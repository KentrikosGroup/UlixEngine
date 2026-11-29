#pragma once
#include <cmath>

namespace ulx {
    inline static constexpr float in2(float t) noexcept {
        return t * t;
    }

    inline static constexpr float in3(float t) noexcept {
        return t * t * t;
    }

    inline static constexpr float in4(float t) noexcept {
        return t * t * t * t;
    }

    inline static constexpr float out2(float t) noexcept {
        return 1 - (1 - t) * (1 - t);
    }

    inline static constexpr float out3(float t) noexcept {
        return 1 - (1 - t) * (1 - t) * (1 - t);
    }

    inline static constexpr float out4(float t) noexcept {
        return 1 - (1 - t) * (1 - t) * (1 - t) * (1 - t);
    }

    inline static constexpr float inout2(float t) noexcept {
        return t < 0.5 ? 2 * t * t : 1 - (-2 * t + 2) * (-2 * t + 2) / 2;
    }

    inline static constexpr float inout3(float t) noexcept {
        return t < 0.5 ? 4 * t * t * t : 1 - (-2 * t + 2) * (-2 * t + 2) * (-2 * t + 2) / 2;
    }

    inline static constexpr float inout4(float t) noexcept {
        return t < 0.5 ? 8 * t * t * t * t : 1 - (-2 * t + 2) * (-2 * t + 2) * (-2 * t + 2) * (-2 * t + 2) / 2;
    }

    inline static constexpr float outin2(float t) noexcept {
        return t < 0.5 ? 0.5f * (1 - (1 - 2 * t) * (1 - 2 * t)) : 0.5f * (2 * t - 1) * (2 * t - 1) + 0.5f;
    }

    inline static constexpr float outin3(float t) noexcept {
        return t < 0.5 ? 0.5f * (1 - (1 - 2 * t) * (1 - 2 * t) * (1 - 2 * t)) : 0.5f * (2 * t - 1) * (2 * t - 1) * (2 * t - 1) + 0.5f;
    }

    inline static constexpr float outin4(float t) noexcept {
        return t < 0.5 ? 0.5f * (1 - (1 - 2 * t) * (1 - 2 * t) * (1 - 2 * t) * (1 - 2 * t)) : 0.5f * (2 * t - 1) * (2 * t - 1) * (2 * t - 1) * (2 * t - 1) + 0.5f;
    }
}