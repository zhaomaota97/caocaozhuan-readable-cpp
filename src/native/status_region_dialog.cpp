#include <caocao/native/status_region_dialog.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_dialog.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_region_center.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_ui_toggle.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::array<char, 0xFA> title_buffer_496ca0{};

constexpr std::array<char, 13> kFallbackTitle = {
    static_cast<char>(0xCF), static_cast<char>(0xD6),
    static_cast<char>(0xD4), static_cast<char>(0xDA),
    static_cast<char>(0xCE), static_cast<char>(0xDE),
    static_cast<char>(0xB7),
    static_cast<char>(0xA8), static_cast<char>(0xCF),
    static_cast<char>(0xD4), static_cast<char>(0xCA),
    static_cast<char>(0xBE)};

std::uint8_t __cdecl default_editor_mode() noexcept {
  return global_byte_4ac63c_equals_3_40b922() ? 1U : 0U;
}

void __cdecl default_set_status_ui(std::uint32_t enabled) noexcept {
  toggle_status_ui_449de6(enabled);
}

char* __cdecl default_title_text() noexcept {
  return title_buffer_496ca0.data();
}

std::uint32_t __cdecl default_string_length(const char* text) noexcept {
  return string_length_47fc5a(text);
}

void __cdecl default_show_dialog(
    std::uint32_t title, std::uint32_t caption,
    std::uint32_t field) noexcept {
  show_main_window_dialog_474b59(title, caption, field);
}

std::uint8_t __cdecl default_lock_count() noexcept {
  return render_frame_lock_count_497a70();
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

void __cdecl default_center_map(std::uint32_t force) noexcept {
  center_fixed_map_region_45a0ce(force);
}

constexpr StatusRegionDialogDependencies kDefaultDependencies = {
    &default_editor_mode,
    &default_set_status_ui,
    &default_title_text,
    &default_string_length,
    &default_show_dialog,
    &default_lock_count,
    &default_release_frame,
    &default_center_map,
};

StatusRegionDialogDependencies dependencies = kDefaultDependencies;

std::uint32_t address_of(const char* text) noexcept {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text));
}

std::uint32_t fallback_address() noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      kFallbackTitle.data()));
}

}  // namespace

StatusRegionDialogDependencies&
status_region_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_status_region_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl show_status_region_dialog_449cec() noexcept {
  auto& hooks = dependencies;
  if (hooks.editor_mode() == 0U) return;
  const auto* const state = fixed_condition_state_4b3d08();
  if (state[0] >= 0x3aU) return;

  hooks.set_status_ui(0U);
  auto* const title = hooks.title_text();
  const auto length = hooks.string_length(title);
  const auto selected = title[0] != '\0' && length < 0xFAU
      ? address_of(title)
      : fallback_address();
  hooks.show_dialog(selected, 0x0048E138U, 0U);
  while (hooks.lock_count() != 0U) hooks.release_frame();
  hooks.center_map(0U);
  hooks.set_status_ui(1U);
}

}  // namespace caocao::native
