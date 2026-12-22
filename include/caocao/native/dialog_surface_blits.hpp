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

struct DialogSurfaceBlitDependencies {
  DialogSurfaceConfigureEntry configure_surface_47d1f1;
  DialogSurfaceLookupEntry lookup_container_47fa40;
  DialogSurfaceDrawEntry draw_bitmap_47e09b;
  DialogSurfaceCopyEntry copy_bytes_47fcfd;
};

DialogSurfaceBlitDependencies&
dialog_surface_blit_dependencies() noexcept;
void reset_dialog_surface_blit_dependencies() noexcept;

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
