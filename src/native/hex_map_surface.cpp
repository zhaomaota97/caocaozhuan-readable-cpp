#include <caocao/native/hex_map_surface.hpp>

#include <cstdint>

namespace caocao::native {

namespace {

void __fastcall default_rebuild(void*, void*) noexcept {}

void* __fastcall default_allocate(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return nullptr;
}

void __cdecl default_fill(void*, std::uint32_t, std::uint32_t) noexcept {}
void __cdecl default_refresh() noexcept {}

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

