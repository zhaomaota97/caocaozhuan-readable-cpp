#include <caocao/native/window_dialog_resize.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/window_client_rectangle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdarg>
#include <cstring>

namespace caocao::native {
namespace {

std::intptr_t __fastcall system_create_dialog(
    void* object, void*, std::uint32_t resource, void* parent) noexcept {
  return create_dynamic_dialog(object, nullptr, resource, parent);
}

std::uint32_t __fastcall system_field_window_dialog_resize_slot_1(
    const void* object, void*) noexcept {
  return field_u32_default_field(object);
}

std::uint32_t __fastcall system_field_window_dialog_resize_slot_2(
    const void* object, void*) noexcept {
  return field_u32_system_field(object);
}

std::uint32_t __fastcall system_field_window_dialog_resize_slot_3(
    const void* object, void*) noexcept {
  return field_u32_default_movement_value(object);
}

std::uint32_t __stdcall system_dialog_base_units() noexcept {
  return ::GetDialogBaseUnits();
}

void* __stdcall system_dialog_item(
    void* window, std::int32_t identifier) noexcept {
  return static_cast<void*>(::GetDlgItem(
      static_cast<HWND>(window), identifier));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __cdecl system_client_rectangle_in_parent(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  return get_client_rectangle_in_parent(
      window, reinterpret_cast<NativeClientRectangle*>(rectangle));
}

std::int32_t __stdcall system_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window),
                        static_cast<HWND>(insert_after), x, y, width, height,
                        flags);
}

void __cdecl system_center_window(void* window, void* anchor) noexcept {
  center_action_window(window, anchor);
}

void __cdecl system_format_window_text(
    void* window, const char* text, ...) noexcept {
  char buffer[256]{};
  va_list arguments;
  va_start(arguments, text);
  auto& hooks = window_dialog_resize_dependencies();
  (void)hooks.vformat(buffer, text, arguments);
  va_end(arguments);
  (void)hooks.set_window_text(window, buffer);
}

int __cdecl system_vformat(
    char* destination, const char* format, va_list arguments) noexcept {
  return ::wvsprintfA(destination, format, arguments);
}

int __stdcall system_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_main_game_window() noexcept {
  return *reinterpret_cast<void* const*>(
      static_cast<std::uintptr_t>(0x004b6a68U));
}

const WindowDialogResizeDependencies kDefaultDependencies{
    &system_create_dialog,
    &system_field_window_dialog_resize_slot_1,
    &system_field_window_dialog_resize_slot_2,
    &system_field_window_dialog_resize_slot_3,
    &system_dialog_base_units,
    &system_dialog_item,
    &system_set_window_position,
    &system_get_window_rectangle,
    &system_get_client_rectangle,
    &system_client_rectangle_in_parent,
    &system_center_window,
    &system_format_window_text,
    &system_vformat,
    &system_set_window_text,
    &system_show_window,
    &system_main_game_window,
};

WindowDialogResizeDependencies dependencies = kDefaultDependencies;

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

}  // namespace

WindowDialogResizeDependencies& window_dialog_resize_dependencies() noexcept {
  return dependencies;
}

void reset_window_dialog_resize_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl format_window_text(
    void* window, const char* format, ...) noexcept {
  char buffer[256];
  va_list arguments;
  va_start(arguments, format);
  auto& hooks = dependencies;
  (void)hooks.vformat(buffer, format, arguments);
  va_end(arguments);
  (void)hooks.set_window_text(window, buffer);
}

void __fastcall resize_help_dialog(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  const auto parent = *reinterpret_cast<void* const*>(
      static_cast<const std::uint8_t*>(receiver) + 0x04U);
  auto* const dialog_object =
      static_cast<std::uint8_t*>(receiver) + 0x0cU;
  (void)hooks.create_dialog(dialog_object, nullptr, 0x15bU, parent);

  auto* created_dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_resize_help_dialog_slot_1(dialog_object, nullptr)));
  (void)hooks.set_window_position(
      created_dialog, nullptr, 0, 0, 0, 0, 5U);

  NativeLayoutRectangle dialog_rectangle{};
  created_dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_resize_help_dialog_slot_1(dialog_object, nullptr)));
  (void)hooks.get_window_rectangle(created_dialog, &dialog_rectangle);
  NativeLayoutRectangle client_rectangle{};
  (void)hooks.get_client_rectangle(parent, &client_rectangle);
  auto* resize_control = hooks.get_dialog_item(parent, 2);
  NativeLayoutRectangle control_rectangle{};
  (void)hooks.get_client_rectangle_in_parent(
      resize_control, &control_rectangle);

  const auto extra_width = subtract_i32(
      subtract_i32(dialog_rectangle.right, dialog_rectangle.left),
      subtract_i32(client_rectangle.right, client_rectangle.left));
  const auto base_unit_y = hooks.get_dialog_base_units() / 0x20000U;
  const auto extra_height = subtract_i32(
      subtract_i32(dialog_rectangle.bottom, dialog_rectangle.top),
      subtract_i32(control_rectangle.top,
                   static_cast<std::int32_t>(base_unit_y)));
  resize_control = hooks.get_dialog_item(parent, 2);
  (void)hooks.set_window_position(
      resize_control, nullptr, add_i32(control_rectangle.left, extra_width),
      add_i32(control_rectangle.top, extra_height), 0, 0, 5U);

  auto* const text_control = hooks.get_dialog_item(parent, 0x59d);
  (void)hooks.get_client_rectangle_in_parent(
      text_control, &dialog_rectangle);
  auto* const positioned_text_control = hooks.get_dialog_item(parent, 0x59d);
  (void)hooks.set_window_position(
      positioned_text_control, nullptr, dialog_rectangle.left,
      add_i32(dialog_rectangle.top, extra_height), 0, 0, 5U);

  (void)hooks.get_window_rectangle(parent, &dialog_rectangle);
  const auto parent_width = add_i32(
      subtract_i32(dialog_rectangle.right, dialog_rectangle.left),
      extra_width);
  const auto parent_height = add_i32(
      subtract_i32(dialog_rectangle.bottom, dialog_rectangle.top),
      extra_height);
  (void)hooks.set_window_position(
      parent, nullptr, 0, 0, parent_width, parent_height, 6U);
  hooks.center_window(parent, hooks.main_game_window());
  const auto field_resize_help_dialog_slot_2 = hooks.field_resize_help_dialog_slot_2(dialog_object, nullptr);
  const auto field_resize_help_dialog_slot_3 = hooks.field_resize_help_dialog_slot_3(dialog_object, nullptr);
  hooks.format_window_text(
      hooks.get_dialog_item(parent, 0x59d),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(0x00486ec8U)),
      field_resize_help_dialog_slot_3, field_resize_help_dialog_slot_2);
  created_dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.field_resize_help_dialog_slot_1(dialog_object, nullptr)));
  (void)hooks.show_window(created_dialog, 5);
}

}  // namespace caocao::native
