#pragma once
#define UNICODE
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN

#include <comdef.h>
#include <windows.h>
#include <vulkan/vulkan.h>
#include <ulix/types.hpp>
#include <ulix/stackstr.hpp>
#include <ulix/rtprints.hpp>

namespace ulx::log {
    inline static constexpr auto str_vkresult(VkResult rs) noexcept -> strvw {
        switch (rs) {
            case VK_ERROR_NOT_PERMITTED: return "VK_ERROR_NOT_PERMITTED";
            case VK_SUCCESS: return "VK_SUCCESS";
            case VK_NOT_READY: return "VK_NOT_READY";
            case VK_TIMEOUT: return "VK_TIMEOUT";
            case VK_EVENT_SET: return "VK_EVENT_SET";
            case VK_EVENT_RESET: return "VK_EVENT_RESET";
            case VK_INCOMPLETE: return "VK_INCOMPLETE";
            case VK_ERROR_OUT_OF_HOST_MEMORY: return "VK_ERROR_OUT_OF_HOST_MEMORY";
            case VK_ERROR_OUT_OF_DEVICE_MEMORY: return "VK_ERROR_OUT_OF_DEVICE_MEMORY";
            case VK_ERROR_INITIALIZATION_FAILED: return "VK_ERROR_INITIALIZATION_FAILED";
            case VK_ERROR_DEVICE_LOST: return "VK_ERROR_DEVICE_LOST";
            case VK_ERROR_MEMORY_MAP_FAILED: return "VK_ERROR_MEMORY_MAP_FAILED";
            case VK_ERROR_LAYER_NOT_PRESENT: return "VK_ERROR_LAYER_NOT_PRESENT";
            case VK_ERROR_EXTENSION_NOT_PRESENT: return "VK_ERROR_EXTENSION_NOT_PRESENT";
            case VK_ERROR_FEATURE_NOT_PRESENT: return "VK_ERROR_FEATURE_NOT_PRESENT";
            case VK_ERROR_INCOMPATIBLE_DRIVER: return "VK_ERROR_INCOMPATIBLE_DRIVER";
            case VK_ERROR_TOO_MANY_OBJECTS: return "VK_ERROR_TOO_MANY_OBJECTS";
            case VK_ERROR_FORMAT_NOT_SUPPORTED: return "VK_ERROR_FORMAT_NOT_SUPPORTED";
            case VK_ERROR_FRAGMENTED_POOL: return "VK_ERROR_FRAGMENTED_POOL";
            case VK_ERROR_UNKNOWN: return "VK_ERROR_UNKNOWN";
            case VK_ERROR_VALIDATION_FAILED: return "VK_ERROR_VALIDATION_FAILED|VK_ERROR_VALIDATION_FAILED_EXT";
            case VK_ERROR_OUT_OF_POOL_MEMORY: return "VK_ERROR_OUT_OF_POOL_MEMORY|VK_ERROR_OUT_OF_POOL_MEMORY_KHR";
            case VK_ERROR_INVALID_EXTERNAL_HANDLE: return "VK_ERROR_INVALID_EXTERNAL_HANDLE|VK_ERROR_INVALID_EXTERNAL_HANDLE_KHR";
            case VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS: return "VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS|VK_ERROR_INVALID_DEVICE_ADDRESS_EXT|VK_ERROR_INVALID_OPAQUE_CAPTURE_ADDRESS_KHR";
            case VK_ERROR_FRAGMENTATION: return "VK_ERROR_FRAGMENTATION|VK_ERROR_FRAGMENTATION_EXT";
            case VK_PIPELINE_COMPILE_REQUIRED: return "VK_PIPELINE_COMPILE_REQUIRED|VK_PIPELINE_COMPILE_REQUIRED_EXT|VK_ERROR_PIPELINE_COMPILE_REQUIRED_EXT";
            case VK_ERROR_SURFACE_LOST_KHR: return "VK_ERROR_SURFACE_LOST_KHR";
            case VK_ERROR_NATIVE_WINDOW_IN_USE_KHR: return "VK_ERROR_NATIVE_WINDOW_IN_USE_KHR";
            case VK_SUBOPTIMAL_KHR: return "VK_SUBOPTIMAL_KHR";
            case VK_ERROR_OUT_OF_DATE_KHR: return "VK_ERROR_OUT_OF_DATE_KHR";
            case VK_ERROR_INCOMPATIBLE_DISPLAY_KHR: return "VK_ERROR_INCOMPATIBLE_DISPLAY_KHR";
            case VK_ERROR_INVALID_SHADER_NV: return "VK_ERROR_INVALID_SHADER_NV";
            case VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR: return "VK_ERROR_IMAGE_USAGE_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PICTURE_LAYOUT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_OPERATION_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_FORMAT_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_PROFILE_CODEC_NOT_SUPPORTED_KHR";
            case VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR: return "VK_ERROR_VIDEO_STD_VERSION_NOT_SUPPORTED_KHR";
            case VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT: return "VK_ERROR_INVALID_DRM_FORMAT_MODIFIER_PLANE_LAYOUT_EXT";
            case VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT: return "VK_ERROR_PRESENT_TIMING_QUEUE_FULL_EXT";
            case VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT: return "VK_ERROR_FULL_SCREEN_EXCLUSIVE_MODE_LOST_EXT";
            case VK_THREAD_IDLE_KHR: return "VK_THREAD_IDLE_KHR";
            case VK_THREAD_DONE_KHR: return "VK_THREAD_DONE_KHR";
            case VK_OPERATION_DEFERRED_KHR: return "VK_OPERATION_DEFERRED_KHR";
            case VK_OPERATION_NOT_DEFERRED_KHR: return "VK_OPERATION_NOT_DEFERRED_KHR";
            case VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR: return "VK_ERROR_INVALID_VIDEO_STD_PARAMETERS_KHR";
            case VK_ERROR_COMPRESSION_EXHAUSTED_EXT: return "VK_ERROR_COMPRESSION_EXHAUSTED_EXT";
            case VK_INCOMPATIBLE_SHADER_BINARY_EXT: return "VK_INCOMPATIBLE_SHADER_BINARY_EXT";
            case VK_PIPELINE_BINARY_MISSING_KHR: return "VK_PIPELINE_BINARY_MISSING_KHR";
            case VK_ERROR_NOT_ENOUGH_SPACE_KHR: return "VK_ERROR_NOT_ENOUGH_SPACE_KHR";
            case VK_RESULT_MAX_ENUM: return "VK_RESULT_MAX_ENUM";
        }
    }

    inline static auto str_hresult(HRESULT rs) noexcept -> stackstr<> {
        static thread_local char buf[512];
        DWORD len = FormatMessageA(
            FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr, static_cast<DWORD>(rs),
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            buf, sizeof(buf), nullptr);
    
        if (len > 0) {
            while (len > 0 && (buf[len-1] == '\r' || buf[len-1] == '\n')) --len;
            buf[len] = '\0';
            return buf;
        }
    
        _com_error err(rs);
        LPCWSTR msg = err.ErrorMessage();
        stackstr<> wstacks;
        if (msg && *msg) {
            if (!WideCharToMultiByte(CP_UTF8, 0, msg, -1, wstacks.chars(), stackstr<>::stacklen(), nullptr, nullptr)) 
                wstacks.fill(0);
            return wstacks;
        }
    
        return "UNKNOWN_HRESULT";
    }

    inline static constexpr auto str_dword(DWORD rs) noexcept -> stackstr<> {
        static thread_local char buf[256];
        DWORD len = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr, rs, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buf, sizeof(buf), nullptr);
        if (len <= 0) return "UNKNOWN_WINDOWS_ERROR_CODE";
        
        while (len > 0 && (buf[len-1] == '\r' || buf[len-1] == '\n'))
            --len;
        buf[len] = '\0';
        return buf;
    }
}

#ifndef ulx_opt_nologs
    namespace ulx::log {
        template<typename... t_args>
        [[noreturn]] inline static constexpr auto uerror(strvw fmt, const t_args&... args) noexcept -> void {
            println("ulix error: {}", formats(fmt, args...));
            ExitProcess(-1);
        }
    
        template<typename... t_args>
        inline static constexpr auto uassert(bool condition, strvw fmt, t_args&&... args) noexcept -> void {
            if (!condition) uerror(fmt, args...);
        }
    
        template<typename... t_args>
        inline static constexpr auto uwarn(strvw fmt, t_args&&... args) noexcept -> void {
            println("ulix warning: {}", formats(fmt, args...));
        }

        template<typename... t_args>
        inline static constexpr auto uassert_vkresult(VkResult rs, strvw fmt, t_args&&... args) noexcept -> void {
            if (rs != VK_SUCCESS)
                uerror("{}, error code: {} ({})", formats(fmt, args...), rs, str_vkresult(rs));
        }

        template<typename... t_args>
        inline static constexpr auto uassert_hresult(HRESULT rs, strvw fmt, t_args&&... args) noexcept -> void {
            if (FAILED(rs))
                uerror("{}, error code: {} ({})", formats(fmt, args...), rs, str_hresult(rs));
        }

        template<typename... t_args>
        inline static constexpr auto uassert_dword(bool condition, strvw fmt, t_args&&... args) noexcept -> void {
            if (!condition) {
                DWORD err = GetLastError();
                uerror("{}, error code: {} ({})", formats(fmt, args...), err, str_dword(err));
            }
        }
    }
#else
    #ifndef ulx_opt_noassert
        namespace ulx::log {
            template<typename... t_args>
            [[noreturn]] inline static constexpr auto uerror(strvw fmt, const t_args&... args) noexcept -> void { ExitProcess(-1); }
        
            template<typename... t_args>
            inline static constexpr auto uassert(bool condition, strvw fmt, t_args&&... args) noexcept -> void { if (!condition) ExitProcess(-1); }
        
            template<typename... t_args>
            inline static constexpr auto uwarn(strvw fmt, t_args&&... args) noexcept -> void { }

            template<typename... t_args>
            inline static constexpr auto uassert_vkrs(VkResult rs, strvw fmt, t_args&&... args) noexcept -> void { if (rs != VK_SUCCESS) ExitProcess(-1); }
            
            template<typename... t_args>
            inline static constexpr auto uassert_hrs(HRESULT rs, strvw fmt, t_args&&... args) noexcept -> void { if (FAILED(rs)) ExitProcess(-1); }
            
            template<typename... t_args>
            inline static constexpr auto uassert_we(bool condition, DWORD rs, strvw fmt, t_args&&... args) noexcept -> void { if (!condition) ExitProcess(-1); }
        }
    #else
        namespace ulx::log {
            template<typename... t_args>
            [[noreturn]] inline static constexpr auto uerror(strvw fmt, const t_args&... args) noexcept -> void { ExitProcess(-1); }
        
            template<typename... t_args>
            inline static constexpr auto uassert(bool condition, strvw fmt, t_args&&... args) noexcept -> void { }
        
            template<typename... t_args>
            inline static constexpr auto uwarn(strvw fmt, t_args&&... args) noexcept -> void { }
            
            template<typename... t_args>
            inline static constexpr auto uassert_vkrs(VkResult rs, strvw fmt, t_args&&... args) noexcept -> void { }
            
            template<typename... t_args>
            inline static constexpr auto uassert_hrs(HRESULT rs, strvw fmt, t_args&&... args) noexcept -> void { }
            
            template<typename... t_args>
            inline static constexpr auto uassert_we(bool condition, DWORD rs, strvw fmt, t_args&&... args) noexcept -> void { }
        }
    #endif
#endif
