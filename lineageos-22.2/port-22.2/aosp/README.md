# Patches to the LineageOS 22.2 tree (outside the device tree)

Apply with `git am` in the named project of a `lineage-22.2` checkout.

| Patch | Project | Why |
| --- | --- | --- |
| `system_libhidl-0001-old-constructor-maps.patch` | `system/libhidl` | HIDL code built before Android 10 (the Qualcomm RIL hooks, IMS, gnss, atcmdfwd blobs) registers its Bn/Bs constructors in `gBnConstructorMap`/`gBsConstructorMap`, which Android 13 removed: export them again and fall back to them, as Android 12 did. Without it the blobs abort in `getOrCreateCachedBinder`. |
| `system_core-0001-libutils-vendor-refbase-stack.patch` | `system/core` | `pm-service` (Android 8 blob, powers the modem) keeps a RefBase object on `main()`'s stack; the vendor variant of libutils warns instead of aborting. |
| `frameworks_av-0001-img_utils-vendor-available.patch` | `frameworks/av` | `camera.msm8996.so` links `libimg_utils` (DNG). |
| `frameworks_base-0001-SystemUI-flashlight-strength-slider-on-long-press.patch`, `frameworks_base-0002-SystemUI-flashlight-strength-set-handlesLongClick-on.patch` | `frameworks/base` | Flashlight strength: long press on the QS flashlight tile opens a slider (only where the device sets `config_flashlightStrengthSlider`, the Axon 7 overlay does). It sets `persist.sys.axon7.torch_pct`; the device's init copies it to the flash driver's `axon7_torch_pct` (kernel patches 0036, 0037). |
| `device_google_cuttlefish-0001-legacy-RIL_CardStatus_v6.patch` | `device/google/cuttlefish` | `libril-modem-lib` (rild_axon7, patch 0033) crashed on every `GET_SIM_STATUS` with a SIM inserted: the 2017 Qualcomm RIL answers with a `RIL_CardStatus_v6`, `radio_1_6::getIccCardStatusResponse` rejected the size, left `rilAppStatus` NULL and still dereferenced it in the v1_5 conversion (`num_applications > 0`). rild crash-looped, so no SIM was ever served and the phone was unstable. The patch views a v6-sized response as v1_5 and stops the conversion from reading an invalid response. Found in the `lineage-22.2-20261127` user logs (2026-11-29, user report). |
