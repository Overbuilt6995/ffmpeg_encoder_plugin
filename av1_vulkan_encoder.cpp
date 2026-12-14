#include "av1_vulkan_encoder.h"

#include "hw_encoder_capabilities.h"

VideoEncoderInfo Av1VulkanEncoder::encoderInfo = {
    .UUID{0x12, 0x1f, 0xa5, 0x6f, 0x3e, 0x4e, 0x4c, 0x3f, 0x9f, 0xf1, 0xb2, 0x26, 0x28, 0xd3, 0xcc, 0x47},
    .codecGroup = "AV1",
    .fourCC = 'av01',
    .encoder = "av1_vulkan",
    .hwAcceleration = Vulkan,
    .qualityModes = CQP | VBR,
    .qp = {1, 25, 63},
    .presets = {{0, "Default"}},
    .defaultPreset = 0,
    .supportsLevel = true,
    .supportsTier = true,
    .defaultLevel = 0,
    .levels =
        {
            {0, "Auto"},
            {8, "4.0"},
            {9, "4.1"},
            {10, "4.2"},
            {11, "4.3"},
            {12, "5.0"},
            {13, "5.1"},
            {14, "5.2"},
            {15, "5.3"},
            {16, "6.0"},
            {17, "6.1"},
            {18, "6.2"},
            {19, "6.3"},
        },
    .formats =
        {
            {
                .codecName = "Vulkan 8-bit 4:2:0 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_NV12,
            },
            {
                .codecName = "Vulkan 10-bit 4:2:0 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_P010,
            },
        },
};

Av1VulkanEncoder::Av1VulkanEncoder(const int formatIndex) : FFmpegEncoder(encoderInfo, formatIndex) {}

StatusCode Av1VulkanEncoder::RegisterCodecs(HostListRef* list) {
    InitializeVulkanPresets(encoderInfo);
    return FFmpegEncoder::RegisterCodecs(list, encoderInfo);
}

StatusCode Av1VulkanEncoder::GetEncoderSettings(HostPropertyCollectionRef* values, HostListRef* settingsList) {
    return FFmpegEncoder::GetEncoderSettings(values, settingsList, encoderInfo);
}
