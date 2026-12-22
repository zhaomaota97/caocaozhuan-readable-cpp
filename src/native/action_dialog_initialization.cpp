#include <caocao/native/action_dialog_initialization.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_dialog_content.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kOwnerOffset = 0x00U;
constexpr std::size_t kAnchorOffset = 0x04U;
constexpr std::size_t kListSubobjectOffset = 0x27cU;
constexpr std::uintptr_t kFixedStateAddress = 0x004B0770U;
constexpr std::uintptr_t kConfigurationTable = 0x00486C60U;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __cdecl center(void* window, void* anchor) noexcept {
  center_action_window(window, anchor);
}

std::uint32_t __fastcall query_action_dialog_initialization_dependencies(
    const void* object, void*) noexcept {
  return read_available_action_value(object);
}

std::int32_t __stdcall system_set_dialog_item_int(
    void* dialog, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), identifier, value,
                         signed_value);
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void __fastcall attach_action_dialog_initialization_dependencies(
    void* subobject, void* unused_edx, void* window) noexcept {
  install_window_tracker(
      subobject, unused_edx, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window)));
}

void __cdecl configure_action_dialog_initialization_dependencies(
    void* window, const void* table, const void** handles) noexcept {
  layout_window_columns(
      window, static_cast<const char* const*>(table),
      static_cast<const void* const*>(handles));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

constexpr ActionDialogInitializationDependencies kDefaultDependencies = {
    &center,
    &query_action_dialog_initialization_dependencies,
    &system_set_dialog_item_int,
    &system_get_dialog_item,
    &attach_action_dialog_initialization_dependencies,
    &configure_action_dialog_initialization_dependencies,
    &system_send_message,
};

ActionDialogInitializationDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogInitializationDependencies&
action_dialog_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_dialog_default_initialize(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  auto* const owner = reinterpret_cast<void*>(
      load_pointer(receiver, kOwnerOffset));
  auto* const anchor = reinterpret_cast<void*>(
      load_pointer(receiver, kAnchorOffset));
  hooks.center(owner, anchor);
  const auto value = hooks.query_action_dialog_initialization_dependencies(
      reinterpret_cast<const void*>(kFixedStateAddress), nullptr);
  (void)hooks.set_dialog_item_int(owner, 0x475, value, 0);
  void* const list_control = hooks.get_dialog_item(owner, 0x56d);
  hooks.attach_action_dialog_initialization_dependencies(
      bytes + kListSubobjectOffset, nullptr, list_control);
  std::array<const void*, 2> handles = {
      hooks.get_dialog_item(owner, 0x5b1),
      hooks.get_dialog_item(owner, 0x3eb),
  };
  hooks.configure_action_dialog_initialization_dependencies(
      list_control, reinterpret_cast<const void*>(kConfigurationTable),
      handles.data());
  (void)hooks.send_message(list_control, 0x130cU, 0, 0);
}

}  // namespace caocao::native
