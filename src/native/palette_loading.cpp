#include <caocao/native/palette_loading.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>

namespace caocao::native {
namespace {

constexpr char kPrimaryPalettePath[] = "PMPALET.E5";
constexpr char kSecondaryPalettePath[] = "SPALET.E5";
constexpr char kLogoPalettePath[] = "LOGO_P.E5";
constexpr std::size_t kResourceExtent = 0x104U;

void* __fastcall default_reset_resource(void* resource) noexcept {
  return clear_first_u32_and_return_4032b0(resource);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource_41fb35(resource, path);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, std::uint8_t* output) noexcept {
  return decompress_lzss_resource_41fc89(resource, index, output);
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* handle) noexcept {
  return close_owned_handle_4192c5(handle);
}

void __cdecl default_rebuild_reverse(
    const std::uint8_t* palette) noexcept {
  rebuild_reverse_palette_42fcc6(palette);
}

void __cdecl default_animate_palette(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept {
  update_animated_palette_47e867(first, count, source);
}

PaletteLoadDependencies dependencies{
    &default_reset_resource,
    &default_set_surface_mode,
    &default_open_resource,
    &default_decode_resource,
    &default_close_resource,
    &default_rebuild_reverse,
    &default_animate_palette,
};

}  // namespace

PaletteLoadDependencies& palette_load_dependencies() noexcept {
  return dependencies;
}

void reset_palette_load_dependencies() noexcept {
  dependencies = {
      &default_reset_resource,
      &default_set_surface_mode,
      &default_open_resource,
      &default_decode_resource,
      &default_close_resource,
      &default_rebuild_reverse,
      &default_animate_palette,
  };
}

void load_palette_resource_41e050(
    std::uint32_t index, std::uint8_t resource_mode) noexcept {
  std::array<std::uint8_t, kResourceExtent> resource{};
  (void)dependencies.reset_resource(resource.data());
  dependencies.set_surface_mode(7U);

  const char* path = nullptr;
  if (resource_mode == 0U) {
    path = kPrimaryPalettePath;
  } else if (resource_mode == 1U) {
    path = kSecondaryPalettePath;
  } else if (resource_mode == 2U) {
    path = kLogoPalettePath;
  }

  auto* handle = reinterpret_cast<std::uint32_t*>(resource.data());
  if (path == nullptr ||
      !dependencies.open_resource(resource.data(), nullptr, path)) {
    (void)dependencies.close_resource(handle);
    return;
  }

  auto& state = palette_blend_state();
  (void)dependencies.decode_resource(
      resource.data(), nullptr, static_cast<std::int32_t>(index & 0xffffU),
      state.palette_497770.data());
  (void)dependencies.close_resource(handle);

  for (auto& component : state.palette_497770) component >>= 4U;
  dependencies.rebuild_reverse(state.palette_497770.data());
  (void)dependencies.close_resource(handle);
}

void animate_loaded_palette_41e1f3() noexcept {
  dependencies.set_surface_mode(7U);
  dependencies.animate_palette(
      10, 0xecU, palette_blend_state().palette_497770.data() + 0x1eU);
}

void refresh_loaded_palette_41e1e9() noexcept {
  animate_loaded_palette_41e1f3();
}

}  // namespace caocao::native
