#include <caocao/native/action_dialog_window_procedure.hpp>

#include <caocao/native/action_dialog_initialization.hpp>
#include <caocao/native/action_dialog_reset.hpp>
#include <caocao/native/action_dialog_sizing.hpp>
#include <caocao/native/action_dialog_visibility_mode.hpp>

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

void __fastcall default_initialize_46aeb8(void* receiver, void*) noexcept {
  initialize_action_dialog_46aeb8(receiver, nullptr);
}

void __fastcall default_close_46af6e(void* receiver, void*, std::uint8_t mode) noexcept {
  set_action_dialog_visibility_mode_46af6e(receiver, nullptr, mode);
}

void __fastcall default_prepare_44f960(void* subobject, void*, void* value) noexcept {
  native_entry<void(__fastcall*)(void*, void*, void*)>(0x0044F960U)(
      subobject, nullptr, value);
}

void __fastcall default_store_44f960(void* subobject, void*, std::uint32_t value) noexcept {
  native_entry<void(__fastcall*)(void*, void*, std::uint32_t)>(0x0044F960U)(
      subobject, nullptr, value);
}

void __fastcall default_finish_469c60(void* subobject, void*) noexcept {
  native_entry<void(__fastcall*)(void*, void*)>(0x00469C60U)(subobject, nullptr);
}

std::uint32_t __fastcall default_begin_mouse_46a7e8(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept {
  return native_entry<std::uint32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t)>(0x0046A7E8U)(
      subobject, nullptr, argument, low_parameter, high_parameter);
}

void __cdecl default_reset_469e77() noexcept {
  reset_action_dialog_overlay_469e77();
}

std::uint32_t __fastcall default_paint_46a1a3(
    void* subobject, void*, std::uint32_t lparam) noexcept {
  return native_entry<std::uint32_t(__fastcall*)(
      void*, void*, std::uint32_t)>(0x0046A1A3U)(subobject, nullptr, lparam);
}

std::uint32_t __fastcall default_sizing_46a118(
    void* subobject, void*, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  return size_action_dialog_list_46a118(
      subobject, nullptr, wparam, lparam);
}

void __fastcall default_step_469adc(
    void* subobject, void*, std::int32_t delta) noexcept {
  native_entry<void(__fastcall*)(void*, void*, std::int32_t)>(0x00469ADCU)(
      subobject, nullptr, delta);
}

void __fastcall default_notify_469ecb(
    void* subobject, void*, std::uint32_t code, void* window) noexcept {
  native_entry<void(__fastcall*)(void*, void*, std::uint32_t, void*)>(
      0x00469ECBU)(subobject, nullptr, code, window);
}

std::uint32_t __fastcall default_update_mouse_46a852(
    void* subobject, void*, std::uint32_t argument,
    std::uint32_t low_parameter, std::uint32_t high_parameter) noexcept {
  return native_entry<std::uint32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uint32_t)>(0x0046A852U)(
      subobject, nullptr, argument, low_parameter, high_parameter);
}

void* __stdcall default_get_capture() noexcept {
  return native_entry<void*(__stdcall*)()>(0x00486384U)();
}

void __fastcall default_increment_release_46a72e(
    void* subobject, void*) noexcept {
  native_entry<void(__fastcall*)(void*, void*)>(0x0046A72EU)(
      subobject, nullptr);
}

std::uint8_t __fastcall default_hit_test_469b7e(void* subobject, void*) noexcept {
  return native_entry<std::uint8_t(__fastcall*)(void*, void*)>(0x00469B7EU)(
      subobject, nullptr);
}

void __fastcall default_decrement_46a75c(void* subobject, void*) noexcept {
  native_entry<void(__fastcall*)(void*, void*)>(0x0046A75CU)(
      subobject, nullptr);
}

std::uintptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return native_entry<std::uintptr_t(__stdcall*)(
      void*, std::uint32_t, std::uintptr_t, std::intptr_t)>(0x004862F4U)(
      window, message, wparam, lparam);
}

std::intptr_t __stdcall system_end_dialog(void* window, std::intptr_t result) noexcept {
  return native_entry<std::intptr_t(__stdcall*)(void*, std::intptr_t)>(0x004862D4U)(
      window, result);
}

constexpr ActionDialogWindowProcedureDependencies kDefaultDependencies = {
    &default_initialize_46aeb8,
    &default_dispatch_window,
    &default_prepare_44f960,
    &default_store_44f960,
    &default_finish_469c60,
    &default_close_46af6e,
    &default_begin_mouse_46a7e8,
    &default_reset_469e77,
    &default_paint_46a1a3,
    &default_sizing_46a118,
    &default_step_469adc,
    &default_notify_469ecb,
    &default_update_mouse_46a852,
    &default_get_capture,
    &default_increment_release_46a72e,
    &default_hit_test_469b7e,
    &default_decrement_46a75c,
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

std::uint32_t __fastcall action_dialog_window_procedure_46aa02(
    void* receiver, void*, void* window, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto& hooks = dependencies;
  void* const front = offset_pointer(receiver, kFrontOffset);
  void* const back = offset_pointer(receiver, kBackOffset);
  void* const action = offset_pointer(receiver, kActionOffset);

  if (message == 0x110U) {
    hooks.initialize_46aeb8(receiver, nullptr);
    (void)hooks.dispatch_window(back, nullptr, window, 0x110U, wparam, 0x3EBU);
    (void)hooks.dispatch_window(front, nullptr, window, 0x110U, wparam, 0x5B1U);
    hooks.prepare_44f960(
        action, nullptr, load_value<void*>(receiver, 0));
    hooks.finish_469c60(action, nullptr);
    hooks.close_46af6e(receiver, nullptr, 0U);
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
      return hooks.begin_mouse_46a7e8(
          action, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x02U:
      hooks.reset_469e77();
      hooks.store_44f960(action, nullptr, 0U);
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
        hooks.close_46af6e(
            receiver, nullptr, static_cast<std::uint8_t>(result));
      }
      break;
    case 0x2BU:
      return hooks.paint_46a1a3(action, nullptr, lparam);
    case 0x2CU:
      return hooks.sizing_46a118(action, nullptr, wparam, lparam);
    case 0x111U: {
      const auto command = wparam & 0xffffU;
      if (command == 0x403U) {
        hooks.step_469adc(action, nullptr, -1);
      } else if (command == 2U) {
        (void)hooks.end_dialog(load_value<void*>(receiver, 0), 0);
      } else if (command == 0x404U) {
        hooks.step_469adc(action, nullptr, 1);
      } else if (command == 0x44AU) {
        hooks.notify_469ecb(
            action, nullptr, (wparam >> 16U) & 0xffffU,
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(lparam)));
      }
      break;
    }
    case 0x138U:
      (void)hooks.dispatch_color(action, nullptr, wparam, lparam);
      break;
    case 0x200U:
      return hooks.update_mouse_46a852(
          action, nullptr, wparam, lparam & 0xffffU, lparam >> 16U);
    case 0x202U:
    case 0x205U:
      if (hooks.get_capture() == window) {
        hooks.increment_release_46a72e(action, nullptr);
        const auto selection = hooks.hit_test_469b7e(action, nullptr);
        if (message == 0x202U) {
          hooks.dispatch_left_up(action, nullptr, selection);
        } else {
          hooks.dispatch_right_up(action, nullptr, selection);
        }
        hooks.decrement_46a75c(action, nullptr);
      }
      break;
    default:
      break;
  }
  return 0U;
}

}  // namespace caocao::native
