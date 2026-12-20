#
# SPDX-License-Identifier: Apache-2.0
#

PRODUCT_SOONG_NAMESPACES += \
    vendor/xiaomi/piano-xiaomi-camera

PRODUCT_PACKAGES += \
    MiuiCamera \
    libhidltransport

PRODUCT_SYSTEM_PROPERTIES += \
    ro.miui.notch=0

# Global values MiuiCamera reads to pick its tablet layout. A
# mod_device ending in _global skips the China permission notice, which
# needs MIUI Security and otherwise leaves the preview black.
PRODUCT_SYSTEM_PROPERTIES += \
    ro.product.mod_device=piano_global \
    ro.miui.build.region=global \
    ro.miui.ui.version.code=816 \
    ro.miui.ui.version.name=V816

# Keep Xiaomi usage tracking (OneTrack) from starting.
PRODUCT_SYSTEM_PROPERTIES += \
    camera.camera_statistic=false

# Let the camera HAL expose its private and logical cameras to MiuiCamera.
PRODUCT_VENDOR_PROPERTIES += \
    persist.vendor.camera.privapp.list=com.android.camera,org.lineageos.aperture \
    vendor.camera.aux.packagelist=com.android.camera,org.lineageos.aperture
