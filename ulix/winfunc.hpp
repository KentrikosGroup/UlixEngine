#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <ulix/types.hpp>
#include <ulix/size.hpp>
#include <ulix/__inside_impl/log_utils.hpp>

namespace ulx::wfn {
    inline static auto init_dpiaware = []() constexpr noexcept -> std::nullptr_t {
        log::uassert_we(SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2) == true, 
            "failed to set DPI awareness");
        return nullptr;
    }();
    
    inline static UINT system_dpi = GetDpiForSystem();
    inline static const HINSTANCE hinstance = GetModuleHandleW(nullptr);
    inline static constexpr f32 base_dpi = 96.0f;
    inline static const f32 dpi_scale = system_dpi / base_dpi;
    inline static const f32 inv_dpi_scale = base_dpi / system_dpi;
    
    inline static constexpr auto logical(f32 physical_pixels) noexcept -> f32 { return physical_pixels * inv_dpi_scale; }
    inline static constexpr auto physical(f32 logical_pixels) noexcept -> f32 { return logical_pixels * dpi_scale; }
    inline static constexpr auto logical(const size& sz) noexcept -> size { return sz * inv_dpi_scale; }
    inline static constexpr auto physical(const size& sz) noexcept -> size { return sz * dpi_scale; }
}
