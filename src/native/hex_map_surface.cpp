#include <caocao/native/hex_map_surface.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/hex_map_resource.hpp>
#include <caocao/native/special_terrain_assembly.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

void __fastcall default_rebuild(void* state, void*) noexcept {
  initialize_hex_map_resource(static_cast<std::uint8_t*>(state));
}

void* __fastcall default_allocate(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t secondary, std::uint32_t alignment) noexcept {
  (void)unused_edx;
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_extent_pointer(object, offset, secondary, alignment)));
}

void __cdecl default_fill(
    void* buffer, std::uint32_t count, std::uint32_t value) noexcept {
  fill_byte(static_cast<std::uint8_t*>(buffer), count,
            static_cast<std::uint8_t>(value));
}

void __cdecl default_refresh() noexcept {
  assemble_special_terrain_records();
}

constexpr HexMapSurfaceDependencies kDefaultDependencies = {
    &default_rebuild,
    &default_allocate,
    &default_fill,
    &default_refresh,
};

HexMapSurfaceDependencies dependencies = kDefaultDependencies;

}  // namespace

HexMapSurfaceDependencies& hex_map_surface_dependencies() noexcept {
  return dependencies;
}

void reset_hex_map_surface_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_hex_map_surface(void* state) noexcept {
  auto& hooks = hex_map_surface_dependencies();
  hooks.rebuild(state, nullptr);
  auto* const buffer = hooks.allocate(
      reinterpret_cast<void*>(0x004AEB38U), nullptr, 8000U, 0U, 4U);
  hooks.fill(buffer, 0x640U, 0xFFU);
  hooks.refresh();
}

}  // namespace caocao::native

