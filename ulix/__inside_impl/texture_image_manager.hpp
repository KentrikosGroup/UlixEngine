#pragma once
#include <ulix/types.hpp>
#include <ulix/pixmap.hpp>

namespace ulx::tim {
    struct tex_data final {
        u32 id;
        const pixmap* pm;
    };
    inline static vec<tex_data> textures;
}

namespace ulx {
    class image final {
        u32 idx, id;

        public: inline constexpr image(const pixmap& pm) noexcept {
            idx = tim::textures.size();
            id = 0;
            tim::textures.push_back({id, &pm});
        }

        public: inline constexpr ~image() noexcept {
            auto& last = tim::textures.back();
            tim::textures[idx] = last;
            tim::textures.pop_back();
            ++last.id;
        }
    };
}