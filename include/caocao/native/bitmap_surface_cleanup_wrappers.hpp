#pragma once

#include <cstdint>

namespace caocao::native {

using CleanupGlobalDeviceContextEntry = void* (__cdecl*)() noexcept;
using CleanupSurfaceObjectEntry = std::uint32_t (__cdecl*)(
    const void* surface) noexcept;
using CleanupDeleteDeviceContextEntry = std::int32_t (__stdcall*)(
    void* device_context) noexcept;
using CleanupDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using CleanupDestroySurfaceEntry = void (__fastcall*)(
    void* surface, void* unused) noexcept;

struct BitmapSurfaceCleanupDependencies {
  CleanupGlobalDeviceContextEntry global_device_context;
  CleanupSurfaceObjectEntry surface_object;
  CleanupDeleteDeviceContextEntry delete_device_context;
  CleanupDeleteObjectEntry delete_object;
  CleanupDestroySurfaceEntry destroy_surface;
};

BitmapSurfaceCleanupDependencies& bitmap_surface_cleanup_dependencies() noexcept;
void reset_bitmap_surface_cleanup_dependencies() noexcept;

// Native function 0x0040ACBC. Delete the global device context when present,
// delete surface field 0x20 when present, then run the verified surface
// destructor 0x0040B890 on the same receiver.
void __fastcall cleanup_bitmap_surface(
    void* surface, void* unused) noexcept;

// Native functions 0x0047126D and 0x0047127C. Clean the two fixed native
// surfaces at 0x004B6598 and 0x004B6058 respectively.
void __cdecl cleanup_fixed_surface_main_slot_1() noexcept;
void __cdecl cleanup_fixed_surface_main_slot_2() noexcept;

}  // namespace caocao::native
