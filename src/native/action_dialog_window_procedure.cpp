#include <caocao/native/action_dialog_window_procedure.hpp>

#include <caocao/native/action_dialog_initialization.hpp>
#include <caocao/native/action_dialog_finish.hpp>
#include <caocao/native/action_dialog_hit_test.hpp>
#include <caocao/native/action_dialog_mouse.hpp>
#include <caocao/native/action_dialog_navigation.hpp>
#include <caocao/native/action_dialog_paint.hpp>
#include <caocao/native/action_dialog_reset.hpp>
#include <caocao/native/action_dialog_selection_notification.hpp>
#include <caocao/native/action_dialog_sizing.hpp>
#include <caocao/native/action_dialog_visibility_mode.hpp>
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

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kFrontOffset = 0x0cU;
constexpr std::size_t kBackOffset = 0xe0U;
constexpr std::size_t kActionOffset = 0x1b0U;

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

void* offset_pointer(void* object, std::size_t offset) noexcept {
  return static_cast<std::uint8_t*>(object) + offset;
}

template <typename Entry>
Entry vtable_entry(void* object, std::size_t index) noexcept {
  auto* const vtable = load_value<void**>(object, 0);
  return reinterpret_cast<Entry>(vtable[index]);
}

std::uint32_t __fastcall default_dispatch_window(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*, void*, std::uint32_t,
                                           std::uint32_t, std::uint32_t);
  return vtable_entry<Entry>(subobject, 0x24U / sizeof(void*))(
      subobject, nullptr, window, message, wparam, lparam);
}

std::uint32_t __fastcall default_dispatch_color(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t,
                                           std::uint32_t);
  return vtable_entry<Entry>(subobject, 0)(subobject, nullptr, wparam, lparam);
}

void __fastcall default_dispatch_left_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint8_t);
  vtable_entry<Entry>(subobject, 2)(subobject, nullptr, selection);
}

void __fastcall default_dispatch_right_up(
    void* subobject, void*, std::uint8_t selection) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint8_t);
  vtable_entry<Entry>(subobject, 3)(subobject, nullptr, selection);
}

template <typename Function>
Function native_entry(std::uintptr_t address) noexcept {
  return reinterpret_cast<Function>(address);
}

void __fastcall default_initialize_action_dialog_window_procedure(void* receiver, void*) noexcept {
  initialize_action_dialog_default_initialize(receiver, nullptr);
}

void __fastcall default_close(void* receiver, void*, std::uint8_t mode) noexcept {
  set_action_dialog_visibility_mode(receiver, nullptr, mode);
}

void __fastcall default_prepare(void* subobject, void*, void* value) noexcept {
  store_u32_default_store_slot_1(
      subobject,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(value)));
}

void __fastcall default_store_action_dialog_window_procedure(void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_1(subobject, value);
}

void __fastcall default_finish(void* subobject, void*) noexcept {
  finish_action_dialog(subobject, nullptr);
}

std::uint32_t __fastcall default_begin_mouse(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t) noexcept {
  return begin_action_dialog_mouse(
      subobject, nullptr, argument, low_parameter);
}

void __cdecl default_reset_action_dialog_window_procedure() noexcept {
  reset_action_dialog_overlay();
}

std::uint32_t __fastcall default_paint(
    void* subobject, void*, std::uint32_t lparam) noexcept {
  return paint_action_dialog_item_default_paint(
      subobject, nullptr, reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(lparam)));
}

std::uint32_t __fastcall default_sizing(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return size_action_dialog_list(
      subobject, nullptr, wparam, lparam);
}

void __fastcall default_step(
    void* subobject, void*, std::int32_t delta) noexcept {
  scroll_action_dialog_selection(subobject, nullptr, delta);
}

void __fastcall default_notify(
    void* subobject, void*, std::uint32_t code, void* window) noexcept {
  notify_action_dialog_selection(
      subobject, nullptr, static_cast<std::int32_t>(code), window);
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

void __fastcall default_increment_release(
    void* subobject, void*) noexcept {
  increment_and_release_capture(subobject);
}

std::uint8_t __fastcall default_hit_test(void* subobject, void*) noexcept {
  return hit_test_action_dialog_controls(subobject, nullptr);
}

void __fastcall default_decrement(void* subobject, void*) noexcept {
  decrement_positive_u32(subobject);
}

std::uintptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::uintptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

std::intptr_t __stdcall system_end_dialog(void* window, std::intptr_t result) noexcept {
  return static_cast<std::intptr_t>(
      ::EndDialog(static_cast<HWND>(window), result));
}

constexpr ActionDialogWindowProcedureDependencies kDefaultDependencies = {
    &default_initialize_action_dialog_window_procedure,
    &default_dispatch_window,
    &default_prepare,
    &default_store_action_dialog_window_procedure,
    &default_finish,
    &default_close,
    &default_begin_mouse,
    &default_reset_action_dialog_window_procedure,
    &default_paint,
    &default_sizing,
    &default_step,
    &default_notify,
    &default_update_mouse,
    &default_get_capture,
    &default_increment_release,
    &default_hit_test,
    &default_decrement,
    &default_dispatch_color,
    &default_dispatch_left_up,
    &default_dispatch_right_up,
    &system_send_message,
    &system_end_dialog,
};

ActionDialogWindowProcedureDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogWindowProcedureDependencies&
action_dialog_window_procedure_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_window_procedure_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_dialog_window_procedure(
    void* receiver, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  void* const front = offset_pointer(receiver, kFrontOffset);
  void* const back = offset_pointer(receiver, kBackOffset);
  void* const action = offset_pointer(receiver, kActionOffset);

  if (message == 0x110U) {
    hooks.initialize_action_dialog_window_procedure_dependencies(receiver, nullptr);
    (void)hooks.dispatch_window(back, nullptr, window, 0x110U, wparam, 0x3EBU);
    (void)hooks.dispatch_window(front, nullptr, window, 0x110U, wparam, 0x5B1U);
    hooks.prepare_action_dialog_window_procedure_dependencies(
        action, nullptr, load_value<void*>(receiver, 0));
    hooks.finish_action_dialog_window_procedure_dependencies(action, nullptr);
    hooks.close_action_dialog_window_procedure_dependencies(receiver, nullptr, 0U);
    return 0U;
  }

  if (hooks.dispatch_window(front, nullptr, window, message, wparam, lparam) != 0U) {
    return 1U;
  }
  if (hooks.dispatch_window(back, nullptr, window, message, wparam, lparam) != 0U) {
    return 1U;
  }

  switch (message) {
    case 0x20U:
      return hooks.begin_mouse(
          action, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x02U:
      hooks.reset_action_dialog_window_procedure();
      hooks.store_toggle_status_ui(action, nullptr, 0U);
      break;
    case 0x4EU:
      if (load_value<std::uint32_t>(
              reinterpret_cast<const void*>(static_cast<std::uintptr_t>(lparam)),
              8U) == 0xFFFFFDD9U) {
        const auto result = hooks.send_message(
            load_value<void*>(
                reinterpret_cast<const void*>(static_cast<std::uintptr_t>(lparam)),
                0U),
            0x130BU, 0U, 0);
        hooks.close_action_dialog_window_procedure_dependencies(
            receiver, nullptr, static_cast<std::uint8_t>(result));
      }
      break;
    case 0x2BU:
      return hooks.paint(action, nullptr, lparam);
    case 0x2CU:
      return hooks.sizing(action, nullptr, wparam, lparam);
    case 0x111U: {
      const auto command = wparam & 0xffffU;
      if (command == 0x403U) {
        hooks.step(action, nullptr, -1);
      } else if (command == 2U) {
        (void)hooks.end_dialog(load_value<void*>(receiver, 0), 0);
      } else if (command == 0x404U) {
        hooks.step(action, nullptr, 1);
      } else if (command == 0x44AU) {
        hooks.notify_action_dialog_window_procedure_dependencies(
            action, nullptr, (wparam >> 16U) & 0xffffU,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)));
      }
      break;
    }
    case 0x138U:
      (void)hooks.dispatch_color(action, nullptr, wparam, lparam);
      break;
    case 0x200U:
      return hooks.update_mouse(
          action, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x202U:
    case 0x205U:
      if (hooks.get_capture() == window) {
        hooks.increment_release(action, nullptr);
        const auto selection = hooks.hit_test(action, nullptr);
        if (message == 0x202U) {
          hooks.dispatch_left_up(action, nullptr, selection);
        } else {
          hooks.dispatch_right_up(action, nullptr, selection);
        }
        hooks.decrement_action_dialog_window_procedure_dependencies(action, nullptr);
      }
      break;
    default:
      break;
  }
  return 0U;
}

}  // namespace caocao::native
