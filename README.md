# zte-axon7

Software for the ZTE Axon 7 (`ailsa_ii` / `axon7`, Snapdragon 820):
LineageOS 22.2, LineageOS 24 and Nura (Linux), plus an experimental iOS 16
port and the hardware documentation gathered while building them. The
installable systems are for owners of the phone; the multi-boot setup used
to develop them is the owner's internal tool and not part of the install
path (see the note at the end of the iOS section).

| System | Base | Maturity | Install |
| --- | --- | --- | --- |
| [LineageOS 22.2](lineageos-22.2/) | Android 15, 4.4 kernel, ZTE drivers | unofficial release, **recommended** | TWRP zip, internal storage |
| [LineageOS 24](lineageos-24-mainline/) | Android 17, mainline Linux 7.3.1, open GPU drivers | alpha | TWRP zip, internal storage |
| [Nura](postmarketos/) | postmarketOS-based Linux, mainline 7.3.1 | beta | internal storage (userdata) or microSD card |
| [iOS 16](#experimental-ios-16) | iOS 16.7.16, XNU port (experimental) | alpha | build from source, no download |

For a phone to use, LineageOS 22.2 is the most complete build: it runs ZTE's
own drivers, so the cameras, fingerprint reader, NFC and sleep work.
LineageOS 24 uses the mainline kernel and Mesa instead of the old kernel and
vendor blobs, but has no calls, no mobile data and no deep sleep yet. The
SIM card has never been served on any of these systems; cellular is untested
everywhere.

## LineageOS 22.2 (Android 15)

Unofficial LineageOS 22.2 on the 4.4 kernel with the stock Axon 7 drivers.
A TWRP zip that installs on **either partition layout**: with the community
vendor partition (as for LineageOS 16–18.1) or on ZTE's original layout with
no vendor partition (the vendor files go inside the system image, no
repartitioning). The installer runs a read-only layout check before it writes
anything and stops if neither layout fits.

Works: display, touch and the three touch keys, backlight, Wi-Fi, Bluetooth
(including audio), hotspot, NFC, 42 sensors, GPS, fingerprint, both cameras
with OIS, sound, file-based encryption, SELinux enforcing. Platform security
patch level follows upstream monthly (2026-11-01 in the newest zip; the
vendor blob patch level stays at the 2018 Oreo blobs).

Open: SIM detection, calls, SMS and mobile data are untested (one user
reports the SIM not detected); one user each reports a black camera preview
and a boot loop on the second start; the phone sometimes wakes or locks by
itself.

The stock-layout install was tested on an A2017G with TWRP 3.3.1-0: it
installed and booted, SELinux enforcing, no denials, stable over hours
([flash test report](lineageos-22.2/docs/flash-test-20261127-stock-layout.md)).

- Download: [newest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest)
  (`lineage-22.2-DATE-UNOFFICIAL-axon7.zip` + `.sha256`)
- Requirements and install steps: [release notes](lineageos-22.2/ci/release-notes.md)
  (Oreo universal bootstack, TWRP 3.3.x, ext4 `/data`)
- Port and sources: [lineageos-22.2/README.md](lineageos-22.2/README.md),
  monthly updates: [lineageos-22.2/ci/monthly-security-update.sh](lineageos-22.2/ci/monthly-security-update.sh)

## LineageOS 24 (Android 17, mainline Linux)

LineageOS 24 on mainline Linux 7.3.1, the same kernel series as Nura, with
open graphics (Mesa freedreno for the Adreno 530, drm_hwcomposer, minigbm).
No old Android kernel and no closed-source HAL blobs. The release zip is
stand-alone: it installs on either partition layout (`boot`, `system`,
`userdata`; the `cache` partition becomes Android's persistent `/metadata`),
with no multi-boot setup, boot menu or shim — the super image is sized for
the community layout's `system`, so the stock partition fits it too. It
refuses a phone that still has the developer `los_*` partitions. The GPU's
`a530_zap` firmware is taken from the old ROM in `system`, from a vendor
partition, or from a previous install's staged copy on `cache`.

Works (seen on a phone): boot to the setup wizard and launcher, display
1440x2560 with brightness, touch and touch keys, Wi-Fi, Bluetooth, speaker
and microphone, five sensors, battery and charging, notification LED, MTP,
modem online and GNSS service, camera preview and photos from both sensors,
online, software codecs, hardware watchdog. Scrolling is usable (a few
percent late frames in the scroll benchmark).

Built, not confirmed by a person: headphone playback, vibration, a GPS fix
outdoors, USB tethering. Not working: calls, SMS and mobile data (no radio
service for the SIM yet), fingerprint (TrustZone-owned), deep sleep, SELinux
enforcing and storage encryption. A rare display-driver crash can restart
the phone.

The stand-alone installer is verified with an offline harness (13 scenarios)
but has **not been installed on a phone yet**. SELinux is permissive. Not
for a daily phone.

- Download: [newest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest)
  (`lineage-24-DATE-UNOFFICIAL-axon7m.zip` + `.sha256`)
- Requirements and install steps: [release notes](lineageos-24-mainline/ci/release-notes.md)
- Plan, decisions and the history of every test run: [PLAN.md](lineageos-24-mainline/PLAN.md),
  radio work: [RIL-PLAN.md](lineageos-24-mainline/RIL-PLAN.md)

## Nura (Linux, postmarketOS-based)

Nura is the postmarketOS port's name for users; packages and device names
stay `zte-axon7`. It installs **like a ROM on the internal storage**: the
root filesystem goes into the `userdata` partition, the kernel into the
`boot` partition — one system on the phone, no microSD card needed. The same
image can also go on a microSD card, which leaves Android and internal
storage untouched (only `boot` is replaced). In both cases the initramfs
finds the root filesystem by label and grows it to the card or partition at
the first start, and Nura copies the firmware for modem, Wi-Fi and GPU from
the phone's own partitions, read-only, and restarts once.

Works: display, touch, on-screen keyboard (buffyboard), Wi-Fi (including
roaming and a late-PCIe-rescan fix), Bluetooth, SSH over USB and Wi-Fi,
USB OTG (mouse, keyboard, stick; automatic), GPU acceleration, suspend,
cameras and sensors on the kernel side, battery level.

Not yet: calls, SMS and mobile data, audio output confirmed by ear, camera
autofocus/OIS, fingerprint, 3 A charging (the second charger chip's driver is
off by default), a graphical desktop (text console for now).

- Download: [newest release](https://github.com/devilAPI/zte-axon7/releases/tag/nura-latest)
  (`nura-axon7-DATE-rootfs.img.xz` for the userdata partition or the card,
  `nura-axon7-DATE-boot.img` for the `boot` partition, `SHA256SUMS-DATE`)
- Install guide: [INSTALL-NURA.md](INSTALL-NURA.md) (also covers building it
  yourself)
- Port details: [postmarketos/README.md](postmarketos/README.md)

## Before installing (all systems)

- Tested on the **A2017G** (4 GB / 64 GB). A2017U (US) and A2017 (China)
  share the hardware and codename but are untested; A2017U differences are
  covered below.
- Unlocked bootloader and **TWRP** as recovery: 3.3.0-0 is the tested
  version, 3.3.1-0 was tested with the 22.2 stock-layout zip
  ([dl.twrp.me/ailsa_ii](https://dl.twrp.me/ailsa_ii/)). The report of
  3.7.0_9-0 restarting by itself was not reproducible on our second phone
  (3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 each ran 10 minutes):
  [docs/twrp-ailsa_ii-3.7.0-restart.md](docs/twrp-ailsa_ii-3.7.0-restart.md).
- Charge to at least 50 %. Back up in TWRP (Boot, EFS, Modem, and anything
  worth keeping) and copy the backup to a computer. A failed flash can brick
  the phone; the backup is the way back.
- Run [`tools/axon7-preflight.sh`](tools/axon7-preflight.sh) in TWRP first
  (`--rom los22`, `los24` or `nura`). It is read-only and reports the
  bootloader, TrustZone version, partition layout and the known blockers.
- The LineageOS 22.2 and 24 installs erase internal storage. So does Nura's
  internal install (userdata becomes Nura's disk); Nura's microSD install does
  not.

Buttons: TWRP is Power + Volume Up from off; a forced restart is Power +
Volume Up held about 10 s; EDL (full-restore) mode is Volume Up + Volume
Down while plugging in USB, used with a full EDL package of the phone's own
model ([FLASHING-PLAN.md](lineageos-22.2/FLASHING-PLAN.md), never
cross-flash models).

When something goes wrong: after a boot loop, pull `/sys/fs/pstore/` from
TWRP right away; on a booted but broken system, enable USB debugging and
save `adb logcat -b all -d` and `adb shell dmesg` before rebooting; report
logs with the TWRP version, the build date and the ROM it was flashed over.

Nura's microSD install can coexist with LineageOS: it lives on the microSD
card and only replaces the `boot` partition, so installing LineageOS first
and Nura after gives both (the Nura guide has the way back to Android). The
internal install instead replaces Android, like a ROM.

## A2017U (US) owners

Same hardware and codename, different stock software. Cellular is untested
on A2017U; the installers accept the A2017U/A2017 model strings.

1. Stock B35 has **no fastboot endpoint**. The reported route is an EDL flash
   of the **B15-NEW `aboot` + `fbop`** (B29 alone was not enough) to restore
   `fastboot oem unlock`, then reflash TWRP (the package overwrites
   recovery).
2. Use an A2017U modem/firmware base, never an A2017G one.
3. Read [docs/variant-a2017u.md](docs/variant-a2017u.md) first. It covers the
   TWRP f2fs `/data` trap (LineageOS 22.2 needs ext4), the dead PARTY tool
   ([`tools/axon7-make-vendor.sh`](tools/axon7-make-vendor.sh) replaces it;
   the 22.2 zip no longer needs the vendor partition at all) and the setup
   gotchas from user reports.
   [`tools/axon7-cellular-diag.sh`](tools/axon7-cellular-diag.sh) checks
   read-only whether the modem and radio come up on the booted ROM.

## Experimental: iOS 16

A port of iOS 16.7.16 (iPhone 8 userland) to the Axon 7 via a XNU kernel
port (submodule [devilAPI/ios-sailfish](https://github.com/devilAPI/ios-sailfish/tree/axon7),
branch `axon7`). It boots to the lock and home screen, GPU-accelerated
(Adreno 530 via Mesa freedreno), with touch, Wi-Fi including rejoining,
Safari and a rootless jailbreak with Sileo. No calls, mobile data, camera or
audio.

There are no downloads: Apple's software may not be redistributed, so it is
built on a PC from an IPSW. Strictly experimental and not part of the
supported installs.
Details: [PORTING-AXON7.md](https://github.com/devilAPI/ios-sailfish/blob/axon7/PORTING-AXON7.md)
(in the `ios` submodule).

The **multi-boot setup** (a boot menu after the ZTE logo that starts iOS,
Nura or LineageOS on one phone) is the developers' internal tool. It is
documented in [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md) and is not needed for any
install above.

## Hardware documentation

- [docs/hardware.md](docs/hardware.md): SoC, memory map, reserved memory,
  pstore, partitions, display, touch, keys, Wi-Fi/BT/NFC, power, audio,
  firmware locations, reboot/recovery modes
- [docs/bootloader.md](docs/bootloader.md): ZTE's LK behaviour, load
  addresses, the missing `fastboot boot` and how to test kernels anyway,
  warning screens
- [docs/display.md](docs/display.md): the split-DSI command-mode display,
  sending frames, raw MDP/DSI register dump
- [docs/fingerprint-feasibility.md](docs/fingerprint-feasibility.md): why
  the Goodix fingerprint sensor is owned by TrustZone/QSEE and what that
  means for the mainline ports
- [docs/variant-a2017u.md](docs/variant-a2017u.md): A2017U differences and
  tools
- [docs/twrp-ailsa_ii-3.7.0-restart.md](docs/twrp-ailsa_ii-3.7.0-restart.md):
  the TWRP 3.7.0_9-0 restart report, not reproduced on a second phone

## Repository layout and development

```sh
git clone --recurse-submodules https://github.com/devilAPI/zte-axon7
```

| Path | Contents |
| --- | --- |
| [postmarketos/](postmarketos/) | Nura: kernel patch series (0001-0063), device tree, pmOS packages, release script, research notes |
| [lineageos-22.2/](lineageos-22.2/) | LineageOS 22.2: 4.4 kernel patches, device tree (`axon7`), zip build for both layouts, monthly security updater |
| [lineageos-24-mainline/](lineageos-24-mainline/) | LineageOS 24: device tree (`axon7m`), kernel/AOSP/Mesa patches, CI scripts, [PLAN.md](lineageos-24-mainline/PLAN.md), [RIL-PLAN.md](lineageos-24-mainline/RIL-PLAN.md) |
| [tools/](tools/) | read-only checks: `axon7-preflight.sh`, `axon7-cellular-diag.sh`, `axon7-make-vendor.sh`, `test-axon7-variant.sh` |
| [audio-tools/](audio-tools/) | Nura audio diagnostics (sound card, ADSP restart) |
| [tests/installer/](tests/installer/), `lineageos-24-mainline/ci/test-installer.sh` | installer tests on fake partition tables, no phone needed |
| [to-test.md](to-test.md) | phone tests that need a person |
| [HANDOFF.md](HANDOFF.md), [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md), [docs/COORDINATOR-HANDOFF.md](docs/COORDINATOR-HANDOFF.md) | developer/coordinator notes (build server, workers, multi-boot) |

Releases are built by GitHub Actions on a self-hosted runner (label
`axon7-build`; an Android tree does not fit on GitHub's runners). Builds
land in draft pre-releases, are published by hand after a phone test, and
publishing refreshes the fixed `lineageos-latest`, `lineageos-24-latest` and
`nura-latest` releases that the guides link. Markdown-only pushes do not
start builds. The installers can be tested offline:

```sh
bash lineageos-24-mainline/ci/test-installer.sh   # LOS 24 installer, 13 scenarios
python3 tests/installer/test_los22_preflight.py   # LOS 22.2 releasetools preflight
bash lineageos-22.2/ci/test-layout.sh             # LOS 22.2 layout detection
```

Kernel sources (GPLv2):
[devilAPI/linux `zte-axon7`](https://github.com/devilAPI/linux/tree/zte-axon7) (mainline,
Nura and LineageOS 24) and
[devilAPI/android_kernel_zte_msm8996 `axon7`](https://github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7)
(LineageOS 22.2, as a submodule).

## Not in this repository

Proprietary firmware (Qualcomm/ZTE blobs), Apple software (IPSW contents),
ROM zips and partition dumps. The installers copy the firmware they need
from the phone's own partitions. Not affiliated with ZTE, LineageOS,
postmarketOS or Apple. Flash at your own risk.
