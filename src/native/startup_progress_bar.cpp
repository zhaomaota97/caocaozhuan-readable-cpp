#include <caocao/native/startup_progress_bar.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextureContainer_4aeb50 = 0x004AEB50U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

bool __cdecl default_editor_mode() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

constexpr StartupProgressBarDependencies kDefaultDependencies = {
    &default_editor_mode,
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &set_selected_surface_mode_47d1ca,
    &configure_selected_primary_surface_47d1f1,
    &container_extent_pointer_47fa40,
    &expand_draw_palette_47d38d,
    &draw_surface_rectangle_47dbc3,
    &release_render_frame_41e5f6,
    &refresh_selected_window_surface_475fc7,
};

StartupProgressBarDependencies dependencies = kDefaultDependencies;

void draw_palette_segment(
    StartupProgressBarDependencies& hooks, std::uint32_t offset) noexcept {
  const auto palette = hooks.lookup_palette_47fa40(
      native_pointer<void>(kTextureContainer_4aeb50), offset, 0U, 4U);
  hooks.expand_palette_47d38d(
      8U, 8, native_pointer<const std::uint8_t>(palette));
}

}  // namespace

StartupProgressBarDependencies& startup_progress_bar_dependencies() noexcept {
  return dependencies;
}

void reset_startup_progress_bar_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_alignment_progress_bar_476715(
    std::uint8_t value) noexcept {
  auto& hooks = startup_progress_bar_dependencies();
  if (hooks.editor_mode_40b922()) return;

  const auto first_division =
      (static_cast<std::uint32_t>(value) * 100U) / 100U;
  auto width = (first_division * 200U) / 100U;
  if (width < 1U) width = 1U;

  hooks.select_surface_47cae3(4);
  hooks.retain_frame_41e5db();
  hooks.set_surface_mode_47d1ca(7U);
  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);

  draw_palette_segment(hooks, value < 0x10U ? 0x40U : 0U);
  hooks.draw_rectangle_47dbc3(
      0, 0, static_cast<std::int32_t>(width - 1U), 7, 2);

  draw_palette_segment(hooks, value < 0x55U ? 0xC0U : 0x40U);
  hooks.draw_rectangle_47dbc3(
      static_cast<std::int32_t>(width), 0, 199, 7, 2);
  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);

  hooks.release_frame_41e5f6();
  hooks.select_surface_47cae3(0);
  hooks.refresh_window_475fc7(
      transition_window_object_4b6a98(), nullptr, 2);
}

}  // namespace caocao::native
