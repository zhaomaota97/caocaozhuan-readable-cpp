#pragma once

#include <cstdint>

namespace caocao::native {

using BitmapSurfaceDeleteObjectEntry = std::int32_t (__stdcall*)(void* object) noexcept;
using BitmapSurfaceCreateDibEntry = void* (__stdcall*)(
    void* device_context, const void* bitmap_info_header,
    std::uint32_t init, const void* bits, const void* bitmap_info,
    std::uint32_t usage) noexcept;
using BitmapSurfaceCreateDisplayDcEntry = void* (__cdecl*)() noexcept;
using BitmapSurfaceDeleteDisplayDcEntry = std::int32_t (__stdcall*)(
    void* device_context) noexcept;
using BitmapSurfaceDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using BitmapSurfaceRebuildEntry = void (__cdecl*)(void* surface) noexcept;
using BitmapSurfaceInitializeEntry = void* (__cdecl*)(
    void* surface, void* device_context) noexcept;

struct BitmapSurfaceDependencies {
  BitmapSurfaceDeleteObjectEntry delete_object;
  BitmapSurfaceCreateDibEntry create_dib_bitmap;
  BitmapSurfaceCreateDisplayDcEntry create_display_dc;
  BitmapSurfaceDeleteDisplayDcEntry delete_display_dc;
  BitmapSurfaceDeviceCapsEntry get_device_caps;
  BitmapSurfaceRebuildEntry rebuild_surface_409b6d;
  BitmapSurfaceInitializeEntry initialize_surface_409b08;
};

BitmapSurfaceDependencies& bitmap_surface_dependencies() noexcept;
void reset_bitmap_surface_dependencies() noexcept;

// Native function 0x004096A0. Query the 12th device capability, creating and
// deleting a DISPLAY DC only when the caller supplied no device context.
std::int32_t display_bit_depth_4096a0(void* device_context) noexcept;

// Native function 0x00409B08. Delete any old native bitmap, create a DIB from
// the object's bitmap-info-header and bits, store it at offset 0x10 and return
// that handle. Null metadata or bits return null without changing the object.
void* initialize_surface_bitmap_409b08(
    void* surface, void* device_context) noexcept;

// Native function 0x0040A51C. Rebuild the native bitmap in a temporary DISPLAY
// DC and choose the creation path from the current color depth, then return the
// handle stored at object offset 0x10.
void* refresh_surface_bitmap_40a51c(void* surface) noexcept;

}  // namespace caocao::native
