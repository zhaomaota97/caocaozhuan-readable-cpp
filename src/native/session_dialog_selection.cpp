#include <caocao/native/session_dialog_selection.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_layout.hpp>
#include <caocao/native/session_dialog_ui.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {

void __fastcall refresh_session_unit_details(void* object, void*) noexcept;

namespace {

constexpr std::size_t kSelectionByte = 0x08U;
constexpr std::size_t kWindowPointer = 0x88U;
constexpr std::size_t kSelectedCount = 0x108U;
constexpr std::size_t kMaximumCount = 0x10CU;
constexpr std::size_t kItemLimit = 0x110U;
constexpr std::size_t kSelectedItems = 0x28U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t load_byte(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void store_byte(void* object, std::size_t offset, std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

[[maybe_unused]] const char* __fastcall unused_record_text(void*, void*) noexcept {
  return "";
}
constexpr std::uintptr_t kDialogWindow = 0x004b5fe8U;
constexpr std::uintptr_t kGridWindow = 0x004b5fecU;

void* resolved_fixed_window(void* stored, std::uintptr_t address) noexcept {
  if (stored != reinterpret_cast<void*>(address)) return stored;
  std::uintptr_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return reinterpret_cast<void*>(value);
}

void __fastcall default_render_item(
    void* object, void*, std::uint32_t item) noexcept {
  render_session_item(object, item);
}

void __fastcall default_refresh_details(void* object, void* unused) noexcept {
  refresh_session_unit_details(object, unused);
}

std::uint32_t __fastcall default_drawable_column(
    void* object, void*, std::uint32_t item) noexcept {
  return session_drawable_column(object, item);
}

std::uint32_t __fastcall default_drawable_row(
    void* object, void*, std::uint32_t item) noexcept {
  return session_drawable_row(object, item);
}

const char* __fastcall default_record_text(void* record, void*) noexcept {
  return reinterpret_cast<const char*>(copy_nondigits(record));
}

int __cdecl default_string_length(const char* text) noexcept {
  return static_cast<int>(string_length(text));
}

void __cdecl default_select_surface(std::uint32_t surface) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(surface));
}

void __fastcall default_set_text_surface_state(
    void* renderer, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      static_cast<TextLayoutCursor*>(renderer)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_shadow_enabled(
    void* renderer, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(renderer), value);
}

void __fastcall default_set_text_surface_color(
    void* renderer, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      static_cast<TextLayoutCursor*>(renderer)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_shadow_index(
    void* renderer, void*, std::uint32_t value) noexcept {
  set_text_shadow_index(*static_cast<TextLayoutCursor*>(renderer), value);
}

void __fastcall default_set_text_tail_color(
    void* renderer, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(
      static_cast<TextLayoutCursor*>(renderer)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    void* renderer, void*, std::int32_t x, std::int32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(renderer),
               static_cast<std::uint32_t>(x),
               static_cast<std::uint32_t>(y));
}

void __cdecl default_draw_text(void*, const char* text) noexcept {
  draw_formatted_text(nullptr, reinterpret_cast<const std::uint8_t*>(text));
}

std::uint32_t __fastcall default_read_indexed_value(
    void* object, void*, std::uint32_t index) noexcept {
  return indexed_u32(object, index);
}

void __fastcall default_write_indexed_value(
    void* object, void*, std::uint32_t index, std::uint32_t value) noexcept {
  store_indexed_u32_main(object, index, value);
}

std::uint8_t __fastcall default_find_indexed_byte(
    void* object, void*, std::uint32_t value) noexcept {
  return find_indexed_byte_main(object, value);
}

void __fastcall default_play_sound(
    void* state, void*, std::uint32_t sound,
    std::uint32_t restart) noexcept {
  play_sound_reset(
      static_cast<DirectSoundState*>(state),
      static_cast<std::int32_t>(sound),
      static_cast<std::int32_t>(restart));
}

void __fastcall default_draw_unit(
    void* object, void*, std::uint32_t index) noexcept {
  draw_session_unit(object, index);
}

void __fastcall default_draw_unit_with_overlay(
    void* object, void*, std::uint32_t index) noexcept {
  draw_session_unit_with_overlay(object, index);
}

void __fastcall default_update_status(void* object, void*) noexcept {
  update_session_status_text(object);
}

std::uint32_t __fastcall default_can_grow(void* object, void*) noexcept {
  return field_reaches_two_thirds(object);
}

std::uint8_t __fastcall default_grid_hit_test(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  return grid_byte_main_slot_2(object, x, y);
}

std::uint8_t __fastcall default_hit_test(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  return grid_byte_main_slot_1(object, x, y);
}

int __stdcall default_get_cursor_position(SessionDialogPoint* point) noexcept {
  return ::GetCursorPos(reinterpret_cast<POINT*>(point));
}

int __stdcall default_get_window_rectangle(
    void* window, SessionDialogRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

int __stdcall default_screen_to_client(
    void* window, SessionDialogPoint* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

void* __stdcall default_get_dialog_item(void* window, int item) noexcept {
  return ::GetDlgItem(static_cast<HWND>(window), item);
}

int __stdcall default_enable_window(void* window, int enable) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enable);
}

void __fastcall default_apply_selection(
    void* dialog, void* unused, std::uint32_t selection) noexcept {
  apply_session_dialog_selection(dialog, unused, selection);
}

const SessionDialogSelectionDependencies kDefaultDependencies = {
    nullptr,
    nullptr,
    reinterpret_cast<void*>(kDialogWindow),
    reinterpret_cast<void*>(kGridWindow),
    &default_render_item,
    &default_refresh_details,
    &default_drawable_column,
    &default_drawable_row,
    &default_record_text,
    &default_string_length,
    &default_select_surface,
    &default_set_text_surface_state,
    &default_set_text_shadow_enabled,
    &default_set_text_surface_color,
    &default_set_text_shadow_index,
    &default_set_text_tail_color,
    &default_move_text,
    &default_draw_text,
    &default_read_indexed_value,
    &default_write_indexed_value,
    &default_find_indexed_byte,
    &unsigned_saturating_subtract,
    &default_play_sound,
    &default_draw_unit,
    &default_draw_unit_with_overlay,
    &default_update_status,
    &default_can_grow,
    &default_hit_test,
    &default_grid_hit_test,
    &default_apply_selection,
    &default_get_cursor_position,
    &default_get_window_rectangle,
    &default_screen_to_client,
    &default_get_dialog_item,
    &default_enable_window,
};

SessionDialogSelectionDependencies dependencies = kDefaultDependencies;

void* text_renderer(SessionDialogSelectionDependencies& hooks) noexcept {
  return hooks.text_renderer != nullptr
             ? hooks.text_renderer : &fixed_text_layout_cursor();
}

void* sound_receiver(SessionDialogSelectionDependencies& hooks) noexcept {
  return hooks.sound_receiver != nullptr
             ? hooks.sound_receiver : fixed_global_sound_state();
}

}  // namespace

SessionDialogSelectionDependencies&
session_dialog_selection_dependencies() noexcept {
  return dependencies;
}

void reset_session_dialog_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_session_dialog_selection(
    void* dialog, void*, std::uint32_t selection) noexcept {
  auto& hooks = session_dialog_selection_dependencies();
  const auto prior = load_byte(dialog, kSelectionByte);
  const auto requested = static_cast<std::uint8_t>(selection);

  if (prior != 0xFFU && requested != prior) {
    hooks.render_item(dialog, nullptr, prior);
  }
  if (requested == 0xFFU) {
    store_byte(dialog, kSelectionByte, requested);
    return;
  }
  if (static_cast<std::uint32_t>(requested) < load_u32(dialog, kItemLimit)) {
    if (requested != prior) {
      store_byte(dialog, kSelectionByte, requested);
      hooks.refresh_details(dialog, nullptr);
    }
    return;
  }

  const auto column = hooks.drawable_column(dialog, nullptr, requested);
  const auto row = hooks.drawable_row(dialog, nullptr, requested);
  const auto table_address = load_u32(dialog, 0U);
  const auto record_address = load_u32(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(table_address) +
          static_cast<std::uint32_t>(requested) * 4U),
      0U);
  auto* const record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address));

  hooks.select_surface(7U);
  const char* const first_text = hooks.record_text(record, nullptr);
  const auto length = static_cast<std::uint32_t>(
      hooks.string_length(first_text));
  hooks.move_text(
      text_renderer(hooks), nullptr,
      static_cast<std::int32_t>((column >> 3U) + ((7U - length) >> 1U)),
      static_cast<std::int32_t>(row + 0x30U));
  hooks.set_text_surface_state(text_renderer(hooks), nullptr, 4U);
  hooks.set_text_shadow_enabled(text_renderer(hooks), nullptr, 1U);
  hooks.set_text_surface_color(text_renderer(hooks), nullptr, 0x12U);
  hooks.set_text_shadow_index(text_renderer(hooks), nullptr, 0x28U);
  hooks.set_text_tail_color(text_renderer(hooks), nullptr, 0U);
  const char* const second_text = hooks.record_text(record, nullptr);
  hooks.draw_text(text_renderer(hooks), second_text);
  hooks.set_text_shadow_index(text_renderer(hooks), nullptr, 0x1FU);
  hooks.set_text_shadow_enabled(text_renderer(hooks), nullptr, 0U);
  hooks.select_surface(0U);

  if (load_byte(dialog, kSelectionByte) != requested) {
    store_byte(dialog, kSelectionByte, requested);
    hooks.refresh_details(dialog, nullptr);
  }
}

void __fastcall toggle_session_dialog_selection(
    void* dialog, void* unused, std::uint32_t selection) noexcept {
  auto& hooks = session_dialog_selection_dependencies();
  if (hooks.read_indexed_value(dialog, nullptr, selection) == 0U) {
    if (load_u32(dialog, kSelectedCount) < load_u32(dialog, kMaximumCount)) {
      hooks.play_sound(sound_receiver(hooks), nullptr, 0x0FU, 1U);
      hooks.write_indexed_value(dialog, nullptr, selection, 1U);
      store_byte(dialog, kSelectedItems + load_u32(dialog, kSelectedCount),
                 static_cast<std::uint8_t>(selection));
      hooks.draw_unit_with_overlay(
          dialog, nullptr, load_u32(dialog, kSelectedCount));
      store_u32(dialog, kSelectedCount,
                load_u32(dialog, kSelectedCount) + 1U);
    }
  } else {
    hooks.play_sound(sound_receiver(hooks), nullptr, 1U, 1U);
    hooks.write_indexed_value(dialog, nullptr, selection, 0U);
    auto index = static_cast<std::uint32_t>(
        hooks.find_indexed_byte(dialog, nullptr, selection));
    if (index == 0xFFU) return;

    while (index < load_u32(dialog, kSelectedCount) - 1U) {
      store_byte(dialog, kSelectedItems + index,
                 load_byte(dialog, kSelectedItems + index + 1U));
      hooks.draw_unit_with_overlay(dialog, nullptr, index);
      ++index;
    }
    const auto new_count =
        hooks.subtract_u32(load_u32(dialog, kSelectedCount), 1U);
    store_u32(dialog, kSelectedCount, new_count);
    store_byte(dialog, kSelectedItems + new_count, 0xFFU);
    hooks.draw_unit(dialog, nullptr, new_count);
  }

  hooks.update_status(dialog, nullptr);
  hooks.render_item(dialog, nullptr, selection);

  SessionDialogPoint point{};
  hooks.get_cursor_position(&point);
  void* const dialog_window =
      resolved_fixed_window(hooks.dialog_window, kDialogWindow);
  void* const grid_window =
      resolved_fixed_window(hooks.grid_window, kGridWindow);
  SessionDialogRectangle rectangle{};
  hooks.get_window_rectangle(dialog_window, &rectangle);
  std::uint8_t hit = 0xFFU;
  if (point.x < rectangle.left || point.x >= rectangle.right ||
      point.y < rectangle.top || point.y >= rectangle.bottom) {
    hooks.screen_to_client(grid_window, &point);
    hit = hooks.hit_test(
        dialog, nullptr, static_cast<std::uint32_t>(point.x),
        static_cast<std::uint32_t>(point.y));
  } else {
    hooks.screen_to_client(dialog_window, &point);
    hit = hooks.grid_hit_test(
        dialog, nullptr, static_cast<std::uint32_t>(point.x),
        static_cast<std::uint32_t>(point.y));
  }
  hooks.apply_selection(dialog, unused, hit);

  int enabled = 0;
  if (load_u32(dialog, kSelectedCount) != 0U) {
    enabled = hooks.can_grow(dialog, nullptr) ? 1 : 0;
  }
  void* const control =
      hooks.get_dialog_item(load_pointer(dialog, kWindowPointer), 1);
  hooks.enable_window(control, enabled);
}

}  // namespace caocao::native
