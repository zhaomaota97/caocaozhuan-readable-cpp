#include <caocao/native/action_dialog_selection_dispatch.hpp>

#include <caocao/native/rich_edit_message_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void* __fastcall select_463f9c(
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

void __fastcall apply_affordability_46b043(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  using Entry = void(__fastcall*)(void*, void*, const std::uint8_t*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046B043U))(
      receiver, nullptr, selected);
}

void __fastcall apply_quantity_46b479(
    void* receiver, void*, const std::uint8_t* selected) noexcept {
  using Entry = void(__fastcall*)(void*, void*, const std::uint8_t*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046B479U))(
      receiver, nullptr, selected);
}

constexpr ActionDialogSelectionDependencies kDefaultDependencies = {
    &select_463f9c,
    &gate_vtable_20,
    &update_fixed_rich_edit_bold_465392,
    &apply_affordability_46b043,
    &apply_quantity_46b479,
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

void __fastcall dispatch_action_dialog_selection_46b3da(
    void* receiver, void* unused_edx,
    std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_463f9c(receiver, unused_edx, index));
  if (hooks.gate_vtable_20(receiver, unused_edx, index) == 0U) return;
  hooks.sound_465392();
  hooks.apply_affordability_46b043(receiver, unused_edx, selected);
}

void __fastcall dispatch_action_dialog_quantity_46b671(
    void* receiver, void* unused_edx,
    std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_463f9c(receiver, unused_edx, index));
  if (hooks.gate_vtable_20(receiver, unused_edx, index) == 0U) return;
  hooks.sound_465392();
  hooks.apply_quantity_46b479(receiver, unused_edx, selected);
}

}  // namespace caocao::native
