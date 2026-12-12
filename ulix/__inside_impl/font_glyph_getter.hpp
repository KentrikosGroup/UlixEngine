// #pragma once
// #include <ulix/types.hpp>
// #include <ulix/font.hpp>
// #include <ulix/pack.hpp>
// #include <ulix/path.hpp>
// #include <ulix/stablestr.hpp>
// #include <ulix/winfunc.hpp>
// #include <ulix/guard.hpp>
// #include <ulix/__inside_impl/log_utils.hpp>
// #include <ulix/__required_libraries/freetype/freetype.hpp>

// namespace ulx::fgg {
//     inline static constexpr auto is_fullwidth_punct(u32 cp) noexcept -> bool {
//         return (cp >= 0x3001 && cp <= 0x3002) ||                                                  // 、。
//                (cp >= 0x3008 && cp <= 0x3011 && cp % 2) ||                                        // 》」』】
//                (cp == 0xFF01 || cp == 0xFF09 || cp == 0xFF0C || cp == 0xFF0E) ||                  // ！），．
//                (cp == 0xFF1A || cp == 0xFF1B || cp == 0xFF0F) ||                                  // ：；？
//                (cp == 0xFF3D) ||                                                                  // ］
//                cp == 0x3000;                                                                      // fullwidth space
//     }

//     inline static std::mutex cache_mutex;
//     inline static hashmap<pathstr, pack<bytes, FT_Face>> font_cache;
//     inline static FT_Library ft_library = nullptr;
//     inline static auto init_freetype = []() constexpr noexcept -> std::nullptr_t {
//         FT_Error error_code = FT_Init_FreeType(&ft_library);

//         FT_Library_SetLcdFilter(ft_library, FT_LCD_FILTER_LIGHT);
//         log::uassert(error_code == 0, "initialize freetype library failed, error code: {}", error_code);
//         return nullptr;
//     }();

//     inline static constexpr auto get_path(const font& font) noexcept -> path {
//         path fontpath = font.get_path();
//         if (!fontpath.exists())
//             fontpath = path("C:\\Windows\\Fonts\\").with(fontpath.str());

//         if (!fontpath.exists()) fontpath = "C:\\Windows\\Fonts\\arial.ttf";
//         return fontpath;
//     }

//     inline static constexpr auto load_face(const font& font) noexcept -> FT_Face {
//         path fontpath = get_path(font);

//         FT_Face cached_face = nullptr;
//         bool found = false;
//         ulx::guard(cache_mutex, [&]() constexpr noexcept {
//             auto it = font_cache.find(fontpath.str());
//             if (it != font_cache.end()) {
//                 cached_face = it->second.get<1>();
//                 found = true;
//             }
//         });
//         if (found) return cached_face;

//         bytes bytes = fontpath.read_bytes();
//         if (bytes.empty()) return nullptr;

//         FT_Face face = nullptr;
//         int face_index = 0;
//         if (bytes.size() > 4 && bytes[0] == 't' &&
//             bytes[1] == 't' && bytes[2] == 'c' &&
//             bytes[3] == 'f') face_index = 0;

//         FT_Error error_code = FT_New_Memory_Face(ft_library, bytes.data(), static_cast<FT_Long>(bytes.size()), face_index, &face);
//         if (error_code != 0)
//             return nullptr;

//         error_code = FT_Set_Char_Size(face, 0, font.get_size() * 64.0f, 0, 0);
//         if (error_code != 0)
//             return nullptr;

//         return ulx::guard(cache_mutex, [&]() {
//             return font_cache.emplace(fontpath.str(), pack{ std::move(bytes), face }).first->second.get<1>();
//         });
//     }

//     inline static constexpr auto decode_utf8(const ulx::str& text, ulx::u64& pos) noexcept -> ulx::u32 {
//         u8 byte = u8(text[pos]);
//         u32 codepoint;

//         if (byte < 0x80) {
//             codepoint = byte;
//             pos += 1;
//         } else if (byte < 0xE0) {
//             codepoint = byte & 0x1F;
//             codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
//             pos += 2;
//         } else if (byte < 0xF0) {
//             codepoint = byte & 0x0F;
//             codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
//             codepoint = (codepoint << 6) | (text[pos + 2] & 0x3F);
//             pos += 3;
//         } else {
//             codepoint = byte & 0x07;
//             codepoint = (codepoint << 6) | (text[pos + 1] & 0x3F);
//             codepoint = (codepoint << 6) | (text[pos + 2] & 0x3F);
//             codepoint = (codepoint << 6) | (text[pos + 3] & 0x3F);
//             pos += 4;
//         }

//         return codepoint;
//     }

//     inline static constexpr auto get_codepoint(const u8char& chr) noexcept -> u32 {
//         u8 byte = u8(chr[0]);

//         u32 codepoint;
//         if (byte < 0x80) {
//             codepoint = byte;
//         } else if (byte < 0xE0) {
//             codepoint = byte & 0x1F;
//             codepoint = (codepoint << 6) | (chr[1] & 0x3F);
//         } else if (byte < 0xF0) {
//             codepoint = byte & 0x0F;
//             codepoint = (codepoint << 6) | (chr[1] & 0x3F);
//             codepoint = (codepoint << 6) | (chr[2] & 0x3F);
//         } else {
//             codepoint = byte & 0x07;
//             codepoint = (codepoint << 6) | (chr[1] & 0x3F);
//             codepoint = (codepoint << 6) | (chr[2] & 0x3F);
//             codepoint = (codepoint << 6) | (chr[3] & 0x3F);
//         }

//         return codepoint;
//     }

//     inline static constexpr auto layout_char(const u8char& chr, const font& font) noexcept -> pack<vec<u8>, u32, u32> {
//         FT_Face face = load_face(font);
//         if (!face) return { {4}, 1, 1 };

//         u32 codepoint = get_codepoint(chr);
//         FT_UInt glyph_index = FT_Get_Char_Index(face, codepoint);
//         if (glyph_index == 0) glyph_index = FT_Get_Char_Index(face, 0x25AF);

//         FT_Int32 load_flags = FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP;

//         FT_Error error_code = FT_Load_Glyph(face, glyph_index, load_flags);
//         if (error_code != 0) return { {4}, 1, 1 };

//         FT_GlyphSlot slot = face->glyph;
//         FT_Bitmap& bitmap = slot->bitmap;

//         f32 ascender_px = static_cast<f32>((face->size->metrics.ascender) / 64.0f);
//         f32 descender_px = static_cast<f32>((-face->size->metrics.descender) / 64.0f);
//         f32 box_height = ascender_px + descender_px;

//         f32 bitmap_top = slot->bitmap_top;
//         f32 bitmap_left = slot->bitmap_left;
//         f32 glyph_y_in_box = ascender_px - bitmap_top;

//         bool is_fullwidth = is_fullwidth_punct(codepoint);
//         f32 advance = slot->metrics.horiAdvance / 64.0f;
//         if (is_fullwidth) advance = advance * 2.0f / 3.0f;

//         u32 pixel_width = bitmap.width / 3;
//         u32 box_width = std::ceil(std::max(advance, bitmap_left + (f32)pixel_width));
//         u32 box_height_u = std::ceil(box_height);

//         vec<u8> pixels(box_width * box_height_u * 4, 0);
//         u32 base_x = std::floor(bitmap_left);
//         u32 base_y = std::floor(glyph_y_in_box);

//         for (u32 y = 0; y < bitmap.rows; y++) {
//             u32 by = base_y + y;
//             if (by < 0 || by >= box_height_u) continue;
//             for (u32 x = 0; x < pixel_width; x++) {
//                 u32 bx = base_x + x;
//                 if (bx < 0 || bx >= box_width) continue;

//                 u8 r = bitmap.buffer[y * bitmap.pitch + x * 3 + 0];
//                 u8 g = bitmap.buffer[y * bitmap.pitch + x * 3 + 1];
//                 u8 b = bitmap.buffer[y * bitmap.pitch + x * 3 + 2];
//                 u8 a = std::max({r, g, b});

//                 u64 idx = (by * box_width + bx) * 4;
//                 pixels[idx + 0] = 255;
//                 pixels[idx + 1] = 255;
//                 pixels[idx + 2] = 255;
//                 pixels[idx + 3] = a;
//             }
//         }

//         return { std::move(pixels), box_width, box_height_u };
//     }

//     inline static constexpr auto widthof(const u8char& chr, const font& font) noexcept -> f32 {
//         f32 size = font.get_size();
//         FT_Face face = load_face(font.make(wfn::physical(size)));
//         if (!face) return 0;

//         u32 codepoint = get_codepoint(chr);
//         FT_UInt glyph_index = FT_Get_Char_Index(face, codepoint);
//         if (glyph_index == 0) glyph_index = FT_Get_Char_Index(face, 0x25AF);

//         FT_Error error_code = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
//         if (error_code != 0) return 0;

//         f32 advance = face->glyph->metrics.horiAdvance / 64.0f;
//         if (is_fullwidth_punct(codepoint)) advance = advance * 2.0f / 3.0f;

//         return advance;
//     }

//     inline static constexpr auto compute_metrics(const font& font) noexcept -> pack<f32, f32, f32> {
//         f32 size = font.get_size();
//         FT_Face face = load_face(font.make(wfn::physical(size)));
//         if (!face) return {size / 2.0f, size / 2.0f, size};

//         f32 asc  = (face->size->metrics.ascender) / 128.0f;
//         f32 desc = (-face->size->metrics.descender) / 128.0f;
//         f32 h  = asc + desc;
//         return {asc, desc, h};
//     }
// }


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

            path fontpath = get_path(font);
            bytes raw = fontpath.read_bytes();
            if (raw.empty()) return empty;

            FT_Face ftface = nullptr;
            if (FT_New_Memory_Face(ft_library, raw.data(), FT_Long(raw.size()), 0, &ftface) != 0)
                return empty;

            if (FT_Set_Char_Size(ftface, 0, FT_F26Dot6(font.get_size() * 64.0f), 0, 0) != 0) {
                FT_Done_Face(ftface);
                return empty;
            }

            hb_font_t* hbface = hb_ft_font_create_referenced(ftface);
            hb_ft_font_set_load_flags(hbface, FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP);
            hb_ft_font_set_funcs(hbface);

            face_entry entry;
            entry.data = std::move(raw);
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

    inline static auto shape_one(const u8char& chr, const font& font) noexcept -> shape {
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
        if (info[0].codepoint == 0) {
            shape shape {
                .glyph = FT_Get_Char_Index(entry.ftface, 0x25AF),
                .x_off = pos[0].x_offset,
                .y_off = pos[0].y_offset,
                .x_adv = hb_position_t(font.get_size() * 48)
            }; hb_buffer_destroy(buf);
            return std::move(shape);
        }

        shape shape {
            .glyph = info[0].codepoint,
            .x_off = pos[0].x_offset,
            .y_off = pos[0].y_offset,
            .x_adv = pos[0].x_advance
        }; hb_buffer_destroy(buf);
        return std::move(shape);
    }

    inline static auto layout_char(const u8char& chr, const font& font) noexcept -> pack<vec<u8>, u32, u32> {
        face_entry& entry = load_entry(font);
        if (!entry.ftface) return { {4}, 1, 1 };

        shape shape = shape_one(chr, font);
        if (shape.glyph == 0) return { {4}, 1, 1 };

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

        vec<u8> pixels(size_t(box_w) * box_hu * 4, 0);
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
        shape s = shape_one(chr, font.make(wfn::physical(size)));
        return (s.glyph != 0)? f32(s.x_adv) / 64.0f : 0.0f;
    }

    inline static auto compute_metrics(const font& font) noexcept -> pack<f32, f32, f32> {
        f32 size = font.get_size();
        FT_Face face = load_face(font.make(wfn::physical(size)));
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
