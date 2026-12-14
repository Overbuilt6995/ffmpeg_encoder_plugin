#include "h265_vaapi_encoder.h"

#include "hw_encoder_capabilities.h"

VideoEncoderInfo H265VaapiEncoder::encoderInfo = {
    .UUID{0x2b, 0xfa, 0xeb, 0xed, 0xaa, 0x3d, 0x45, 0xbf, 0xe2, 0x27, 0x32, 0x4a, 0x96, 0x7a, 0xb4, 0x66},
    .codecGroup = "H.265",
    .fourCC = 'hvc1',
    .encoder = "hevc_vaapi",
    .hwAcceleration = Vaapi,
    .qualityModes = CQP | VBR,
    .qp = {1, 25, 51},
    .presets = {{FF_COMPRESSION_DEFAULT, "Default"}},
    .defaultPreset = FF_COMPRESSION_DEFAULT,
    .supportsLevel = true,
    .supportsTier = true,
    .defaultLevel = 0,
    .levels =
        {
            {0, "Auto"},
            {120, "4.0"},
            {123, "4.1"},
            {150, "5.0"},
            {153, "5.1"},
            {156, "5.2"},
            {180, "6.0"},
            {183, "6.1"},
            {186, "6.2"},
        },
    // Hardware encoders take separate AVOptions, not one params string.
    .customParamsAsOptions = true,
    .formats =
        {
            {
                .codecName = "VAAPI 8-bit 4:2:0 (FFmpeg)",
                .bitDepth = 8,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_NV12,
            },
            {
                .codecName = "VAAPI 10-bit 4:2:0 (FFmpeg)",
                .bitDepth = 10,
                .colorModel = clrNV12,
                .hSubsampling = 2,
                .vSubsampling = 2,
                .pixelFormat = AV_PIX_FMT_P010,
            },
        },
};

H265VaapiEncoder::H265VaapiEncoder(const int formatIndex) : FFmpegEncoder(encoderInfo, formatIndex) {}

StatusCode H265VaapiEncoder::RegisterCodecs(HostListRef* list) {
    InitializeVaapiPresets(encoderInfo);
    return FFmpegEncoder::RegisterCodecs(list, encoderInfo);
}

StatusCode H265VaapiEncoder::GetEncoderSettings(HostPropertyCollectionRef* values, HostListRef* settingsList) {
    return FFmpegEncoder::GetEncoderSettings(values, settingsList, encoderInfo);
}
