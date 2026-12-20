#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <ulix/path.hpp>
#include <ulix/requires.hpp>
#include <ulix/font.hpp>
#include <ulix/size.hpp>
#include <ulix/stackstr.hpp>
#include <ulix/types.hpp>
#include <ulix/svg.hpp>
#include <ulix/__inside_impl/font_glyph_getter.hpp>
#include <ulix/__inside_impl/pixmap_decodes.hpp>
#include <ulix/__inside_impl/svg_decodes.hpp>
#include <ulix/__required_libraries/fpng/fpng.hpp>


namespace ulx {
    class pixmap final {
        u32 m_width, m_height;
        u64 m_size;
        dynarr<u8> m_pixels;

        public: inline constexpr pixmap(dynarr<u8> pixels, u32 width, u32 height) noexcept: m_pixels(pixels), m_width(width), m_height(height), m_size(pixels.len()) {}
        public: inline constexpr pixmap(u32 width, u32 height) noexcept: m_pixels(width * height * 4, 0), m_width(width), m_height(height), m_size(width * height * 4) {}

        public: inline explicit constexpr pixmap(const path& bitmap) noexcept {
            auto decoded = pds::decode(bitmap);
            m_pixels = decoded.get<0>();
            m_width = decoded.get<1>();
            m_height = decoded.get<2>();
            m_size = m_pixels.len();
        }

        public: inline explicit constexpr pixmap(const svg& svg) noexcept {
            auto generated = sds::generate(svg.get_path(), svg.get_size().w(), svg.get_size().h());
            m_pixels = generated.get<0>();
            m_width = generated.get<1>();
            m_height = generated.get<2>();
            m_size = m_pixels.len();
        }

        public: inline explicit constexpr pixmap(const u8char& c, const font& font = {}) noexcept {
            auto layouted = fgg::layout_char(c, font);
            m_pixels = layouted.get<0>();
            m_width = layouted.get<1>();
            m_height = layouted.get<2>();
            m_size = m_pixels.len();
        }

        public: inline constexpr auto size() const noexcept -> size { return { f32(m_width), f32(m_height) }; }
        public: inline constexpr auto w() const noexcept -> u32 { return m_width; }
        public: inline constexpr auto h() const noexcept -> u32 { return m_height; }
        public: inline constexpr auto pixel_size() const noexcept -> u64 { return m_size; }
        public: inline constexpr auto pixels() noexcept -> dynarr<ulx::u8>& { return m_pixels; }

        public: inline constexpr auto savepng(const path& p) const noexcept -> bool {
            std::vector<u8> out;
            bool suc = fpng::fpng_encode_image_to_memory(m_pixels.data(), m_width, m_height, 4, out);
            p.write(out);

            return suc;
        }
    };
}
