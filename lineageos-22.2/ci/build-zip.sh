#!/bin/bash
# Build the standalone LineageOS 22.2 TWRP zip on the build server (run by the
# self-hosted GitHub Actions runner, user "build", or by hand).
#
# Release flavour (/data on userdata, microSD for Android, no multi-boot), no
# developer adb keys, no test files. TWO builds of the same tree, then combined
# (combine-zip.py) into one zip that detects the layout at install time:
#   AXON7_STANDALONE=1        community layout: vendor partition (512 MiB after system)
#   AXON7_STANDALONE=novendor ZTE's original layout: vendor files inside system
# AXON7_REUSE_VENDOR=1 keeps an existing $AXON7_RELEASES/parts/vendor.zip (same tree).
# Set AXON7_LAYOUTS=vendor to build only the first (the old single-layout zip).
#
# Output: /srv/aosp/releases/lineage-22.2-DATE-UNOFFICIAL-axon7.zip + .sha256;
# the zip path also goes to $GITHUB_OUTPUT (zip=...).
set -euo pipefail
tree=${AXON7_TREE:-/srv/aosp/lineage-22.2}
dest=${AXON7_RELEASES:-/srv/aosp/releases}
out=$tree/out/target/product/axon7
# Absolute directory of this script, captured BEFORE the cd into $tree below:
# CI runs "bash lineageos-22.2/ci/build-zip.sh" from the workspace, so $0 is
# relative and a later dirname "$0" would resolve inside the Android tree
# (CI 2026-12-08: "cd: lineageos-22.2/ci/../port-22.2/aosp: No such file or
# directory").
here=$(cd "$(dirname "$0")" && pwd)

# one build at a time in this tree (manual builds use the same lock)
# (AXON7_HAVE_LOCK=1 or AXON7_BUILD_LOCK_FD=9: the caller already holds it)
if [ -z "${AXON7_HAVE_LOCK:-}" ] && [ "${AXON7_BUILD_LOCK_FD:-}" != 9 ]; then
	exec 9>/srv/aosp/build.lock
	echo "== waiting for the build lock $(date +%T)"; flock 9; echo "== got it $(date +%T)"
fi

cd "$tree"
# The monthly updater passes the fork heads it restored. Re-check immediately
# before the build: an untracked port file or a wrong HEAD must abort, not
# produce a zip from a half-restored tree.
if [[ -n ${AXON7_EXPECT_DEVICE_SHA:-} ]]; then
	dev_head=$(git -c safe.directory='*' -C device/zte/axon7 rev-parse HEAD)
	kernel_head=$(git -c safe.directory='*' -C kernel/zte/msm8996 rev-parse HEAD)
	if [[ $dev_head != "$AXON7_EXPECT_DEVICE_SHA" || $kernel_head != "$AXON7_EXPECT_KERNEL_SHA" ]]; then
		echo "ERROR: wrong fork heads: device=$dev_head (want $AXON7_EXPECT_DEVICE_SHA), kernel=$kernel_head (want $AXON7_EXPECT_KERNEL_SHA)" >&2
		exit 1
	fi
	for p in device/zte/axon7 kernel/zte/msm8996 vendor/zte; do
		if [[ -n $(git -c safe.directory='*' -C "$p" status --porcelain) ]]; then
			echo "ERROR: $p is dirty (untracked port files?) before the build" >&2
			exit 1
		fi
	done
	echo "== verified fork heads device=$dev_head kernel=$kernel_head, trees clean $(date +%T)"
fi
# shellcheck disable=SC1090
. ~/.profile
ulimit -n 65536
# No SOONG_GOMEMLIMIT export: nothing in the lineage-22.2 soong reads it and
# soong_build runs with env -i, so the heap limit has to come from the
# build/blueprint patch below (port-22.2/aosp) or the kernel OOM-kills the
# Android.bp analysis on the 31 GB build container (CI 2026-12-08).
export USE_CCACHE=1 CCACHE_EXEC=/usr/bin/ccache CCACHE_DIR=/srv/aosp/.ccache
export AXON7_ADB_KEYS= AXON7_TEST=
layouts=${AXON7_LAYOUTS:-both}
parts=$dest/parts
mkdir -p "$parts"

# The patches to the AOSP-side projects (the cuttlefish RIL shim among them)
# from this checkout. The monthly updater applies the same patches after its
# repo sync; here they are already committed in the tree and each application
# is skipped when its commit is already present, so this is a no-op unless a
# repo sync moved a project upstream.
aosp_patch_dir=$(cd "$here/../port-22.2/aosp" && pwd)
patch_subject() {	# a format-patch file's commit subject, unwrapped
	awk '/^Subject: /{
		sub(/^Subject: (\[PATCH[^\]]*\] )?/, "")
		s = $0
		while ((getline line) > 0 && line ~ /^ /) { s = s line }
		print s; exit
	}' "$1"
}
aosp_patch() {
	local proj=$1 f=$2
	# Idempotency by commit subject, like the device series below: git am
	# commits get a new SHA on every machine, and the reverse-apply check
	# breaks as soon as a later patch of the same project edits an earlier
	# one's context (cuttlefish 0002 on top of 0001: with both committed,
	# the reverse AND the forward check of 0001 fail, CI 2026-12-16).
	# Subjects survive re-exports and re-applies.
	if git -C "$tree/$proj" log --format=%s | grep -qxF "$(patch_subject "$f")"; then
		echo "== $proj: $(basename "$f") already applied"
		return 0
	fi
	if ! git -C "$tree/$proj" apply --check "$f"; then
		echo "ERROR: $(basename "$f") neither applied nor applicable to $proj (a repo sync moved it?)" >&2
		exit 1
	fi
	if ! git -C "$tree/$proj" am --whitespace=nowarn "$f"; then
		git -C "$tree/$proj" am --abort >/dev/null 2>&1 || true
		echo "ERROR: git am failed for $proj ($(basename "$f"))" >&2
		exit 1
	fi
	echo "== $proj: applied $(basename "$f") -> $(git -C "$tree/$proj" rev-parse --short HEAD)"
}
aosp_patch build/blueprint "$aosp_patch_dir/build_blueprint-0001-bootstrap-soft-memory-limit-for-soong_build.patch"
aosp_patch frameworks/av "$aosp_patch_dir/frameworks_av-0001-img_utils-vendor-available.patch"
aosp_patch frameworks/base "$aosp_patch_dir/frameworks_base-0001-SystemUI-flashlight-strength-slider-on-long-press.patch"
aosp_patch frameworks/base "$aosp_patch_dir/frameworks_base-0002-SystemUI-flashlight-strength-set-handlesLongClick-on.patch"
aosp_patch system/core "$aosp_patch_dir/system_core-0001-libutils-vendor-refbase-stack.patch"
aosp_patch system/libhidl "$aosp_patch_dir/system_libhidl-0001-old-constructor-maps.patch"
aosp_patch device/google/cuttlefish "$aosp_patch_dir/device_google_cuttlefish-0001-legacy-RIL_CardStatus_v6.patch"
aosp_patch device/google/cuttlefish "$aosp_patch_dir/device_google_cuttlefish-0002-serve-iccid-of-a-pin-locked-sim.patch"

# The device fork on the server carries the port series up to its head; the
# patches beyond it (the stock-layout 0058/0059 today) are applied for this
# build and the fork is reset back at the end - the 2026-11-27 manual build
# did the same by hand ("applied during the build only, device tree restored
# afterwards"). Without them AXON7_STANDALONE=novendor changes nothing in the
# board config and the "stock" zip gets a vendor image (CI 2026-12-09, caught
# by combine-zip.py). The monthly updater's AXON7_EXPECT_DEVICE_SHA check ran
# above, before this; the EXIT trap puts the fork back for it either way.
dev_head=$(git -c safe.directory='*' -C device/zte/axon7 rev-parse HEAD)
cleanup() {
	git -c safe.directory='*' -C "$tree/device/zte/axon7" reset --quiet --hard "$dev_head"
}
trap cleanup EXIT
dev_patches=$here/../port-22.2/device_zte_axon7
# Whether a series file is already in the fork is decided by commit subject:
# the fork carries commits that are not in the exported series (60 commits vs
# 59 patches) and its early commits no longer content-match the files (patch-
# id mismatch tried to git am 0001, CI 48300573731), but subjects survive
# rebases and re-exports. Files whose subject is in the fork history are
# skipped, the rest are applied in series order.
dev_subjects=$(git -c safe.directory='*' -C device/zte/axon7 log --format=%s)
for f in "$dev_patches"/[0-9][0-9][0-9][0-9]-*.patch; do
	if printf '%s\n' "$dev_subjects" | grep -qxF "$(patch_subject "$f")"; then continue; fi
	if ! git -c safe.directory='*' -C device/zte/axon7 am --whitespace=nowarn "$f"; then
		git -c safe.directory='*' -C device/zte/axon7 am --abort >/dev/null 2>&1 || true
		echo "ERROR: git am failed for $(basename "$f")" >&2
		exit 1
	fi
	echo "== device/zte/axon7: applied $(basename "$f")"
done

build_one() {	# $1 = vendor|stock
	local flavour out=$tree/out/target/product/axon7
	if [ "$1" = vendor ]; then
		flavour=1; unset OUT_DIR
	else
		# The stock-layout tree has /system/vendor as a real directory, the
		# vendor build has it as a symlink to /vendor: they cannot share an out/.
		# absolute: vendor/lineage's kernel O= prefix logic only copes with the standard out/
		flavour=novendor; export OUT_DIR=${AXON7_STOCK_OUT_DIR:-/srv/aosp/out-novendor}
		out=$OUT_DIR/target/product/axon7
		# This out dir is for the stock layout only, and its state is probed,
		# never stamped: a stamp says what a previous run intended, but the
		# stock build before the 0058/0059 patches (CI 2026-12-09) left a
		# vendor-configured staging tree behind - system/vendor as a symlink
		# to /vendor - on which the stock graph's mkdir system/vendor/etc died
		# with ENOENT at 43 % (2026-11-27's reuse tripped the system/vendor
		# symlink guard the same way). Any staging whose system/vendor is not
		# a real directory belongs to another layout: wipe it; the shared
		# ccache keeps that cheap.
		if [ -L "$out/system/vendor" ] || { [ -e "$out/system/vendor" ] && [ ! -d "$out/system/vendor" ]; }; then
			what=vendor-layout; [ -L "$out/system/vendor" ] || what=unknown-layout
			echo "== $OUT_DIR holds $what state (system/vendor is $([ -L "$out/system/vendor" ] && echo a symlink || echo 'not a directory')), wiping it for the $flavour build"
			rm -rf "$OUT_DIR"
		fi
		mkdir -p "$OUT_DIR"
	fi
	export AXON7_STANDALONE=$flavour
	# Files that developer/test builds copied into out/ stay there otherwise.
	rm -f "$out"/vendor/etc/init/init.axon7-test.rc "$out"/vendor/etc/axon7-misc-pmos.bin \
		"$out"/vendor/bin/axon7-testguard.sh "$out"/vendor/etc/init/init.axon7-log.rc \
		"$out"/vendor/bin/axon7-testlog.sh "$out"/product/etc/security/adb_keys
	rm -f "$out"/lineage-22.2-*-UNOFFICIAL-axon7.zip "$out"/lineage-22.2-*-UNOFFICIAL-axon7.zip.sha256sum
	set +u
	source build/envsetup.sh >/dev/null
	breakfast axon7 >/dev/null
	set -u
	echo "== $1 layout $(date) device $(git -c safe.directory='*' -C device/zte/axon7 log --oneline -1)"
	echo "== kernel $(git -c safe.directory='*' -C kernel/zte/msm8996 log --oneline -1)"
	m -j10 bacon
	cp "$(ls -t "$out"/lineage-22.2-*-UNOFFICIAL-axon7.zip | head -1)" "$parts/$1.zip"
	# raw images for ci/verify-stock-image.sh (the out/ copies are overwritten by the next build)
	cp "$out/system.img" "$parts/$1-system.img"
	[ "$1" != vendor ] || cp "$out/vendor.img" "$parts/vendor-vendor.img"
}

case $layouts in
	vendor) build_one vendor ;;
	both)	# AXON7_REUSE_VENDOR=1: keep an existing parts/vendor.zip (same source tree)
		if [ -z "${AXON7_REUSE_VENDOR:-}" ] || [ ! -f "$parts/vendor.zip" ]; then build_one vendor; fi
		build_one stock ;;
	*) echo "AXON7_LAYOUTS must be vendor or both" >&2; exit 2 ;;
esac

name=$(unzip -p "$parts/vendor.zip" META-INF/com/android/metadata | sed -n "s/^post-timestamp=//p" | xargs -I{} date -u -d @{} +lineage-22.2-%Y%m%d-UNOFFICIAL-axon7.zip)
mkdir -p "$dest"
if [ "$layouts" = both ]; then
	sec=build/make/target/product/security
	python3 "$here/combine-zip.py" --vendor-zip "$parts/vendor.zip" --stock-zip "$parts/stock.zip" \
		--out "$dest/$name" \
		--sign-cmd "java -Djava.library.path=$tree/out/host/linux-x86/lib64 -jar $tree/out/host/linux-x86/framework/signapk.jar -w $tree/$sec/testkey.x509.pem $tree/$sec/testkey.pk8 {in} {out}"
else
	cp "$parts/vendor.zip" "$dest/$name"
fi
(cd "$dest" && sha256sum "$name" > "$name.sha256")
echo "== $dest/$name ($(du -h "$dest/$name" | cut -f1))"
if [ -n "${GITHUB_OUTPUT:-}" ]; then echo "zip=$dest/$name" >> "$GITHUB_OUTPUT"; fi
