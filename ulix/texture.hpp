#pragma once
#include <ulix/element.hpp>
#include <ulix/__inside_impl/font_glyph_getter.hpp>
#include <utility>

namespace ulx {
    class texture final: public element {
        public: inline constexpr texture() = default;
        public: template<typename t_bitmappath>
            requires expect<t_bitmappath, path>
        inline constexpr texture(strvw id, t_bitmappath&& bitmap, bool staging = false, f32 sigma = 1.0f, u32 radius = 0, u32 taps = 1) noexcept {
            this->id(id).texture(std::forward<t_bitmappath>(bitmap), staging, sigma, radius, taps).size(ulx::size::autos());
        }

        public: template<typename t_svgpath, typename t_size>
            requires expect<t_svgpath, path> && expect<t_size, ulx::size>
        inline constexpr texture(strvw id, t_svgpath&& svg, t_size&& size, bool staging = false) noexcept {
            this->id(id).texture(std::forward<t_svgpath>(svg), std::forward<t_size>(size), staging);
        }
    };
}
