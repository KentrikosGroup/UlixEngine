#pragma once
#define WUFFS_IMPLEMENTATION
#define WUFFS_CONFIG__MODULES
#define WUFFS_CONFIG__MODULE__DEFLATE
#define WUFFS_CONFIG__MODULE__ZLIB
#define WUFFS_CONFIG__MODULE__CRC32
#define WUFFS_CONFIG__MODULE__ADLER32
#define WUFFS_CONFIG__MODULE__BASE
#define WUFFS_CONFIG__MODULE__BMP
#define WUFFS_CONFIG__MODULE__GIF
#define WUFFS_CONFIG__MODULE__JPEG
#define WUFFS_CONFIG__MODULE__NIE
#define WUFFS_CONFIG__MODULE__NETPBM
#define WUFFS_CONFIG__MODULE__PNG
#define WUFFS_CONFIG__MODULE__QOI
#define WUFFS_CONFIG__MODULE__TARGA
#define WUFFS_CONFIG__MODULE__WBMP
#define WUFFS_CONFIG__MODULE__VP8
#define WUFFS_CONFIG__MODULE__WEBP

#include <ulix/path.hpp>
#include <ulix/pack.hpp>
#include <ulix/__inside_impl/log_utils.hpp>
#include <ulix/__required_libraries/wuffs/wuffs.h>
#include <variant>

#define ulx_casedec(name, lname) case WUFFS_BASE__FOURCC__##name: { \
    auto& adec = initaldec.emplace<std::unique_ptr<wuffs_##lname##__decoder>>(std::make_unique<wuffs_##lname##__decoder>()); \
    status = wuffs_##lname##__decoder__initialize(adec.get(), sizeof__wuffs_##lname##__decoder(), WUFFS_VERSION, WUFFS_INITIALIZE__DEFAULT_OPTIONS); \
    decoder = wuffs_##lname##__decoder__upcast_as__wuffs_base__image_decoder(adec.get()); \
    break; \
}

namespace ulx::pds {
    using variantdec = std::variant<
        std::unique_ptr<wuffs_bmp__decoder>,
        std::unique_ptr<wuffs_gif__decoder>,
        std::unique_ptr<wuffs_jpeg__decoder>,
        std::unique_ptr<wuffs_nie__decoder>,
        std::unique_ptr<wuffs_netpbm__decoder>,
        std::unique_ptr<wuffs_png__decoder>,
        std::unique_ptr<wuffs_qoi__decoder>,
        std::unique_ptr<wuffs_targa__decoder>,
        std::unique_ptr<wuffs_wbmp__decoder>,
        std::unique_ptr<wuffs_webp__decoder>
    >;

    inline static constexpr auto decode(const path& image) noexcept -> pack<dynarr<u8>, u32, u32> {
        if (!image.exists()) return { {4}, 1, 1 };
        pathstr file = image.str();

        auto rrs = image.read<bytes>();
        if (!rrs) return { {4}, 1, 1 };
        auto raws = rrs.get<bytes>();

        wuffs_base__slice_u8 raw_slice = wuffs_base__make_slice_u8(raws.data(), raws.len());
        i32 fourcc = wuffs_base__magic_number_guess_fourcc(raw_slice, true);

        variantdec initaldec;
        wuffs_base__image_decoder* decoder = nullptr;
        wuffs_base__status status;
        switch (fourcc) {
            ulx_casedec(BMP,  bmp)
            ulx_casedec(GIF,  gif)
            ulx_casedec(JPEG, jpeg)
            ulx_casedec(NIE,  nie)
            ulx_casedec(NPBM, netpbm)
            ulx_casedec(PNG,  png)
            ulx_casedec(QOI,  qoi)
            ulx_casedec(TGA,  targa)
            ulx_casedec(WBMP, wbmp)
            ulx_casedec(WEBP, webp)
            default: return { {4}, 1, 1 };
        } if (wuffs_base__status__is_error(&status))
            return { {4}, 1, 1 };

        wuffs_base__io_buffer src_buffer;
        src_buffer.data = wuffs_base__make_slice_u8(raws.data(), raws.len());
        src_buffer.meta.wi = raws.len();
        src_buffer.meta.ri = 0;
        src_buffer.meta.pos = 0;
        src_buffer.meta.closed = true;

        wuffs_base__image_config image_config;
        status = decoder->decode_image_config(&image_config, &src_buffer);
        if (wuffs_base__status__is_error(&status))
            return { {4}, 1, 1 };

        wuffs_base__pixel_config pixel_config;
        wuffs_base__pixel_buffer pixel_buffer;
        uint32_t w = wuffs_base__pixel_config__width(&image_config.pixcfg);
        uint32_t h = wuffs_base__pixel_config__height(&image_config.pixcfg);
        wuffs_base__pixel_config__set(&pixel_config, WUFFS_BASE__PIXEL_FORMAT__RGBA_NONPREMUL, WUFFS_BASE__PIXEL_SUBSAMPLING__NONE, w, h);

        size_t stride = 4 * w;
        size_t buffer_size = stride * h;
        dynarr<u8> pixels(buffer_size);
        wuffs_base__slice_u8 slice = wuffs_base__make_slice_u8(pixels.data(), buffer_size);
        status = wuffs_base__pixel_buffer__set_from_slice(&pixel_buffer, &pixel_config, slice);
        if (wuffs_base__status__is_error(&status))
            return { {4}, 1, 1 };

        wuffs_base__range_ii_u64 workbuffer_len = decoder->workbuf_len();
        dynarr<u8> work_memory(workbuffer_len.max_incl, 0);
        wuffs_base__slice_u8 workbuf = wuffs_base__make_slice_u8(work_memory.data(), work_memory.len());

        status = decoder->decode_frame(&pixel_buffer, &src_buffer, WUFFS_BASE__PIXEL_BLEND__SRC, workbuf, nullptr);
        if (wuffs_base__status__is_error(&status))
            return { {4}, 1, 1 };

        return { std::move(pixels), w, h };
    }
}

#undef ulx_casedec
