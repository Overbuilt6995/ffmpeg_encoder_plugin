#pragma once
#include <map>
#include <string>
#include <vector>

#include "pixel_format_repacker.h"

namespace IOPlugin {

enum HardwareAcceleration { None, Vaapi, Nvenc, Vulkan };

struct VideoEncoderFormat {
    const char* codecName{};
    int bitDepth{8};
    uint32_t colorModel{};
    uint8_t hSubsampling{};
    uint8_t vSubsampling{};
    AVPixelFormat pixelFormat{};
    AVPixelFormat srcPixelFormat{AV_PIX_FMT_NONE};
    PixelFormatRepacker* pixelFormatRepacker{};
};

struct VideoEncoderInfo {
    uint8_t UUID[16]{};
    const char* codecGroup{};
    uint32_t fourCC{};
    const char* encoder{};
    HardwareAcceleration hwAcceleration{};
    int32_t qualityModes{};
    uint8_t qp[3]{};
    std::map<int, std::string> presets{};
    int defaultPreset{};
    std::map<int, std::string> tunes{};
    int defaultTune{-1};
    // Level/tier and GOP. The level unit is per-encoder: general_level_idc for
    // H.264/H.265 (150 = 5.0, 153 = 5.1), seq_level_idx for av1_vaapi (12 = 5.0)
    // and level_idc for av1_vulkan (50 = 5.0) — see av1_vulkan_encoder.cpp. 0
    // leaves the encoder default. libx265/libx264 ignore ctx->level and take
    // level-idc/profiles instead, so they set levelViaCustomParams.
    bool supportsLevel{};
    bool supportsTier{};
    bool levelViaCustomParams{};
    uint8_t defaultLevel{};
    std::map<int, std::string> levels{};
    // Either the name of a codec-level params string (x265-params) or, when
    // customParamsAsOptions is set, an empty string meaning "the box holds
    // key=value pairs, each applied with av_opt_set to the private context".
    const char* customParamsKey{};
    // Hardware encoders (VAAPI/Vulkan/NVENC) expose no combined params string —
    // every option is its own AVOption on priv_data — so the free-text box is
    // parsed as comma-separated key=value pairs instead.
    bool customParamsAsOptions{};
    std::vector<VideoEncoderFormat> formats{};
    bool isVaapiRadeonSi{};
};

struct AudioEncoderFormat {
    const char* codecName{};
    int bitDepth{16};
};

struct AudioEncoderInfo {
    uint8_t UUID[16]{};
    uint32_t fourCC{};
    const char* encoder{};
    // Ceiling of the Bit Rate slider. Default is for a future encoder; AAC
    // overrides it to 245 because FFmpeg's native AAC clamps stereo 48 kHz to
    // roughly that whatever you ask for, so a higher slider would be a lie.
    int maxBitRateKbps{320};
    std::vector<AudioEncoderFormat> formats{};
};

}
