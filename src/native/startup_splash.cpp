#include <caocao/native/startup_splash.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/native_object_wrappers.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

std::int32_t wrapping_signed_add(
    std::int32_t value, std::uint32_t amount) noexcept {
  const auto sum = std::bit_cast<std::uint32_t>(value) + amount;
  return std::bit_cast<std::int32_t>(sum);
}

std::uint32_t __fastcall default_surface_field(
    const void* object, void*) noexcept {
  return field_u32_40be40(object);
}

void __cdecl default_compact_text() noexcept {
  (void)invoke_fixed_4b7514_476870();
}

void __cdecl default_compact_notice() noexcept {
  (void)invoke_fixed_4b7518_476882();
}

void __fastcall default_set_surface_state(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow(
    void*, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor_492f38(), value);
}

void __fastcall default_set_tail_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_color(
    void*, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

std::int32_t __stdcall default_get_client_rect(
    void* window, std::int32_t* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

void __cdecl default_refresh_rectangle() noexcept {
  refresh_surface_rectangle_47d340();
}

void __cdecl default_render_offset(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept {
  render_offset_text_41ecf8(
      left, top, right, bottom, width, offset, surface_mode, text,
      text_flag);
}

// 0x0041E9B4 remains a separately tracked native renderer. Keeping the call
// behind this dependency preserves the exact 0x0040B940 control flow while the
// renderer is reconstructed and differentially verified on its own.
void __cdecl unresolved_draw_text(
    const std::int32_t*, std::int32_t, std::int32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

void __cdecl default_restore_palette() noexcept {
  restore_loaded_palette_41e405();
}

void __fastcall default_set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, amount);
}

void __cdecl default_delay(std::uint32_t iterations) noexcept {
  run_cursor_hold_iterations_42c646(
      static_cast<std::int32_t>(iterations));
}

void __cdecl default_fade_palette() noexcept {
  release_and_fade_loaded_palette_41e5c2();
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface_47d239(
      state, color, tail_color);
}

void __cdecl unresolved_offset_draw_text(
    const std::int32_t*, std::int32_t, std::int32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {}

constexpr OffsetTextRenderDependencies kDefaultOffsetDependencies = {
    &default_configure_surface,
    &unresolved_offset_draw_text,
};

constexpr StartupSplashDependencies kDefaultDependencies = {
    &default_surface_field,
    &default_compact_text,
    &default_compact_notice,
    &default_set_surface_state,
    &default_set_shadow,
    &default_set_tail_color,
    &default_set_color,
    &default_get_client_rect,
    &default_refresh_rectangle,
    &default_render_offset,
    &unresolved_draw_text,
    &default_restore_palette,
    &default_set_deadline,
    &default_delay,
    &default_fade_palette,
};

OffsetTextRenderDependencies offset_dependencies =
    kDefaultOffsetDependencies;
StartupSplashDependencies splash_dependencies = kDefaultDependencies;

void draw_splash_phase(
    const std::int32_t* rectangle, const char* text) noexcept {
  auto& access = startup_splash_dependencies();
  access.refresh_rectangle_47d340();
  access.render_offset_41ecf8(
      rectangle[0], rectangle[1], rectangle[2], rectangle[3], 0x40, 2U,
      0x18U, text, 1U);
  access.render_offset_41ecf8(
      rectangle[0], rectangle[1], rectangle[2], rectangle[3], 0x40, 1U,
      0x15U, text, 1U);
  access.set_color_40ec84(nullptr, nullptr, 0x12U);
  access.draw_text_41e9b4(
      rectangle, 0x20, 0x40, text, 1U, 0U, 0U);
  access.restore_palette_41e405();
  access.set_deadline_403340(
      reinterpret_cast<void*>(0x004B1B18U), nullptr, 0x14U);
}

}  // namespace

OffsetTextRenderDependencies&
offset_text_render_dependencies() noexcept {
  return offset_dependencies;
}

void reset_offset_text_render_dependencies() noexcept {
  offset_dependencies = kDefaultOffsetDependencies;
}

StartupSplashDependencies& startup_splash_dependencies() noexcept {
  return splash_dependencies;
}

void reset_startup_splash_dependencies() noexcept {
  splash_dependencies = kDefaultDependencies;
}

void __cdecl render_offset_text_41ecf8(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept {
  const std::int32_t rectangle[4] = {
      wrapping_signed_add(left, offset),
      wrapping_signed_add(top, offset),
      wrapping_signed_add(right, offset),
      wrapping_signed_add(bottom, offset),
  };
  auto& access = offset_text_render_dependencies();
  access.configure_surface_47d239(
      4U, surface_mode & 0xFFU, 0U);
  access.draw_text_41e9b4(
      rectangle, width / 2, width, text, text_flag, 0U, 0U);
}

void __cdecl show_startup_splash_40b940(
    std::uint32_t selector, const char* text) noexcept {
  if ((selector & 0xFFU) > 4U) return;

  static constexpr std::uintptr_t resources[] = {
      0x0048B204U,
      0x0048B20CU,
      0x0048B214U,
      0x0048B21CU,
      0x0048B224U,
  };
  auto& access = startup_splash_dependencies();
  if (access.fixed_surface_field_40be40(
          fixed_surface_composite_storage_4b6a98(), nullptr) != 0U) {
    access.compact_text_476870();
    access.compact_notice_476882();
  }

  access.set_surface_state_40ed36(nullptr, nullptr, 4U);
  access.set_shadow_40ed0a(nullptr, nullptr, 0U);
  access.set_tail_color_40ecbc(nullptr, nullptr, 0U);

  std::int32_t rectangle[4]{};
  (void)access.get_client_rect(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), rectangle);
  rectangle[1] = wrapping_signed_add(rectangle[1], 0x28U);

  const auto* const image = reinterpret_cast<const char*>(
      resources[selector & 0xFFU]);
  draw_splash_phase(rectangle, image);
  access.delay_42c646(0x14U);
  access.fade_41e5c2();

  draw_splash_phase(rectangle, text);
  access.delay_42c646(0x28U);
  access.fade_41e5c2();
}

}  // namespace caocao::native
