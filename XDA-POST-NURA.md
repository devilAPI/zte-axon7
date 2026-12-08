# XDA thread: Nura (first post, BBCode)

The first post of the Nura thread, kept current with every user-visible
change (status table, changelog). Only things confirmed on the phone go into
the "works" column.

To update the thread: copy everything between the two marker lines into the
XDA editor (switch the editor to BBCode mode with the `[ ]` button first),
replacing the old text, then save.

Last update: 2026-12-08 (Nura now also installs on the phone's **internal storage** (the `userdata` partition), like a ROM: one system on the NAND, no microSD card needed. The download is the same rootfs image for both destinations, renamed `nura-axon7-DATE-rootfs.img.xz`; the microSD install stays available and keeps Android untouched. The initramfs finds the root by label and grows the filesystem to the card or the partition at the first start, as before on the card. New images with the renamed file are built by the workflow; the internal install path is not yet flashed on a phone here). Before: 2026-11-27 (TWRP 3.7.0_9-0 restart report checked on our second phone: the official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images flashed to recovery each booted and stayed up for 10 minutes without a restart, so the report is unconfirmed; 3.3.1-0 remains the safe flashed baseline. See docs/twrp-ailsa_ii-3.7.0-restart.md). Before: 2026-11-26 (r32: packages synced with the LOS 24 #1 kernel base (0063 accelerometer scale, measured 9.84 m/s² flat on LOS build 58); Wi-Fi now reloads ath10k_pci after a late PCIe rescan, and the board data comes from the phone's modem partition as before). Before: 2026-11-22 (r31: accelerometer scale corrected and measured at rest: 9.85 m/s² instead of 10.63). Before: 2026-11-22 (r31: audio restarts no longer leave the sound off). Before: 2026-11-21 (A2017U/US notes; images unchanged). Before: 2026-11-20 (r30: Bluetooth start fixed in the kernel). Before: 2026-11-19 (r29: Bluetooth comes up on every start). Before: 2026-11-19 (r28: suspend works, SMB1351 second charger chip driver (off by default until tested), CPU idle states). Before: 2026-11-19 (r27: kernel 0049-0053 from LineageOS 24: display scaling (QSEED2), GPU memory bandwidth, three crash fixes; GPU acceleration listed under Works). Before: 2026-11-16 (cameras and sensors moved to Works on the owner's call: for Linux the hardware working counts, no app needed; r26 published as nura-20261116 / nura-latest: GPU buffer and vsync fixes, GPU firmware on the stock layout)

First image release published 2026-11-09 (nura-20261109), tested on the
phone from a freshly written card: first start with the firmware copy, the
root partition grows to the card, modem online, Wi-Fi, GPS engine. The
"Nura images" workflow builds every change into a draft release (nura-DATE);
publish it after testing and the `nura-latest` link in this post follows.

<!-- XDA-POST-BEGIN -->
```bbcode
[CENTER][SIZE=6][B][BETA] Nura: Linux for the ZTE Axon 7 (A2017G)[/B][/SIZE]
[I]Mainline Linux 7.3, built on Nura (formerly postmarketOS). Installs on the internal storage or the microSD card.[/I][/CENTER]

[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/linux/tree/zte-axon7']github.com/devilAPI/linux/tree/zte-axon7[/URL] (Linux 7.3.1 + the Nura patch series; one tag per release, e.g. nura-20261116)

[SIZE=5][B]What is Nura?[/B][/SIZE]
Nura is a Linux system for the ZTE Axon 7, built on [URL='https://nura.eco']Nura[/URL] (the distribution formerly called postmarketOS) with a current mainline kernel (Linux 7.3.1) instead of the old Android kernel. It installs in one of two ways with the same download: on the [B]internal storage[/B] (the [I]userdata[/I] partition, like a ROM: one system on the phone, Android and its data are erased, no microSD card needed) or on the [B]microSD card[/B] (Android untouched, only the boot partition is replaced).
Phase: [B]beta[/B]. What works, works reliably so far; a lot is still missing (see below).

[SIZE=5][B]Status (2026-11-26)[/B][/SIZE]
[SPOILER="Works"]
[LIST]
[*]Display
[*]Touch
[*]On-screen keyboard
[*]Wi-Fi (also roaming between 2.4 and 5 GHz)
[*]Bluetooth (mouse, keyboard; factory Bluetooth address)
[*]SSH over USB and Wi-Fi
[*]USB OTG (mouse, keyboard, USB stick; automatic)
[*]Battery level, voltage, current and temperature
[*]Charging control: charges to 4.4 V like stock, up to 2 A (stock reaches 3 A with a second charger chip that has no driver yet)
[*]Speakers (heard by the phone's own microphone)
[*]Microphones (bottom and top, stereo recording)
[*]Earpiece (top speaker through the earpiece opening)
[*]Vibration (heard by the microphone)
[*]Both cameras: raw pictures, front 8 MP (OV8856) and rear 20 MP (S5K2T8, focus by hand) through the mainline camera subsystem (media-ctl + v4l2-ctl)
[*]Motion sensors (accelerometer, gyroscope, compass), light and proximity; the standard sensor service (iio-sensor-proxy) sees them, so a desktop can rotate the screen
[*]Graphics acceleration: Adreno 530 GPU with OpenGL ES 3.1 (Mesa freedreno)
[*]Suspend ([I]systemctl suspend[/I]): the phone sleeps and wakes up again on an alarm; Wi-Fi, modem, touch and USB work after waking up
[/LIST]
[/SPOILER]
[B]New, still to be confirmed by eye or ear:[/B]
[LIST]
[*]Accelerometer scale: kernel patch 0063 now uses 9.81 / 690310 instead of 9.81 / 640000. With the same patch in the LineageOS 24 #1 kernel (build 58) the phone reads 9.84 m/s² lying flat, down from 10.6. The Nura r32 kernel carries the patch; a Nura-side reading is still to be confirmed.
[*]Wi-Fi on a late PCIe link: [I]axon7-wifi-rescan[/I] now loads ath10k_pci after a successful bus rescan; the Wi-Fi board file is still copied from the phone's own modem partition at first start. Needs a boot where the link comes up late to confirm on Nura.
[*]Waking up from suspend with the power key or by plugging in a charger
[*]Headphone audio through the Hi-Fi DAC (AK4490)
[*]Flashlight (torch)
[*]Flip cover sensor (open is confirmed, closed not yet)
[*]Touch keys under the screen (Back, Home, App switch)
[*]Headset detection (plugging in a headset or headphones)
[/LIST]
[B]Not yet:[/B]
[LIST]
[*]Fast charging (SMB1351): included, off by default until tested
[*]Calls
[*]SMS
[*]Mobile data
[/LIST]

[SIZE=5][B]Installation[/B][/SIZE]
[LIST]
[*]Developed and tested on the [B]A2017G[/B] (4 GB / 64 GB). [B]A2017U[/B] (US) and [B]A2017[/B] (China) share the hardware/codename but are untested here; on stock A2017U B35 there is no fastboot, so unlock it first via the EDL B15-NEW aboot+fbop route (B29 alone was not enough) and flash TWRP again. Use an A2017U modem/firmware base, never an A2017G one.
[*]Internal install: [B]Android and all its data are erased[/B] (userdata becomes Nura's disk; back up Data and System too if you want them back). microSD install: [B]the card is erased[/B]. In both cases the [B]boot partition is replaced[/B] (restore your TWRP Boot backup to go back to Android; on the internal install also Data/System).
[*]You need: unlocked bootloader, TWRP 3.3.0 or newer, a computer. For the microSD install also a card (8 GB+) and an image writer (balenaEtcher). Note: a user reported TWRP 3.7.0_9-0 restarting by itself on the Axon 7. We could not reproduce it on our second phone (2026-11-27): the official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images flashed to the recovery partition each booted and stayed up for 10 minutes. 3.3.1-0 stays the safe flashed baseline; if 3.7.0_9-0 restarts on your phone, flash 3.3.1-0 or 3.6.2_9-0, or use [I]fastboot boot[/I]. See docs/twrp-ailsa_ii-3.7.0-restart.md.
[/LIST]
[B]Download:[/B] [URL='https://github.com/devilAPI/zte-axon7/releases/tag/nura-latest']newest release[/URL]: [I]nura-axon7-DATE-rootfs.img.xz[/I] (one image: userdata partition or microSD card) and [I]nura-axon7-DATE-boot.img[/I] (kernel).
Nura contains no Qualcomm/ZTE firmware: at the first start it copies the firmware from your phone's own partitions and restarts once.

[B]Short version, internal install (default):[/B]
[LIST=1]
[*]TWRP: back up [B]Boot[/B] (plus [B]Data[/B], [B]System[/B] if you want Android back without reflashing a ROM).
[*]Computer: unpack the rootfs image ([I]xz -d nura-axon7-DATE-rootfs.img.xz[/I]; Windows: 7-Zip).
[*]TWRP: Wipe → [B]Format Data[/B] (this is the erase).
[*]TWRP: Install → Install Image → the [I]rootfs.img[/I] → partition [B]Data[/B] → swipe.
[*]TWRP: Install → Install Image → the [I]boot.img[/I] → [B]Boot[/B] → Reboot.
[*]Log in as [B]user[/B] / [B]nura[/B] and change the password with [I]passwd[/I].
[/LIST]
[B]Short version, microSD card (Android untouched):[/B]
[LIST=1]
[*]TWRP: back up [B]Boot[/B].
[*]Computer: write the rootfs image to the microSD card with balenaEtcher, put the card into the phone.
[*]TWRP: Install → Install Image → the boot.img → [B]Boot[/B] → Reboot.
[*]Log in as [B]user[/B] / [B]nura[/B] and change the password with [I]passwd[/I].
[/LIST]
Full guide with Wi-Fi setup, updates and the way back to Android: [URL='https://github.com/devilAPI/zte-axon7/blob/main/INSTALL-NURA.md']INSTALL-NURA.md[/URL]

[SIZE=5][B]Changelog[/B][/SIZE]
[SPOILER="2026-12-08"]
[LIST]
[*][B]Internal storage install[/B]: the rootfs image can now be written into the phone's [I]userdata[/I] partition, like a ROM (one system on the NAND, no microSD card needed; Android and its data are erased). The download is the same raw image for both destinations, renamed [I]nura-axon7-DATE-rootfs.img.xz[/I] (the previous [I]sdcard.img.xz[/I]); on the card nothing changes. The initramfs finds the root filesystem by its [I]pmOS_root[/I] label and grows it to the card or the partition at the first start, as it already did on the card ([I]pmos.force-partition-resize[/I], device-zte-axon7 r28 comment/deviceinfo). Install steps in the guide: TWRP Format Data, Install Image → [B]Data[/B], Install Image → [B]Boot[/B]. The internal path is not yet flashed on a phone here; the microSD path is the tested one.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-27"]
[LIST]
[*][B]TWRP 3.7.0_9-0 restart report checked[/B]: on our second phone (stock layout) the official 3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 images flashed to the recovery partition each booted and stayed up for 10 minutes without a restart (end uptimes 611-627 s); 3.7.0_9-0 was also left for another 10 minutes in its main menu (active page for the 10-minute run, behind the screen-timeout lock). The bootloader log in [I]pstore[/I] shows the ramdisk size of the image just flashed, so each start really came from the recovery partition. There was no panic and no watchdog bite; the previous boot's console ends with our own `reboot: Restarting system with command 'recovery'`. The reported "only starts via [I]fastboot boot[/I]" did not reproduce either: the recovery partition already held the official 3.7.0_9-0 image, and flashing it again booted normally. The restart is therefore unconfirmed (it may depend on the unit or on interaction); 3.3.1-0 remains the safe flashed baseline and was left on the second phone at its main menu. Details: docs/twrp-ailsa_ii-3.7.0-restart.md.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-26, r32"]
[LIST]
[*]Kernel (linux-zte-axon7 r32): the Nura patch series 0001-0063 is the same source as the LineageOS 24 [B]7.3.1-axon7m #1[/B] kernel base [I]aae3898ef[/I] (Linux 7.3.1 plus the Nura patches, no sleep drafts). It includes kernel patch 0063: the accelerometer scale is 9.81 / 690310 instead of 9.81 / 640000. On LOS 24 build 58 the phone reads [B]9.84 m/s²[/B] lying flat (was 10.6). The kernel config keeps ath10k_pci, smgr_accel and IPA v2.5 as modules, as in the LOS kernel.
[*]Wi-Fi (device-zte-axon7 r27): the board file (bdwlan30.bin) has always been read from the phone's own [I]modem[/I] partition by [I]axon7-firmware[/I]; the PCIe rescan helper now also loads ath10k_pci if the chip appeared after the driver was skipped at boot. From the LOS 24 wifi24 work: a rescan alone leaves the chip unbound when the module was not loaded by modalias. Uses the sysfs symlink check (-L) so it does not follow into the device directory.
[*]The kernel config check against the LOS kernel fragment reports 0 device-driver option differences. The package's config checksum was stale after the sync and is fixed; the whole 0001-0063 series re-applies cleanly to vanilla Linux 7.3.1 (63/63, resulting tree identical to [I]aae3898ef[/I]) and `Image` plus the Axon 7 dtb build with the Nura config. The r32 packages are prepared for the next local build; they have not been boot-tested on Nura in this snapshot. No sleep draft patches are included.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-22, r31"]
[LIST]
[*]Sensors: accelerometer magnitude was ~8 % high at rest (10.58 m/s^2 instead of 9.81). The SLPI applies the factory calibration from /persist/sensors/sns.reg, so 1 g comes out as ~690310 counts rather than the 640000 a plain Q16 scale assumes; the driver scale is corrected to 9.81 / 690310. Gyroscope and magnetometer keep their Q16 scale (gyro bias is not a scale issue; magnetometer reads ~67 uT, in range).
[*]2026-11-22 measurement: the patched module was loaded into the running LineageOS 24 kernel to check the same driver without flashing a test kernel. Flat on the table, screen up: 10.650 m/s^2 before, 9.876 m/s^2 after (target 9.81 +/- 1 %); the original module was put back. Gyro bias and magnetometer reading did not change.
[*]Audio: a playback started while the audio processor (ADSP) was being restarted could leave the sound off until a reboot. The start helper now waits for a really usable sound card, re-checks it right before a restart, never restarts the processor while a player holds the card, never starts a half-stopped one, and asks the audio session to look for the card again afterwards.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-21"]
[LIST]
[*][B]A2017U (US) notes[/B]: same hardware and codename, but no fastboot on stock B35 (EDL B15-NEW aboot+fbop restores it; reflash TWRP afterwards) and a model-specific modem. Nura does not need fastboot or a vendor partition: the rootfs image and boot.img go through TWRP (userdata partition or microSD card), and the first start copies firmware read-only from [I]modem[/I] and from [I]vendor[/I] or, without a vendor partition, from [I]system[/I]. Calls/SMS/data are [B]untested[/B] on A2017U. Nothing changed in the images.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-20, r30"]
[LIST]
[*]Bluetooth: the real cause of the failed starts is fixed in the kernel. After the phone sets its Bluetooth address the chip restarts, and the next command came too early; Nura now waits for the chip. 16 starts in a row without a failure; the restart helper from r29 stays as a fallback.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-19, r29"]
[LIST]
[*]Bluetooth: on some starts (about one in three) Bluetooth stayed off until a restart. Setting the phone's Bluetooth address makes the chip start a second time, and that sometimes failed. Nura now checks that Bluetooth really came up and restarts the chip if not (at most three times).
[/LIST]
[/SPOILER]
[SPOILER="2026-11-19, r28"]
[LIST]
[*]Suspend works: [I]systemctl suspend[/I] puts the phone to sleep and an alarm wakes it again (waking with the power key or by plugging in a charger is still to be confirmed). Wi-Fi, the modem, touch and USB keep working after waking up. Fixes from the LineageOS 24 work for this: the chip's internal buses keep their clocks, and the charger can wake the phone.
[*]Fast charging (SMB1351): included, off by default until tested. A driver for the second charger chip: once switched on ([I]smb1351_charger.enable=1[/I]) it adds up to 1 A on a wall charger, 3 A in total as on stock, only while the battery is cool enough and below 4.15 V, with limits below the stock values (4.4 V). Off, it only keeps the chip switched off.
[*]Power saving: the processor cores now use their deep idle state when there is nothing to do (about 6 % less power with the screen off).
[/LIST]
[/SPOILER]
[SPOILER="2026-11-19"]
[LIST]
[*]Display: the display engine can now scale a picture layer itself (the QSEED2 scaler of the Snapdragon 820). Before, any scaled window or video layer had to be drawn by the GPU first; desktops that use hardware planes save that work.
[*]Graphics speed: the GPU now asks for the memory bandwidth it needs (up to the full 14.4 GB/s at its top speed, low again when idle). Before, memory ran at the speed the display alone asked for and starved the GPU.
[*]Three rare crashes fixed (from long tests on LineageOS 24 with the same kernel): a debug snapshot after a display timeout could restart the phone, a late camera bus interrupt could crash the kernel, and an audio bus message that timed out could corrupt memory.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-16"]
[LIST]
[*]Graphics: two fixes from the LineageOS 24 work. Programs that share picture buffers (the desktop and its apps) could make the graphics chip read memory that was already given back when one of them closed, which showed up as GPU faults and garbled areas on the screen. Shared buffers now stay valid until the last program lets go of them. And after a single display timeout the screen's refresh signal (vsync) stopped for good, so everything became slow and choppy until a restart; it now keeps running.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-15"]
[LIST]
[*]Graphics on phones with the stock partition layout (no vendor partition, e.g. still on stock Android): Nura did not find the graphics chip's firmware there, so the GPU stayed off. It now also looks in the system partition's firmware folder where stock Android keeps it, and tries again at the next start if a file was missing before, instead of only at the very first start.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-14"]
[LIST]
[*]Touchscreen: quick taps were lost and typing was nearly impossible. The touch driver read far more data from the controller than it needs on every touch, so the screen reported only about 6 times a second. It now reads just the finger data, and the touch bus runs at full speed (400 kHz) as on stock: the screen should follow your finger closely again. Please confirm typing works.
[*]Temperature protection: the kernel did not read the processor's temperature sensors, so nothing slowed the chip down when it got hot. The sensors and the thermal limits are now active (14 temperature zones: CPU, GPU, memory, modem, camera ...).
[*]Restarting: after one restart into recovery (TWRP), every later normal restart also ended in TWRP. A normal restart now starts the system again.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-12"]
[LIST]
[*]Sound: on some starts the sound card did not appear at all (no speaker, no microphone until a reboot). Nura now notices that within a minute after start and restarts the audio processor, which brings the card back.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-11"]
[LIST]
[*]Touch keys: the three keys under the screen now work as Back, Home and App switch (they are part of the touchscreen; the kernel had their driver switched off). Please confirm they react. Their backlight stays off for now.
[*]Headset detection: Nura sees when a headset or headphones are plugged in and whether they have a microphone (it shows as "Headphone Jack" / "Mic Jack"). Please tell us if that is right for yours. The sound settings don't switch by themselves yet; that comes once this is confirmed.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-09"]
[LIST]
[*]The modem starts and switches itself on (it needed room for its file-system buffer above the kernel, and someone to set it online). It restarts itself a few times in the first two minutes after power-on; it is switched on again each time.
[*]Nura uses the whole microSD card: the system partition grows to the card size at the first start (it stayed at 1.2 GB before).
[*]GPS: the console tool [I]sudo axon7-gps --status[/I] shows the satellites and the position; [I]axon7-gps --nmea[/I] gives NMEA for other programs. Outdoors the first fix takes about 10 minutes, indoors there is usually none.
[*]A memory region that ZTE reserves for the modem side (vlog) is kept free.
[*]Battery level: the fuel gauge reports level, voltage, current and temperature ([I]cat /sys/class/power_supply/qcom-battery/capacity[/I]). It only reads; charging still works as the bootloader set it up.
[*]Headphone audio through the Hi-Fi DAC: the sound card "ZTE Axon 7" plays through the AK4490 to the headphone jack ([I]speaker-test -c 2 -t sine[/I]). New, please tell us if you hear it.
[*]Vibration (force-feedback rumble) and the flashlight ([I]echo 10 | sudo tee /sys/class/leds/white:torch/brightness[/I], 1-16). New, please confirm.
[*]Flip cover sensor: reported as a lid switch. Closing a cover does nothing yet, because suspend doesn't work.
[*]Charging: Nura now controls the charger. It charges to 4.4 V like the stock software (before, the bootloader's 4.2 V setting stayed, so the battery never got full) with up to 2 A, and the battery status shows Charging/Full.
[*]A crash in the battery driver that froze the phone when the charger driver appeared is fixed, and a hardware watchdog now restarts the phone if the kernel ever hangs.
[*]Front camera (OV8856): raw 8-megapixel pictures through the mainline camera subsystem (developers: media-ctl + v4l2-ctl, see the README). No camera app yet.
[*]Wi-Fi is reliable again: the kernel from 2026-11-08 had been put back by mistake on some development installs.
[*]Speakers and microphone: the main codec (AK4961) runs on the mainline kernel and feeds both speaker amplifiers; a test tone on the speakers is picked up loudly by the bottom microphone. Keep the volume moderate (no speaker protection profile yet). For now both speakers play the left channel (mono); stereo needs a check. In the sound settings: "Speakers", "Headphones", "Earpiece", "Microphone".
[*]Headset microphone: new sound device "Headset" (pick it by hand, plug detection is still missing). Please tell us if it records your voice.
[*]Rear camera (Samsung S5K2T8): new driver, raw 20-megapixel pictures (5952x3348) and faster 2976x1674 and 1080p60 modes. The lens can be focused by hand (a control from 0 to 1023); automatic focus needs a camera app, which doesn't exist yet. No image stabilisation.
[*]Motion sensors: accelerometer, gyroscope and compass work. They sit on the phone's sensor processor, which Nura now starts; it needs the phone's own sensor settings, which Nura reads from the persist partition at every start (nothing to do). The proximity and light sensor works too (light in lux), and the standard sensor service (iio-sensor-proxy) sees accelerometer, light and proximity, so a desktop can rotate the screen once there is one. The compass is not calibrated yet.
[*]Wi-Fi comes up at every start: sometimes the Wi-Fi chip answered too late and there was no Wi-Fi until the next restart; Nura now looks for it again.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-08"]
[LIST]
[*]The postmarketOS port is now called [B]Nura[/B] and is in beta.
[*]Install guide for Nura on its own (no multi-boot).
[*]Ready-made images: the firmware comes from your phone at the first start, so nothing proprietary is in the download.
[/LIST]
[/SPOILER]
[SPOILER="2026-11-06"]
[LIST]
[*]Boots from the microSD card: display (Samsung S6E3HA3, both DSI links), touch, on-screen keyboard with a large console font, Wi-Fi, SSH.
[*]USB OTG works automatically (Pericom PI5USB302 Type-C driver).
[*]Wi-Fi roaming fixed: switching between 2.4 and 5 GHz takes half a second instead of minutes.
[*]Bluetooth with the phone's own factory address.
[/LIST]
[/SPOILER]

[SIZE=5][B]Source[/B][/SIZE]
[B]Kernel source (GPLv2):[/B] [URL='https://github.com/devilAPI/linux/tree/zte-axon7']github.com/devilAPI/linux, branch zte-axon7[/URL] (Linux 7.3.1 + the Nura patch series, one commit per patch; tag per release, e.g. [URL='https://github.com/devilAPI/linux/tree/nura-20261116']nura-20261116[/URL]; the same patches as files: [URL='https://github.com/devilAPI/zte-axon7/tree/main/postmarketos/pmaports-local/device/testing/linux-zte-axon7']linux-zte-axon7 package[/URL]); kernel configuration: [URL='https://github.com/devilAPI/zte-axon7/blob/main/postmarketos/pmaports-local/device/testing/linux-zte-axon7/config-zte-axon7.aarch64']config-zte-axon7.aarch64[/URL]
Packages, build scripts and docs: [URL='https://github.com/devilAPI/zte-axon7']github.com/devilAPI/zte-axon7[/URL] (folder postmarketos)
The same project also brings LineageOS 22.2 (unofficial release) and iOS 16 (alpha) to the Axon 7, each with its own thread.

[SIZE=5][B]Credits[/B][/SIZE]
Nura (formerly postmarketOS), the mainline Linux and msm8996 mainline developers, Richard Acayan (ath10k key-deletion fix), TWRP.

[I]Not affiliated with ZTE or the Nura (formerly postmarketOS) project. You flash this at your own risk.[/I]
```
<!-- XDA-POST-END -->
