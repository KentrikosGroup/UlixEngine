#pragma once
#include <ulix/types.hpp>

namespace ulx::vm {
    struct vec2 {
        float x, y;
    };

    struct vec3 {
        float x, y, z;
    };

    struct vec4 {
        float x, y, z, w;
    };
    
    struct mat4 {
        arr<float, 16> data;
    
        inline constexpr auto operator[](size_t i) noexcept -> float& { return data[i]; }
        inline constexpr auto operator[](size_t i) const noexcept -> const float& { return data[i]; }
    };

    inline static constexpr mat4 ortho(float left, float right, float bottom, float top, float zNear, float zFar) {
        mat4 mat{};
        
        mat[0] = 2.0f / (right - left);
        mat[5] = 2.0f / (top - bottom);
        mat[10] = -2.0f / (zFar - zNear);
        mat[12] = -(right + left) / (right - left);
        mat[13] = -(top + bottom) / (top - bottom);
        mat[14] = -(zFar + zNear) / (zFar - zNear);
        mat[15] = 1.0f;
    
        return mat;
    }
}