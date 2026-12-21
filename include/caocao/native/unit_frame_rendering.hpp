#pragma once

#include <cstdint>

namespace caocao::native {

using UnitFrameTableEntry = std::uint32_t (__fastcall*)(
    std::uint32_t index) noexcept;
using UnitFrameContainerEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitFrameDrawEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept;
using UnitFrameCaptureEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void* bitmap) noexcept;

struct UnitFrameRenderingDependencies {
  UnitFrameTableEntry table_entry;
  UnitFrameContainerEntry container_entry;
  UnitFrameDrawEntry draw_bitmap;
  UnitFrameCaptureEntry capture_bitmap;
};

UnitFrameRenderingDependencies& unit_frame_rendering_dependencies() noexcept;
void reset_unit_frame_rendering_dependencies() noexcept;

// Native function 0x00432E21. Resolve the low-byte index through fixed table
// 0x0048C950, draw the 0x40-by-0x50 bitmap pointer and y field from the
// receiver's stride-0x0C entry at +4/+8 through 0x0047FA40 and 0x0047E09B.
void __fastcall draw_unit_frame_432e21(
    void* object, void* unused_edx, std::uint32_t index) noexcept;

// Native function 0x00432E7D. Perform the matching fixed-resource lookup,
// then capture the 0x40-by-0x50 rectangle through 0x0047E251.
void __fastcall capture_unit_frame_432e7d(
    void* object, void* unused_edx, std::uint32_t index) noexcept;

}  // namespace caocao::native
