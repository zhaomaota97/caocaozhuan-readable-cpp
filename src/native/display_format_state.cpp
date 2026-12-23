#include <caocao/native/display_format_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMode = 0x0048ECE0U;

void* __fastcall default_initialize_pair(
    std::uint32_t* pair, void*, std::uint32_t value) noexcept {
  return initialize_u32_pair_main_slot_1(pair, value);
}

void __cdecl default_store_global(
    std::uintptr_t address, std::uint32_t value) noexcept {
  *reinterpret_cast<std::uint32_t*>(address) = value;
}

constexpr DisplayFormatStateDependencies kDefaultDependencies = {
    &initialize_renderer_surfaces,
    &read_selected_surface_dimensions,
    &default_initialize_pair,
    &set_selected_surface_mode,
    &default_store_global,
};

DisplayFormatStateDependencies dependencies = kDefaultDependencies;

}  // namespace

DisplayFormatStateDependencies&
display_format_state_dependencies() noexcept {
  return dependencies;
}

void reset_display_format_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl initialize_display_format_state() noexcept {
  auto& hooks = dependencies;
  std::uint32_t width = 0U;
  std::uint32_t height = 0U;
  std::uint32_t pair[2]{};

  hooks.initialize_surfaces();
  hooks.read_dimensions(&width, &height);
  hooks.store_global(0x004BCC38U, 8U);
  hooks.initialize_pair(pair, nullptr, 0U);
  hooks.store_global(0x004BCC20U, pair[0]);
  hooks.store_global(0x004BCC24U, pair[1]);
  hooks.store_global(0x004BCC28U, width);
  hooks.store_global(0x004BCC2CU, height);
  hooks.store_global(0x004BCC1CU, 0U);
  hooks.store_global(0x004BCC18U, 0U);
  hooks.store_global(kMode, 3U);
  hooks.set_surface_mode(3U);
  hooks.store_global(0x004BCC3CU, 0U);
  hooks.store_global(0x004BCC34U, 0U);
  hooks.store_global(0x004BCC30U, 0U);

}

}  // namespace caocao::native
