#include <caocao/native/action_dialog_value_initialization.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/exact_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kFirstWindowOffset = 0x00U;
constexpr std::size_t kSecondWindowOffset = 0x04U;
constexpr std::size_t kPrimaryListSubobjectOffset = 0x778U;
constexpr std::uintptr_t kFixedStateAddress = 0x004B0770U;
constexpr std::uintptr_t kConfigurationTable = 0x00486C78U;

void __cdecl attach_action_dialog_value_initialization_dependencies(void* first, void* second) noexcept {
  center_action_window(first, second);
}

std::uint32_t __fastcall query_action_dialog_initialization_dependencies(const void* object, void*) noexcept {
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

void __fastcall attach_subobject(
    void* subobject, void*, void* window) noexcept {
  install_window_tracker(
      subobject, nullptr, static_cast<std::uint32_t>(
                              reinterpret_cast<std::uintptr_t>(window)));
}

void __cdecl configure_action_dialog_initialization_dependencies(
    void* window, const void* table, const void** handles) noexcept {
  layout_window_columns(
      window, static_cast<const char* const*>(table),
      static_cast<const void* const*>(handles));
}

constexpr ActionDialogValueInitializationDependencies kDefaultDependencies = {
    &attach_action_dialog_value_initialization_dependencies,
    &query_action_dialog_initialization_dependencies,
    &system_set_dialog_item_int,
    &system_get_dialog_item,
    &attach_subobject,
    &configure_action_dialog_initialization_dependencies,
};

ActionDialogValueInitializationDependencies dependencies =
    kDefaultDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[offset + index];
  }
  return value;
}

}  // namespace

ActionDialogValueInitializationDependencies&
action_dialog_value_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_value_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_action_dialog_values(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto first = load_value<void*>(receiver, kFirstWindowOffset);
  hooks.attach_action_dialog_value_initialization_dependencies(
      first, load_value<void*>(receiver, kSecondWindowOffset));
  const auto value = hooks.query_action_dialog_initialization_dependencies(
      reinterpret_cast<const void*>(kFixedStateAddress), nullptr);
  (void)hooks.set_dialog_item_int(first, 0x475, value, 0);
  hooks.attach_subobject(
      bytes + kPrimaryListSubobjectOffset, nullptr,
      hooks.get_dialog_item(first, 0x56e));
  std::array<const void*, 2> handles = {
      hooks.get_dialog_item(first, 0x5b1),
      hooks.get_dialog_item(first, 0x3eb),
  };
  hooks.configure_action_dialog_initialization_dependencies(
      hooks.get_dialog_item(first, 0x56e),
      reinterpret_cast<const void*>(kConfigurationTable), handles.data());
}

}  // namespace caocao::native
