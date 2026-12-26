#pragma once
#include <ulix/point.hpp>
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

    struct shape {
        hb_codepoint_t glyph = 0;
        hb_position_t  x_off = 0, 
                       y_off = 0, 
                       x_adv = 0;
    };

    inline static auto metricsof(const font& font) noexcept -> pack<f32, f32> {
        f32 size = font.get_size();
        FT_Face face = load_face(font.make(physical(size)));
        if (!face) return { size / 2.0f, size / 2.0f };
        f32 asc  = f32(face->size->metrics.ascender)   / 64.0f;
        f32 desc = f32(-face->size->metrics.descender) / 64.0f;
        return { asc, desc };
    }

    inline static constexpr auto next_idx(const ulx::str& text, ulx::u64& pos) noexcept -> ulx::u32 {
        u8 byte = u8(text[pos]);
        u32 cp;

        if (byte < 0x80) {
            cp = byte;
            pos += 1;
        } else if (byte < 0xE0) {
            cp = byte & 0x1F;
            cp = (cp << 6) | (text[pos + 1] & 0x3F);
            pos += 2;
        } else if (byte < 0xF0) {
            cp = byte & 0x0F;
            cp = (cp << 6) | (text[pos + 1] & 0x3F);
            cp = (cp << 6) | (text[pos + 2] & 0x3F);
            pos += 3;
        } else {
            cp = byte & 0x07;
            cp = (cp << 6) | (text[pos + 1] & 0x3F);
            cp = (cp << 6) | (text[pos + 2] & 0x3F);
            cp = (cp << 6) | (text[pos + 3] & 0x3F);
            pos += 4;
        }

        return cp;
    }

    struct shaped {
        u32 id    = 0;
        i32 x_adv = 0;
        i32 x_off = 0;
        i32 y_off = 0;
    };

    inline static auto dxof(u32 id, const font& font) noexcept -> f32 {
        ulx::font newft = font.make(physical(font.get_size()));
        face_entry& entry = load_entry(newft);
        if (!entry.ftface) return 0.0f;
    
        if (FT_Load_Glyph(entry.ftface, id, FT_LOAD_NO_BITMAP) != 0) return 0.0f;
    
        FT_GlyphSlot slot = entry.ftface->glyph;
        FT_Bitmap& bm = slot->bitmap;
    
        f32 advance  = slot->advance.x / 64.0f;
        f32 bmp_left = f32(slot->bitmap_left);
        u32 pix_w = bm.width / 3;
        u32 box_w = std::ceil(std::max(advance, bmp_left + f32(pix_w)));
    
        return logical(advance - f32(box_w));
    }
    
    inline static auto loads(const str& text, const font& font) noexcept -> dynarr<shaped> {
        dynarr<shaped> out;
        if (text.length() == 0) return out;
    
        ulx::font shaper = font.make(physical(font.get_size()));
        face_entry& entry = load_entry(shaper);
    
        if (!entry.hbface) {
            u64 pos = 0;
            while (pos < text.length()) {
                u32 cp = next_idx(text, pos);
                out.add(shaped(cp, 0, 0, 0));
            }
            return out;
        }
    
        hb_buffer_t* buf = hb_buffer_create();
        hb_buffer_add_utf8(buf, reinterpret_cast<const char*>(text.c_str()),
                           i32(text.length()), 0, -1);
        hb_buffer_guess_segment_properties(buf);
    
        hb_feature_t feats[] = {
            { HB_TAG('l','i','g','a'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','a','l','t'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('d','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('r','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','c','m','p'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('h','a','l','t'), 0, 0, HB_FEATURE_GLOBAL_END },
        };
        hb_shape(entry.hbface, buf, feats, sizeof(feats) / sizeof(feats[0]));
    
        u32 count = 0;
        auto* infos = hb_buffer_get_glyph_infos(buf, &count);
        auto* pos   = hb_buffer_get_glyph_positions(buf, &count);
    
        out.reserve(count);
        for (u32 i = 0; i < count; ++i)
            out.add(shaped(infos[i].codepoint, pos[i].x_advance, pos[i].x_offset, pos[i].y_offset));
    
        hb_buffer_destroy(buf);
        return out;
    }
    
    inline static auto pointof(const shaped& shaped, const font& font) noexcept -> point {
        f32 dx = dxof(shaped.id, font) + f32(shaped.x_off) / 64.0f;
        f32 dy = f32(shaped.y_off) / 64.0f;
        return { logical(dx), logical(dy) };
    }

    inline static auto widthof(const str& text, const font& font) noexcept -> f32 {
        if (text.length() == 0) return 0.0f;
    
        ulx::font shaper = font.make(physical(font.get_size()));
        face_entry& entry = load_entry(shaper);
        if (!entry.hbface) return 0.0f;
    
        hb_buffer_t* buf = hb_buffer_create();
        hb_buffer_add_utf8(buf, reinterpret_cast<const char*>(text.c_str()),
                           i32(text.length()), 0, -1);
        hb_buffer_guess_segment_properties(buf);
    
        hb_feature_t feats[] = {
            { HB_TAG('l','i','g','a'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','a','l','t'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('d','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('r','l','i','g'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('c','c','m','p'), 1, 0, HB_FEATURE_GLOBAL_END },
            { HB_TAG('h','a','l','t'), 0, 0, HB_FEATURE_GLOBAL_END },
        };
        hb_shape(entry.hbface, buf, feats, sizeof(feats) / sizeof(feats[0]));
    
        u32 count = 0;
        auto* pos = hb_buffer_get_glyph_positions(buf, &count);
    
        f32 total = 0.0f;
        for (u32 i = 0; i < count; ++i)
            total += f32(pos[i].x_advance) / 64.0f;
    
        hb_buffer_destroy(buf);
        return logical(total);
    }
    
    inline static auto shape(u32 id, const font& font) noexcept -> pack<dynarr<u8>, u32, u32> {
        ulx::font newft = font.make(physical(font.get_size()));
        face_entry& entry = load_entry(newft);
        if (!entry.ftface) return { {4}, 1, 1 };
    
        if (FT_Load_Glyph(entry.ftface, id, FT_LOAD_RENDER | FT_LOAD_TARGET_LCD | FT_LOAD_NO_BITMAP) != 0)
            return { {4}, 1, 1 };
    
        FT_GlyphSlot slot = entry.ftface->glyph;
        FT_Bitmap& bm = slot->bitmap;
    
        f32 asc  = entry.ftface->size->metrics.ascender  / 64.0f;
        f32 desc = -entry.ftface->size->metrics.descender / 64.0f;
        f32 box_h = asc + desc;
    
        f32 advance  = slot->advance.x / 64.0f;
        f32 bmp_left = f32(slot->bitmap_left);
        f32 glyph_y  = asc - slot->bitmap_top;
    
        u32 pix_w = bm.width / 3;
        u32 box_w = std::ceil(std::max(advance, bmp_left + f32(pix_w)));
        u32 box_hu = std::ceil(box_h);
    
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
}