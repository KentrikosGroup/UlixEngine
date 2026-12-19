#pragma once
#include <ulix/types.hpp>
#include <ulix/font.hpp>
#include <ulix/pack.hpp>
#include <ulix/path.hpp>
#include <ulix/stackstr.hpp>
#include <ulix/dynarr.hpp>
#include <ulix/winfunc.hpp>
#include <ulix/guard.hpp>
#include <ulix/__inside_impl/log_utils.hpp>
#include <ulix/__required_libraries/freetype/freetype.hpp>
#include <ulix/__required_libraries/harfbuzz/hb.h>
#include <ulix/__required_libraries/harfbuzz/hb-ft.h>

namespace ulx::fgg {
    struct face_entry {
        bytes      data;
        FT_Face    ftface  = nullptr;
        hb_font_t* hbface  = nullptr;
        inline constexpr face_entry() noexcept = default;
    };

    inline static std::mutex cache_mutex;
    inline static hashmap<font, face_entry> font_cache;
    inline static FT_Library ft_library = nullptr;
    inline static auto init_freetype = []() noexcept -> std::nullptr_t {
        FT_Error ec = FT_Init_FreeType(&ft_library);
        FT_Library_SetLcdFilter(ft_library, FT_LCD_FILTER_LIGHT);
        log::uassert(ec == 0, "initialize freetype library failed, error code: {}", ec);
        return nullptr;
    }();

    inline static constexpr auto get_path(const font& font) noexcept -> path {
        path pat = font.get_path();
        if (!pat.exists()) pat = path("C:\\Windows\\Fonts\\").with(pat.str());
        if (!pat.exists()) pat = "C:\\Windows\\Fonts\\arial.ttf";
        return pat;
    }

    inline static auto load_entry(const font& font) noexcept -> face_entry& {
        static face_entry empty{};
        return ulx::guard(cache_mutex, [&]() noexcept -> face_entry& {
            auto it = font_cache.find(font);
            if (it != font_cache.end()) return it->second;

            auto fontpath = get_path(font);
            auto rrs = fontpath.read<bytes>();
            if (!rrs) return empty;
            auto raws = rrs.get<bytes>();

            FT_Face ftface = nullptr;
            if (FT_New_Memory_Face(ft_library, raws.data(), FT_Long(raws.len()), 0, &ftface) != 0)
                return empty;

            if (FT_Set_Char_Size(ftface, 0, FT_F26Dot6(font.get_size() * 64.0f), 0, 0) != 0) {
                FT_Done_Face(ftface);
                return empty;
            }

            hb_font_t* hbface = hb_ft_font_create_referenced(ftface);
            hb_ft_font_set_load_flags(hbface, FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP);
            hb_ft_font_set_funcs(hbface);

            face_entry entry;
            entry.data = std::move(raws);
            entry.ftface = ftface;
            entry.hbface = hbface;
            return font_cache.emplace(font, std::move(entry)).first->second;
        });
    }

    inline static auto load_face(const font& font) noexcept -> FT_Face {
        return load_entry(font).ftface;
    }

    inline static constexpr auto get_codepoint(const u8char& chr) noexcept -> u32 {
        u8 b = u8(chr[0]);
        if (b < 0x80)  return b;
        if (b < 0xE0)  return ((b & 0x1F) << 6) | (chr[1] & 0x3F);
        if (b < 0xF0)  return (((b & 0x0F) << 6) | (chr[1] & 0x3F)) << 6 | (chr[2] & 0x3F);
        return ((((b & 0x07) << 6) | (chr[1] & 0x3F)) << 6 | (chr[2] & 0x3F)) << 6 | (chr[3] & 0x3F);
    }

    struct shape {
        hb_codepoint_t glyph = 0;
        hb_position_t  x_off = 0, 
                       y_off = 0, 
                       x_adv = 0;
    };

    inline static auto shape_char(const u8char& chr, const font& font) noexcept -> shape {
        face_entry& entry = load_entry(font);
        if (!entry.hbface) return {};

        hb_buffer_t* buf = hb_buffer_create();
        hb_buffer_add_utf8(buf, reinterpret_cast<const char*>(chr.chars()), i32(chr.len()), 0, -1);
        hb_buffer_guess_segment_properties(buf);

        hb_feature_t feat { HB_TAG('h','a','l','t'), 1, 0, HB_FEATURE_GLOBAL_END };
        hb_shape(entry.hbface, buf, &feat, 1);

        u32 len = 0;
        auto* info = hb_buffer_get_glyph_infos(buf, &len);
        auto* pos  = hb_buffer_get_glyph_positions(buf, &len);
        
        if (len < 1) { hb_buffer_destroy(buf); return shape{0}; }
        shape shape {
            .glyph = info[0].codepoint,
            .x_off = pos[0].x_offset,
            .y_off = pos[0].y_offset,
            .x_adv = pos[0].x_advance
        }; hb_buffer_destroy(buf);
        return std::move(shape);
    }

    inline static auto layout_char(const u8char& chr, const font& font) noexcept -> pack<dynarr<u8>, u32, u32> {
        ulx::font newft = font.make(physical(font.get_size()));
        face_entry& entry = load_entry(newft);
        if (!entry.ftface) return { {4}, 1, 1 };

        shape shape = shape_char(chr, newft);
        if (FT_Load_Glyph(entry.ftface, shape.glyph, FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP) != 0)
            return { {4}, 1, 1 };

        FT_GlyphSlot slot = entry.ftface->glyph;
        FT_Bitmap& bm = slot->bitmap;

        f32 asc  = f32(entry.ftface->size->metrics.ascender)  / 64.0f;
        f32 desc = f32(-entry.ftface->size->metrics.descender) / 64.0f;
        f32 box_h = asc + desc;

        f32 x_off_px = f32(shape.x_off) / 64.0f;
        f32 advance  = f32(shape.x_adv) / 64.0f;
        f32 bmp_left = f32(slot->bitmap_left) + x_off_px;
        f32 glyph_y  = asc - f32(slot->bitmap_top);

        u32 pix_w = bm.width / 3;
        u32 box_w = u32(std::ceil(std::max(advance, bmp_left + f32(pix_w))));
        u32 box_hu = u32(std::ceil(box_h));

        dynarr<u8> pixels(u64(box_w) * box_hu * 4, 0);
        i32 bx0 = i32(std::floor(bmp_left));
        i32 by0 = i32(std::floor(glyph_y));

        for (u32 y = 0; y < bm.rows; y++) {
            i32 by = by0 + i32(y);
            if (by < 0 || by >= i32(box_hu)) continue;
            for (u32 x = 0; x < pix_w; x++) {
                i32 bx = bx0 + i32(x);
                if (bx < 0 || bx >= i32(box_w)) continue;
                u8 r = bm.buffer[y * bm.pitch + x * 3 + 0];
                u8 g = bm.buffer[y * bm.pitch + x * 3 + 1];
                u8 b = bm.buffer[y * bm.pitch + x * 3 + 2];
                u8 a = std::max({r, g, b});
                u64 idx = (u64(by) * box_w + bx) * 4;
                pixels[idx+0] = 255; pixels[idx+1] = 255; pixels[idx+2] = 255; pixels[idx+3] = a;
            }
        }
        return { std::move(pixels), box_w, box_hu };
    }

    inline static auto widthof(const u8char& chr, const font& font) noexcept -> f32 {
        f32 size = font.get_size();
        shape shape = shape_char(chr, font.make(physical(size)));
        return f32(shape.x_adv) / 64.0f;
    }

    inline static auto compute_metrics(const font& font) noexcept -> pack<f32, f32, f32> {
        f32 size = font.get_size();
        FT_Face face = load_face(font.make(physical(size)));
        if (!face) return { size/2.0f, size/2.0f, size };
        f32 asc  = f32(face->size->metrics.ascender)   / 128.0f;
        f32 desc = f32(-face->size->metrics.descender) / 128.0f;
        return { asc, desc, asc + desc };
    }

    inline static constexpr auto decode_utf8(const ulx::str& text, ulx::u64& pos) noexcept -> ulx::u32 {
        u8 byte = u8(text[pos]);
        u32 codepoint;

        if (byte < 0x80) {
            codepoint = byte;
            pos += 1;
        } else if (byte < 0xE0) {
            codepoint = byte & 0x1F;
            codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
            pos += 2;
        } else if (byte < 0xF0) {
            codepoint = byte & 0x0F;
            codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
            codepoint = (codepoint << 6) | (text[pos + 2] & 0x3F);
            pos += 3;
        } else {
            codepoint = byte & 0x07;
            codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
            codepoint = (codepoint << 6) | (text[pos + 2] & 0x3F);
            codepoint = (codepoint << 6) | (text[pos + 3] & 0x3F);
            pos += 4;
        }

        return codepoint;
    }
}
