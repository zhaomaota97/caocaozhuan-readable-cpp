#pragma once

#include <cstdint>

namespace caocao::native {

using SceneTableHeapSwapEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using SceneTableHeapAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using SceneTableForwardEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;

struct SceneResourceTableDependencies {
  SceneTableForwardEntry seek;
  SceneTableForwardEntry read;
  SceneTableHeapSwapEntry swap_heap_flag;
  SceneTableHeapAllocateEntry allocate_heap;
};

SceneResourceTableDependencies& scene_resource_table_dependencies() noexcept;
void reset_scene_resource_table_dependencies() noexcept;

// Native function 0x004028A6. Seek past the fixed scene header, then allocate
// and exactly read width-times-height bytes into each counted primary table
// slot followed by each counted secondary slot, stopping on a state change,
// allocation failure or short read.
std::uint32_t __fastcall populate_scene_resource_table_4028a6(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
