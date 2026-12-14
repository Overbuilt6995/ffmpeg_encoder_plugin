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
    // FFmpeg 8.1 parses this encoder's `tier` option into common.opts.tier and never
    // copies it onto the encoder, so seq_tier stays 0 whatever is chosen (master fixed
    // it: `enc->seq_tier = enc->common.opts.tier`). A dropdown that cannot change the
    // output is worse than none. Flip to true on an FFmpeg upgrade.
    .supportsTier = false,
    .defaultLevel = 0,
    // av1_vulkan takes `avctx->level` as a level_idc (major*10+minor: 20 -> 2.0,
    // 50 -> 5.0, 73 -> 7.3), NOT as a seq_level_idx. FFmpeg 8.1 runs it through
    // ff_vk_av1_level_to_vk(), whose switch has no case for 0..19, so sending
    // seq_level_idx (as av1_vaapi wants) silently produced level 7.3 for every
    // choice. Verified with a direct libavcodec encode: ctx->level 50 -> 5.0,
    // 51 -> 5.1, 62 -> 6.2.
    .levels =
        {
            {0, "Auto"},
            {40, "4.0"},
            {41, "4.1"},
            {42, "4.2"},
            {43, "4.3"},
            {50, "5.0"},
            {51, "5.1"},
            {52, "5.2"},
            {53, "5.3"},
            {60, "6.0"},
            {61, "6.1"},
            {62, "6.2"},
            {63, "6.3"},
        },
    // Hardware encoders take separate AVOptions, not one params string.
    .customParamsAsOptions = true,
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
