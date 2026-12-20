/*
 * SPDX-License-Identifier: Apache-2.0
 */

// HyperOS adds a bool to android::lockImageFromBuffer(). When it is true, a
// buffer in the implementation-defined format is locked as YCbCr_420_888
// instead of being refused as opaque. The MiuiCamera JNI libraries call that
// version, so provide it on top of the AOSP one.

#define LOG_TAG "piano_camera_shim"

#include <android_media_Utils.h>
#include <system/graphics.h>
#include <utils/Log.h>

namespace android {

status_t lockImageFromBuffer(sp<GraphicBuffer> buffer, uint32_t inUsage, const Rect& rect,
                             int fenceFd, LockedImage* outputImage, bool implDefinedAsYuv) {
    if (!implDefinedAsYuv || buffer == nullptr || outputImage == nullptr ||
        buffer->getPixelFormat() != HAL_PIXEL_FORMAT_IMPLEMENTATION_DEFINED) {
        return lockImageFromBuffer(buffer, inUsage, rect, fenceFd, outputImage);
    }

    android_ycbcr ycbcr = android_ycbcr();
    status_t res = buffer->lockAsyncYCbCr(inUsage, rect, &ycbcr, fenceFd);
    if (res != OK) {
        ALOGW("lockAsyncYCbCr failed with error %d", res);
    }

    void* data = ycbcr.y;
    if (data == nullptr) {
        res = buffer->lockAsync(inUsage, rect, &data, fenceFd);
        if (res != OK) {
            ALOGE("Lock buffer failed!");
            return res;
        }
    }

    outputImage->data = static_cast<uint8_t*>(data);
    outputImage->width = buffer->getWidth();
    outputImage->height = buffer->getHeight();
    outputImage->format = HAL_PIXEL_FORMAT_IMPLEMENTATION_DEFINED;
    outputImage->flexFormat = HAL_PIXEL_FORMAT_YCbCr_420_888;
    outputImage->stride =
            ycbcr.y != nullptr ? static_cast<uint32_t>(ycbcr.ystride) : buffer->getStride();
    outputImage->dataCb = static_cast<uint8_t*>(ycbcr.cb);
    outputImage->dataCr = static_cast<uint8_t*>(ycbcr.cr);
    outputImage->chromaStride = static_cast<uint32_t>(ycbcr.cstride);
    outputImage->chromaStep = static_cast<uint32_t>(ycbcr.chroma_step);
    return OK;
}

}  // namespace android
