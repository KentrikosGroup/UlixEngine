#pragma once
#include <ulix/path.hpp>
#include <ulix/__inside_impl/log_utils.hpp>

namespace ulx::vcm {
    inline static constexpr auto read_cache(const path& file_path) noexcept -> dynarr<char> {
        std::ifstream file = std::ifstream(file_path.str().chars(), std::ios::ate | std::ios::binary);
        log::uassert(file.is_open(), "open vulkan cache file {} failed", file_path.str().chars());
        
        u64 file_size = file.tellg();
        auto buffer = dynarr<char>(file_size);
        file.seekg(0, std::ios::beg);
        file.read(buffer.data(), file_size);
        
        file.close();
        return buffer;
    }

    inline static constexpr auto write_cache(const path& file_path, const dynarr<char>& buffer) noexcept -> void {
        std::ofstream file = std::ofstream(file_path.str().chars(), std::ios::binary);
        log::uassert(file.is_open(), "open vulkan cache file {} failed", file_path.str().chars());
        file.write(buffer.data(), buffer.len());
        file.close();
    }

    inline static constexpr auto ensure_cache_exists(const path& file_path) -> void {
        if (!file_path.exists()) write_cache(file_path, {});
    }
}