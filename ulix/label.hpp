#pragma once
#include <ulix/font.hpp>
#include <ulix/element.hpp>
#include <ulix/__inside_impl/font_glyph_manage.hpp>

namespace ulx {
    class label final: public element {
        public: inline constexpr label() noexcept = default;
        public: inline constexpr label(strvw id, const str& txt, const font& font = {}, const color& color = {255, 255, 255}) noexcept {
            align(alignleft | aligntop);
            box(horbox).pad(0);
            auto metrics = fgg::metricsof(font);
            size(fgg::widthof(txt, font), metrics.get<0>() + metrics.get<1>());

            for (fgg::shaped shaped : fgg::loads(txt, font)) {
                child(element("char")
                    .pos(fgg::pointof(shaped, font))
                    .tex(shaped.id, font)
                    .size(size::autos())
                    .border(0).corner(0)
                    .back(color::empty())
                    .data(color.to_vec4())
                );
            }
        }
    };
}
