#include <caocao/native/action_dialog_list_finalize.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_dialog_finish.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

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

void __fastcall attach_list(
    void* subobject, void*, void* parent) noexcept {
  store_u32_constrain_window_layout_slot_2(
      subobject, static_cast<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(parent)));
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t identifier) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), identifier);
}

void __fastcall attach_item(
    void* subobject, void*, void* item) noexcept {
  store_u32_constrain_window_layout_slot_3(
      subobject, static_cast<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(item)));
}

void __fastcall invoke_primary_update(void* this_field, void* object) noexcept {
  auto* const methods = static_cast<void**>(object);
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(methods[0x28U / sizeof(void*)])(
      this_field, object);
}

void __fastcall prepare_secondary(
    void* subobject, void*, void* parent) noexcept {
  store_u32_default_store_slot_1(
      subobject, static_cast<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(parent)));
}

void __fastcall finish_secondary(void* subobject, void*) noexcept {
  finish_action_dialog(subobject, nullptr);
}

void __cdecl attach_windows(void* first, void* second) noexcept {
  center_action_window(first, second);
}

constexpr ActionDialogListFinalizeDependencies kDefaultDependencies = {
    &attach_list,
    &system_get_dialog_item,
    &attach_item,
    &invoke_primary_update,
    &prepare_secondary,
    &finish_secondary,
    &attach_windows,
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

void __fastcall finalize_action_dialog_list(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto parent = load_value<void*>(receiver, kParentOffset);
  const auto second = load_value<void*>(receiver, kSecondaryWindowOffset);
  auto* const primary = bytes + kPrimarySubobjectOffset;
  hooks.attach_list(primary, nullptr, parent);
  hooks.attach_item(
      primary, nullptr,
      hooks.get_dialog_item(parent, kActionListControl));
  hooks.invoke_primary_update(
      primary, load_value<void*>(receiver, kPrimarySubobjectOffset));
  auto* const secondary = bytes + kSecondarySubobjectOffset;
  hooks.prepare_secondary(secondary, nullptr, parent);
  hooks.finish_secondary(secondary, nullptr);
  hooks.attach_windows(parent, second);
}

}  // namespace caocao::native
