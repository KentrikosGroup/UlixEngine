#pragma once
#include <ulix/element.hpp>
#include <ulix/__inside_impl/font_glyph_getter.hpp>
#include <utility>

namespace ulx {
    class texture final: public element {
        public: inline constexpr texture() = default;
        public: inline constexpr texture(strvw id, const image& img, f32 sigma = 1.0f, u32 radius = 0, u32 taps = 1) noexcept {
            this->id(id).tex(img, sigma, radius, taps).size(ulx::size::autos());
        }

        public: template<typename t_svg>
            requires expect<t_svg, svg>
        inline constexpr texture(strvw id, t_svg&& svg) noexcept {
            this->id(id).tex(std::forward<t_svg>(svg)).size(ulx::size::autos());
        }
    };
}
