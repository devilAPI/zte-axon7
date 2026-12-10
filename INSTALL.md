# Installing on the ZTE Axon 7 (A2017G / A2017U)

| System | Phase | How to install |
|---|---|---|
| **Nura** (Linux, based on postmarketOS) | beta | on its own, from the microSD card: [INSTALL-NURA.md](INSTALL-NURA.md) |
| **LineageOS 22.2** (Android 15) | unofficial release, `lineage-22.2-20261127` | TWRP zip: [newest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-latest) (requirements in its notes: Oreo universal bootloader, TWRP 3.3.x; **installs on either partition layout** — with the 512 MiB community vendor partition or on ZTE's original stock layout, no repartitioning; the installer checks which one before writing anything); developers: [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md) |
| **LineageOS 24** (Android 17, mainline Linux) | alpha | stand-alone TWRP zip on **either partition layout** (stock or the community 512 MiB vendor layout — no repartitioning in either direction; `cache` becomes Android's `/metadata` and keeps the GPU zap; the installer prints the layout it found): [newest release](https://github.com/devilAPI/zte-axon7/releases/tag/lineageos-24-latest) (requirements in its notes). The installer refuses a phone still on the developer `los_*` layout. Needs an old Android ROM in `system` (or a vendor partition, or a previous stand-alone install) as the GPU `a530_zap` firmware source. The install path is harness-tested, not yet installed on a phone |
| **iOS 16.7.16** | alpha | no downloads during the alpha (built on your PC from Apple's IPSW); developers: [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md) |

**TWRP version:** 3.3.0-0 is the version tested with both LineageOS zips;
3.3.1-0 was tested with the 22.2 stock-layout zip. The reports of
3.7.0_9-0 restarting by itself could not be reproduced on our second phone
(3.7.0_9-0, 3.6.2_9-0 and 3.3.1-0 each booted and stayed up 10 minutes):
[docs/twrp-ailsa_ii-3.7.0-restart.md](docs/twrp-ailsa_ii-3.7.0-restart.md).

The multi-boot setup (boot menu with all three systems) is the development
setup; it is described in [DEV-MULTIBOOT.md](DEV-MULTIBOOT.md).

## A2017U (US) owners

All three models share the codename `ailsa_ii`/`axon7` and the same hardware;
the differences are the modem/band firmware and the stock software. A2017U
units on stock B35 **have no fastboot endpoint**, so the A2017G unlock
instructions do not apply as written. A user reports that an EDL flash of the
B15-NEW `aboot`+`fbop` restored `fastboot oem unlock` (B29 alone was not
enough), that TWRP 3.7 can format `/data` as f2fs while LineageOS 22.2 needs
ext4, and that the PARTY download is dead (a `sgdisk` replacement works).
LineageOS 22.2 boots on that phone; calls/SMS/data are **untested** on
A2017U. Read [docs/variant-a2017u.md](docs/variant-a2017u.md) first and run
`tools/axon7-preflight.sh` before flashing.

**Gotcha 1: TWRP formats /data as f2fs, fstab requires ext4**
"twrp format data" on 3.7.0_9-0 produces f2fs here. fstab.qcom wants ext4 with
fileencryption=ice,quota, so first boot fails to mount /data with "invalid
magic", root stays read-only, apexd cannot create /data/apex/sessions, aborts,
and reboot_on_failure loops the phone in a way that looks like a bootloader
fault. `mke2fs -t ext4` on userdata fixed it. The symptom points nowhere near
the cause.

**Gotcha 2: PARTY is no longer obtainable**
The link in the install notes (AFH fid 1322778262903995063) returns no mirrors,
and the XDA attachment was not archived. Equivalent using TWRP's own sgdisk,
vendor = 512 MiB from the tail of system:

    sgdisk --delete=13 /dev/block/sde
    sgdisk --new=13:<system_start>:<old_end-131072> --change-name=13:system /dev/block/sde
    sgdisk --new=28:<old_end-131071>:<old_end> --change-name=28:vendor /dev/block/sde

Also: the bootstack zip overwrites recovery, so TWRP must be written back after
flashing it. LineageOS 22.2 no longer needs the vendor partition (the installer
installs the stock layout without one), so the PARTY/sgdisk step is only needed
for ROMs or multi-boot setups that require it.
