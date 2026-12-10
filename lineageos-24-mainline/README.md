# LineageOS 24 (Android 17) on mainline Linux for the ZTE Axon 7

Status (2026-12-08, zip updated 2026-12-10): **alpha / developer preview**. The CI workflow builds a
**stand-alone** TWRP zip (either partition layout: `boot`, `system`,
`userdata`, `cache` as Android's persistent `/metadata`; the super image is
sized for the community layout's 5.5 GiB `system`, so the stock 6 GiB
partition fits it too — no repartitioning in either direction, and an
existing 512 MiB vendor partition is only read for the GPU firmware),
with no multi-boot, boot menu or shim. `AXON7_MULTIBOOT=1` keeps the
developer flavour for the owner's boot-menu slot (not published).
**The stand-alone install path has only been checked with the offline
installer harness (`ci/test-installer.sh`, 13 scenarios), not yet on a
phone**, and the CI image build stopped at a duplicate `nfc_device`
SELinux type (fixed in `57693de`); the next run is the first that can
produce a zip from the merged tree.

The plan, decisions and run history: [PLAN.md](PLAN.md). Radio/data work:
[RIL-PLAN.md](RIL-PLAN.md). Release notes that go into the GitHub release:
[ci/release-notes.md](ci/release-notes.md). The 4.4-kernel LineageOS 22.2
port is in [../lineageos-22.2](../lineageos-22.2); the mainline kernel comes
from Nura ([../postmarketos](../postmarketos)).

| Path | Contents |
| --- | --- |
| `PLAN.md` | plan: LineageOS 24 facts, prior art, kernel/boot/partitions, HAL per hardware block, milestones, risks, every phone run |
| `RIL-PLAN.md` | radio HAL (QMI WMS/DMS/NAS/UIM), IPA v2.5 mobile data, voice |
| `kernel/android-axon7m.config` | Android config fragment merged over Nura's kernel config |
| `kernel/patches/` | Android-specific kernel patches on top of Nura's series (0002-0022: PID 1 `fs_struct`, CRTC fence race, DPU flip completion and kickoff timeout, s6e3ha3 backlight scale, shared-GPU-VM teardown, USB gadget configfs/Android class, CCI IRQ, NGD TX, QSEED2 scaler, GPU DDR votes, NoC keep-alive, SMBCHG/SMB1351, q6voice, btqca ROME reset, `pn5xx-raw`) |
| `aosp/` | patches to AOSP/LineageOS projects (audio HAL tinyalsa, mixer routes, usb configfs MTP, ashmem, ...) |
| `mesa/` | Mesa patches (freedreno cache behaviour, `nocache` default) |
| `device/zte/axon7m/` | LineageOS device tree (codename `axon7m`): BoardConfig, fstab (developer and `.standalone`), sepolicy, HALs (audio, sensors, GNSS, NFC, radio, vibrator), bin scripts |
| `ci/build-release.sh` | server/CI: kernel + image as the release flavour, then the stand-alone zip |
| `ci/make-zip.sh`, `ci/make-standalone-boot.py`, `ci/zip/` | zip packaging and the TWRP installer (`update-binary`) |
| `ci/test-installer.sh` | offline installer harness: 13 scenarios on fake partitions (refusals, EXIT-trap unmounts, reinstall-from-cache, multi-boot refusal, both firmware-link flavours) |
| `scripts/kernel-build.sh` | server: build the 7.3.1 + Nura kernel with the fragment, stage Image/DTB/modules |
| `scripts/los24-build.sh` | server: apply AOSP patches (skips already-applied ones, `scripts/patch-applied.py`), install device tree and kernel, build; developer mode sets `AXON7_MULTIBOOT=1` |
| `scripts/mesa-build.sh` | server: build Mesa 26.x freedreno for the NDK (API 35) |
| `scripts/gen-firmware-links.py` | generates flavour-specific `/vendor/firmware` symlinks (standalone -> `/metadata/axon7-fw`, multiboot -> `/mnt/vendor/fw_vendor`) |
| `scripts/server-sync-device.sh` | PC: copy these files to the server and into the Android tree |
| `scripts/los24-kfast.sh`, `scripts/los24-build-after.sh` | kernel-only test loop, build queue helper |
| `tools/` | NDK tools used by the phone tests (`sensread`, `planedump`, `qmi-raw`, `lc-snap`, `lc-manual`, `cam2test`, NFC clients) |
| `manifest/axon7m.xml` | repo local manifest |

## Build server (`root@compiler`, user `build`)

| What | Where | How |
| --- | --- | --- |
| LineageOS 24.0 source | `/srv/los24/lineage-24.0` (depth 1) | `tmux new -d -s los24sync /srv/los24/sync.sh`, log `/srv/los24/logs/repo-sync.log` (rerun to resume) |
| Kernel tree | `/srv/los24/kernel/linux` (v7.3.1 + Nura series from `main` + `kernel/patches/`, branch `axon7-android`) | `/srv/los24/axon7/repo/lineageos-24-mainline/scripts/kernel-build.sh [setup\|config\|build\|stage\|all]`, log `/srv/los24/logs/kernel-build.log` |
| Kernel output | `/srv/los24/kernel/out`, staged in `/srv/los24/kernel/prebuilt` | |
| Android build | `/srv/los24/lineage-24.0/out` | `tmux new -d -s los24build /srv/los24/axon7/repo/lineageos-24-mainline/scripts/los24-build.sh [targets]`, log `/srv/los24/logs/build-latest.log` |
| Reference trees | `/srv/los24/ref` | outside the Android tree on purpose |

`/srv/aosp` (LineageOS 22.2) is not touched by any of this.

Android build (once the sync is done; first build about 4-6 h, later ones
much less). Developer builds write the multi-boot slot (`los_boot`,
`los_metadata`, `los_data`) and carry the PC's adb key for unattended tests:

```sh
lineageos-24-mainline/scripts/server-sync-device.sh       # on the PC
ssh root@compiler
su - build
cd /srv/los24/lineage-24.0 && source build/envsetup.sh
breakfast axon7m            # or: lunch lineage_axon7m-<release>-userdebug
AXON7_SPEAKER_MUTE=1 lineageos-24-mainline/scripts/los24-build.sh droid
```

Release build (what CI runs; kernel + image as the release flavour, then the
stand-alone zip in `/srv/los24/releases`):

```sh
lineageos-24-mainline/ci/build-release.sh
```

It waits for a running developer build and takes `/srv/aosp/build.lock`
(shared with the 22.2 builds), so only one Android build runs at a time.

## State and where to continue

The state table (per hardware block, every phone run and its evidence) is at
the end of [PLAN.md](PLAN.md) (§9). Latest verified: modem EFS shadow fix
(15/15 boots without MPSS fatals), Bluetooth on every boot (kernel 0021),
camera on both sensors (AE responds, light seen), PN548 NFC AIDL HAL working
with a test shim, IPA v2.5 mobile-data path implemented (blocked on a SIM),
accelerometer scale fixed (kernel 0063). Not started: calls/SMS/data
without SIM, fingerprint, deep sleep, SELinux enforcing. [../to-test.md](../to-test.md)
lists what needs a person; [../HANDOFF.md](../HANDOFF.md) the build server and
test-loop commands.
