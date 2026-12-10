# XDA thread: LineageOS 22.2 (first post, BBCode)

The first post of the LineageOS thread, kept current with every user-visible
change (status table, changelog). Only things confirmed on the phone go into
the "works" column; "built, untested" is said as such.

To update the thread: copy everything between the two marker lines into the
XDA editor (switch the editor to BBCode mode with the `[ ]` button first),
replacing the old text, then save.

Last update: 2026-12-10 (released lineage-22.2-20261209: the SIM crash is fixed — with a SIM inserted the radio daemon no longer dies on every SIM status reply, so the SIM should be served now; calls, SMS and mobile data are still untested, please report what works with your SIM. The boot-loop-on-second-start and no-headphone-audio reports were most likely side effects of the same crash loop: retest with this build and report. Root on the 4.4 kernel stays open. Same tree and platform security patch as 20261127 (2026-11-01), built end to end by CI. SHA-256 92e5c356…b1916). Before: 2026-12-08 (user log archive analysed: the SIM failure is explained — rild crash-looped on every SIM status reply whenever a SIM was inserted, so no SIM was ever served and the phone was unstable; fix written in our sources, in the next build; the current lineage-22.2-20261127 still has the bug. Headphone audio (audioserver restarts on route changes) and root on the 4.4 kernel stay open). Before: 2026-11-27 (released lineage-22.2-20261127: 2026-11 security patch, installs on ZTE's original partition layout without a vendor partition (tested on hardware), A2017U/A2017 model names accepted; installer detects the partition layout: ZTE's original layout without a vendor partition is supported, vendor inside system, combined zip built, flash test pending; TWRP restart report tested on the second phone, not reproduced; new standalone zip lineage-22.2-20261126 built from the upstream 2026-11 ASB: platform security patch 2026-11-01, SHA-256 570d8408…609e, flash test still pending; A2017U host-side tools merged, installer accepts the A2017U/A2017 model strings and preflight only warns about a missing vendor). Before: 2026-11-26 (host-side A2017U support: new read-only tools/axon7-cellular-diag.sh modem/radio diagnostic and ro.boot.* device detection for LOS 22.2 and LOS 24, cellular still untested; added a repeatable monthly security-patch updater; A2017U/US notes: documented two gotchas from issue #1, the f2fs /data trap and the dead PARTY/sgdisk replacement). Before: 2026-11-21 (A2017U/US notes: user reports 22.2 boots, the stock-B35 no-fastboot route, the TWRP f2fs `/data` trap and the dead PARTY download; cellular still untested). Before: 2026-11-16 (the owner's posted version: "Does not work" lists
only the SIM report; the wake/lock, black camera and second-start boot loop
items were removed from the thread)

First release published 2026-11-09 (lineageos-22.2-20261109; the download
link in the post points to lineageos-latest, which follows each published
release). The install was tested with the devtest variant of the same zip
(/data on los_data): TWRP 3.3.0-0 (the oldest supported) flashed system,
vendor and boot, the phone
booted with SELinux enforcing. The release variant itself (/data on userdata)
has not been booted on our phone, and TWRP 3.7.0_9-0 was never used with it.

2026-11-14: a user report (TWRP 3.7.0_9-0 restarted by itself in its main
menu; with an unofficial TWRP 3.2.1-8 TREBLE the zip flashed, then a boot loop
after the logo, coming from crDroid 11 / LineageOS 18.1) made the install
steps stricter: TWRP 3.3.0-0 (the tested one) instead of "3.7.0 recommended",
Format Data always (Advanced Wipe > Data keeps internal storage, and
Android 15's file-based encryption cannot take it over), /data as ext4
(18.1 also allowed F2FS, Format Data keeps the file system), and a
"Problems" section with the logs to send.

2026-11-14, second report from the same user (A2017G, daily driver a
modified stock ZTE Oreo 8.0): after several attempts the ROM booted to the
home screen, but no SIM card was detected and the camera app showed a black
screen; after a reboot, a boot loop. Telephony with a SIM in the phone was
never tested by us (rild_axon7 is our own shim, 0033/0043/0046), and the
release variant (/data on userdata) was never booted by us, so all three are
listed as known issues. The zip only installs with the TrustZone check
passed and a vendor partition present (block_image_update does not create
the device node), so that phone had TZ.BF.4.0.1-00353 and a vendor partition
at the time. Added: a "Coming from stock ZTE firmware" section with read-only
checks for both, and how to collect logs while it still boots.

<!-- XDA-POST-BEGIN -->
```bbcode
[CENTER][SIZE=6][B][ROM][15][UNOFFICIAL] LineageOS 22.2 for the ZTE Axon 7 (A2017G / A2017U)[/B][/SIZE]
[I]Android 15 on the 4.4 kernel, with ZTE's drivers ported from their 3.18 kernel.[/I][/CENTER]

[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7']github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7[/URL] (Linux 4.4, exactly the kernel in the release zip)

[SIZE=5][B]What is this?[/B][/SIZE]
A port of LineageOS 22.2 (Android 15) to the ZTE Axon 7. The newest official LineageOS for the phone is 18.1; this one runs on the msm8996 4.4 kernel with ZTE's own drivers (audio codec, fingerprint, NFC, camera parts) ported from ZTE's 3.18 kernel, and Android 15 shims for the old vendor blobs.
An [B]unofficial LineageOS 22.2 release[/B]: almost everything works (see the status below), as a TWRP-flashable zip.

[SIZE=5][B]Status (last phone-tested build: 2026-11-09)[/B][/SIZE]
Newest release: [I]lineage-22.2-20261127-UNOFFICIAL-axon7.zip[/I] (platform security patch 2026-11-01, vendor blob level 2018-12-01; one zip for the community vendor layout and ZTE's original layout; SHA-256 [I]d6aca4d2c0ec1f69c7688e7085541b8c59cf3170501d1987d8a849a0e4a1bea6[/I]). Download: https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest
[SPOILER="Works"]
[LIST]
[*]Boots to the home screen; SELinux enforcing
[*]Display and brightness
[*]Touch and the three touch keys
[*]Battery level
[*]Encrypted storage (file-based encryption)
[*]USB, adb
[*]Wi-Fi, Wi-Fi hotspot
[*]Bluetooth, also audio to speakers
[*]NFC
[*]Flashlight, with strength slider (long-press the tile)
[*]All 42 sensors
[*]GPS (fix outdoors in about 10 s)
[*]Fingerprint (enrolment works)
[*]Both cameras, optical image stabilisation
[*]Sound and volume (speaker; AK4961 codec and AK4490 Hi-Fi DAC drivers)
[*]Modem services for both SIM slots (dual SIM)
[/LIST]
[/SPOILER]
[B]Does not work / not tested:[/B]
[LIST]
[*][B]SIM card not detected[/B] (two user reports, A2017G). Cause found 2026-11-29 from a user's log archive: with a SIM inserted, the radio daemon (rild) crashed with a NULL dereference on every SIM status reply — the 2017 Qualcomm RIL answers in a smaller struct than the Android 15 shim expects, so no SIM was ever served and the crash loop made the phone unstable (boot loops). [B]Fixed in lineage-22.2-20261209[/B] (released 2026-12-10; patch to the cuttlefish RIL shim). Calls, SMS and mobile data remain untested: please post what works with your SIM.
[/LIST]

[SIZE=5][B]Warning[/B][/SIZE]
[LIST]
[*]This ROM only works with the [B]Oreo "universal" bootloader[/B] (TrustZone TZ.BF.4.0.1-00353, the bootstack LineageOS 15.1 to 18.1 needed) and the [B]modem package for your model[/B]. The installer checks the bootloader and stops if it is missing. If LineageOS 18.1 or crDroid 7.x installs on your phone, you have it (their installers check the same version).
[*]Tested with [B]TWRP 3.3.0-0[/B] only. A user reported TWRP 3.7.0_9-0 restarting by itself in its main menu; on our second phone (stock layout) the official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images flashed to recovery each booted and stayed up 10 minutes (2026-11-27), so the report is unconfirmed. Older TWRP builds (3.2.x, e.g. the 3.2.1 "TREBLE" build) are untested.
[*]Installing [B]erases internal storage[/B] (Format Data, see below). Copy your photos and files to a computer first.
[*]Partition layout: the installer detects it and needs [B]no repartitioning[/B]. With the [B]community vendor partition[/B] (512 MB after system, as LineageOS 16 to 18.1) it installs system + vendor as before. On the [B]original ZTE layout without a vendor partition[/B] it puts the vendor files inside the system image (tested 2026-11-27 on an A2017G with the original layout). If neither works it stops before writing anything. With a vendor partition you cannot flash official ZTE firmware until you remove it again (PARTY or the sgdisk replacement below).
[*]Developed and tested on the [B]A2017G[/B]. [B]A2017U[/B] (US): a user reports 22.2-20261109 booting on a 4/64 A2017U (Android 15, orange verified boot, TZ.BF.4.0.1-00353); read the A2017U section below, [B]cellular is untested[/B]. A2017 (China): untested.
[*]Any failure while flashing or repartitioning can brick the phone. Make a backup and keep EDL in mind.
[/LIST]

[SIZE=5][B]Coming from stock ZTE firmware (Nougat or Oreo)?[/B][/SIZE]
The stock ZTE partition layout has [B]no vendor partition[/B]; the installer then uses the vendor-inside-system image (no PARTY/sgdisk needed). Check first, in TWRP → Advanced → Terminal (read-only, changes nothing):
[CODE]cat /dev/block/bootdevice/by-name/tz | tr -c '[:print:]' '\n' | grep QC_IMAGE_VERSION_STRING
ls -l /dev/block/bootdevice/by-name/vendor[/CODE]
[LIST]
[*]The first line must contain [B]TZ.BF.4.0.1-00353[/B]. If not (Nougat or older bootloader), install the Oreo universal bootloader and the modem for your model first (step 1 below).
[*]The second line shows a link to a block device if you have the vendor partition; [I]No such file or directory[/I] means the stock layout, which is fine: the installer picks the vendor-inside-system image and does not touch any other partition. Creating the vendor partition (step 2 below) is only needed if you want the vendor-partition layout.
[*]Note the baseband version of your current ROM (Settings → About phone) for a problem report.
[/LIST]
A good first test of firmware and partitions: install [B]LineageOS 18.1[/B] (rcky844's unofficial build, see his XDA thread) and check that calls, mobile data and the camera work there. If they do, your firmware is fine for this ROM too. Going back to stock ZTE firmware later needs the vendor partition removed again (PARTY) or a full stock package for your model; keep your TWRP backup and EFS backup.

[SIZE=5][B]A2017U (US) owners: read this[/B][/SIZE]
The U uses the same hardware and codename ([I]ailsa_ii[/I]/[I]axon7[/I]), so the installer's device check passes. A user reports [B]22.2-20261109 booting[/B] on an A2017U 4/64 (Android 15, orange verified boot, bootloader unlocked, [B]TZ.BF.4.0.1-00353[/B] confirmed after the Oreo bootstack). Five differences:
[LIST]
[*][B]Unlocking/recovery:[/B] stock A2017U B35 has [B]no fastboot endpoint[/B]; [I]adb reboot bootloader[/I] does not expose one. The route that worked was an [B]EDL[/B] flash (phone off, hold Volume Up + Volume Down, plug in USB) of the [B]B15-NEW aboot+fbop[/B] from the archived full EDL package, which restores [I]fastboot oem unlock[/I]; [B]B29 alone was not enough[/B]. The package overwrites recovery, so [B]flash TWRP again[/B] and re-check the TrustZone line above.
[*][B]Modem:[/B] use an [B]A2017U[/B] modem/firmware package, never the A2017G one. The Oreo bootstack is universal, the modem is model-specific.
**Gotcha 1: [I]/data[/I] must be ext4** — TWRP 3.7.0_9-0 can format userdata as [B]f2fs[/B]; this ROM then fails to mount [I]/data[/I] ("invalid magic"), root stays read-only, apexd aborts and the phone loops. [B]Check Data again after Format Data[/B] (step 6) and change it to EXT4. [I]mke2fs -t ext4[/I] also worked for the reporter.
[*][B]Vendor:[/B] PARTY is no longer downloadable (the AFH file has no mirrors, the XDA attachment was not archived). The equivalent with TWRP's own [I]sgdisk[/I]: with the real sector numbers of partition 13 (system, 4096-byte sectors), [I]sgdisk --delete=13 /dev/block/sde[/I], recreate 13 from its start to [I]old_end-131072[/I], and create 28 from [I]old_end-131071[/I] to [I]old_end[/I] named [I]vendor[/I]. Then reboot to recovery. Do not copy sector numbers from another phone. The repository's [I]tools/axon7-make-vendor.sh[/I] computes and checks this and is read-only unless given [I]--apply --yes[/I].
**Gotcha 2: PARTY is no longer obtainable** — The AFH `fid=1322778262903995063` link has no mirrors; the XDA attachment was not archived. The working alternative is the `sgdisk` procedure above. Also: the bootstack zip overwrites recovery, so TWRP must be written back after flashing it.
[*][B]Cellular is UNTESTED on A2017U.[/B] The reporter says the U variant uses a different modem path and has not verified calls, SMS or data. Do not assume they work.
[/LIST]
Before flashing, the repository's [I]tools/axon7-preflight.sh --rom los22[/I] (run in TWRP) checks f2fs, the vendor partition and the TrustZone read-only. Full notes and sources: [URL='https://github.com/devilAPI/zte-axon7/blob/main/docs/variant-a2017u.md']docs/variant-a2017u.md[/URL].

[SIZE=5][B]Installation[/B][/SIZE]
[B]Attention:[/B] the bootloader must be unlocked, and you need the vendor partition.
[LIST=1]
[*]Install the [B]Oreo universal bootloader[/B] and the [B]modem for your model[/B] (unnecessary if you ran LineageOS 15.1 to 18.1 before). They are linked in the [URL='https://xdaforums.com/t/official-lineageos-15-1-for-zte-axon-7.3800214/']official LineageOS 15.1 thread[/URL]. [B]A2017U:[/B] stock B35 has no fastboot; first restore it with the B15-NEW EDL aboot+fbop route (see above), then flash TWRP again.
[*]Create the [B]vendor partition[/B]. Oki's [URL='https://xdaforums.com/t/tool-treble-party-v0-5-vendor-partition-manager-2018-08-31.3831517/']PARTY tool[/URL] (TWRP zip) is unnecessary if you already have the partition (e.g. from LineageOS 16 to 18.1), but its download is [B]dead[/B] (AFH has no mirrors). The equivalent is TWRP's own [I]sgdisk[/I]: use the phone's real sector numbers for partition 13 ([I]system[/I], 4096-byte sectors), delete 13, recreate it 512 MiB shorter ([I]old_end-131072[/I]) and create 28 ([I]vendor[/I]) from [I]old_end-131071[/I] to [I]old_end[/I]. Then reboot to recovery. The repository's [I]tools/axon7-make-vendor.sh[/I] does the arithmetic, prints a read-only plan, backs up the GPT and refuses a wrong layout; it writes only with [I]--apply --yes[/I]. If TWRP restarts on the first PARTY run, boot back into recovery and flash it again.
[*]Install [B]TWRP 3.3.0-0[/B] ([I]twrp-3.3.0-0-ailsa_ii.img[/I] from [URL='https://dl.twrp.me/ailsa_ii/']dl.twrp.me/ailsa_ii[/URL]; the version this zip was tested with): Install → Install Image → the .img → [B]Recovery[/B], then Reboot → Recovery and check the version in the title bar. If TWRP restarts by itself, do not flash anything with it; go back to 3.3.0-0.
[*]Back up your current ROM in TWRP (Boot, System, Vendor, Data, EFS) and copy it, and your photos and files, to a computer.
[*]Wipe → Advanced Wipe → tick only [B]Data[/B] → Repair or Change File System. If it says [B]F2FS[/B]: Change File System → [B]EXT4[/B] → swipe (this ROM mounts /data as ext4 only). Back.
[*]Wipe → [B]Format Data[/B] → type [I]yes[/I]. [B]Always[/B], whichever ROM you come from (stock, LineageOS, crDroid, encrypted or not); only an update from an earlier LineageOS 22.2 build skips this. Android 15 uses file-based encryption and cannot use an old data partition; [I]Advanced Wipe → Data[/I] alone is not enough (it keeps internal storage). [B]Then check Data again[/B] (Advanced Wipe → Data → Repair or Change File System): TWRP 3.7.0_9-0 can leave it as [B]F2FS[/B]; change it to [B]EXT4[/B] if so. Then Reboot → Recovery.
[*]Wipe → Advanced Wipe: [B]Dalvik / ART Cache, Cache, System, Vendor[/B].
[*]Copy the ROM zip to the phone (USB in TWRP, or a microSD card) and install it: [URL='https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest']newest release[/URL] ([I]lineage-22.2-DATE-UNOFFICIAL-axon7.zip[/I]; check it against the [I].sha256[/I] file). The install must end without an error.
[*]GApps (optional): a package for [B]Android 15, arm64[/B] (e.g. MindTheGapps 15), right after the ROM, before the first start. If the first start fails, try once without GApps.
[*]Reboot → System. The first start takes a few minutes.
[/LIST]
Not needed: the multi-boot with iOS and Nura is a developer setup, not part of this ROM ([URL='https://github.com/devilAPI/zte-axon7/blob/main/DEV-MULTIBOOT.md']DEV-MULTIBOOT.md[/URL]).

[SIZE=5][B]Problems?[/B][/SIZE]
[LIST]
[*][B]TWRP restarts by itself[/B]: a user reported this for TWRP 3.7.0_9-0; on our second phone the flashed 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 were stable for 10 minutes each (2026-11-27), so the report is unconfirmed. Use TWRP 3.3.0-0 (above) and flash the ROM only with a TWRP that runs stably.
[*][B]Boot loop or stuck at the logo[/B]: did you Format Data (typed [I]yes[/I]) and is /data EXT4? If not, do it and install again. Otherwise hold [B]Power + Volume Up[/B] about 10 s to get to TWRP, and right away (before starting anything else) save the kernel log of the failed start: with a computer, [I]adb pull /sys/fs/pstore/ los-pstore[/I]; or with a microSD card in the phone, Advanced → Terminal: [I]cat /sys/fs/pstore/console-ramoops* > /external_sd/los-ramoops.txt[/I] (not to internal storage: TWRP cannot read Android 15's encrypted /data). If adb works during the start, [I]adb logcat > logcat.txt[/I] helps too.
[*][B]It starts, but something does not work[/B] (SIM, camera, ...): before rebooting, switch on Settings → About phone → tap Build number 7 times, then System → Developer options → USB debugging, connect a computer and run [I]adb logcat -b all -d > logcat.txt[/I], [I]adb shell dmesg > dmesg.txt[/I] and [I]adb shell getprop > props.txt[/I]. For a SIM problem, also say which slot the SIM is in and your carrier/country.
[*]When you report a problem, please post: the ROM you came from and whether it was encrypted, whether you did Format Data, your TWRP version, your model and modem/baseband version, the kernel log above and TWRP's log ([I]adb pull /tmp/recovery.log[/I], or Advanced → Copy Log to the microSD card, right after installing the zip).
[/LIST]

[SIZE=5][B]Changelog[/B][/SIZE]
[SPOILER="2026-12-10"]
[LIST]
[*][B]Released lineage-22.2-20261209[/B] (SHA-256 [CODE]92e5c356e470b65731cf7434945b1c4afdd028782cc95b295f1a9058c9ab1916[/CODE], 1,973,954,418 bytes): [B]the SIM crash fix[/B]. With a SIM inserted, the radio daemon no longer segfaults on every SIM status reply — the 2017 Qualcomm RIL answers in a RIL_CardStatus_v6, smaller than the Android 15 radio shim expected, and the shim dereferenced a NULL pointer; it now serves the v6 reply. Calls, SMS and mobile data remain untested: please report what works with your SIM. The two follow-up reports (boot loop on the second start, no audio through plugged-in headphones) were most likely side effects of the crash loop: retest with this build and report if they persist. Same tree and platform security patch as 20261127 (2026-11-01); the one-zip-both-layouts installer is unchanged. This is the first 22.2 zip built end to end by the CI workflow.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-27"]
[LIST]
[*][B]Released lineage-22.2-20261127[/B] (SHA-256 [CODE]d6aca4d2c0ec1f69c7688e7085541b8c59cf3170501d1987d8a849a0e4a1bea6[/CODE]): platform security patch 2026-11-01; one zip for both partition layouts; the installer accepts A2017G/A2017U/A2017 model names. Flash-tested on our second phone with ZTE's original layout (no vendor partition) and TWRP 3.3.1-0: install picked the stock layout, booted, SELinux enforcing with 0 denials, Wi-Fi scan, audio/camera/sensor services up, 2.5+ hours without a reboot. Installer fixes found during the test: 64-bit size checks (TWRP's shell overflowed above 4 GiB) and the layout script's /sbin/sh shebang.
[*][B]Stock partition layout supported (not yet released)[/B]: the next zip carries a second system image with the vendor files inside and chooses it when there is no usable vendor partition. The layout check runs before anything is written and aborts cleanly (system/boot missing or system smaller than 5.5 GiB). No repartitioning; only system, boot and userdata are written.
[*][B]2026-11 security update built (not flashed or published yet)[/B]: [I]lineage-22.2-20261126-UNOFFICIAL-axon7.zip[/I] was rebuilt with -j4 from upstream manifest 353894cd (2026-11 ASB). [B]ro.build.version.security_patch[/B] is now 2026-11-01 (was 2026-10-01); the vendor blob level stays 2018-12-01. All 57 device and 38 kernel port patches were checked to apply, and the five AOSP patches were re-applied. SHA-256: [CODE]570d84087ac0f2f3c03fb4dd83b8c3297d716c82abe90b0a3d91470d8cea609e[/CODE], verified against the [I].sha256[/I] file. The updater now also refuses to build if a restore left untracked port files or a fork at the wrong commit. No phone was touched: this zip has not been flashed or boot-tested, and the release link still serves the older published zip.
[*][B]TWRP 3.7.0_9-0 restart report[/B]: tested on our second phone (stock layout) on 2026-11-26/27. The official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images were each flashed to the recovery partition (read-back SHA256 matched) and started with [I]adb reboot recovery[/I]; each stayed up for 10 minutes (end uptimes 611-627 s), and 3.7.0_9-0 was also left for another 10 minutes in its main menu (active page for the 10-minute run, behind the screen-timeout lock) with no restart, no panic and no watchdog bite. The bootloader log in [I]pstore[/I] shows the ramdisk size of the image just flashed, so each start came from the recovery partition. The "only starts via [I]fastboot boot[/I]" observation did not reproduce: the recovery partition already contained the official 3.7.0_9-0 image and booted normally when flashed again. The restart report is unconfirmed; 3.3.0-0 stays the version this zip is tested with. Details: docs/twrp-ailsa_ii-3.7.0-restart.md.
[*][B]A2017U host-side work merged (no new zip, no phone touched)[/B]: the read-only cellular diagnostic and `ro.boot.*` device detection from the A2017U branch are on main, the 22.2 device-tree OTA assert now lists the `A2017U`/`ZTE_A2017U` (US) and `A2017`/`ZTE_A2017` (China) model strings alongside `ailsa_ii`/`axon7`, and `tools/axon7-preflight.sh --rom los22` warns instead of failing when vendor is missing (for the stock-layout zip still in `agent/stock22`). The static tests for the tools and both installers pass on the PC. Cellular on the U remains untested.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-26"]
[LIST]
[*][B]A2017U gotchas documented[/B]: added Gotcha 1 (TWRP f2fs trap, ext4 requirement) and Gotcha 2 (PARTY dead, sgdisk replacement) to INSTALL.md, docs/variant-a2017u.md and the A2017U section of XDA-POST-LINEAGEOS.md. Last update refreshed.
[*][B]Monthly updater tooling (no new zip yet)[/B]: one script now syncs lineage-22.2 upstream, re-applies our five AOSP patches, checks that all 57 device and 38 kernel port patches still apply, rebuilds the standalone TWRP zip with -j4 and reports the security patch level before/after plus the zip's SHA-256. On 2026-11-26 all 57 device and all 38 kernel patches were confirmed to apply cleanly. The upstream manifest has moved to the 2026-11 ASB; the rebuild is still waiting for the shared build lock. The published 20261109 zip remains at platform patch level 2026-10-01 (the vendor blob level stays 2018-12-01).
[/LIST]
[/SPOILER]
[SPOILER="2026-11-21"]
[LIST]
[*][B]A2017U (US) support notes[/B] (no new zip): a user reports 22.2-20261109 booting on an A2017U 4/64 with TZ.BF.4.0.1-00353. Added the stock-B35 no-fastboot route (EDL B15-NEW aboot+fbop, then reflash TWRP), the model-specific modem rule, the TWRP-3.7 f2fs [I]/data[/I] trap and the ext4 check after Format Data, and the dead-PARTY/[I]sgdisk[/I] replacement (read-only planner [I]tools/axon7-make-vendor.sh[/I]). Cellular on A2017U is [B]untested[/B]; the SIM report on A2017G stays open.
[*][B]2026-11-26: host-side A2017U support[/B] (no new zip, no new build): new read-only [I]tools/axon7-cellular-diag.sh[/I] for the reporter - device/variant detection from the bootloader properties (`ro.boot.*`, fallback `ro.product.*`), modem firmware version from the `gsm.version.baseband` property, radio stack check (rild / rmtfs+qrtr+radio HAL) and MBN firmware set listing; no writes, no SIM needed; `--rom los22` for the reporter's ROM and `--rom los24` for our mainline build. `tools/axon7-preflight.sh` now reads the `ro.boot.*` device properties first. Cellular on A2017U is still untested.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-09"]
[LIST]
[*]First TWRP-flashable zip (no multi-boot): needs the Oreo universal bootloader and the community vendor partition; download link under Installation.
[*]GPS works (confirmed outdoors: fix in 8 s, 8 m accuracy). The location daemons start again (their config was in an older format), and a memory region that ZTE reserves for the modem side (vlog) is kept free.
[*]Flashlight strength: long-press the flashlight tile in Quick Settings for a slider (the torch blinks briefly at each step: the LED chip takes a new current only when switched on).
[/LIST]
[/SPOILER]
[SPOILER="2026-11-08"]
[LIST]
[*]The battery icon sits at the right edge of the status bar (Android kept space free there for a privacy dot).
[*]Screen colours stay correct after waking (a colour table of the display engine lost its contents during sleep and turned colours into rainbow blocks on each half).
[*]Battery percentage is shown correctly (was stuck at 50 %; the battery profile is now chosen by name, as ZTE does).
[*]Back key works (it was sent as a Menu key).
[*]Bluetooth audio to speakers works.
[*]Wi-Fi hotspot can be switched on and off, and Wi-Fi has internet again afterwards (the device declared a tethering offload driver that does not exist; Android waited for it forever).
[*]Front camera works (the image processor speaks ZTE's camera interface now).
[*]Rear camera works, with optical image stabilisation (the kernel ran Xiaomi's stabiliser firmware routine on ZTE's module, which blocked the camera's I2C bus; ZTE's camera software loads the right firmware itself).
[*]Sound is audible and the volume works (the audio policy lost all volume steps over a missing Bluetooth include).
[*]The brightness slider works (the Samsung panel needs ZTE's brightness command sequence in high-speed mode).
[*]Fingerprint enrolment works (ZTE's fingerprint HAL no longer depends on an Android framework library).
[*]Bluetooth works.
[*]The modem's radio service (rild) runs on Android 15's new radio interface; the Qualcomm modem daemons no longer crash.
[*]Fingerprint sensor driver (Goodix, ported from ZTE's kernel) works; enrolling a finger is not tested yet.
[*]Both cameras are detected (Android 15 needs the HAL3 mode of the camera blob); flashlight works.
[*]NFC works (PN548 driver ported from ZTE's kernel).
[*]Audio: the sound card comes up (AK4961 codec and AK4490 Hi-Fi DAC drivers ported from ZTE's kernel); the audio HAL routes sound and switches the speaker amplifier on.
[*]Telephony starts cleanly with both SIM slots (dual SIM, one radio service per slot).
[/LIST]
[/SPOILER]
[SPOILER="2026-11-07"]
[LIST]
[*]First boot to the setup wizard: encrypted storage on its own partition, display, USB/adb, battery and charging info.
[*]Wi-Fi works; all 42 sensors are detected.
[*]The modem starts and its services register with Android 15 (new radio service on top of Qualcomm's RIL); mobile data and IMS daemons no longer crash.
[/LIST]
[/SPOILER]

[SIZE=5][B]Source[/B][/SIZE]
[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/android_kernel_zte_msm8996/tree/axon7']github.com/devilAPI/android_kernel_zte_msm8996, branch axon7[/URL] (Linux 4.4, LineageOS msm8996 kernel with the Axon 7 drivers and fixes)
Device tree, Android patches and build notes: [URL='https://github.com/devilAPI/zte-axon7']github.com/devilAPI/zte-axon7[/URL] (folder lineageos)
The same project also brings Nura (Linux, beta) and iOS 16 (alpha) to the Axon 7, each with its own thread.

[SIZE=5][B]Credits[/B][/SIZE]
LineageOS, the Axon 7 LineageOS maintainers (device tree base), ZTE (kernel source), TWRP.

[I]Not affiliated with ZTE or LineageOS. You flash this at your own risk.[/I]
```
<!-- XDA-POST-END -->
