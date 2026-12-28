#include <cstdint>
#include <cstddef>
#include <array>

enum class UpscaleMode { UnsignedShift, LutSignedBias };

static consteval std::array<int16_t, 256> make_lut() {
    std::array<int16_t, 256> lut{};
    for (int i = 0; i < 256; ++i) {
        int centered = i - 128;
        lut[i] = static_cast<int16_t>(centered * 256);
    }
    return lut;
}

inline void upscale_u8_to_s16(const uint8_t* src, int16_t* dst, size_t samples, UpscaleMode mode) {
    static constexpr auto lut = make_lut();
    for (size_t i = 0; i < samples; ++i) {
        if (mode == UpscaleMode::LutSignedBias) {
            dst[i] = lut[src[i]];
        } else {
            dst[i] = static_cast<int16_t>((static_cast<int>(src[i]) - 128) << 8);
        }
    }
}
