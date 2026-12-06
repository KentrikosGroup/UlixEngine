#pragma once
#include <ulix/font.hpp>
#include <ulix/__inside_impl/font_glyph_getter.hpp>

namespace ulx {
    class fontmetrics {
        f32 m_asc, m_desc, m_h;

        public: inline constexpr fontmetrics(f32 asc, f32 desc, f32 h) noexcept:
            m_asc(asc), m_desc(desc), m_h(h) {}

        public: inline constexpr auto asc() const noexcept -> f32 { return m_asc; }
        public: inline constexpr auto desc() const noexcept -> f32 { return m_desc; }
        public: inline constexpr auto h() const noexcept -> f32 { return m_h; }
    };

    inline static constexpr auto metricsof(const font& font) noexcept -> fontmetrics {
        auto metrics = fgg::compute_metrics(font);
        return fontmetrics(metrics.get<0>(), metrics.get<1>(), metrics.get<2>());
    }

    inline static constexpr auto widthof(const u8char& chr, const font& font) noexcept -> f32 {
        return wfn::logical(fgg::widthof(chr, font));
    }

    inline static constexpr auto widthofs(const str& txt, const font& font) noexcept -> f32 {
        f32 totalw = 0;
        for (u64 i = 0; i < txt.size();) {
            u32 cp = fgg::decode_utf8(txt, i);
            u8char glyph_str;

            if (cp < 0x80) {
                glyph_str += cp;
            } else if (cp < 0x800) {
                glyph_str += 0xC0 | (cp >> 6);
                glyph_str += 0x80 | (cp & 0x3F);
            } else {
                glyph_str += 0xE0 | (cp >> 12);
                glyph_str += 0x80 | ((cp >> 6) & 0x3F);
                glyph_str += 0x80 | (cp & 0x3F);
            }
            totalw += widthof(glyph_str, font);
        }
        return totalw;
    }
}
