#include <caocao/native/action_dialog_list_finalize.hpp>

#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kParentOffset = 0x00U;
constexpr std::size_t kSecondaryWindowOffset = 0x04U;
constexpr std::size_t kPrimarySubobjectOffset = 0x08U;
constexpr std::size_t kSecondarySubobjectOffset = 0x6a0U;
constexpr std::int32_t kActionListControl = 0x5b1;

void __fastcall attach_list_472880(
    void* subobject, void*, void* parent) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00472880U))(
      subobject, nullptr, parent);
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void __fastcall attach_item_4728a0(
    void* subobject, void*, void* item) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004728A0U))(
      subobject, nullptr, item);
}

void __fastcall invoke_primary_update(void* this_field, void* object) noexcept {
  auto* const methods = static_cast<void**>(object);
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(methods[0x28U / sizeof(void*)])(
      this_field, object);
}

void __fastcall prepare_secondary_44f960(
    void* subobject, void*, void* parent) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0044F960U))(
      subobject, nullptr, parent);
}

void __fastcall finish_secondary_469c60(void* subobject, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00469C60U))(
      subobject, nullptr);
}

void __cdecl attach_windows_4623a6(void* first, void* second) noexcept {
  using Entry = void(__cdecl*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004623A6U))(
      first, second);
}

constexpr ActionDialogListFinalizeDependencies kDefaultDependencies = {
    &attach_list_472880,
    &system_get_dialog_item,
    &attach_item_4728a0,
    &invoke_primary_update,
    &prepare_secondary_44f960,
    &finish_secondary_469c60,
    &attach_windows_4623a6,
};

ActionDialogListFinalizeDependencies dependencies = kDefaultDependencies;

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

ActionDialogListFinalizeDependencies&
action_dialog_list_finalize_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_list_finalize_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall finalize_action_dialog_list_46c43a(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto parent = load_value<void*>(receiver, kParentOffset);
  const auto second = load_value<void*>(receiver, kSecondaryWindowOffset);
  auto* const primary = bytes + kPrimarySubobjectOffset;
  hooks.attach_list_472880(primary, nullptr, parent);
  hooks.attach_item_4728a0(
      primary, nullptr,
      hooks.get_dialog_item(parent, kActionListControl));
  hooks.invoke_primary_update(
      primary, load_value<void*>(receiver, kPrimarySubobjectOffset));
  auto* const secondary = bytes + kSecondarySubobjectOffset;
  hooks.prepare_secondary_44f960(secondary, nullptr, parent);
  hooks.finish_secondary_469c60(secondary, nullptr);
  hooks.attach_windows_4623a6(parent, second);
}

}  // namespace caocao::native
