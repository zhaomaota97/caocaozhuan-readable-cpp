#pragma once

#include <cstdint>

namespace caocao::native {

using TerrainRecordsEntry = const std::uint8_t* (__cdecl*)() noexcept;
using TerrainDimensionEntry = std::uint8_t (__cdecl*)() noexcept;
using TerrainCoordinateEntry = void (__fastcall*)(
    std::uint8_t* coordinate, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using TerrainBufferEntry = std::uint8_t* (__fastcall*)(
    void* owner, void* unused_edx, std::uint32_t offset,
    std::uint32_t secondary, std::uint32_t alignment) noexcept;
using TerrainLoaderBeginEntry = void (__fastcall*)(
    void* loader, void* unused_edx) noexcept;
using TerrainLoaderOpenEntry = bool (__fastcall*)(
    void* loader, void* unused_edx, const std::uint32_t* filename) noexcept;
using TerrainLoaderReadEntry = std::uint32_t (__fastcall*)(
    void* loader, void* unused_edx, std::uint32_t entry,
    std::uint8_t* destination) noexcept;
using TerrainLoaderFinishEntry = std::uint32_t (__fastcall*)(
    void* loader, void* unused_edx) noexcept;
using TerrainLoaderDestroyEntry = void (__fastcall*)(
    void* loader, void* unused_edx) noexcept;
using TerrainCopyEntry = void (__cdecl*)(
    const void* source, void* destination, std::uint32_t length) noexcept;

struct SpecialTerrainAssemblyDependencies {
  TerrainRecordsEntry records;
  TerrainDimensionEntry width;
  TerrainDimensionEntry height;
  TerrainCoordinateEntry write_coordinate;
  TerrainBufferEntry resolve_buffer;
  TerrainLoaderBeginEntry begin_loader;
  TerrainLoaderOpenEntry open_gate_resource;
  TerrainLoaderReadEntry read_gate_entry;
  TerrainLoaderFinishEntry finish_loader;
  TerrainLoaderDestroyEntry destroy_loader;
  TerrainCopyEntry copy;
};

SpecialTerrainAssemblyDependencies&
special_terrain_assembly_dependencies() noexcept;
void reset_special_terrain_assembly_dependencies() noexcept;

// Rebuild every configured terrain marker and expand gate image ids 4..0xFE
// into the nine surrounding map cells in native record order.
void __cdecl assemble_special_terrain_records() noexcept;

}  // namespace caocao::native
