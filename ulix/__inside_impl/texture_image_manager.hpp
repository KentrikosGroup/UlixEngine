#pragma once
#include <ulix/autohasher.hpp>
#include <ulix/types.hpp>
#include <ulix/pixmap.hpp>

namespace ulx::tim {
    inline static std::atomic<u64> id_idx = 0;
    inline static vec<u64> pending_ids;
    inline static vec<u64> free_texture_slots;
    inline static void reserve_pending() { pending_ids.reserve(256); }
}
