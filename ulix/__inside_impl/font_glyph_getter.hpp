#pragma once
#include <ulix/types.hpp>
#include <ulix/font.hpp>
#include <ulix/pack.hpp>
#include <ulix/path.hpp>
#include <ulix/stablestr.hpp>
#include <ulix/winfunc.hpp>
#include <ulix/guard.hpp>
#include <ulix/__inside_impl/log_utils.hpp>
#include <ulix/__required_libraries/freetype/freetype.hpp>

namespace ulx::fgg {
    inline static constexpr auto is_fullwidth_punct(u32 cp) noexcept -> bool {
        return (cp >= 0x3001 && cp <= 0x3002) ||                                                  // 、。
               (cp >= 0x3008 && cp <= 0x3011 && cp % 2) ||                                        // 》」』】
               (cp == 0xFF01 || cp == 0xFF09 || cp == 0xFF0C || cp == 0xFF0E) ||                  // ！），．
               (cp == 0xFF1A || cp == 0xFF1B || cp == 0xFF0F) ||                                  // ：；？
               (cp == 0xFF3D) ||                                                                  // ］
               cp == 0x3000;                                                                      // fullwidth space
    }

    inline static std::mutex cache_mutex;
    inline static hashmap<pathstr, pack<bytes, FT_Face>> font_cache;
    inline static FT_Library ft_library = nullptr;
    inline static auto init_freetype = []() constexpr noexcept -> std::nullptr_t {
        FT_Error error_code = FT_Init_FreeType(&ft_library);

        FT_Library_SetLcdFilter(ft_library, FT_LCD_FILTER_LIGHT);
        log::uassert(error_code == 0, "initialize freetype library failed, error code: {}", error_code);
        return nullptr;
    }();

    inline static constexpr auto get_path(const font& font) noexcept -> path {
        path fontpath = font.get_path();
        if (!fontpath.exists())
            fontpath = path("C:\\Windows\\Fonts\\").with(fontpath.str());

        if (!fontpath.exists()) fontpath = "C:\\Windows\\Fonts\\arial.ttf";
        return fontpath;
    }

    inline static constexpr auto load_face(const font& font) noexcept -> FT_Face {
        path fontpath = get_path(font);

        FT_Face cached_face = nullptr;
        bool found = false;
        ulx::guard(cache_mutex, [&]() constexpr noexcept {
            auto it = font_cache.find(fontpath.str());
            if (it != font_cache.end()) {
                cached_face = it->second.get<1>();
                found = true;
            }
        });
        if (found) return cached_face;

        bytes bytes = fontpath.read_bytes();
        if (bytes.empty()) return nullptr;

        FT_Face face = nullptr;
        int face_index = 0;
        if (bytes.size() > 4 && bytes[0] == 't' &&
            bytes[1] == 't' && bytes[2] == 'c' &&
            bytes[3] == 'f') face_index = 0;

        FT_Error error_code = FT_New_Memory_Face(ft_library, bytes.data(), static_cast<FT_Long>(bytes.size()), face_index, &face);
        if (error_code != 0)
            return nullptr;

        error_code = FT_Set_Char_Size(face, 0, font.get_size() * 64.0f, 0, 0);
        if (error_code != 0)
            return nullptr;

        return ulx::guard(cache_mutex, [&]() {
            return font_cache.emplace(fontpath.str(), pack{ std::move(bytes), face }).first->second.get<1>();
        });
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

    inline static constexpr auto get_codepoint(const u8char& chr) noexcept -> u32 {
        u8 byte = u8(chr[0]);

        u32 codepoint;
        if (byte < 0x80) {
            codepoint = byte;
        } else if (byte < 0xE0) {
            codepoint = byte & 0x1F;
            codepoint = (codepoint << 6) | (chr[1] & 0x3F);
        } else if (byte < 0xF0) {
            codepoint = byte & 0x0F;
            codepoint = (codepoint << 6) | (chr[1] & 0x3F);
            codepoint = (codepoint << 6) | (chr[2] & 0x3F);
        } else {
            codepoint = byte & 0x07;
            codepoint = (codepoint << 6) | (chr[1] & 0x3F);
            codepoint = (codepoint << 6) | (chr[2] & 0x3F);
            codepoint = (codepoint << 6) | (chr[3] & 0x3F);
        }

        return codepoint;
    }

    inline static constexpr auto layout_char(const u8char& chr, const font& font) noexcept -> pack<vec<u8>, u32, u32> {
        FT_Face face = load_face(font);
        if (!face) return { {4}, 1, 1 };

        u32 codepoint = get_codepoint(chr);
        FT_UInt glyph_index = FT_Get_Char_Index(face, codepoint);
        if (glyph_index == 0) glyph_index = FT_Get_Char_Index(face, 0x25AF);

        FT_Int32 load_flags = FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP;

        FT_Error error_code = FT_Load_Glyph(face, glyph_index, load_flags);
        if (error_code != 0) return { {4}, 1, 1 };

        FT_GlyphSlot slot = face->glyph;
        FT_Bitmap& bitmap = slot->bitmap;

        f32 ascender_px = static_cast<f32>((face->size->metrics.ascender) / 64.0f);
        f32 descender_px = static_cast<f32>((-face->size->metrics.descender) / 64.0f);
        f32 box_height = ascender_px + descender_px;

        f32 bitmap_top = slot->bitmap_top;
        f32 bitmap_left = slot->bitmap_left;
        f32 glyph_y_in_box = ascender_px - bitmap_top;

        bool is_fullwidth = is_fullwidth_punct(codepoint);
        f32 advance = slot->metrics.horiAdvance / 64.0f;
        if (is_fullwidth) advance = advance * 2.0f / 3.0f;

        u32 pixel_width = bitmap.width / 3;
        u32 box_width = std::ceil(std::max(advance, bitmap_left + (f32)pixel_width));
        u32 box_height_u = std::ceil(box_height);

        vec<u8> pixels(box_width * box_height_u * 4, 0);
        u32 base_x = std::floor(bitmap_left);
        u32 base_y = std::floor(glyph_y_in_box);

        for (u32 y = 0; y < bitmap.rows; y++) {
            u32 by = base_y + y;
            if (by < 0 || by >= box_height_u) continue;
            for (u32 x = 0; x < pixel_width; x++) {
                u32 bx = base_x + x;
                if (bx < 0 || bx >= box_width) continue;

                u8 r = bitmap.buffer[y * bitmap.pitch + x * 3 + 0];
                u8 g = bitmap.buffer[y * bitmap.pitch + x * 3 + 1];
                u8 b = bitmap.buffer[y * bitmap.pitch + x * 3 + 2];
                u8 a = std::max({r, g, b});

                u64 idx = (by * box_width + bx) * 4;
                pixels[idx + 0] = 255;
                pixels[idx + 1] = 255;
                pixels[idx + 2] = 255;
                pixels[idx + 3] = a;
            }
        }

        return { std::move(pixels), box_width, box_height_u };
    }

    inline static constexpr auto widthof(const u8char& chr, const font& font) noexcept -> f32 {
        f32 size = font.get_size();
        FT_Face face = load_face(font.make(wfn::physical(size)));
        if (!face) return 0;
    
        u32 codepoint = get_codepoint(chr);
        FT_UInt glyph_index = FT_Get_Char_Index(face, codepoint);
        if (glyph_index == 0) glyph_index = FT_Get_Char_Index(face, 0x25AF);
    
        FT_Error error_code = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
        if (error_code != 0) return 0;
    
        f32 advance = face->glyph->metrics.horiAdvance / 64.0f;
        if (is_fullwidth_punct(codepoint)) advance = advance * 2.0f / 3.0f;
    
        return advance;
    }

    inline static constexpr auto compute_metrics(const font& font) noexcept -> pack<f32, f32, f32> {
        f32 size = font.get_size();
        FT_Face face = load_face(font.make(wfn::physical(size)));
        if (!face) return {size / 2.0f, size / 2.0f, size};

        f32 asc  = (face->size->metrics.ascender) / 128.0f;
        f32 desc = (-face->size->metrics.descender) / 128.0f;
        f32 h  = asc + desc;
        return {asc, desc, h};
    }
}
