#pragma once
#include <ulix/fontmetrics.hpp>
#include <ulix/element.hpp>
#include <ulix/__inside_impl/font_glyph_getter.hpp>

namespace ulx {
    class label final: public element {
        public: inline constexpr label() noexcept = default;
        public: inline constexpr label(strvw id, const str& txt, const font& font = {}, const color& color = {255, 255, 255}) noexcept {
            align(alignleft | aligntop);
            box(horbox).pad(0);
            auto metrics = metricsof(font);
            size(widthof(txt, font), metrics.h());

            for (u64 i = 0; i < txt.size();) {
                u64 start = i;
                fgg::decode_utf8(txt, i);
                u8char glyph_str = txt[start];
                for (u64 j = 0; j <= i - start; j++) {
                    glyph_str += txt[start + j + 1];
                }

                auto c = element(glyph_str.chars())
                    .tex(glyph_str, font)
                    .size(ulx::size::autos())
                    .border(0).corner(0).back(color::empty());
                c.data(color.to_vec4());
                child(c);
            }
        }
    };
}
