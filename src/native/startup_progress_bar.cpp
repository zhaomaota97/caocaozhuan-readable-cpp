#include <caocao/native/startup_progress_bar.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextureContainer = 0x004AEB50U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

bool __cdecl default_editor_mode() noexcept {
  return configuration_byte_is_three();
}

constexpr StartupProgressBarDependencies kDefaultDependencies = {
    &default_editor_mode,
    &select_surface_draw_base,
    &retain_render_frame,
    &set_selected_surface_mode,
    &configure_selected_primary_surface,
    &container_extent_pointer,
    &expand_draw_palette,
    &draw_surface_rectangle,
    &release_render_frame,
    &refresh_selected_window_surface,
};

StartupProgressBarDependencies dependencies = kDefaultDependencies;

void draw_palette_segment(
    StartupProgressBarDependencies& hooks, std::uint32_t offset) noexcept {
  const auto palette = hooks.lookup_palette(
      native_pointer<void>(kTextureContainer), offset, 0U, 4U);
  hooks.expand_palette(
      8U, 8, native_pointer<const std::uint8_t>(palette));
}

}  // namespace

StartupProgressBarDependencies& startup_progress_bar_dependencies() noexcept {
  return dependencies;
}

void reset_startup_progress_bar_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_alignment_progress_bar(
    std::uint8_t value) noexcept {
  auto& hooks = startup_progress_bar_dependencies();
  if (hooks.editor_mode()) return;

  const auto first_division =
      (static_cast<std::uint32_t>(value) * 100U) / 100U;
  auto width = (first_division * 200U) / 100U;
  if (width < 1U) width = 1U;

  hooks.select_surface(4);
  hooks.retain_frame();
  hooks.set_surface_mode(7U);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);

  draw_palette_segment(hooks, value < 0x10U ? 0x40U : 0U);
  hooks.draw_rectangle(
      0, 0, static_cast<std::int32_t>(width - 1U), 7, 2);

  draw_palette_segment(hooks, value < 0x55U ? 0xC0U : 0x40U);
  hooks.draw_rectangle(
      static_cast<std::int32_t>(width), 0, 199, 7, 2);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);

  hooks.release_frame();
  hooks.select_surface(0);
  hooks.refresh_window(
      transition_window_object(), nullptr, 2);
}

}  // namespace caocao::native
