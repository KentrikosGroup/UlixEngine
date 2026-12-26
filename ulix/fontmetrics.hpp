#pragma once
#include <ulix/font.hpp>
#include <ulix/__inside_impl/font_glyph_manage.hpp>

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
        return fontmetrics(physical(metrics.get<0>()), physical(metrics.get<1>()), physical(metrics.get<2>()));
    }
    
    inline static constexpr auto widthof(const str& txt, const font& font) noexcept -> f32 {
        f32 totalw = 0;
        for (u64 i = 0; i < txt.size();) {
            u64 start = i;
            fgg::decode_utf8(txt, i);
            u8char glyph_str = txt.substr(start, i - start).c_str();
            totalw += ulx::logical(fgg::widthof(glyph_str, font));
        }
        return totalw;
    }
}
