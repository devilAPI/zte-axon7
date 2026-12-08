<div align="center">

# 📱 ZTE Axon 7 — new life

**LineageOS 22.2 · LineageOS 24 · Nura (Linux)**
for the ZTE Axon 7 (`ailsa_ii` / `axon7`, Snapdragon 820)

[![LineageOS 22.2](https://img.shields.io/badge/LineageOS_22.2-released-success?style=flat-square)](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest)
[![LineageOS 24](https://img.shields.io/badge/LineageOS_24-alpha-orange?style=flat-square)](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest)
[![Nura](https://img.shields.io/badge/Nura-beta-blue?style=flat-square)](https://github.com/devilAPI/zte-axon7/releases/tag/nura-latest)
[![iOS 16](https://img.shields.io/badge/iOS_16-experimental-red?style=flat-square)](#-experimental-ios-16)

**This repository is for Axon 7 owners who want to install a new system on their phone.**
It also holds everything we learned about the hardware, how the builds are made, and the sources.

</div>

---

## 🚦 Which one should I install?

| If you want… | Install | Maturity | Storage |
| :--- | :--- | :--- | :--- |
| **A working phone**, most hardware, the latest Android we can run reliably | **LineageOS 22.2** (Android 15) | ✅ **Unofficial release** — recommended | Internal |
| **To help test** cutting-edge Android on a modern, open kernel | **LineageOS 24** (Android 17, mainline Linux) | 🧪 **Alpha** — not for daily use | Internal |
| **A real Linux** on your phone (SSH, console, Wi-Fi, USB) | **Nura** (postmarketOS-based) | 🔵 **Beta** | microSD card |

> **Not sure? Take LineageOS 22.2.** It uses ZTE's own drivers, so cameras, fingerprint,
> NFC and sleep work. LineageOS 24 is the future (no old blobs, open GPU drivers) but
> still lacks calls, mobile data and deep sleep.

---

## 🖼 What each one does

### 🟢 LineageOS 22.2 — Android 15 *(recommended)*

An unofficial LineageOS 22.2 built on the 4.4 kernel with the stock Axon 7 drivers.
It is a normal TWRP zip and **installs on either partition layout**: with the community
vendor partition (LineageOS 16–18.1 style) **or** on ZTE's original layout with no vendor
partition — no repartitioning, no PARTY tool. The installer checks which one you have
*before* writing anything.

| ✅ Works | ⚠️ Open / untested |
| :--- | :--- |
| Display, touch, touch keys, backlight | SIM detection, calls, SMS, mobile data (untested here; one user reports "SIM not detected") |
| Wi-Fi, Bluetooth (also audio), hotspot | One user report: black camera preview after first start |
| NFC, sensors, GPS | One user report: boot loop on the second start |
| Fingerprint, both cameras with OIS | The phone sometimes wakes or locks by itself |
| Sound, hardware encryption, SELinux **enforcing** | |

- **Security:** platform patch level follows upstream every month (newest build: **2026-11-01**).
- **Tested:** installed on an A2017G with ZTE's stock layout and TWRP 3.3.1-0, booted,
  enforcing with **zero SELinux denials**, stable for hours.
- **Download:** [latest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest) · **Guide:** [release notes](lineageos-22.2/ci/release-notes.md) (install steps, recovery, logs)

### 🟠 LineageOS 24 — Android 17 on mainline Linux *(alpha)*

LineageOS 24 running on **mainline Linux 7.3.1** — the same kernel as Nura — with fully
open graphics (Mesa freedreno for the Adreno 530). No old Android kernel, no closed-source
HAL blobs. The release zip is **stand-alone**: it installs on the stock partition layout
(`boot`, `system`, `userdata`; `cache` becomes Android's `/metadata`) and does not need the
multi-boot setup, a boot menu or a vendor partition.

| ✅ Works (seen on a phone) | ⚠️ Built, not confirmed | ❌ Not working / not done |
| :--- | :--- | :--- |
| Display 1440×2560, brightness | Headphone playback (by ear) | Calls, SMS, mobile data (no SIM ever served) |
| Touch, touch keys | Vibration (felt) | Fingerprint (TrustZone-owned) |
| Wi-Fi (scans + connects), Bluetooth | GPS fix outdoors | Deep sleep (short standby battery life) |
| Speaker, microphone | USB tethering | SELinux enforcing, storage encryption |
| 5 sensors, battery/charging, notification LED | | |
| USB file transfer (MTP), hardware watchdog | | |
| Modem boots and goes online, GNSS service | | |
| Camera preview/photos from both sensors | | |

> **Alpha warning:** SELinux is *permissive*, a rare display-driver crash can restart the
> phone, and **the stand-alone install path has only been tested with an offline installer
> harness so far — not yet installed on a phone.** Back up first.
> **Download:** [latest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest) · **Notes:** [release notes](lineageos-24-mainline/ci/release-notes.md) · **Plan & history:** [PLAN.md](lineageos-24-mainline/PLAN.md)

### 🔵 Nura — Linux on your phone *(beta)*

**Nura** is our name for this postmarketOS port. It boots from the **microSD card**, so your
internal storage and Android stay untouched. The first start copies the firmware from your
phone's own partitions (nothing is written to them) and restarts once.

| ✅ Works | ⚠️ Not yet |
| :--- | :--- |
| Display, touch, on-screen keyboard (buffyboard) | Calls, SMS, mobile data (no SIM served yet) |
| Wi-Fi (with roaming and late-PCIe fixes), Bluetooth | Audio (headphone/eardrum tests pending) |
| SSH over USB and Wi-Fi | Camera autofocus/OIS, fingerprint |
| USB OTG (mouse, keyboard, stick — automatic) | 3 A charging (second charger chip; driver off by default) |
| GPU acceleration, suspend (`systemctl suspend`) | No graphical desktop yet (text console + on-screen keyboard) |
| Cameras, sensors (kernel side) | |

- **Login:** `user` / the password printed in the release notes — **change it right away** with `passwd`.
- **Download:** [latest release](https://github.com/devilAPI/zte-axon7/releases/tag/nura-latest)
  (`*-sdcard.img.xz` for the card, `*-boot.img` for the `boot` partition)
- **Guide:** [INSTALL-NURA.md](INSTALL-NURA.md) · **Tech notes:** [postmarketos/README.md](postmarketos/README.md)

---

## 📲 Getting started (every option)

All three installs start the same way, so read this once.

### 1 · Before you touch anything

- **Phone:** ZTE Axon 7 **A2017G** (the model we test). A2017U / A2017 share the
  hardware and codename but are untested — see [A2017U notes](#-a2017u-us-owners).
- **Bootloader unlocked**, **TWRP** as recovery (3.3.0-0 is the tested version;
  3.3.1-0 also works). Get TWRP from [dl.twrp.me/ailsa_ii](https://dl.twrp.me/ailsa_ii/).
- **Charge to at least 50 %** and back up in TWRP (**Boot**, **EFS**, **Modem**, plus
  anything you want to keep). Copy the backup to a computer. A flash failure can brick
  the phone; the backup is your way back.
- **Check the phone first (read-only):** run [`tools/axon7-preflight.sh`](tools/axon7-preflight.sh)
  in TWRP. It reports bootloader, TrustZone, partition layout and the known blockers and
  writes nothing.

<details>
<summary><b>Buttons you will use</b> (click to expand)</summary>

| | How |
| :--- | :--- |
| **TWRP** | phone off, hold **Power + Volume Up** until the ZTE logo, keep Volume Up until TWRP appears |
| **Force restart** | hold **Power + Volume Up** for ~10 s (lands in TWRP) |
| **EDL rescue** | phone off, hold **Volume Up + Volume Down**, plug in USB — full restore with your model's EDL package (see [FLASHING-PLAN.md](lineageos-22.2/FLASHING-PLAN.md)) |
</details>

### 2 · Pick your install

| | LineageOS 22.2 | LineageOS 24 | Nura |
| :--- | :--- | :--- | :--- |
| **Where to follow** | [release notes](lineageos-22.2/ci/release-notes.md) | [release notes](lineageos-24-mainline/ci/release-notes.md) | [INSTALL-NURA.md](INSTALL-NURA.md) |
| **Needs** | Oreo universal bootstack (the installer checks it) | stock partition layout; an old ROM in `system` (or a vendor partition) for the GPU firmware | a microSD card (8 GB+) |
| **Flash in** | TWRP → Install / adb sideload | TWRP → Install / adb sideload | PC writes the card; TWRP writes the `boot` image |
| **Persistence** | internal storage (erased on install) | internal storage (erased on install) | microSD card |

> 💡 **Want LineageOS and Linux on the same phone?** You can: Nura lives on the microSD
> card and only replaces the `boot` partition. Install LineageOS first, then Nura; the
> Nura guide explains how to get back to Android.

### 3 · If something goes wrong

- **Boot loop:** in TWRP, pull the kernel log — `adb pull /sys/fs/pstore/`.
- **It starts but something is broken:** enable USB debugging (Settings → About phone →
  tap Build number 7 times → Developer options) and save `adb logcat -b all -d` and
  `adb shell dmesg` **before** rebooting.
- **Nothing boots:** EDL mode + a full EDL package for *your* model (never cross-flash one
  model's package onto another).

---

## 🇺🇸 A2017U (US) owners

The same hardware and codename, a different stock software. Three things matter:

1. **No fastboot on stock B35.** The reported route is an **EDL flash of the B15-NEW
   `aboot` + `fbop`** (B29 alone was not enough) to get `fastboot oem unlock` back, then
   reflash TWRP (the package overwrites recovery).
2. **Use your model's modem/firmware base**, never an A2017G one.
3. **Read [docs/variant-a2017u.md](docs/variant-a2017u.md) first.** It covers the
   TWRP f2fs `/data` trap, the dead PARTY tool (replaced by
   [`tools/axon7-make-vendor.sh`](tools/axon7-make-vendor.sh)) and the setup gotchas from
   user reports. [`tools/axon7-cellular-diag.sh`](tools/axon7-cellular-diag.sh) checks
   (read-only) whether the modem and radio come up.

Cellular is **untested** on A2017U. Both LineageOS installers accept the A2017U/A2017
model strings in their device check.

---

## 🧪 Experimental: iOS 16

Separately from the three options above, we have an **experimental** port of **iOS 16.7.16**
(iPhone 8 userland on the Axon 7, via a XNU port using the submodule
[devilAPI/ios-sailfish](https://github.com/devilAPI/ios-sailfish/tree/axon7)).

- It boots to the lock and home screen, GPU-accelerated (Adreno 530 via Mesa freedreno),
  with touch, Wi-Fi (including rejoining networks), browser, and a rootless jailbreak (Sileo).
- **No downloads**: Apple's software cannot be redistributed. You build it on your PC from
  an IPSW. It is strictly for people who build it themselves and have backed up first.
- **Not a daily driver**: no calls, mobile data, camera or audio.

Details: [`ios/PORTING-AXON7.md`](https://github.com/devilAPI/ios-sailfish/blob/axon7/PORTING-AXON7.md)
(in the `ios` submodule, branch `axon7`).

> The developers' **multi-boot setup** (boot menu with iOS, Nura and LineageOS on one phone)
> is an internal development tool, not part of the user installation path. It lives in
> [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md) and is not recommended for users.

---

## 🔍 Hardware documentation

Everything we measured on the phone, by hand, from its own devices:

| Document | Contents |
| :--- | :--- |
| [docs/hardware.md](docs/hardware.md) | SoC, memory map, reserved memory, pstore, partitions, display, touch, keys, Wi-Fi/BT/NFC, power, audio, firmware locations, reboot/recovery modes |
| [docs/bootloader.md](docs/bootloader.md) | ZTE's LK bootloader, load addresses, **no `fastboot boot`** and how to test kernels anyway, warning screens |
| [docs/display.md](docs/display.md) | the split-DSI command-mode display, sending frames, raw MDP/DSI register dump |
| [docs/fingerprint-feasibility.md](docs/fingerprint-feasibility.md) | why the Goodix fingerprint sensor can only be used from inside the stock Android stack (TrustZone) |
| [docs/variant-a2017u.md](docs/variant-a2017u.md) | A2017U (US) differences, traps and tools |
| [docs/twrp-ailsa_ii-3.7.0-restart.md](docs/twrp-ailsa_ii-3.7.0-restart.md) | the "TWRP 3.7 restarts by itself" report, tested on a second phone (not reproduced) |

---

## 🧰 For developers

The repo contains the full ports, the CI that builds the releases, and the notes behind them.

| Path | Contents |
| :--- | :--- |
| [postmarketos/](postmarketos/) | Nura: kernel patch series (0001–0063), device tree, pmOS packages, release script, research |
| [lineageos-22.2/](lineageos-22.2/) | LineageOS 22.2: 4.4 kernel patches, device tree (`axon7`), build for both partition layouts, monthly security updater |
| [lineageos-24-mainline/](lineageos-24-mainline/) | LineageOS 24: device tree (`axon7m`), kernel/AOSP/Mesa patches, CI scripts, [`PLAN.md`](lineageos-24-mainline/PLAN.md), [`RIL-PLAN.md`](lineageos-24-mainline/RIL-PLAN.md) |
| [tools/](tools/) | read-only checks: `axon7-preflight.sh`, `axon7-cellular-diag.sh`, `axon7-make-vendor.sh`, `test-axon7-variant.sh` |
| [audio-tools/](audio-tools/) | Nura audio diagnostics (sound card / ADSP restart) |
| `tests/installer/`, `lineageos-24-mainline/ci/test-installer.sh` | PC tests for the TWRP installers against fake partitions — no phone needed |
| [to-test.md](to-test.md) | phone tests that need a human (eyes, ears, hands) |
| [HANDOFF.md](HANDOFF.md) | coordinator/build-server notes |

### Building

```sh
git clone --recurse-submodules https://github.com/devilAPI/zte-axon7
cd zte-axon7
```

- **Nura:** [INSTALL-NURA.md](INSTALL-NURA.md#building-nura-yourself-instead-of-the-download) (`scripts/nura-release.sh`, 30–90 min)
- **LineageOS 22.2 / 24:** built on a server with a full AOSP tree — see
  [lineageos-22.2/](lineageos-22.2/) and [lineageos-24-mainline/README.md](lineageos-24-mainline/README.md)

### Releases and CI

Built by GitHub Actions on a self-hosted runner (an Android tree does not fit on GitHub's
runners). Builds land as draft pre-releases, are published by hand after a phone test, and
publishing refreshes the fixed `*-latest` tag linked from the guides and XDA threads.

| Release | Trigger |
| :--- | :--- |
| [`lineageos-latest`](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest) (22.2) | pushes touching `lineageos-22.2/` |
| [`lineageos-24-latest`](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest) | pushes to `lineageos-24-mainline` |
| [`nura-latest`](https://github.com/devilAPI/zte-axon7/releases/tag/nura-latest) | pushes touching `postmarketos/` |

Markdown-only pushes do not start builds. Run the installers' offline tests with:

```sh
bash lineageos-24-mainline/ci/test-installer.sh   # LineageOS 24 installer, 13 scenarios
python3 tests/installer/test_los22_preflight.py   # LineageOS 22.2 preflight
bash lineageos-22.2/ci/test-layout.sh             # LineageOS 22.2 layout detection
```

---

## ⚖️ Legal & credits

- **No proprietary firmware** is included: Qualcomm/ZTE blobs, Apple's IPSW contents, ROM
  images and partition dumps are not in this repository. The installers copy what they need
  from your own phone.
- Kernel source (GPLv2): [devilAPI/linux `zte-axon7`](https://github.com/devilAPI/linux/tree/zte-axon7)
  and [devilAPI/android_kernel_zte_msm8996 `axon7`](https://github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7).
- Built on the shoulders of [LineageOS](https://lineageos.org), [postmarketOS](https://postmarketos.org),
  [Mesa](https://mesa3d.org), the mainline Linux community and many others. Thank you.

<div align="center">

*Not affiliated with ZTE, LineageOS, postmarketOS or Apple. Flash at your own risk.*

*Last updated 2026-12-08 · LineageOS 22.2 `lineage-22.2-20261127` · LineageOS 24 `lineageos-24-latest` (alpha) · Nura `nura-latest` (beta)*

</div>
