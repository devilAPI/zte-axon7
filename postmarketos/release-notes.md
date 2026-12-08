**Nura (beta)**: Linux (postmarketOS, mainline Linux 7.3) for the ZTE Axon 7 (A2017G). Installs on the **internal storage** (userdata partition, replaces Android) or on the **microSD card** (Android untouched).

### Files

- `nura-axon7-DATE-rootfs.img.xz`: Nura itself, one raw image for both destinations. Internal install: decompress it (`xz -d`), then in TWRP **Wipe → Format Data** and **Install → Install Image** → the `.img` → the **Data** partition. microSD install: write it to the card as-is (balenaEtcher, or `xz -dc … | dd`). **The destination is erased.**
- `nura-axon7-DATE-boot.img`: flash it in TWRP: Install → Install Image → **Boot**. Back up your Boot partition first (that is your way back to Android).
- `SHA256SUMS-DATE`: checksums (`sha256sum -c`).

### First start

The root filesystem grows to the whole card / partition at the first start. Nura contains no Qualcomm/ZTE firmware: at the first start it copies the firmware from your phone's own partitions and restarts once. Then log in as **user**, password **@NURA_PASSWORD@**, and change the password right away with `passwd`.

Full guide: https://github.com/devilAPI/zte-axon7/blob/main/INSTALL-NURA.md. What works and what doesn't: see the XDA thread.

Kernel source (GPLv2): https://github.com/devilAPI/linux/tree/zte-axon7. Not affiliated with ZTE or postmarketOS. Flash at your own risk.
