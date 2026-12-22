#include <caocao/native/action_dialog_selection_dispatch.hpp>

#include <caocao/native/action_dialog_affordability.hpp>
#include <caocao/native/action_dialog_quantity_apply.hpp>
#include <caocao/native/rich_edit_message_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void* __fastcall select_action_dialog_entry_dependencies(
    void* receiver, void*, std::int32_t index) noexcept {
  using Entry = void*(__fastcall*)(void*, void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463F9CU))(
      receiver, nullptr, index);
}

std::uint32_t __fastcall gate_vtable_20(
    void* receiver, void*, std::int32_t index) noexcept {
  using Entry = std::uint32_t(__fastcall*)(void*, void*, std::int32_t);
  const auto* const vtable = *static_cast<void* const* const*>(receiver);
  return reinterpret_cast<Entry>(vtable[0x20U / sizeof(void*)])(
      receiver, nullptr, index);
}

void __fastcall apply_affordability(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  apply_action_dialog_affordability(
      receiver, nullptr, selected);
}

void __fastcall apply_quantity(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  apply_action_dialog_quantity(receiver, nullptr, selected);
}

constexpr ActionDialogSelectionDependencies kDefaultDependencies = {
    &select_action_dialog_entry_dependencies,
    &gate_vtable_20,
    &update_fixed_rich_edit_bold,
    &apply_affordability,
    &apply_quantity,
};

ActionDialogSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionDialogSelectionDependencies&
action_dialog_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall dispatch_action_dialog_selection(
    void* receiver, void* unused_edx,
    std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_action_dialog_entry_dependencies(receiver, unused_edx, index));
  if (hooks.gate_vtable_20(receiver, unused_edx, index) == 0U) return;
  hooks.sound_action_dialog_mode_dependencies();
  hooks.apply_affordability(receiver, unused_edx, selected);
}

void __fastcall dispatch_action_dialog_quantity(
    void* receiver, void* unused_edx,
    std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_action_dialog_entry_dependencies(receiver, unused_edx, index));
  if (hooks.gate_vtable_20(receiver, unused_edx, index) == 0U) return;
  hooks.sound_action_dialog_mode_dependencies();
  hooks.apply_quantity(receiver, unused_edx, selected);
}

}  // namespace caocao::native
