#pragma once
#include <ulix/types.hpp>
#include <ulix/pixmap.hpp>

namespace ulx::tim {
    struct tex_data final {
        u32 id;
        const pixmap* pm;

        u32 gen;
    };
    inline static vec<tex_data> textures;
    inline static u32 id_idx = 0;
}

namespace ulx {
    class image final {
        u32 id, idx, gen;

        public: inline constexpr image(const pixmap& pm) noexcept {
            id = tim::id_idx++;
            idx = tim::textures.size();
            gen = 0;
            tim::textures.push_back({ id, &pm, gen });
        }

        public: inline constexpr ~image() noexcept {
            auto& last = tim::textures.back();
            tim::textures[idx] = last;
            tim::textures.pop_back();
            ++last.gen;
        }
    };
}