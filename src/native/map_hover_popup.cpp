#include <caocao/native/map_hover_popup.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/popup_text_body.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/status_record_word_accessors.hpp>
#include <caocao/native/window_object_state.hpp>
#include <caocao/native/window_scrollbar.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kAnchorX = 0x00U;
constexpr std::size_t kAnchorY = 0x04U;
constexpr std::size_t kHiddenMarker = 0x08U;
constexpr std::size_t kPopupText = 0x0cU;
constexpr std::uint32_t kActionStateObject = 0x004b0770U;
constexpr std::uint32_t kInteractionObject = 0x00497fb0U;
constexpr std::uint32_t kMapObject = 0x004b4250U;
constexpr std::int32_t kShowWindow = 5;
constexpr std::int32_t kTopMargin = 0x28;
constexpr std::int32_t kPopupOffset = 0x20;
constexpr std::int32_t kPopupLeftShift = 0x28;
constexpr std::int32_t kAnchorRadius = 8;
constexpr std::uint8_t kEmptyText[] = {0};

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void* __cdecl default_look_up_record(std::uint16_t record_index) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address(record_index)));
}

std::uint32_t __fastcall default_read_record_field_04(
    void* record, void*) noexcept {
  return read_status_record_field_04(record);
}

std::uint32_t __fastcall default_read_record_field_06(
    void* record, void*) noexcept {
  return read_status_record_field_06(record);
}

std::uint32_t __fastcall default_read_record_field_08(
    void* record, void*) noexcept {
  return field_u16_sort_status_objects_slot_4(record);
}

void __cdecl default_transform_coordinates(
    std::uint16_t* x, std::uint16_t* y,
    std::uint32_t layer) noexcept {
  transform_map_coordinates(x, y, layer);
}

std::int32_t __stdcall default_game_client_rectangle(
    void* window, MapHoverPopupRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall default_text_length(const void* text) noexcept {
  return ::lstrlenA(static_cast<LPCSTR>(text));
}

std::uint16_t __fastcall default_action_phase(void* object, void*) noexcept {
  return field_u16_invoke_slot_2(object);
}

void __fastcall default_hide_popup(void* object, void*) noexcept {
  hide_main_window_if_unmarked(object, nullptr);
}

void __fastcall default_draw_popup_frame(void* object, void*) noexcept {
  draw_window_object_frame(object, nullptr);
}

std::int32_t __fastcall default_draw_popup_body(
    void*, void*, const std::uint8_t* text,
    std::int32_t text_length) noexcept {
  return draw_popup_text_body(text, text_length);
}

std::uint32_t __fastcall default_popup_interaction(
    void* object, void*) noexcept {
  return scrollbar_interaction_state(object, nullptr);
}

std::int32_t __cdecl default_compare_text(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return compare_native_strings(left, right);
}

std::uint32_t __fastcall default_map_width(void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint8_t* __cdecl default_copy_text(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  return copy_c_string(destination, source);
}

std::int32_t __stdcall default_move_window(
    void* window, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t repaint) noexcept {
  return ::MoveWindow(static_cast<HWND>(window), x, y, width, height,
                      repaint);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return get_show_window_entry()(window, command);
}

std::int32_t __stdcall default_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

void* __cdecl default_read_game_window() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_handle()));
}

void* __cdecl default_read_popup_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      auxiliary_window_snapshot().popup_window_auxiliary_window_snapshot));
}

std::int32_t __cdecl default_popup_height() noexcept {
  return window_object_control_dependencies().frame_height;
}

MapHoverPopupDependencies make_default_dependencies() noexcept {
  return {
      &default_look_up_record,
      &default_read_record_field_04,
      &default_read_record_field_06,
      &default_read_record_field_08,
      &default_transform_coordinates,
      &default_game_client_rectangle,
      &default_text_length,
      &default_action_phase,
      &default_hide_popup,
      &default_draw_popup_frame,
      &default_draw_popup_body,
      &default_popup_interaction,
      &default_compare_text,
      &default_map_width,
      &default_copy_text,
      &default_move_window,
      &default_show_window,
      &default_update_window,
      &default_read_game_window,
      &default_read_popup_window,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kActionStateObject)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kInteractionObject)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kMapObject)),
      &default_popup_height,
  };
}

MapHoverPopupDependencies dependencies = make_default_dependencies();

void hide_and_clear(
    MapHoverPopupDependencies& access, void* object) noexcept {
  access.hide_popup(object, nullptr);
  (void)access.copy_text(
      static_cast<std::uint8_t*>(object) + kPopupText, kEmptyText);
}

}  // namespace

MapHoverPopupDependencies& map_hover_popup_dependencies() noexcept {
  return dependencies;
}

void reset_map_hover_popup_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __fastcall update_map_hover_popup(
    void* object, void*, const std::uint8_t* text,
    std::uint16_t record_index) noexcept {
  auto& access = map_hover_popup_dependencies();
  void* const record = access.look_up_record(record_index);
  auto x = static_cast<std::uint16_t>(
      access.read_record_field_04(record, nullptr));
  auto y = static_cast<std::uint16_t>(
      access.read_record_field_06(record, nullptr));
  const auto layer = access.read_record_field_08(record, nullptr);
  access.transform_coordinates(&x, &y, layer);

  MapHoverPopupRectangle client{};
  (void)access.game_client_rectangle(
      access.read_game_window(), &client);
  const auto text_size = access.text_length(text);
  const auto signed_x = static_cast<std::int32_t>(x);
  const auto signed_y = static_cast<std::int32_t>(y);
  if (text_size == 0) {
    hide_and_clear(access, object);
    return;
  }
  const auto phase =
      access.action_phase(access.action_state_object, nullptr);
  if (phase == 0U || signed_y < kTopMargin ||
      signed_x < client.left || client.right < signed_x ||
      client.bottom < signed_y) {
    hide_and_clear(access, object);
    return;
  }

  access.draw_popup_frame(object, nullptr);
  const auto body_width =
      access.draw_popup_body(object, nullptr, text, text_size);
  if (access.popup_interaction(access.interaction_object, nullptr) == 1U) {
    access.hide_popup(object, nullptr);
    return;
  }

  const auto anchor_x = static_cast<std::int32_t>(
      load_value<std::uint32_t>(object, kAnchorX));
  const auto anchor_y = static_cast<std::int32_t>(
      load_value<std::uint32_t>(object, kAnchorY));
  if (anchor_x <= signed_x + kAnchorRadius &&
      signed_x - kAnchorRadius <= anchor_x &&
      anchor_y <= signed_y + kAnchorRadius &&
      signed_y - kAnchorRadius <= anchor_y &&
      access.compare_text(
          text, static_cast<const std::uint8_t*>(object) + kPopupText) == 0) {
    return;
  }

  access.hide_popup(object, nullptr);
  const auto map_width = static_cast<std::int32_t>(
      access.map_width(access.map_object, nullptr));
  const auto popup_right_limit = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(map_width) -
      static_cast<std::uint32_t>(body_width) -
      static_cast<std::uint32_t>(kPopupOffset));
  if (popup_right_limit <= signed_x) {
    x = static_cast<std::uint16_t>(
        static_cast<std::uint32_t>(x) -
        static_cast<std::uint32_t>(body_width) -
        static_cast<std::uint32_t>(kPopupLeftShift));
  }
  if (signed_y - kPopupOffset < kTopMargin) {
    y = static_cast<std::uint16_t>(
        static_cast<std::uint32_t>(y) +
        static_cast<std::uint32_t>(
            kTopMargin - (signed_y - kPopupOffset)));
  }

  const auto popup = access.read_popup_window();
  (void)access.move_window(
      popup,
      static_cast<std::int32_t>(x) + kPopupOffset,
      static_cast<std::int32_t>(y) - kPopupOffset,
      body_width, access.popup_height(), 0);
  if (load_value<std::uint32_t>(object, kHiddenMarker) == 0U) return;

  (void)access.show_window(popup, kShowWindow);
  store_value<std::uint32_t>(object, kHiddenMarker, 0U);
  auto* const destination =
      static_cast<std::uint8_t*>(object) + kPopupText;
  (void)access.copy_text(destination, kEmptyText);
  (void)access.copy_text(destination, text);
  (void)access.update_window(popup);
}

}  // namespace caocao::native
