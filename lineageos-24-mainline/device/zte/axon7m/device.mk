#
# ZTE Axon 7 on mainline Linux: product packages and files (M0/M1 scope).
#
DEVICE_PATH := device/zte/axon7m

PRODUCT_SHIPPING_API_LEVEL := 34
PRODUCT_FULL_TREBLE_OVERRIDE := true
PRODUCT_USE_DYNAMIC_PARTITIONS := true
PRODUCT_BUILD_SUPER_PARTITION := true

PRODUCT_SOONG_NAMESPACES += $(DEVICE_PATH)

# The kernel is 7.3, newer than any <kernel> entry of the framework
# compatibility matrices: don't check kernel version/configs at build/OTA time.
PRODUCT_OTA_ENFORCE_VINTF_KERNEL_REQUIREMENTS := false

# Shared memory: no ashmem in mainline, use memfd (libcutils ashmem-dev.cpp)
PRODUCT_SYSTEM_PROPERTIES += sys.use_memfd=true

# Dalvik heap for 4 GB RAM: without it every Java process got the 16 MB
# default heap, and system_server and SystemUI died with OutOfMemoryError
# (M1a run 13)
$(call inherit-product, frameworks/native/build/phone-xhdpi-4096-dalvik-heap.mk)

# Bluetooth (QCA6174 over UART, no rampatch yet): the stack's Qualcomm vendor
# LE commands (LE_ADV_FILTER 0xfd57) get "unknown opcode" and the stack
# aborts in a loop (M1a run 13); plain Bluetooth LE without them
PRODUCT_VENDOR_PROPERTIES += bluetooth.core.le.vendor_capabilities.enabled=false

# Display: 1440x2560 at about 534 ppi
PRODUCT_AAPT_CONFIG := normal
PRODUCT_AAPT_PREF_CONFIG := 560dpi
PRODUCT_VENDOR_PROPERTIES += ro.sf.lcd_density=560

# Codec2: use the AIDL software store. With the HIDL default (no
# hwservicemanager here) media.swcodec registered an empty store and
# MediaCodecList had only AAC: Vorbis ringtones/alarms failed ("Failed to
# create audio/vorbis decoder"), no sound. As cuttlefish.
PRODUCT_VENDOR_PROPERTIES += media.c2.hal.selection?=aidl

# APSS watchdog daemon (init.axon7m.rc)
PRODUCT_PACKAGES += watchdogd

# Modem bring-up (qcom/README.md): rmtfs (read-only), QRTR tools, online switch
PRODUCT_PACKAGES += rmtfs libqrtr qrtr-lookup axon7m-modem-online

# Graphics: drm_hwcomposer on the msm DRM device and minigbm gralloc, then
#   AXON7_GPU=swiftshader (bring-up fallback): SwiftShader Vulkan + ANGLE GLES
#     on the CPU, works without the GPU;
#   AXON7_GPU=mesa (default since M1a run 19): Mesa freedreno on the Adreno 530 (GLES only: turnip has no
#     a5xx), prebuilts from scripts/mesa-build.sh in device/zte/axon7m-mesa.
AXON7_GPU ?= mesa
PRODUCT_PACKAGES += \
    com.android.hardware.graphics.composer.drm_hwcomposer \
    android.hardware.graphics.allocator-service.minigbm \
    mapper.minigbm
$(call soong_config_set,minigbm,platform,msm)
PRODUCT_VENDOR_PROPERTIES += \
    ro.hardware.gralloc=minigbm \
    ro.opengles.version=196609 \
    debug.hwui.renderer=skiagl \
    vendor.minigbm.debug=nocompression
# nocompression (linear buffers only), for both GPU choices: minigbm's msm
# backend gives render targets UBWC (Qualcomm compressed) layout.
# - SwiftShader: msm_bo_map() refuses to map UBWC, SurfaceFlinger aborted
#   ("Failed to create a valid texture", M1a run 8).
# - Mesa: freedreno renders UBWC, but mainline MDP5 (MSM8996) scans planes
#   out as linear only, so the panel showed garbage (M1a run 16).
# GLES 3.1 (196609); no Android Extension Pack claim until Mesa's a5xx support
# is checked on the phone
ifeq ($(AXON7_GPU),mesa)
PRODUCT_SOONG_NAMESPACES += device/zte/axon7m-mesa
PRODUCT_PACKAGES += \
    libEGL_mesa.axon7m \
    libGLESv2_mesa.axon7m \
    libgallium_dri.axon7m
PRODUCT_VENDOR_PROPERTIES += \
    ro.hardware.egl=mesa \
    debug.renderengine.backend=skiagl
# skiagl: SurfaceFlinger's default threaded Skia RenderEngine on freedreno
# composed black (first boot) or striped garbage (after a restart) whenever
# the GPU composed (client composition, screencap); the plain one is
# correct (M1a run 18h, checked by dumping the scanned-out DRM planes).
else
PRODUCT_PACKAGES += \
    libEGL_angle libGLESv1_CM_angle libGLESv2_angle \
    vulkan.pastel
PRODUCT_VENDOR_PROPERTIES += \
    ro.hardware.egl=angle \
    ro.hardware.vulkan=pastel
PRODUCT_REQUIRES_INSECURE_EXECMEM_FOR_SWIFTSHADER := true
endif

# Init, fstab, ueventd. The fstab names normal partitions by-name in the
# standalone flavour (the release zip) and los_* partitions in the developer
# multi-boot flavour (AXON7_MULTIBOOT=1).
ifeq ($(AXON7_MULTIBOOT),1)
AXON7_FSTAB := $(DEVICE_PATH)/init/fstab.axon7m
else
AXON7_FSTAB := $(DEVICE_PATH)/init/fstab.axon7m.standalone
endif
PRODUCT_COPY_FILES += \
    $(AXON7_FSTAB):$(TARGET_COPY_OUT_RAMDISK)/fstab.axon7m \
    $(AXON7_FSTAB):$(TARGET_COPY_OUT_VENDOR)/etc/fstab.axon7m \
    $(DEVICE_PATH)/init/init.axon7m.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/hw/init.axon7m.rc \
    $(DEVICE_PATH)/init/init.axon7m.usb.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/hw/init.axon7m.usb.rc \
    $(DEVICE_PATH)/init/init.recovery.axon7m.rc:$(TARGET_COPY_OUT_RECOVERY)/root/init.recovery.axon7m.rc \
    $(DEVICE_PATH)/init/ueventd.axon7m.rc:$(TARGET_COPY_OUT_VENDOR)/etc/ueventd.rc \
    $(DEVICE_PATH)/bin/axon7m-modules.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-modules.sh \
    $(DEVICE_PATH)/bin/axon7m-bootguard.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-bootguard.sh \
    $(DEVICE_PATH)/bin/axon7m-bdaddr.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-bdaddr.sh \
    $(DEVICE_PATH)/bin/axon7m-audio-routes.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-audio-routes.sh \
    $(DEVICE_PATH)/bin/axon7m-sns-reg.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-sns-reg.sh \
    $(DEVICE_PATH)/bin/axon7m-slpi-kick.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-slpi-kick.sh \
    $(DEVICE_PATH)/bin/axon7m-efs-shadow.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-efs-shadow.sh \
    $(DEVICE_PATH)/bin/axon7m-ipa-load.sh:$(TARGET_COPY_OUT_VENDOR)/bin/axon7m-ipa-load.sh
# q6asm takes period sizes in steps of 480 frames only (capture periods up to
# 4096 bytes): with aosp/hardware/interfaces 0001 the AIDL HAL rounds its PCM
# buffers to 4 periods of 480-frame steps (85 ms at 48 kHz -> 3840 frames,
# periods of 960). Without it: "cannot set hw params" (M1a run 22h).
PRODUCT_VENDOR_PROPERTIES += ro.vendor.audio.tinyalsa.period_step_frames=480
# mixer routes per device (hardware/interfaces patch 0002); wired devices
# play on MultiMedia2 and record on MultiMedia1 like the built-in ones
PRODUCT_VENDOR_PROPERTIES += \
    ro.vendor.audio.tinyalsa.routes=/vendor/etc/audio_routes.conf \
    ro.vendor.audio.tinyalsa.default_out_address=CARD_0_DEV_1 \
    ro.vendor.audio.tinyalsa.default_in_address=CARD_0_DEV_0
# call audio in the ADSP: the CS-Voice PCM (kernel 0019/0020, HAL patch 0003)
PRODUCT_VENDOR_PROPERTIES += ro.vendor.audio.voice.card=0 ro.vendor.audio.voice.device=2
PRODUCT_PACKAGES += FrameworksResAxon7m LineageSdkResAxon7m
# tinymix for the mixer routes (vendor variant of external/tinyalsa)
PRODUCT_PACKAGES += tinymix.vendor tinycap.vendor
# AXON7_SPEAKER_MUTE=1: speaker switches stay off (unattended test boots in
# the owner's quiet hours; routes and the mic are still set)
AXON7_SPEAKER_MUTE ?= 0
ifeq ($(AXON7_SPEAKER_MUTE),1)
PRODUCT_VENDOR_PROPERTIES += ro.vendor.axon7m.speaker_mute=1
PRODUCT_COPY_FILES += $(DEVICE_PATH)/audio/audio_routes_muted.conf:$(TARGET_COPY_OUT_VENDOR)/etc/audio_routes.conf
else
PRODUCT_COPY_FILES += $(DEVICE_PATH)/audio/audio_routes.conf:$(TARGET_COPY_OUT_VENDOR)/etc/audio_routes.conf
endif

# System suspend (s2idle) is on; init.axon7m.rc has the keep-awake switch

# HALs that need no hardware work
PRODUCT_PACKAGES += \
    android.hardware.health-service.example \
    com.android.hardware.thermal \
    android.hardware.bluetooth-service.default \
    bdaddr.axon7m \
    android.hardware.vibrator-service.axon7m \
    android.hardware.light-service.axon7m \
    android.hardware.camera.provider-service.lineage \
    android.hardware.wifi-service \
    hostapd \
    wpa_supplicant

PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.wifi.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.wifi.xml \
    $(DEVICE_PATH)/wifi/wpa_supplicant.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant.conf \
    $(DEVICE_PATH)/wifi/wpa_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant_overlay.conf \
    frameworks/native/data/etc/android.hardware.bluetooth.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.bluetooth.xml \
    frameworks/native/data/etc/android.hardware.bluetooth_le.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.bluetooth_le.xml \
    frameworks/native/data/etc/android.hardware.touchscreen.multitouch.jazzhand.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.touchscreen.multitouch.jazzhand.xml \
    frameworks/native/data/etc/android.hardware.usb.host.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.usb.host.xml

# Camera: upstream libcamera (simple pipeline on CAMSS + software ISP) with its
# Android HAL as camera.axon7m (scripts/libcamera-build.sh, prebuilts in
# device/zte/axon7m-libcamera, torch included; the torch-only module in
# camera/ is disabled).
PRODUCT_SOONG_NAMESPACES += device/zte/axon7m-libcamera
PRODUCT_PACKAGES += camera.axon7m.libcamera
# camera app (common_mini_phone.mk leaves it out; the libcamera HAL gives frames)
PRODUCT_PACKAGES += Aperture
PRODUCT_COPY_FILES += \
    device/zte/axon7m-libcamera/lib64/libcamera/ipa/ipa_softisp.so.sign:$(TARGET_COPY_OUT_VENDOR)/lib64/libcamera/ipa/ipa_softisp.so.sign \
    device/zte/axon7m-libcamera/etc/uncalibrated.yaml:$(TARGET_COPY_OUT_VENDOR)/etc/libcamera/ipa/softisp/uncalibrated.yaml \
    $(DEVICE_PATH)/camera/camera_hal.yaml:$(TARGET_COPY_OUT_VENDOR)/etc/libcamera/camera_hal.yaml

# Torch: SystemUI's flashlight tile needs the camera flash feature (camera.axon7m
# is a torch-only camera for now, camera/)
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.camera.flash-autofocus.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.camera.flash-autofocus.xml

# GNSS: the modem's QMI LOC service over QRTR sockets (gnss/). Works once
# the modem is online (rmtfs etc., init.axon7m.rc); until then the HAL waits.
PRODUCT_PACKAGES += android.hardware.gnss-service.axon7m axon7m-gnss-test
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.location.gps.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.location.gps.xml

# Telephony (milestone M7): radio AIDL HAL over QMI (radio/, RIL-PLAN.md):
# modem identity, SIM state, registration, operator, signal and 3GPP SMS over
# QMI WMS. SIM files, calls and data are not implemented (the voice service is
# a stub that answers REQUEST_NOT_SUPPORTED), so only radio access,
# subscription and messaging features are declared. config_voice_capable stays
# false in the framework overlay.
PRODUCT_PACKAGES += android.hardware.radio-service.axon7m
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.telephony.radio.access.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.telephony.radio.access.xml \
    frameworks/native/data/etc/android.hardware.telephony.subscription.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.telephony.subscription.xml \
    frameworks/native/data/etc/android.hardware.telephony.messaging.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.telephony.messaging.xml

# Developer builds: AXON7_ADB_KEYS=FILE (adb public key of the developer host,
# as in the LineageOS 22.2 axon7 tree) puts the key into system and recovery
# and starts adbd from the first boot. adb authentication stays on
# (ro.adb.secure=1).
ifneq ($(AXON7_ADB_KEYS),)
PRODUCT_ADB_KEYS := $(AXON7_ADB_KEYS)
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += persist.sys.usb.config=adb
# adbd as root from the start (ro.debuggable=1 via LINEAGE_DEBUGGABLE_USERDEBUG):
# LineageOS gates `adb root` behind a Developer options switch kept in /data,
# which unattended test boots cannot flip (M1a run 16).
PRODUCT_SYSTEM_DEFAULT_PROPERTIES += service.adb.root=1
endif

# KeyMint: keystore2 is a critical service and aborts without a TEE KeyMint
# (M1a run 7: init rebooted after 4 crashes). ZTE's keymaster runs in QSEE
# (milestone M8 at the earliest); for bring-up AOSP's software KeyMint, which
# is not secure (keys live in normal-world memory).
PRODUCT_PACKAGES += \
    android.hardware.security.keymint-service \
    android.hardware.hardware_keystore.xml

# Firmware (M2): /vendor/firmware from vendor/zte/axon7m-firmware in the
# Android tree on the build server (scripts/firmware-from-nura.sh: the
# phone's ZTE/Qualcomm images + linux-firmware files; proprietary, never in
# git). The kernel looks there (firmware_class.path in BoardConfig.mk).
# AXON7_FIRMWARE=1 (los24-build.sh default from build 15 to 37: LineageOS reached the
# setup wizard without firmware first; AXON7_FIRMWARE=0 builds without).
AXON7_FIRMWARE ?= 0
AXON7M_FW_DIR := vendor/zte/axon7m-firmware
ifeq ($(AXON7_FIRMWARE),1)
PRODUCT_COPY_FILES += $(foreach f,$(shell cd $(AXON7M_FW_DIR) 2>/dev/null && find . -type f | sed 's|^\./||' | sort),\
    $(AXON7M_FW_DIR)/$(f):$(TARGET_COPY_OUT_VENDOR)/firmware/$(f))
endif
# AXON7_FIRMWARE=phone (releases): no ZTE/Qualcomm image in the build. Only
# the redistributable linux-firmware files are copied; the phone's own images
# are reached through symlinks (firmware/Android.bp, from
# scripts/gen-firmware-links.py) into the modem partition and, for the GPU,
# either the staged copy on /metadata (standalone: stock `cache` partition,
# written by update-binary) or the GPT vendor partition (multiboot, mounted
# read-only at /mnt/vendor/fw_vendor). scripts/los24-build.sh regenerates
# firmware/Android.bp for the flavour it is building.
AXON7M_FW_PUBLIC := \
    ath10k/QCA6174/hw3.0/firmware-6.bin \
    qca/nvm_00440302.bin qca/rampatch_00440302.bin \
    qcom/a530_pfp.fw qcom/a530_pm4.fw qcom/a530v3_gpmu.fw2 \
    regulatory.db regulatory.db.p7s
ifeq ($(AXON7_FIRMWARE),phone)
PRODUCT_COPY_FILES += $(foreach f,$(AXON7M_FW_PUBLIC),$(AXON7M_FW_DIR)/$(f):$(TARGET_COPY_OUT_VENDOR)/firmware/$(f))
PRODUCT_PACKAGES += axon7m-firmware-links
endif

# Audio: audioserver crashes without any audio HAL, and system_server then
# blocks on AudioSystem until its watchdog kills it (M1a run 9). For bring-up
# AOSP's example AIDL audio HAL + effects (APEX); the audio policy comes from
# the HAL. No real output yet: the sound card needs the ADSP (milestone M3).
PRODUCT_PACKAGES += com.android.hardware.audio
# the effects HAL exits without its config, and its onrestart restarts
# audioserver every time (M1a run 10)
PRODUCT_COPY_FILES += \
    hardware/interfaces/audio/aidl/default/audio_effects_config.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_effects_config.xml
# the example HAL creates its modules (IModule/default, r_submix) from the
# audio policy configuration; without it audioserver waited forever for
# IModule/default and system_server's watchdog fired (M1a run 11)
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/audio/audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_configuration.xml \
    $(DEVICE_PATH)/audio/primary_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/primary_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/bluetooth_with_le_audio_policy_configuration_7_0.xml:$(TARGET_COPY_OUT_VENDOR)/etc/bluetooth_with_le_audio_policy_configuration_7_0.xml \
    frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml

# Sensors (SLPI Sensor Manager through the kernel's qcom-smgr IIO drivers):
# sns-reg registry server, AIDL sensors HAL on IIO (sensors/)
PRODUCT_PACKAGES += \
    android.hardware.sensors-service.axon7m \
    sns-reg \
    sns-reg-generator
PRODUCT_COPY_FILES += \
    frameworks/native/data/etc/android.hardware.sensor.accelerometer.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.accelerometer.xml \
    frameworks/native/data/etc/android.hardware.sensor.gyroscope.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.gyroscope.xml \
    frameworks/native/data/etc/android.hardware.sensor.compass.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.compass.xml \
    frameworks/native/data/etc/android.hardware.sensor.light.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.light.xml \
    frameworks/native/data/etc/android.hardware.sensor.proximity.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.sensor.proximity.xml

# Power HAL: LineageOS' libperfmgr service, CPU boosts on touch (INTERACTION)
# and app launch (power/powerhint.json); the AOSP example HAL did nothing,
# so a drag started on a cluster idling at 307 MHz
PRODUCT_SOONG_NAMESPACES += \
    hardware/google/interfaces \
    hardware/google/pixel \
    hardware/google/pixel/power-libperfmgr \
    hardware/lineage/interfaces/power-libperfmgr
PRODUCT_PACKAGES += android.hardware.power-service.lineage-libperfmgr
PRODUCT_COPY_FILES += $(DEVICE_PATH)/power/powerhint.json:$(TARGET_COPY_OUT_VENDOR)/etc/powerhint.json
PRODUCT_VENDOR_PROPERTIES += vendor.powerhal.disp.idle_support=false

# NFC (experimental, AXON7_NFC=1): PN548 on the mainline kernel via the
# pn5xx-raw character driver and our small AIDL HAL in nfc/ (README.md).
# AOSP's libnfc-nci stack speaks NCI through it; the HAL only owns the device.
# The HAL, its manifest/init rc and the NFC app are only built with the switch,
# so normal builds keep the untouched Nura kernel NCI stack and do not
# advertise NFC. Do not set AXON7_NFC=1 in CI before the phone test passes.
ifeq ($(AXON7_NFC),1)
PRODUCT_PACKAGES += \
    Nfc \
    android.hardware.nfc-service.axon7m
PRODUCT_COPY_FILES += \
    $(DEVICE_PATH)/nfc/libnfc-nci.conf:$(TARGET_COPY_OUT_VENDOR)/etc/libnfc-nci.conf \
    $(DEVICE_PATH)/nfc/init.axon7m.nfc.rc:$(TARGET_COPY_OUT_VENDOR)/etc/init/hw/init.axon7m.nfc.rc \
    frameworks/native/data/etc/android.hardware.nfc.xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/android.hardware.nfc.xml
endif
