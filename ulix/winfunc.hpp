#pragma once
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <ulix/types.hpp>
#include <ulix/__inside_impl/log_utils.hpp>

namespace ulx::wfn {
    inline UINT screen_physical_width() {
        DISPLAY_DEVICEW display_device = { sizeof(display_device) };
        EnumDisplayDevicesW(nullptr, 0, &display_device, 0);

        DEVMODEW devmode = {};
        devmode.dmSize = sizeof(devmode);
        EnumDisplaySettingsW(display_device.DeviceName, ENUM_CURRENT_SETTINGS, &devmode);
        return devmode.dmPelsWidth;
    }

    inline UINT screen_physical_height() {
        DISPLAY_DEVICEW display_device = { sizeof(display_device) };
        EnumDisplayDevicesW(nullptr, 0, &display_device, 0);

        DEVMODEW devmode = {};
        devmode.dmSize = sizeof(devmode);
        EnumDisplaySettingsW(display_device.DeviceName, ENUM_CURRENT_SETTINGS, &devmode);
        return devmode.dmPelsHeight;
    }

    inline static auto init_dpiaware = []() -> std::nullptr_t {
        log::uassert_we(SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2) == true, 
            "failed to set DPI awareness");
        return nullptr;
    }();
    
    inline static UINT system_dpi = GetDpiForSystem();
    inline static const HINSTANCE hinstance = GetModuleHandleW(nullptr);
    inline static constexpr f32 base_dpi = 96.0f;
    inline static const f32 dpi_scale = system_dpi / base_dpi;
    inline static const f32 inv_dpi_scale = base_dpi / system_dpi;
    
    inline constexpr auto logical(f32 physical_pixels) -> ulx::f32 {
        return physical_pixels * inv_dpi_scale;
    }
    
    inline constexpr auto physical(f32 logical_pixels) -> ulx::f32 {
        return logical_pixels * dpi_scale;
    }
}
