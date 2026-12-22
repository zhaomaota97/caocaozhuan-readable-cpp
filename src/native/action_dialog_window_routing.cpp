#include <caocao/native/action_dialog_window_routing.hpp>

#include <caocao/native/action_dialog_mode_toggle.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x00U;
constexpr std::size_t kPrimaryOffset = 0x0CU;
constexpr std::size_t kSecondaryOffset = 0x6A0U;
constexpr std::size_t kVtableDispatchOffset = 0x24U;
constexpr std::uint32_t kInitializeMessage = 0x0110U;
constexpr std::uint32_t kDeviceChangeMessage = 0x004EU;
constexpr std::uint32_t kCommandMessage = 0x0111U;
constexpr std::uint32_t kModeQueryMessage = 0x130BU;
constexpr std::int32_t kDeviceMarker = static_cast<std::int32_t>(0xFFFFFDD9U);

void __fastcall default_initialize(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046B931U))(
      receiver, nullptr);
}

std::int32_t __fastcall dispatch_vtable_24(
    void* subobject, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, void* lparam) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, std::uintptr_t, void*);
  const auto* subobject_bytes = static_cast<void* const*>(subobject);
  const auto* const vtable = static_cast<void* const*>(subobject_bytes[0]);
  const auto function = reinterpret_cast<Entry>(
      vtable[kVtableDispatchOffset / sizeof(void*)]);
  return function(subobject, nullptr, window, message, wparam, lparam);
}

void __fastcall default_store_reset_list_control_procedure_dependencies_slot_1(
    void* subobject, void*, std::uint32_t value) noexcept {
  store_u32_default_store_slot_2(subobject, value);
}

void __fastcall default_toggle(
    void* receiver, void*, std::uint32_t mode) noexcept {
  toggle_action_dialog_mode(receiver, nullptr, mode);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::int32_t __stdcall default_end_dialog(
    void* dialog, std::int32_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(dialog), result);
}

constexpr ActionDialogWindowRoutingDependencies kDefaultDependencies = {
    &default_initialize,
    &dispatch_vtable_24,
    &dispatch_vtable_24,
    &default_store_reset_list_control_procedure_dependencies_slot_1,
    &default_toggle,
    &default_send_message,
    &default_end_dialog,
};

ActionDialogWindowRoutingDependencies dependencies = kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
T load_value_at(const void* pointer) noexcept {
  T value{};
  std::memcpy(&value, pointer, sizeof(value));
  return value;
}

}  // namespace

ActionDialogWindowRoutingDependencies&
action_dialog_window_routing_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_window_routing_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall route_action_dialog_window_message(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, void* lparam) noexcept {
  auto& hooks = dependencies;
  auto* const primary = static_cast<std::uint8_t*>(receiver) + kPrimaryOffset;
  auto* const secondary =
      static_cast<std::uint8_t*>(receiver) + kSecondaryOffset;

  if (message == kInitializeMessage) {
    hooks.initialize_action_dialog_window_routing_dependencies(receiver, unused_edx);
    (void)hooks.dispatch_primary(
        primary, unused_edx, window, message, wparam,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x5B1U)));
    (void)hooks.dispatch_secondary(
        secondary, unused_edx, window, message, wparam,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x3EBU)));
    hooks.store_action_dialog_constructor_dependencies_slot_1(
        primary, unused_edx,
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(secondary)));
    hooks.toggle_route_action_dialog_window_message(receiver, unused_edx, 0U);
    return 0U;
  }

  if (hooks.dispatch_primary(
          primary, unused_edx, window, message, wparam, lparam) != 0) {
    return 1U;
  }
  if (hooks.dispatch_secondary(
          secondary, unused_edx, window, message, wparam, lparam) != 0) {
    return 1U;
  }

  if (message == kDeviceChangeMessage) {
    const auto marker = load_value_at<std::int32_t>(
        static_cast<const std::uint8_t*>(lparam) + 8U);
    if (marker == kDeviceMarker) {
      void* const source = load_value_at<void*>(lparam);
      const auto result = hooks.send_message(
          source, kModeQueryMessage, 0U, 0);
      hooks.toggle_route_action_dialog_window_message(
          receiver, unused_edx,
          static_cast<std::uint32_t>(
              static_cast<std::uint8_t>(result)));
    }
  } else if (message == kCommandMessage &&
             (wparam & 0xFFFFU) == 2U) {
    (void)hooks.end_dialog(
        load_value<void*>(receiver, kDialogOffset), 0);
  }
  return 0U;
}

}  // namespace caocao::native
