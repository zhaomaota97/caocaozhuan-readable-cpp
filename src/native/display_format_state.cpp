#include <caocao/native/display_format_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMode = 0x0048ECE0U;
constexpr std::uintptr_t kNativePair = 0x004BCC08U;
constexpr std::uintptr_t kNativeWidth = 0x004BCC10U;
constexpr std::uintptr_t kNativeHeight = 0x004BCC14U;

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
  std::array<std::uint32_t, 2> pair{};
  const bool mapped = native_image_is_mapped();
  auto* const pair_target = mapped
      ? reinterpret_cast<std::uint32_t*>(kNativePair) : pair.data();
  auto* const width_target = mapped
      ? reinterpret_cast<std::uint32_t*>(kNativeWidth) : &width;
  auto* const height_target = mapped
      ? reinterpret_cast<std::uint32_t*>(kNativeHeight) : &height;

  hooks.initialize_surfaces();
  hooks.read_dimensions(width_target, height_target);
  hooks.store_global(0x004BCC38U, 8U);
  hooks.initialize_pair(pair_target, nullptr, 0U);
  hooks.store_global(0x004BCC20U, pair_target[0]);
  hooks.store_global(0x004BCC24U, pair_target[1]);
  hooks.store_global(0x004BCC28U, *width_target);
  hooks.store_global(0x004BCC2CU, *height_target);
  hooks.store_global(0x004BCC1CU, 0U);
  hooks.store_global(0x004BCC18U, 0U);
  hooks.store_global(kMode, 3U);
  hooks.set_surface_mode(3U);
  hooks.store_global(0x004BCC3CU, 0U);
  hooks.store_global(0x004BCC34U, 0U);
  hooks.store_global(0x004BCC30U, 0U);

}

}  // namespace caocao::native
