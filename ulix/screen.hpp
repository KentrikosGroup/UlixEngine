#pragma once
#include <ulix/size.hpp>
#include <ulix/winfunc.hpp>
#include <ulix/types.hpp>

namespace ulx::screen {
    inline static constexpr auto size() noexcept -> ulx::size { 
        return { wfn::logical(wfn::screen_physical_width()), 
                 wfn::logical(wfn::screen_physical_height()) }; 
    }
    inline static constexpr auto w() noexcept -> ulx::f32 { return size().w(); }
    inline static constexpr auto h() noexcept -> ulx::f32 { return size().h(); }
    inline static constexpr auto dpi() noexcept -> ulx::u32 { return wfn::system_dpi; }
}
