#pragma once
#include <ulix/types.hpp>
#include <ulix/pixmap.hpp>
#include <ulix/point.hpp>

namespace ulx::ats {
    using uv = pack<point, size>;
    using idx = pack<u64, uv>;
    
    inline static constexpr auto push_pixmap(vec<pixmap>& pixmaps, u32& current, u32& current_x, u32& current_y, u32& max_height, pixmap& pm) noexcept -> idx {
        if (pm.w() > 256 || pm.h() > 256) {
            pixmaps.push_back(pm);
            return {pixmaps.size()-1, {{0, 0}, {1, 1}}};
        }
        
        pixmap& current_pixmap = pixmaps[current];
        
        u32 padded_w = pm.w() + 1;
        u32 padded_h = pm.h() + 1;
        
        if (current_x + padded_w > current_pixmap.w()) {
            current_y += max_height;
            current_x = 0;
            max_height = 0;
        } if (current_y + padded_h > current_pixmap.h()) {
            current_x = current_y = max_height = 0;
            pixmaps.push_back(pixmap(2048, 2048));
            current = pixmaps.size()-1;
            return push_pixmap(pixmaps, current, current_x, current_y, max_height, pm);
        }
        
        u32 x = current_x;
        u32 y = current_y;
        if (padded_h > max_height) max_height = padded_h;
        current_x += padded_w;
        
        for (u32 row = 0; row < pm.h(); ++row) {
            std::memcpy(
                &current_pixmap.pixels()[((y + row) * current_pixmap.w() + x) * 4],
                &pm.pixels()[row * pm.w() * 4],
                pm.w() * 4
            );
        }
        
        f32 w = f32(current_pixmap.w());
        f32 h = f32(current_pixmap.h());
        return {current, {
            {x / w, y / h},
            {pm.w() / w, pm.h() / h}
        }};
    }

    inline static constexpr auto push_staging_pixmap(vec<pixmap>& pixmaps, u32& current, u32& current_x, u32& current_y, u32& max_height, pixmap& pm) noexcept -> idx {
        if (current == 0) {
            pixmaps.push_back({ 4096, 4096 });
            current = pixmaps.size()-1;
        }

        if (pm.w() > 4096 || pm.h() > 4096) {
            pixmaps.push_back(pm);
            return {pixmaps.size()-1, {{0, 0}, {1, 1}}};
        }
        
        pixmap& current_pixmap = pixmaps[current];
        
        u32 padded_w = pm.w() + 1;
        u32 padded_h = pm.h() + 1;
        
        if (current_x + padded_w > current_pixmap.w()) {
            current_y += max_height;
            current_x = 0;
            max_height = 0;
        } if (current_y + padded_h > current_pixmap.h()) {
            current_x = current_y = max_height = 0;
            pixmaps.push_back(pixmap(2048, 2048));
            current = pixmaps.size()-1;
            return push_pixmap(pixmaps, current, current_x, current_y, max_height, pm);
        }
        
        u32 x = current_x;
        u32 y = current_y;
        if (padded_h > max_height) max_height = padded_h;
        current_x += padded_w;
        
        for (u32 row = 0; row < pm.h(); ++row) {
            std::memcpy(
                &current_pixmap.pixels()[((y + row) * current_pixmap.w() + x) * 4],
                &pm.pixels()[row * pm.w() * 4],
                pm.w() * 4
            );
        }
        
        f32 w = f32(current_pixmap.w());
        f32 h = f32(current_pixmap.h());
        return {current, {
            {x / w, y / h},
            {pm.w() / w, pm.h() / h}
        }};
    }
}