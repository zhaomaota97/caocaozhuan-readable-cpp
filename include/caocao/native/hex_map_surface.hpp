#pragma once

#include <cstdint>

namespace caocao::native {

using HexMapRebuildEntry = void(__fastcall*)(void*, void*) noexcept;
using HexMapAllocateEntry = void*(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using HexMapFillEntry = void(__cdecl*)(
    void*, std::uint32_t, std::uint32_t) noexcept;
using HexMapRefreshEntry = void(__cdecl*)() noexcept;

struct HexMapSurfaceDependencies {
  HexMapRebuildEntry rebuild;
  HexMapAllocateEntry allocate;
  HexMapFillEntry fill;
  HexMapRefreshEntry refresh;
};

HexMapSurfaceDependencies& hex_map_surface_dependencies() noexcept;
void reset_hex_map_surface_dependencies() noexcept;

void __fastcall initialize_hex_map_surface(void* state) noexcept;

}  // namespace caocao::native

