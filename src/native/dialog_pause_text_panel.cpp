#include <caocao/native/dialog_pause_text_panel.hpp>

#include <caocao/native/dialog_text.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kPauseContainer = 0x004AAB68U;
constexpr std::uintptr_t kPauseTileContainer = 0x004AEB50U;
constexpr std::uintptr_t kGameWindow = 0x004B6A68U;
constexpr std::uintptr_t kCursorTracker = 0x00497FB0U;
constexpr std::uintptr_t kActionModeState = 0x004B0770U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t as_signed(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      container, offset, first_index, count));
}

std::uint32_t __cdecl default_send_window_message() noexcept {
  const auto window = *reinterpret_cast<HWND*>(kGameWindow);
  return static_cast<std::uint32_t>(
      ::SendMessageA(window, 0x202U, 0U, 0U));
}

void __fastcall default_set_text_state(
    void* state, void*, std::uint8_t value) noexcept {
  set_text_surface_state_40ed36(
      *static_cast<TextSurfaceColorState*>(state), value);
}

void __fastcall default_set_text_color(
    void* state, void*, std::uint8_t value) noexcept {
  set_text_surface_color_40ec84(
      *static_cast<TextSurfaceColorState*>(state), value);
}

std::uint8_t __fastcall default_action_mode(
    const void* state, void*) noexcept {
  return field_u8_41c330(state);
}

constexpr DialogPauseTextPanelDependencies kDefaultDependencies = {
    &default_lookup_container,
    &draw_surface_bitmap_47e09b,
    &configure_selected_primary_surface_47d1f1,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &draw_surface_rectangle_47dbc3,
    &default_send_window_message,
    &default_set_text_state,
    &default_set_text_color,
    &render_dialog_text_42c8b0,
    &show_tracker_cursor_426066,
    &run_cursor_hold_iterations_42c646,
    &default_action_mode,
};

DialogPauseTextPanelDependencies dependencies = kDefaultDependencies;

const std::uint8_t* lookup_tile(
    DialogPauseTextPanelDependencies& hooks, std::uint32_t offset) noexcept {
  return reinterpret_cast<const std::uint8_t*>(hooks.lookup_container(
      reinterpret_cast<void*>(kPauseTileContainer), nullptr,
      offset, 0U, 4U));
}

}  // namespace

DialogPauseTextPanelDependencies&
dialog_pause_text_panel_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_pause_text_panel_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_dialog_pause_text_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t use_action_mode) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto side_offset = side != 0U ? 0x2CU : 0U;
  const auto header = load_u32(receiver, side_offset + 0x20U);
  const auto record_base = load_u32(receiver, side_offset + 0x1CU);
  const auto overlay = side == 0U
      ? load_u32(receiver, 0x1CU) - 0x10U
      : record_base + 0x140U;
  const auto left_tile = side == 0U
      ? load_u32(receiver, 0x1CU) + 0x130U
      : overlay - 0x10U;
  const auto* const bytes = reinterpret_cast<const std::uint8_t*>(text);

  if (*bytes == 0U) {
    const auto offset = side == 0U ? 0U : 0x27000U;
    auto* const bitmap = reinterpret_cast<const std::uint8_t*>(
        hooks.lookup_container(
            reinterpret_cast<void*>(kPauseContainer), nullptr,
            offset, 0U, 4U));
    hooks.draw_bitmap(
        static_cast<std::int32_t>(load_u32(receiver, 0x68U)),
        static_cast<std::int32_t>(load_u32(receiver, 0x70U) +
                                  (side != 0U ? 0x100U : 0U)),
        0x270U, 0x80, bitmap);
    return;
  }

  hooks.configure_surface(4U, 0x12U, 0U);
  hooks.retain_frame();
  hooks.draw_bitmap(
      static_cast<std::int32_t>(overlay),
      static_cast<std::int32_t>(header + 0x18U),
      0x10U, 0x10,
      lookup_tile(hooks, side != 0U ? 0x199C0U : 0x198C0U));
  hooks.draw_bitmap(
      static_cast<std::int32_t>(record_base),
      static_cast<std::int32_t>(header), 0x10U, 0x40,
      lookup_tile(hooks, 0x19AC0U));
  hooks.draw_bitmap(
      static_cast<std::int32_t>(left_tile),
      static_cast<std::int32_t>(header), 0x10U, 0x40,
      lookup_tile(hooks, 0x19EC0U));
  hooks.draw_rectangle(
      static_cast<std::int32_t>(record_base + 0x10U),
      static_cast<std::int32_t>(header),
      static_cast<std::int32_t>(record_base + 0x130U),
      static_cast<std::int32_t>(header + 0x3FU), 0);
  hooks.release_frame();

  const auto mode = use_action_mode == 0U
      ? std::uint8_t{3U}
      : hooks.action_mode(
            reinterpret_cast<const void*>(kActionModeState), nullptr);
  auto* cursor = bytes;
  auto first_page = true;
  while (*cursor != 0U) {
    auto y = 5U;
    if (!first_page) {
      hooks.retain_frame();
      hooks.configure_surface(4U, 0x12U, 0U);
      hooks.draw_rectangle(
          static_cast<std::int32_t>(record_base + 0x10U),
          static_cast<std::int32_t>(header),
          static_cast<std::int32_t>(record_base + 0x130U),
          static_cast<std::int32_t>(header + 0x3FU), 0);
      hooks.release_frame();
    }
    (void)hooks.send_window_message();
    hooks.set_text_state(
        &fixed_text_layout_cursor_492f38().surface, nullptr, 4U);
    hooks.set_text_color(
        &fixed_text_layout_cursor_492f38().surface, nullptr, 0x1FU);
    for (std::uint8_t row = 0U; *cursor != 0U && row < 3U; ++row) {
      const auto consumed = hooks.render_text(
          (record_base + 0x10U) >> 3U,
          as_signed(header + y), cursor, 1);
      cursor += static_cast<std::uint32_t>(consumed);
      y += 0x14U;
    }
    hooks.show_cursor(reinterpret_cast<void*>(kCursorTracker));
    (void)hooks.send_window_message();
    if (mode == 0U) hooks.delay(5);
    else if (mode == 1U) hooks.delay(0x0C);
    else if (mode == 2U) hooks.delay(0x14);
    first_page = false;
  }
  hooks.show_cursor(reinterpret_cast<void*>(kCursorTracker));
}

}  // namespace caocao::native
