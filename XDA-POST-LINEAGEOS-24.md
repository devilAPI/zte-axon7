# XDA thread: LineageOS 24 on mainline Linux (first post, BBCode)

The first post of the LineageOS 24 thread, kept current with every
user-visible change (status table, changelog). Only things confirmed on the
phone go into the "works" list; "built, untested" is said as such.

To update the thread: copy everything between the two marker lines into the
XDA editor (switch the editor to BBCode mode with the `[ ]` button first),
replacing the old text, then save.

Last update: 2026-12-10 (published lineage-24-20261210: the installer now installs on **either partition layout** — the super image is sized for the community layout's 5.5 GiB `system`, so the stock 6 GiB partition fits it too; no PARTY/vendor repartitioning in either direction, and an existing 512 MiB vendor partition is only read as the GPU `a530_zap` firmware source. The installer prints the layout it found before writing and still refuses the developer `los_*` layouts. Also fixed a partition size check that would have overflowed 32-bit arithmetic on TWRP 3.3 (the standalone path had never run on a phone, so a first install could have compared garbage). Same 7.3.1 kernel as lineage-24-20261209. SHA-256 7d0b5805…f1f50). Before: 2026-12-10 (published lineage-24-20261209: the release download (`lineageos-24-latest`) is now the **stand-alone single-boot zip** — stock `boot`/`system`/`userdata`, no boot menu or multi-boot setup — replacing the November multi-boot developer build the latest page served before. The installer refuses a phone with the developer `los_*` partitions. The stand-alone install path is harness-tested (13 scenarios) but has not been run on a phone yet: read the release notes before flashing and please report how it went. Same sources as the 2026-12-08 CI build. SHA-256 f8a0fc7c…cc87). Before: 2026-12-08 (stand-alone install: the release zip now installs on the stock partition layout, `boot`/`system`/`userdata`, with no multi-boot setup, boot menu or vendor partition; `cache` becomes Android's `/metadata` and holds the GPU zap. The installer refuses a phone with the developer `los_*` partitions and reuses the staged zap when you reflash. The build comes from the rebased `lineageos-24-mainline` CI workflow). Before: 2026-11-27 (TWRP 3.7.0_9-0 restart report tested on our second phone: the official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images flashed to recovery each booted and stayed up 10 minutes without a restart, so the report is unconfirmed; 3.3.0-0 stays the version this ROM is tested with. See docs/twrp-ailsa_ii-3.7.0-restart.md). Before: 2026-11-26 (host-side A2017U support: new read-only tools/axon7-cellular-diag.sh and ro.boot.* detection in tools/axon7-preflight.sh, no new build; changelog note corrected: the QSEED2 display scaler and the GPU DDR votes are kernel patches 0013/0014, present since build 47; no ROM change). Before: 2026-11-22 (accelerometer scale fix from Nura patch 0063 measured on build #31 with a runtime module swap; not in a release kernel yet). Before: 2026-11-21 (A2017U/US notes; no new build). Before: 2026-11-20 (install path tested with the CI-built zip: TWRP 3.3.0-0, adb sideload; power HAL with touch boosts, suspend while unplugged; before: recommendation LineageOS 22.2 for now; builds 40-47; kernel 0013/0014)

First alpha (lineageos-24-YYYYMMDD draft release, published by hand after
testing). Everything in "Works" was seen on our phone in the unattended test
runs (PLAN.md, runs up to 36) or by the owner. Not yet confirmed: headphone
playback by ear, vibration, a GPS fix, the zip install path as a whole and
the firmware read from the phone's partitions (new in this release). Encryption is not part of
this alpha.

Changelog notes:
- 2026-12-08: the release zip installs on the [B]stock partition layout[/B] now
  (normal `boot`/`system`/`userdata`, no multi-boot, boot menu or vendor
  partition). `cache` is formatted as Android's persistent `/metadata` and
  holds the GPU firmware; the installer refuses the developer `los_*` layout
  and reuses the staged zap on a reflash. The CI workflow was rebased onto the
  current build branch, so its zip now matches the ROM.
- 2026-11-26: corrected the 2026-11-16 note below, which still called the
  display scaler a TODO. dpu has programmed msm8996's QSEED2 scaler since
  kernel 0013 and the GPU votes its DDR bandwidth per OPP since 0014 (both in
  builds from 47 on; Nura patches 0052/0053). No ROM change; the note is
  fixed so it does not contradict the performance section.
- 2026-11-22: the accelerometer scale fix from Nura kernel patch 0063 was
  measured on the main phone's LineageOS 24 build #31 kernel by loading the
  patched module at runtime (the release kernel is unchanged): lying flat,
  10.650 m/s^2 before and 9.876 m/s^2 after (target 9.81 +/- 1 %). The
  original module was restored. Gyro and magnetometer scales are unchanged.
- 2026-11-16: builds 40-47 (PLAN.md runs 40-47). Vibration counted by the
  driver, not felt; camera frames come through, picture not looked at (phone
  in the dark); hall sensor closed state needs a magnet. Animations were
  still janky then because dpu did not program msm8996's QSEED2 scaler; kernel
  0013 adds that scaler (the follow-up below; Nura patch 0052).
- 2026-11-16 (later): kernel 0013 (QSEED2 scaler in dpu) and 0014 (GPU DDR
  votes) measured on build 47 with los24-anim.sh and los24-bench.sh (kfast
  kernel #23). Wallpaper zoom off (RRO) is in build 48, not confirmed yet,
  so not in the post. Shade and open/back still above 10 %.
- 2026-11-20: the release flavour (built by CI's ci/build-release.sh, here
  with only the test adb key added) installed on the main phone exactly as
  written below: TWRP 3.3.0-0, adb sideload, reboot through the boot menu;
  first start 231-325 s to the setup wizard. The installer's boot-menu check
  was fixed first (it refused to install). Power HAL boosts, suspend while
  unplugged (not measured on battery yet).
- 2026-11-26: host-side support for the A2017U (US) on this ROM line
  (no build change): new read-only [I]tools/axon7-cellular-diag.sh[/I]
  (`--rom los24`) that reports whether the modem and the radio come up
  (modem firmware version, radio stack, MBN firmware set) and the
  `ro.boot.*` device detection added to [I]tools/axon7-preflight.sh[/I].
  Cellular on the US variant remains untested.
- 2026-11-15: first alpha. Multi-boot slot only (system + los_boot,
  los_metadata/los_data wiped). No SIM detected so far (UIM: no ATR in both
  slots, SIM presence asked in to-test.md).

<!-- XDA-POST-BEGIN -->
```bbcode
[CENTER][SIZE=6][B][ROM][17][ALPHA][UNOFFICIAL] LineageOS 24 on mainline Linux for the ZTE Axon 7 (A2017G)[/B][/SIZE]
[I]Android 17 on the mainline Linux 7.3.1 kernel, with open graphics drivers. A developer preview.[/I][/CENTER]

[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/linux/tree/zte-axon7-lineageos24']github.com/devilAPI/linux/tree/zte-axon7-lineageos24[/URL] (Linux 7.3.1 + the Nura patch series + the Android patches)

[SIZE=5][B]What is this?[/B][/SIZE]
A port of LineageOS 24 (Android 17) to the ZTE Axon 7 that does not use the old Android kernel or the old vendor blobs. It runs on [B]mainline Linux 7.3.1[/B] (the same kernel series as Nura, our Linux for the phone, built on Nura, formerly postmarketOS) plus the patches Android needs. Graphics are open source: Mesa freedreno for the Adreno 530 (OpenGL ES 3.1), drm_hwcomposer and minigbm.
Phase: [B]alpha / developer preview[/B]. It boots and a good part of the hardware works, but there are no calls and no mobile data, the camera is new and unchecked, and while the phone suspends with the screen off, standby battery life is not measured and the chip does not reach its deepest sleep state. Not for your daily phone yet.
[B]Recommendation for now:[/B] use our [B]LineageOS 22.2[/B] (Android 15 on the 4.4 kernel, own thread). It is the more reliable build today: it uses ZTE's own drivers, so the cameras, fingerprint, NFC and sleep work there (SIM and calls are still untested on that one too). LineageOS 24 is not too unstable (30-minute stress tests usually run clean, scrolling is smooth), but it still lacks calls and mobile data, and a rare display driver crash restarts the phone. Try it if you are curious or want to help testing.
Build type userdebug, SELinux [B]permissive[/B] (the policy is being written).

[SIZE=5][B]Status (2026-11-16)[/B][/SIZE]
[SPOILER="Works (tested on our phone)"]
[LIST]
[*]Boots to the setup wizard and the home screen
[*]Display 1440x2560 (command-mode panel), brightness slider
[*]Touchscreen and the three touch keys (Back, Home, App switch)
[*]Wi-Fi (scans and connects)
[*]Bluetooth turns on
[*]Speaker playback (heard by the phone's own microphone), microphone recording
[*]Sensors: accelerometer, gyroscope, compass, light, proximity
[*]Battery level, charging status, voltage and temperature in Settings
[*]Notification LED, flashlight tile in Quick Settings
[*]USB file transfer (MTP)
[*]Web pages in the browser and in Chromium-based browsers (Cromite)
[*]Flip cover sensor reads "open" (closing not tried yet)
[*]Temperature sensors and thermal limits
[*]Hardware watchdog (restarts the phone if the kernel hangs)
[*]A normal restart returns to LineageOS
[*]Modem firmware starts and goes online (its services are up); the GPS service starts
[*]Software audio and video codecs
[/LIST]
[/SPOILER]
[B]Built, not tested yet:[/B]
[LIST]
[*]Headphone playback (plugging in is detected, nobody has listened yet)
[*]Vibration (the driver plays it; nobody has felt it yet)
[*]GPS position fix (the GPS runs and reports; no fix indoors so far)
[*]Camera, front and rear: preview and photos come through the camera service (Aperture app included), but nobody has looked at a picture with light yet
[*]USB tethering
[/LIST]
[B]Does not work / not done:[/B]
[LIST]
[*]Calls, SMS, mobile data: a first radio service shows the modem version and the network signal, but the SIM card is not detected so far, and mobile data needs a kernel driver that is not ported yet
[*]Fingerprint (controlled by TrustZone; not possible on mainline)
[*]NFC
[*]Deep sleep: the phone suspends with the screen off on battery, but the chip does not reach its lowest power state yet, so standby battery life is still short (not measured)
[*]SELinux enforcing, storage encryption
[/LIST]
[B]Performance:[/B] scrolling is smooth: under 1 % late frames in our scroll benchmark (was 13 % in the first builds). Animations got much better after two kernel fixes: the display hardware now scales images itself (before, any scaled layer such as the wallpaper made the whole screen go through the GPU), and the GPU now asks for enough memory bandwidth. Late frames: app drawer 3 %, ripple on press 5-7 %, opening an app and going home 11 %, notification shade about 17 %, opening a settings page and going back about 19 % (were 30-40 %). The shade and opening pages still stutter a little: those apps need about 18 ms of drawing per frame on this GPU driver, more than one screen refresh.
[B]Stability:[/B] 30-minute stress tests ran clean on several builds. A rare crash in the kernel's display driver (twice in one build) is being investigated; the phone restarts by itself when it happens.

[SIZE=5][B]Warning[/B][/SIZE]
[LIST]
[*]This is an [B]alpha[/B]. Things will break. Back up first (TWRP: Boot, EFS, Modem, and anything else you want to keep) and copy the backup to a computer.
[*]Developed and tested on the [B]A2017G[/B] (4 GB / 64 GB). [B]A2017U[/B] (US) and A2017 (China) share the hardware/codename but are [B]untested[/B] here; see the A2017U note under Installation. Cellular is not implemented on this build on any model.
[*]This is now a [B]stand-alone ROM[/B]: it installs on the stock partition layout (normal [I]boot[/I], [I]system[/I], [I]userdata[/I]) and does not need the multi-boot setup, a boot menu or a vendor partition. It [B]refuses[/B] a phone that still has the developer multi-boot partitions ([I]los_boot[/I]/[I]los_metadata[/I]/[I]los_data[/I]): there [I]userdata[/I] is the original Android data (iOS on our phone). Restore the stock GPT first, or keep using the developer multi-boot build.
[*]Any failure while flashing can brick the phone. Keep EDL in mind.
[/LIST]

[SIZE=5][B]Installation[/B][/SIZE]
[B]You need:[/B] unlocked bootloader, TWRP 3.3.0 or newer (3.3.0-0 is the tested one), and the [B]stock partition layout[/B]: [I]boot[/I], [I]system[/I], [I]userdata[/I] and [I]cache[/I]. No multi-boot, no [I]los_*[/I] partitions, no PARTY/vendor repartitioning. An old Android ROM must still be in [I]system[/I] (stock or LineageOS 16-22.2) with the GPU's [I]a530_zap[/I] firmware, or a previous install of this ROM must have left it in [I]/metadata/axon7-fw[/I] on [I]cache[/I].
[B]What the zip does:[/B] it writes the system image into the partition [I]system[/I], the kernel into [I]boot[/I] and formats [I]userdata[/I]. ZTE's bootloader starts it directly; there is no boot menu or shim. [I]cache[/I] becomes Android's persistent [I]/metadata[/I] and holds the GPU firmware. It does not touch [I]misc[/I], [I]persist[/I], the modem/EFS partitions or the bootloader.
[LIST=1]
[*]TWRP: make a backup (above).
[*]Download the zip: [URL='https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest']newest release[/URL] (file [I]lineage-24-DATE-UNOFFICIAL-axon7m.zip[/I]) and check it against the [I].sha256[/I] file.
[*]Install it in TWRP: either [I]Advanced > ADB Sideload[/I] and on the computer [I]adb sideload lineage-24-DATE-UNOFFICIAL-axon7m.zip[/I] (nothing is stored on the phone), or copy it to the phone and use [I]Install[/I]. It takes a few minutes (writing and checking 5.6 GB) and must end with "Done. Reboot normally (no boot menu needed)." and no ERROR line.
[*]Reboot normally. The first start takes a few minutes, then the setup wizard appears.
[/LIST]
[B]No proprietary firmware in the download:[/B] the installer copies the GPU's [I]a530_zap[/I] from your old ROM (or from a vendor partition, or from the previous install's [I]cache[/I]) into [I]/metadata/axon7-fw[/I]. At every start LineageOS 24 loads that, plus the modem, DSP and Wi-Fi firmware straight from your phone's own partitions, read-only.
[B]A2017U (US):[/B] same hardware and codename ([I]ailsa_ii[/I]/[I]axon7[/I]), [B]untested[/B] for this ROM. The zip installs through TWRP, so the stock-B35 no-fastboot problem only matters for unlocking/recovery (the reported route is an EDL flash of the B15-NEW aboot+fbop, B29 alone was not enough, then reflash TWRP). It uses the same stock layout as on the A2017G and needs no vendor partition. Use an A2017U modem/firmware base, never an A2017G one. The installer's device check accepts [I]A2017U[/I] and verifies every partition size and read-back before writing. Notes and sources: [URL='https://github.com/devilAPI/zte-axon7/blob/main/docs/variant-a2017u.md']docs/variant-a2017u.md[/URL].

[SIZE=5][B]Problems?[/B][/SIZE]
[LIST]
[*][B]It starts, but something does not work:[/B] switch on USB debugging (Settings → About phone → tap Build number 7 times; System → Developer options), and before rebooting run [I]adb logcat -b all -d > logcat.txt[/I] and [I]adb shell dmesg > dmesg.txt[/I].
[*][B]Crash or restart:[/B] go to TWRP right away (hold [B]Power + Volume Up[/B] about 10 s) and save the kernel log of the failed start: [I]adb pull /sys/fs/pstore/ los24-pstore[/I].
[*]Please also say what you did right before the problem and which build (date) you run.
[/LIST]

[SIZE=5][B]Changelog[/B][/SIZE]
[SPOILER="2026-12-10"]
[LIST]
[*][B]Released lineage-24-20261210[/B] (SHA-256 [CODE]7d0b580590f9978613d162c542c9cdbcdd3fed13a7e2cb26efd4a4f29e4f1f50[/CODE]): the installer installs on [B]either partition layout[/B]. The super image is built at the community layout's `system` size (5.5 GiB), so it also fits the stock 6 GiB partition — no repartitioning in either direction, and an existing 512 MiB `vendor` partition is only read as the GPU `a530_zap` firmware source, never written. The installer prints the layout it found before writing anything; the developer `los_*` layouts are still refused. Installer bug fixed before it could ever bite: the `system` size check used busybox `[ -ge ]`, which is 32-bit on TWRP 3.3 and overflows above 4 GiB (the same class of bug the 22.2 installer hit); it now uses 64-bit shell arithmetic. Offline installer harness: 15 scenarios, all passing. Same 7.3.1 kernel and sources as the previous release; the stand-alone install is still not yet run on a phone — please report how it went.
[*][B]Released lineage-24-20261209[/B] (SHA-256 [CODE]f8a0fc7cce4fe575c5541b16e9ea39fcc8ca457fa3197bee4a61a2e5da03cc87[/CODE], 1,050,571,271 bytes): the stand-alone single-boot zip is now the published release download (`lineageos-24-latest`); the November multi-boot developer build is no longer served there — if you still have the developer `los_*` partitions, restore the stock GPT first or keep your old build, this zip refuses to install over that layout. Same sources as the 2026-12-08 CI build (branch head 57693de, installer and its 13-scenario test harness unchanged). The stand-alone install has not been run on a phone yet: read the requirements in the release notes before flashing, and please report how it went.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-27"]
[LIST]
[*][B]TWRP 3.7.0_9-0 restart report[/B]: tested on our second phone (stock layout) on 2026-11-26/27. The official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images were each flashed to the recovery partition (read-back SHA256 matched) and started with [I]adb reboot recovery[/I]; each stayed up for 10 minutes (end uptimes 611-627 s), and 3.7.0_9-0 was also left for another 10 minutes in its main menu (active page for the 10-minute run, behind the screen-timeout lock) with no restart, no panic and no watchdog bite. The bootloader log in [I]pstore[/I] shows the ramdisk size of the image just flashed, so each start came from the recovery partition. The "only starts via [I]fastboot boot[/I]" observation did not reproduce: the recovery partition already contained the official 3.7.0_9-0 image and booted normally when flashed again. The restart report is unconfirmed; 3.3.0-0 stays the tested version for this ROM. Details: docs/twrp-ailsa_ii-3.7.0-restart.md.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-21"]
[LIST]
[*][B]A2017U (US) notes[/B] (no new build): same hardware/codename but untested. The TWRP zip needs neither fastboot nor the stock bootloader, but it does need the multi-boot layout and a vendor partition for the GPU firmware. Stock-B35 unlock is the EDL B15-NEW aboot+fbop route (B29 alone was not enough; reflash TWRP afterwards). Cellular is not implemented on any model, so nothing is claimed for A2017U. Read [I]docs/variant-a2017u.md[/I] and run [I]tools/axon7-preflight.sh --rom los24[/I].
[/LIST]
[/SPOILER]
[SPOILER="2026-11-20"]
[LIST]
[*]Install tested end to end the way you do it: TWRP 3.3.0-0, ADB sideload, reboot through the boot menu, setup wizard after about 4-5 minutes. The installer no longer refuses a valid boot menu.
[*]Smoother touch scrolling: the CPU now speeds up the moment you touch the screen and when an app starts (it stayed at its lowest clock before). Setup wizard language list: about 5 % late frames.
[*]Battery: the CPU cores power down when idle, and the phone can sleep (suspend) when the screen is off and no cable is plugged in; with a cable it stays awake. Battery life on standby not measured yet.
[*]Kernel: fixes for bus clocks that could drop to zero (a likely cause of rare freezes), and the camera app no longer crashes the screen compositor.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-16, kernel update"]
[LIST]
[*]Animations: the display hardware scales layers itself now (the wallpaper and windows while apps open), so the screen no longer falls back to drawing everything on the GPU. App drawer, opening apps and the notification shade stutter much less (late frames 30-40 % before, now 3-19 %).
[*]The GPU asks for memory bandwidth while it draws; before, the memory ran at the speed the display alone needed.
[*]Scrolling: under 1 % late frames in our scroll benchmark.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-16"]
[LIST]
[*]No more GPU faults and garbled areas (seen on the wallpaper): a buffer shared between apps was taken away from the GPU when one app closed it, while the others still used it.
[*]Web pages load and show in the browser and in Chromium-based browsers (their sandbox could not use shared memory before).
[*]Scrolling: about 2 % late frames (was 13 %); the GPU runs at full clock while drawing and still powers down when idle.
[*]Notification LED and flashlight tile, brightness slider fixed.
[*]Battery level, charging status, voltage and temperature in Settings.
[*]USB file transfer (MTP).
[*]Camera: both cameras deliver preview and photos to Android's camera service, with the Aperture camera app (picture quality not checked yet).
[*]Vibration, flip cover sensor and GPS services added (not confirmed by hand or outdoors yet).
[*]First radio service: modem version and network signal (SIM, calls and data still missing).
[*]Kernel fixes for crashes in the camera control bus and the audio data bus; the display no longer loses its refresh signal after a timeout.
[*]Bluetooth tries again if the chip does not answer at start.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-15"]
[LIST]
[*]First alpha: TWRP zip for the LineageOS slot of the multi-boot setup.
[*]Works: display with brightness, touch and touch keys, Wi-Fi, Bluetooth on, speaker and microphone, five sensors, battery and charging, temperature sensors, watchdog, modem online, software codecs.
[*]Scrolling much smoother than in the first builds (kernel display driver and Mesa frame pacing fixes); still about 13 % late frames.
[*]Firmware is read from the phone's own partitions, nothing proprietary in the zip (new, still being tested).
[/LIST]
[/SPOILER]

[SIZE=5][B]Source[/B][/SIZE]
[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/linux/tree/zte-axon7-lineageos24']github.com/devilAPI/linux, branch zte-axon7-lineageos24[/URL] (Linux 7.3.1 + the Nura patch series + the Android patches, one commit per patch; the patch files themselves are in the branch below, folder lineageos-24-mainline/kernel/patches)
Device tree, Android, kernel and Mesa patches, build scripts: [URL='https://github.com/devilAPI/zte-axon7/tree/lineageos-24-mainline']github.com/devilAPI/zte-axon7, branch lineageos-24-mainline[/URL] (folder lineageos-24-mainline)
The same project also brings LineageOS 22.2 (unofficial release), Nura (Linux, beta) and iOS 16 (alpha) to the Axon 7, each with its own thread.

[SIZE=5][B]Credits[/B][/SIZE]
LineageOS, AOSP, the Mesa/freedreno developers, drm_hwcomposer and minigbm, Linaro (dragonboard device and tools), AOSPM, the mainline Linux and msm8996 mainline developers, Nura (formerly postmarketOS), TWRP.

[I]Not affiliated with ZTE or LineageOS. You flash this at your own risk.[/I]
```
<!-- XDA-POST-END -->
