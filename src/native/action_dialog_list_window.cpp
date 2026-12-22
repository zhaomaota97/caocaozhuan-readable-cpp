#include <caocao/native/action_dialog_list_window.hpp>

#include <caocao/native/action_dialog_hit_test.hpp>
#include <caocao/native/action_dialog_list_finalize.hpp>
#include <caocao/native/action_dialog_mouse.hpp>
#include <caocao/native/action_dialog_navigation.hpp>
#include <caocao/native/action_dialog_paint.hpp>
#include <caocao/native/action_dialog_reset.hpp>
#include <caocao/native/action_dialog_selection_notification.hpp>
#include <caocao/native/action_dialog_sizing.hpp>
#include <caocao/native/dialog_value_sync.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x00U;
constexpr std::size_t kPrimaryOffset = 0x08U;
constexpr std::size_t kSecondaryOffset = 0x6a0U;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename Entry>
Entry vtable_entry(void* object, std::size_t index) noexcept {
  auto* const vtable = load_value<void**>(object, 0U);
  return reinterpret_cast<Entry>(vtable[index]);
}

std::uint32_t __fastcall default_dispatch_primary(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  using Entry = std::uint32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
  return vtable_entry<Entry>(subobject, 0x24U / sizeof(void*))(
      subobject, nullptr, window, message, wparam, lparam);
}

void __fastcall default_finalize_list(void* receiver, void*) noexcept {
  finalize_action_dialog_list(receiver, nullptr);
}

std::uint32_t __fastcall default_begin_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t) noexcept {
  return begin_action_dialog_mouse(
      subobject, nullptr, argument, low_parameter);
}

void __cdecl default_reset_overlay() noexcept {
  reset_action_dialog_overlay();
}

void __fastcall default_store_parent(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_1(subobject, value);
}

void __fastcall default_scroll_selection(
    void* subobject, void*, std::int32_t delta) noexcept {
  scroll_action_dialog_selection(subobject, nullptr, delta);
}

std::intptr_t __stdcall default_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return static_cast<std::intptr_t>(
      ::EndDialog(static_cast<HWND>(window), result));
}

void __fastcall default_notify_selection(
    void* subobject, void*, std::uint32_t code, void* window) noexcept {
  notify_action_dialog_selection(
      subobject, nullptr, static_cast<std::int32_t>(code), window);
}

std::uint32_t __fastcall default_paint_item(
    void* subobject, void*, std::uint32_t lparam) noexcept {
  return paint_action_dialog_item_default_paint(
      subobject, nullptr,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)));
}

std::uint32_t __fastcall default_size_list(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return size_action_dialog_list(subobject, nullptr, wparam, lparam);
}

std::uint32_t __fastcall default_update_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t) noexcept {
  return update_action_dialog_mouse(
      subobject, nullptr, argument, low_parameter);
}

void* __stdcall default_get_capture() noexcept {
  return static_cast<void*>(::GetCapture());
}

void __fastcall default_increment_and_release(void* subobject, void*) noexcept {
  increment_and_release_capture(subobject);
}

std::uint8_t __fastcall default_hit_test(void* subobject, void*) noexcept {
  return hit_test_action_dialog_controls(subobject, nullptr);
}

void __fastcall default_left_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint8_t);
  vtable_entry<Entry>(subobject, 2U)(subobject, nullptr, selection);
}

void __fastcall default_right_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint8_t);
  vtable_entry<Entry>(subobject, 3U)(subobject, nullptr, selection);
}

void __fastcall default_decrement(void* subobject, void*) noexcept {
  decrement_positive_u32(subobject);
}

std::uint32_t __fastcall default_dispatch_color(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  using Entry = std::uint32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t);
  return vtable_entry<Entry>(subobject, 0U)(
      subobject, nullptr, wparam, lparam);
}

constexpr ActionDialogListWindowDependencies kDefaultDependencies = {
    &default_dispatch_primary,
    &default_finalize_list,
    &default_begin_mouse,
    &default_reset_overlay,
    &default_store_parent,
    &default_scroll_selection,
    &default_end_dialog,
    &default_notify_selection,
    &default_paint_item,
    &default_size_list,
    &default_update_mouse,
    &default_get_capture,
    &default_increment_and_release,
    &default_hit_test,
    &default_left_up,
    &default_right_up,
    &default_decrement,
    &default_dispatch_color,
};

ActionDialogListWindowDependencies dependencies = kDefaultDependencies;

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

}  // namespace

ActionDialogListWindowDependencies&
action_dialog_list_window_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_list_window_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall handle_action_dialog_list_message(
    void* receiver, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  void* const primary = offset_pointer(receiver, kPrimaryOffset);
  void* const secondary = offset_pointer(receiver, kSecondaryOffset);

  if (message == 0x110U) {
    (void)hooks.dispatch_primary(
        primary, nullptr, window, 0x110U, wparam, 0x5b1U);
    hooks.finalize_list(receiver, nullptr);
    return 0U;
  }

  if (message != 0x138U &&
      hooks.dispatch_primary(
          primary, nullptr, window, message, wparam, lparam) != 0U) {
    return 1U;
  }

  switch (message) {
    case 0x20U:
      return hooks.begin_mouse(
          secondary, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x02U:
      hooks.reset_overlay();
      hooks.store_parent(secondary, nullptr, 0U);
      break;
    case 0x2bU:
      return hooks.paint_item(secondary, nullptr, lparam);
    case 0x2cU:
      return hooks.size_list(secondary, nullptr, wparam, lparam);
    case 0x111U: {
      const auto command = wparam & 0xffffU;
      if (command == 0x403U) {
        hooks.scroll_selection(secondary, nullptr, -1);
      } else if (command == 2U) {
        (void)hooks.end_dialog(
            load_value<void*>(receiver, kWindowOffset), 0);
      } else if (command == 0x404U) {
        hooks.scroll_selection(secondary, nullptr, 1);
      } else if (command == 0x44aU) {
        hooks.notify_selection(
            secondary, nullptr, (wparam >> 16U) & 0xffffU,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)));
      }
      break;
    }
    case 0x138U:
      (void)hooks.dispatch_color(secondary, nullptr, wparam, lparam);
      break;
    case 0x200U:
      return hooks.update_mouse(
          secondary, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x202U:
    case 0x205U:
      if (hooks.get_capture() == window) {
        hooks.increment_and_release(secondary, nullptr);
        const auto selection = hooks.hit_test(secondary, nullptr);
        if (message == 0x202U) {
          hooks.dispatch_left_up(secondary, nullptr, selection);
        } else {
          hooks.dispatch_right_up(secondary, nullptr, selection);
        }
        hooks.decrement(secondary, nullptr);
      }
      break;
    default:
      break;
  }
  return 0U;
}

}  // namespace caocao::native
