#pragma once
#include <ulix/box.hpp>
#include <ulix/align.hpp>
#include <ulix/element.hpp>

namespace ulx {
    class layout final: public element {
        public: inline constexpr layout(strvw id, ulx::box box, u8 align = alignleft | aligntop) noexcept {
            this->id(id).size(ulx::size::fulls()).box(box).align(align);
        }
    };
}
