#pragma once

#include <cstdint>

namespace caocao::native {

using DialogSurfaceConfigureEntry = void(__cdecl*)(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t mode) noexcept;
using DialogSurfaceLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogSurfaceDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept;
using DialogSurfaceCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using DialogSurfaceNoArgEntry = void(__cdecl*)() noexcept;
using DialogSurfaceRecordWidthEntry = std::int32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using DialogSurfaceCachedImageEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t index) noexcept;
using DialogSurfaceCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept;
using DialogSurfaceGrayscaleEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height) noexcept;

struct DialogSurfaceBlitDependencies {
  DialogSurfaceConfigureEntry configure_surface_render_title_list_row;
  DialogSurfaceLookupEntry lookup_container_render_map_region;
  DialogSurfaceDrawEntry draw_bitmap_draw_map_viewport_border;
  DialogSurfaceCopyEntry copy_bytes;
};

struct DialogRecordSurfaceDependencies {
  DialogSurfaceConfigureEntry configure_surface_render_title_list_row;
  DialogSurfaceNoArgEntry retain_frame;
  DialogSurfaceRecordWidthEntry record_width;
  DialogSurfaceCachedImageEntry draw_cached_record_image;
  DialogSurfaceLookupEntry lookup_container_render_map_region;
  DialogSurfaceCaptureEntry capture_bitmap;
  DialogSurfaceGrayscaleEntry apply_grayscale;
  DialogSurfaceDrawEntry draw_bitmap_draw_map_viewport_border;
  DialogSurfaceNoArgEntry release_frame;
};

DialogSurfaceBlitDependencies&
dialog_surface_blit_dependencies() noexcept;
void reset_dialog_surface_blit_dependencies() noexcept;

DialogRecordSurfaceDependencies&
dialog_record_surface_dependencies() noexcept;
void reset_dialog_record_surface_dependencies() noexcept;

// Native function 0x00443A0D. Select the front or back `0x2C`-byte dialog
// record, configure the primary surface and retain a frame, draw its cached
// image at the record position, then optionally capture a `0x40`-by-`0x50`
// region, grayscale it recursively and redraw it before releasing the frame.
void __fastcall draw_dialog_record_surface(
    void* receiver, void* unused_edx, std::uint32_t record_side,
    std::uint32_t shade_recursively) noexcept;

// Native function 0x00443AED. Configure the shared color-0x12 surface, draw the
// optional fixed backdrop from buffer 0x24000, then overlay the supplied bitmap
// header and pixel buffer at the receiver-relative native position.
void __fastcall draw_dialog_bitmap(
    void* receiver, void* unused_edx, const void* bitmap,
    std::uint32_t include_backdrop) noexcept;

// Native function 0x00443C1D. Clamp the horizontal destination against the
// unsigned receiver bounds, publish the requested width in the bitmap header,
// copy exactly 0x4000 bytes into the selected resource buffer, configure the
// shared surface, and draw the caller-owned bitmap.
void __fastcall blit_clamped_dialog_bitmap(
    void* receiver, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* pixels, void* bitmap_header) noexcept;

}  // namespace caocao::native
