#pragma once
#define UNICODE
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <ulix/types.hpp>
#include <ulix/size.hpp>
#include <ulix/stackarr.hpp>
#include <ulix/stackstr.hpp>
#include <ulix/__inside_impl/log_utils.hpp>

namespace ulx {
    inline static auto init_dpiaware = []() constexpr noexcept -> std::nullptr_t {
        log::uassert_dword(SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2) == true,
            "failed to set DPI awareness");
        return nullptr;
    }();

    inline static const HINSTANCE hinstance = GetModuleHandleW(nullptr);
    inline static const f32 dpi_scale = GetDpiForSystem() / 96.0f;
    inline static const f32 inv_dpi_scale = 96.0f / GetDpiForSystem();

    inline static constexpr auto logical(f32 physical_pixels) noexcept -> f32 { return physical_pixels * inv_dpi_scale; }
    inline static constexpr auto physical(f32 logical_pixels) noexcept -> f32 { return logical_pixels * dpi_scale; }
    inline static constexpr auto logical(const size& sz) noexcept -> size { return sz * inv_dpi_scale; }
    inline static constexpr auto physical(const size& sz) noexcept -> size { return sz * dpi_scale; }

    template<u64 c_stacksize>
    inline static constexpr auto wchars(const stackstr<c_stacksize>& stacks) noexcept -> stackarr<wchar, c_stacksize> {
        stackarr<wchar, c_stacksize> warr;
        if (!MultiByteToWideChar(CP_UTF8, 0, stacks.chars(), -1, warr.data(), c_stacksize)) warr.fill(0);
        return warr;
    }

    template<u64 c_stacksize>
    inline static constexpr auto wstacks(const wchar* stacks) noexcept -> stackstr<c_stacksize> {
        stackstr<c_stacksize> wstacks;
        if (!WideCharToMultiByte(CP_UTF8, 0, stacks, -1, wstacks.chars(), c_stacksize, nullptr, nullptr)) 
            wstacks.fill(0);
        return wstacks;
    }
}
