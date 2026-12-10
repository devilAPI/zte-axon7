#!/bin/bash
# LineageOS 24 release build on the build server (self-hosted GitHub Actions
# runner, user "build"; or by hand from a checkout of lineageos-24-mainline):
#   1. the checkout's lineageos-24-mainline/ and Nura's kernel patch series
#      -> /srv/los24/axon7/repo (what server-sync-device.sh does from the PC)
#   2. kernel (scripts/kernel-build.sh all)
#   3. image: los24-build.sh droid as a release flavour: no developer adb key,
#      speaker on, AXON7_FIRMWARE=phone (nothing proprietary in the image)
#   4. standalone TWRP zip (ci/make-zip.sh: normal boot/system/userdata, no
#      multi-boot or shim) -> /srv/los24/releases, zip=... in $GITHUB_OUTPUT
#
# Developer builds keep the multi-boot slot (scripts/los24-build.sh sets
# AXON7_MULTIBOOT=1 by default); the owner can also make a multi-boot zip with
# AXON7_MULTIBOOT=1 ci/make-zip.sh OUT DEST.
# Test variant (never for release): AXON7_RELEASE_ADB_KEYS=test-keys/adbkey.pub
# builds the same release flavour with that adb key, so an unattended test
# phone stays reachable after the zip wiped its data; the zip is named
# ...-axon7m-TESTKEYS-NOT-FOR-RELEASE.zip and goes to /srv/los24/releases-testkeys.
# Waits for a running developer build (tmux los24build / los24kernel) first.
# Note: the release flavour changes product files; the next developer build
# rebuilds those (minutes).
set -euo pipefail
src=$(cd "$(dirname "$0")/../.." && pwd)   # checkout root
repo=/srv/los24/axon7/repo
logs=/srv/los24/logs
while tmux has-session -t los24build 2>/dev/null || tmux has-session -t los24kernel 2>/dev/null; do
	echo "waiting for a running developer build ($(date -u +%T))"; sleep 60
done
# One lock for kernel, image and zip: a developer build that starts in
# between would overwrite out/ and the kernel prebuilt before the zip is made
# (2026-11-19: the release build's images were taken over that way, and
# build-latest.log already pointed at the developer build).
exec 8>/srv/aosp/build.lock
echo "== waiting for /srv/aosp/build.lock ($(date -u +%T))"; flock 8; echo "== got the build lock ($(date -u +%T))"
export AXON7_HAVE_BUILD_LOCK=1
echo "== sync $(git -C "$src" log --oneline -1 2>/dev/null || echo '?')"
rsync -a --delete -R -C --exclude=.git \
	"$src/./lineageos-24-mainline" "$src/./postmarketos/pmaports-local/device/testing/linux-zte-axon7" "$repo/"
echo "== kernel $(date -u +%T)"
"$repo/lineageos-24-mainline/scripts/kernel-build.sh" all > "$logs/kernel-latest.log" 2>&1 ||
	{ tail -40 "$logs/kernel-latest.log"; exit 1; }
cat /srv/los24/kernel/prebuilt/version 2>/dev/null || true
echo "== image $(date -u +%T)"
keys=${AXON7_RELEASE_ADB_KEYS:-}
# Experimental build options, opt-in via the environment (both default off in
# the device config). AXON7_SELINUX_ENFORCING=1: enforcing SELinux test image
# (the release stays permissive until a zero-denial stand-alone boot);
# AXON7_NFC=1: the PN548 AIDL HAL + pn5xx_raw (per device.mk: not in CI
# release builds before its phone test passes).
extra=
[ -z "${AXON7_SELINUX_ENFORCING:-}" ] || extra="AXON7_SELINUX_ENFORCING=$AXON7_SELINUX_ENFORCING"
[ -z "${AXON7_NFC:-}" ] || extra="$extra AXON7_NFC=$AXON7_NFC"
[ -z "$extra" ] || echo "== experimental: $extra"
dest=/srv/los24/releases tag=
[ -n "$keys" ] && { dest=/srv/los24/releases-testkeys; tag=TESTKEYS-NOT-FOR-RELEASE; echo "== TEST variant: adb key $keys"; }
rc=0
AXON7_STANDALONE=1 AXON7_MULTIBOOT=0 AXON7_ADB_KEYS=$keys AXON7_SPEAKER_MUTE=0 AXON7_FIRMWARE=phone $extra \
	"$repo/lineageos-24-mainline/scripts/los24-build.sh" droid || rc=$?
tr '\r' '\n' < "$logs/build-latest.log" | grep -E '####|build-exit|FAILED|error:' | tail -20 || true
if [ $rc != 0 ]; then
	# The grep above only catches a few patterns; show the end of the log so
	# the CI job's output contains the actual failing step.
	echo "== build failed (rc $rc), last 60 lines of $logs/build-latest.log:"
	tail -60 "$logs/build-latest.log" | tr '\r' '\n' || true
	exit $rc
fi
echo "== zip $(date -u +%T)"
AXON7_ZIP_TAG=$tag "$repo/lineageos-24-mainline/ci/make-zip.sh" /srv/los24/lineage-24.0/out/target/product/axon7m "$dest"
