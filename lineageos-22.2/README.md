# LineageOS on the ZTE Axon 7

Kernel: [`kernel-4.4/`](kernel-4.4) is a submodule of
[devilAPI/android_kernel_zte_msm8996](https://github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7)
(branch `axon7`, Linux 4.4.302 with the Axon 7 series from
`kernel-4.4-patches/` applied). Check it out with
`git submodule update --init lineageos-22.2/kernel-4.4`.

Status (2026-12-08): **released as unofficial LineageOS 22.2** on two partition
layouts (`lineage-22.2-20261127`, below). Two user reports on the release zip:
no SIM detected, a black camera preview on first start and a boot loop on the
second start (2026-11-14); and a 2026-11-29 report **with logs** (both cameras
working, SIM not detected, boot loop with the SIM inserted, occasional reboots,
no headphone audio, no root). The logs explain the SIM failure and the
instability — a `rild` NULL dereference on every `GET_SIM_STATUS` with a SIM
present — and the fix is in the tree
([`port-22.2/aosp/device_google_cuttlefish-0001-legacy-RIL_CardStatus_v6.patch`](port-22.2/aosp/README.md),
not in a released zip yet). Cellular, calls and mobile data are untested here.
LineageOS 24 (Android 17, mainline kernel) is a separate alpha port
([../lineageos-24-mainline](../lineageos-24-mainline)).

Historical context: before this port, **no LineageOS 19.1 or newer existed for
the Axon 7**, neither builds nor sources (2026-11-05). The newest public ROM
then was an unofficial **LineageOS 18.1 (Android 11)** by blueyfish / rcky844
(tipzbuilds), 2026-11-01.

Our port (2026-11-07): **LineageOS 22.2 (Android 15) boots to the setup
wizard** in the triple boot (shim menu entry, `los_boot`, /data on `los_data`, file-based encryption), with the 4.4 kernel port
([KERNEL-4.4-PORT.md](KERNEL-4.4-PORT.md)) and the device tree series in
`port-22.2/` (0001-0059, plus eight patches to the Android tree in
`port-22.2/aosp/` and kernel patches 0001-0039). Developer builds; the
2026-11-08 findings below were the first phone runs.
Confirmed on the phone (2026-11-08): display, touch, USB/adb,
backlight, Wi-Fi, Bluetooth, NFC, 42 sensors, GPS service, flashlight,
fingerprint driver and daemon, both cameras detected (HAL3), the sound card
(AK4961 + AK4490, audio HAL routes and the speaker amplifier switch on), the
modem with `rild` on the Android 15 radio AIDL services for both SIM slots,
telephony starting cleanly (dual SIM). Open: the rear camera reports an empty
stream configuration (0x0, the camera app crashes; the front camera's is
complete), audible sound and fingerprint enrolment untested,
screen colours on one half after waking, calls/data with a SIM (untested).

**A2017U (US):** the device tree's OTA assert accepts `ailsa_ii`/`axon7`
plus the `A2017U`/`ZTE_A2017U` and `A2017`/`ZTE_A2017` model strings (our
phones report model `ZTE_A2017U`, device `ailsa_ii` in TWRP), and a user
reports 22.2-20261109 booting on an A2017U 4/64. Three U-specific traps are
documented in
[../docs/variant-a2017u.md](../docs/variant-a2017u.md): stock B35 has no
fastboot (restore it with the B15-NEW EDL `aboot`+`fbop`, then reflash TWRP),
TWRP 3.7 can format `/data` as f2fs while this ROM needs ext4, and PARTY's
download is dead (`tools/axon7-make-vendor.sh` replaces it). Cellular is
**untested** on A2017U. The read-only `tools/axon7-preflight.sh --rom los22`
checks these before flashing; it warns (not fails) when vendor is absent,
because the release zip installs on the stock layout too.

Old vendor blobs on Android 15, and what makes them run (2026-11-08):

| Blob | Problem | Fix |
| --- | --- | --- |
| rild (IRadio 1.0-1.3 only) | Android 15 needs radio AIDL / IRadio 1.4+ | `rild_axon7`: cuttlefish `libril-modem-lib` on top of the Qualcomm RIL (0033) |
| libril-qc-qmi-1 | Android 8 sized `Parcel` on its stack (stack corruption) | imports renamed to `PaRcel`, `libril_parcel_shim` (0043) |
| netmgrd, cnd, ATFWD, IMS daemons, gnss, RIL hooks | `gBnConstructorMap` gone from libhidlbase | `aosp/system_libhidl` patch |
| pm-service | RefBase on the stack aborts | `aosp/system_core` patch |
| rild (libsettings), Widevine | `libprotobuf-cpp-*-v28` | AOSP vndk v28 prebuilts, soname `-v28` (0037) |
| camera, fingerprint | `libstdc++.so`, `libimg_utils`, `libandroid.so`, `checkCallingPermission` | `libstdc++_vendor`, frameworks/av patch, dropped NEEDED, `libbinder_perm_shim` |
| camera HAL | cameras exposed as HAL1 | `persist.vendor.camera.HAL3.enabled=1` (0045) |
| ims_rtp_daemon | `libmedia.so` | NEEDED dropped (unused) |

The released zip (`lineage-22.2-*-UNOFFICIAL-axon7.zip`) is not for the triple boot: it
writes `boot` and would replace the boot menu. Test boots run unattended
with `ios/tools/axon7-los-test.sh`. Developer builds (`AXON7_ADB_KEYS`)
have adb for that one host and write each boot's log to `los_metadata`;
unattended test boots also set `AXON7_TEST=1`.

User reports on the release zip (2026-11-14, one A2017G user, details in
`../XDA-POST-LINEAGEOS.md`): it installed (so that phone had
`TZ.BF.4.0.1-00353` and a vendor partition: `verify_trustzone` asserts, and
`block_image_update` does not create a missing by-name node) and booted to
the home screen, but **no SIM was detected**, the **camera app showed a black
screen**, and the **second start boot-looped**. None of the three was seen on
our phone, which differs in three ways: no SIM was ever inserted
(`rild_axon7`, 0033/0043/0046, never served a SIM), the release variant
(/data on `userdata`, microSD voldmanaged) was never booted (devtest keeps
/data on `los_data`), and the firmware/camera module is a different unit.
To check on the next build (needs the build server):

- `userdata` label: 0027 found that ueventd labels by-name nodes by the
  platform path only (`/dev/block/bootdevice/...` patterns never match;
  fsck/tune2fs on `los_data` were denied). Check that the release image
  labels userdata: `grep -n 'by-name/userdata\|by-name/cache'` in
  `$OUT/vendor/etc/selinux/vendor_file_contexts` and
  `$OUT/system/etc/selinux/plat_file_contexts`. If only the bootdevice path
  is there, add to `sepolicy/vendor/file_contexts`
  `/dev/block/platform/soc/624000\.ufshc/by-name/userdata u:object_r:userdata_block_device:s0`
  (and `cache` with `cache_block_device`).
- SIM: with a SIM in slot 1, `adb logcat -b radio` for `GET_SIM_STATUS` /
  `getIccCardStatus` replies from `rild_axon7`, and `dumpsys telephony.registry`.
  Answered by the 2026-11-29 logs: rild crashed on every reply (below).
- Second start: with a SIM inserted, a `com.android.phone` crash loop would
  make RescueParty reboot (looks like a boot loop); `adb logcat -b crash`.
  Answered by the 2026-11-29 logs: rild, not com.android.phone, crash-looped
  (below); RescueParty was not involved.

## User report with logs (2026-11-29, `lineage-22.2-20261127`, A2017G, SIM in slot 1)

Both cameras work (the 2026-11-14 black preview did not reappear). The phone
boot-looped with the SIM inserted, usually booted without it, with occasional
reboots; no audio on plugged-in headphones; no root (Magisk Alpha 30.7/31.1
boot-loops, Lygisk and KernelSU call the 4.4 kernel unsupported). The log
archive of that phone (28 logcat rotations, pstore, TWRP):

- **SIM: rild crash-loop, root cause found and fixed.** Every
  `RIL_REQUEST_GET_SIM_STATUS` reply crashed rild with SIGSEGV at NULL:
  `getIccCardStatusResponse: Invalid response` in `RILC`, then
  `radio_1_6::getIccCardStatusResponse` → `RIL_onRequestComplete` in
  `libril-modem-lib.so`. The 2017 Qualcomm RIL answers with a 408-byte
  `RIL_CardStatus_v6`; cuttlefish's `radio_1_6` only accepts the 888-byte
  `RIL_CardStatus_v1_5`, so the reply was "invalid" — but the v1_5 conversion
  still read `p_cur->base.base.iccid` (past the shorter struct) and
  dereferenced the NULL `rilAppStatus` in its applications loop, which runs
  exactly when a SIM is present (`num_applications > 0`). Without a SIM the
  loop is skipped — which is why our phone (no SIM ever) never crashed.
  Several crashes per minute, hundreds of `avc` denials and debuggerd dumps
  each: no SIM could ever be served. Fix:
  [`port-22.2/aosp/device_google_cuttlefish-0001-legacy-RIL_CardStatus_v6.patch`](port-22.2/aosp/README.md)
  (views a v6-sized reply as v1_5, guards the invalid path); verified by
  [`tests/test-cuttlefish-card-status.cpp`](tests/test-cuttlefish-card-status.cpp),
  which builds the old and the patched decision logic against the real r32
  struct definitions: the old code segfaults exactly like the tombstones,
  the patched code serves the same reply (also under ASan/UBSan, and the
  genuine v1_5 and NULL paths are unchanged). `ci/build-zip.sh` applies the
  AOSP patches before building. Next build needed.
- **Boot loop / reboots:** around the rild storm the phone rebooted
  repeatedly (three boots within seconds of each other; the boot after them
  reports `kernel_panic,bug` for the previous one). Most likely fallout of
  the crash storm (tombstone generation + `audit_lost` > 800 backlog), but
  the panics themselves were
  not captured: pstore's `console-ramoops` holds only the LK bootloader log,
  the kernel console never reaches it. Verify with the fix that both the SIM
  boot loop and the no-SIM reboots disappear; if a panic remains, capture
  `/sys/fs/pstore` before anything else boots (as the test loop already does).
- **Headphones:** plugging in switches the route to the AK4490 hi-fi path
  (`headphones-hi-fi` backend; kernel logs show quat-MI2S up, ISL54405 select
  to AK4490, unmute — then a ~10 s power cycle repeating). At the same time
  audioserver aborted repeatedly on binder `TimeCheck` timeouts
  (`setDeviceConnectionState`, 11x `setForceUse`), i.e. an audio route change
  blocked for seconds and audioserver restarted mid-playback. The kernel also
  reports `msm_pcm_playback_close: CMD_EOS failed` on front-end close. This
  was observed only during the rild storm; retest with the fixed build first.
  Not related: the eight `ak4961_{cram,pram,aram}_*.bin` voice-scenario
  coefficient files the codec driver requests and the 2018 vendor never had
  (`ak4961_aram_null`, `ak4961_cram_null`, `ak4961_cram_narrow_hs/hp/hf`,
  `ak4961_cram_wide_headset`, `ak4961_pram_narrow`, `ak4961_pram_barge_in`;
  the blueyfish blob list matches the stock Oreo vendor, which also lacks
  them — stock behaves the same, so this is not the headphone problem and
  not fixable by blobs that do not exist in any dump we have).
- **Root:** unchanged by this fix, still open. Magisk Alpha patches the boot
  image but the result boot-loops (no logs of that boot were captured); Lygisk
  and KernelSU refuse the 4.4 kernel (KernelSU suggests a "legacy support
  driver" — that means kernel-side integration, which this 4.4 tree does not
  have). Nothing to test on the phone until someone builds a KernelSU-legacy
  kernel or Magisk-on-4.4 logs arrive.

## User report with logs (2026-12-12, `lineage-22.2-20261209`, A2017G, stock layout)

Both cameras work, root achieved with Magisk Alpha 31.1. SIM still not
detected; reboots correlate with the microSD card (none inserted: mostly
stable; microSD: frequent; SIM+microSD: typically reboots); music plays on
the speakers, plugging headphones stays silent and switching takes ~10 s.
The log archive of that phone (37 logcat files across ~20 boots, pstore of
four crashed boots):

- **SIM: detected now, but no subscription was created - root cause found
  and fixed.** The 2026-12-09 fix works: rild stays alive, the framework
  receives `CARDSTATE_PRESENT` with the USIM app (`APPSTATE_PIN`,
  `pin1=PINSTATE_ENABLED_NOT_VERIFIED`), the radio powers on and the SIM
  state reaches `PIN_REQUIRED` (in one boot even SIM records loaded:
  `EF_LI LOADED`). But the card status is a legacy `RIL_CardStatus_v6`,
  which has no `iccid` — and Android 15 builds the subscription from it:
  `UiccSlot.mIccIds` stays empty (`mIccId={0=}`),
  `areUiccAppsEnabledOnCard` returns false ("updateSubscription: UICC
  app disabled on slot 0") and `SubscriptionManagerService` never creates
  a subscription record. Without it Settings shows no SIM at all — and no
  PIN prompt, so the PIN-locked SIM can never be unlocked. The same v6
  gap also left `physicalSlotId=-1` (tolerated: the framework falls back
  to the phone id). Fix:
  [`port-22.2/aosp/device_google_cuttlefish-0002-serve-iccid-of-a-pin-locked-sim.patch`](port-22.2/aosp/README.md):
  the shim reads EF_ICCID (MF-level, readable before PIN verification)
  through the vendor's own `SIM_IO`, caches the BCD-decoded ICCID per
  slot, serves it with the next card status and kicks the framework with
  `RIL_UNSOL_RESPONSE_SIM_STATUS_CHANGED`. Verified by
  [`tests/test-cuttlefish-iccid.cpp`](tests/test-cuttlefish-iccid.cpp).
  Built: the `lineage-22.2-20261215` draft (untested on a phone; the
  `lineage-22.2-20261216` build adds the ramoops ECC kernel patch on top).
  Then SIM in slot 1, expect a SIM entry in Settings
  showing "locked (PIN)" with a working PIN prompt (test with a SIM
  whose PIN is known), or full service with a PIN-less SIM.
- **Reboots: the crashes are kernel-side, all captured panics are different,
  the microSD correlation is real but not explained.** Three readable panic
  signatures in four pstore dumps (the dumps are ECC-corrupted from the warm
  reboots, single-bit errors everywhere): an `Internal error: Oops - BUG` in
  binder (`binder_next` / `binder_inc_ref_for_node` from a system_server
  binder thread, ~116 s after boot), a V4L2 `video_usercopy` oops from the
  camera daemon (~23 s), and an el0 exception with `gic_handle_irq` on the
  stack (~39 s, `ActivityManager` interrupted). Three different subsystems
  point at memory corruption rather than one bug; the boots with SIM+SD
  die fastest (one crashed mid SIM-records loading, 30 s after boot).
  All pstore dumps show the microSD enumerated and healthy
  (`SDR104 SDXC`, 118 GiB) - the card itself is not the problem. Next
  step: ramoops ECC is prepared as
  [`kernel-4.4-patches/0039-ARM-dts-axon7-ramoops-ECC-so-panic-logs-survive.patch`](kernel-4.4-patches/0039-ARM-dts-axon7-ramoops-ECC-so-panic-logs-survive.patch)
  (`ecc-size = <16>`; the kernel's RS code then corrects up to 8 byte
  errors per 128-byte block - the observed flip density is ~1.6), which
  makes the next crash dumps readable. In the kernel fork since 2026-12-16
  (69414c95); the server's fork follows the GitHub fork via the
  `22.2 kernel fork sync` dispatch workflow (`.github/workflows/`), and the
  zips from `lineage-22.2-20261216` on carry it. If the corruption pattern
  persists despite ECC, a KASAN debug kernel is the next step.
- **Headphones: the route switches, the DAC is programmed - still silent.**
  The 2026-12-12 logs (without any rild storm) show the full switch works:
  jack IRQ → `WiredAccessoryManager` → HAL `connect=4` →
  `out_snd_device(8: headphones-hi-fi)` → mixer path applied → AK4490
  powered (I2C writes seen), AK8157 clock opened, `mute[OFF]`,
  `isl54405_sel_gpio` to AK4490 — all within ~400 ms, so the long switch
  the user perceives is not the routing itself. What is real: on device
  switch the audio policy binder calls stall for seconds (`TimeCheck
  second chance` for `setForceUse`/`listAudioPatches`/`listAudioPorts`)
  and every stream close hits `msm_pcm_playback_close: CMD_EOS failed,
  cmd_pending 0x8` (the DSP never returns EOS; a ~500 ms close path).
  The silence itself: the stream runs, unmuted, but the ACDB lookup for
  the headphone device fails right at the switch
  (`Failed to fetch the lookup information of the device 000000CF`
  (=207, the headphones-hi-fi acdb id) and `ACDB AFE returned = -19`)
  — whether the AFE route to quat-MI2S is then established needs
  on-device checking (compare a speaker session's kernel log lines).
  The ~10 s power cycle is the deep-buffer stream going to standby after
  the music activity paused (screen off) and reopening on the next
  write — normal, but it hides the silence problem. Retest with a
  build that has the SIM fix and no crash storm around; if still silent,
  capture `cat /proc/asound/card0/pcm*/sub0/hw_params` during playback
  and a speaker-vs-headphones kernel log diff.

| File | Contents |
| --- | --- |
| [FLASHING-PLAN.md](FLASHING-PLAN.md) | installing LineageOS 18.1 (or crDroid 7.39) on an A2017G: files, checksums, what the installer checks, backups, EDL rescue |
| [BUILD-PLAN-LOS22.md](BUILD-PLAN-LOS22.md) | what porting LineageOS 22.2 (Android 15) takes: a 4.4 kernel port (as gemini / LG msm8996 got), device tree forward-port, blob shims, and a build setup for an 8-thread / 31 GB / 400 GB machine |
| `build/local_manifests/axon7.xml` | repo local manifest for the build |
| [port-22.2/](port-22.2/) | the device tree forward-port to 22.2 (patch series `device_zte_axon7/0001`-`0059` plus patches to the Android tree in `aosp/`) |
| [ci/build-zip.sh](ci/build-zip.sh) | CI build of the release zip: applies the AOSP patches, then two builds (vendor / stock layout, each in its own layout-stamped out dir) combined by `ci/combine-zip.py` |
| [`tests/test-cuttlefish-card-status.cpp`](tests/test-cuttlefish-card-status.cpp) | executable check of the SIM crash fix: old logic segfaults like the phone, patched logic serves the legacy card status (plain, -O0 and ASan/UBSan builds) |
| [`tests/test-cuttlefish-iccid.cpp`](tests/test-cuttlefish-iccid.cpp) | executable check of the pre-PIN ICCID fix: BCD vectors and malformed replies, cache and kick state machine, attempt cap and reset |
| [docs/flash-test-20261127-stock-layout.md](docs/flash-test-20261127-stock-layout.md) | flash test of `lineage-22.2-20261127` on ZTE's stock layout (A2017G, TWRP 3.3.1-0) |
| [ci/monthly-security-update.sh](ci/monthly-security-update.sh) | one script for the monthly upstream security-patch update (below) |

## Monthly security-patch updates

`ci/monthly-security-update.sh` runs on the build server as user `build`;
copy it together with `port-22.2/` and `kernel-4.4-patches/` into one scratch
directory (the script documents the exact commands). It waits for
`/srv/aosp/build.lock`, records the old `ro.build.version.security_patch`,
old zip and sha256, proves that all 57 device and 38 kernel patches apply to
their bases, saves the three forked project heads, syncs `lineage-22.2`
(`repo sync`, `-j4`), restores the forks, re-applies the eight AOSP patches
(including both cuttlefish RIL shim patches),
rebuilds the standalone zip (`AXON7_STANDALONE=1`, `-j4`), and writes a
summary with before/after patch levels and hashes. The vendor patch string
stays at the level of the 2018 Oreo blobs (`2018-12-01`); only the platform
patch level follows upstream. No phone is touched: flashing the new zip is
a human step.

2026-11-26/27 run: the tree started at manifest `10ba61c` and platform patch
`2026-10-01`; upstream `lineage-22.2` moved to `353894c` ("manifest: Track
forks for 2026-11 ASB"). The port patches were checked in throwaway repos:
57/57 device patches apply to `b125362` and 38/38 kernel patches to `535079d`
(server logs `verify-r3/{device,kernel}.log`). After `repo sync -j4` the
device, kernel and vendor forks were restored byte-for-byte (including the
untracked port files) and the five AOSP patches were re-applied. The standalone
zip `lineage-22.2-20261126-UNOFFICIAL-axon7.zip` was rebuilt successfully with
`m -j4`: platform patch `2026-10-01` → `2026-11-01`, vendor blob patch still
`2018-12-01`. Its SHA-256 is
`570d84087ac0f2f3c03fb4dd83b8c3297d716c82abe90b0a3d91470d8cea609e`
(`sha256sum -c` passed against the `.sha256` file on the server). Full run
evidence: `/srv/aosp/axon7-monthly-22.2/sec22-resume.log` and
`monthly-20261126-211513.summary`. No phone was touched; flashing the new zip
is a human step.

ROM zips, recovery images and vendor blobs are not in this repository.

**Partition layouts (released 2026-11-27):** the release zip is built twice from one tree
(`ci/build-zip.sh`: `AXON7_STANDALONE=1` with a vendor image, `AXON7_STANDALONE=novendor`
with the vendor files inside system and `/vendor -> /system/vendor`) and combined by
`ci/combine-zip.py`. Its updater-script first runs the read-only `ci/axon7-layout.sh`
(vendor partition >= 512 MiB: community layout; else stock layout; system/boot unusable:
abort before any write). Offline tests: `ci/test-layout.sh`, `ci/test-combine.py`
(with `EDIFY_SIM`, the real AOSP edify interpreter, built by `ci/edify-sim/build.sh`).
Device tree: `port-22.2/device_zte_axon7/0059` (labels and `fs_config` for
`/system/vendor`, verified against the vendor-layout image: 1882 identical labels with
`ci/verify-stock-image.py`, which checks the built image through `debugfs`).

`lineage-22.2-20261127` is the first release built from this: platform security patch
`2026-11-01`, A2017U/A2017 model strings accepted in the OTA assert. Flash test on an
A2017G with ZTE's original layout and TWRP 3.3.1-0 passed —
[`docs/flash-test-20261127-stock-layout.md`](docs/flash-test-20261127-stock-layout.md):
installed, booted, SELinux enforcing with 0 denials, Wi-Fi/audio/camera services up,
2 h 39 min uptime. TWRP-side fixes found by that test: `axon7-layout.sh` needs
`#!/sbin/sh` (TWRP has no `/bin/sh`) and 64-bit size compares (TWRP 3.3.1's busybox
`[ -ge ]` overflows above 4 GiB). The newer `lineage-22.2-20261126` standalone zip
(vendor layout, same ASB) was not flashed.
