#include <caocao/native/action_dialog_entry_helpers.hpp>

#include <caocao/native/action_window_constructors.hpp>
#include <caocao/native/game_record.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitEntryTable4a1140 = 0x004A1140U;
constexpr std::size_t kUnitEntryStride = 0x19U;
constexpr std::size_t kActionSlotOffset = 0x50U;
constexpr std::size_t kActionSlotStride = 8U;

void* __fastcall select_entry(
    void* receiver, void* unused_edx, std::int32_t index) noexcept {
  using Entry = void*(__fastcall*)(void*, void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463F9CU))(
      receiver, unused_edx, index);
}

std::uint32_t __cdecl condition_value(
    const std::uint8_t* entry, std::uint32_t modifier) noexcept {
  return unit_condition_value(entry, modifier);
}

void __fastcall dispatch_action(
    void* receiver, void* unused_edx, std::uint32_t action_record) noexcept {
  dispatch_window_action(receiver, unused_edx, action_record);
}

constexpr ActionDialogEntryDependencies kDefaultDependencies = {
    &select_entry,
    &condition_value,
    &dispatch_action,
};

ActionDialogEntryDependencies dependencies = kDefaultDependencies;

const std::uint8_t* fixed_entry(const std::uint8_t* selected) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kUnitEntryTable4a1140 +
      static_cast<std::uintptr_t>(selected[0]) * kUnitEntryStride);
}

void store_u32(std::uint8_t* object, std::size_t offset,
    std::uint32_t value) noexcept {
  std::memcpy(object + offset, &value, sizeof(value));
}

}  // namespace

ActionDialogEntryDependencies& action_dialog_entry_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_entry_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_dialog_modified_entry_available(
    void* receiver, void* unused_edx, std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_action_dialog_entry_dependencies(receiver, unused_edx, index));
  if (index < 0) return 0U;
  return hooks.condition(fixed_entry(selected), selected[2]) != 0xffffU
      ? 1U : 0U;
}

std::uint32_t __fastcall action_dialog_entry_available(
    void* receiver, void* unused_edx, std::int32_t index) noexcept {
  auto& hooks = dependencies;
  const auto* const selected = static_cast<const std::uint8_t*>(
      hooks.select_action_dialog_entry_dependencies(receiver, unused_edx, index));
  if (index < 0) return 0U;
  return hooks.condition(fixed_entry(selected), 0U) != 0xffffU
      ? 1U : 0U;
}

void __fastcall register_action_dialog_command(
    void* receiver, void* unused_edx, std::uint32_t command) noexcept {
  const auto command_byte = static_cast<std::uint8_t>(command);
  const auto slot_index = static_cast<std::uint8_t>(command_byte - 0x57U);
  auto* const object = static_cast<std::uint8_t*>(receiver);
  auto* const slot = object + kActionSlotOffset +
      static_cast<std::size_t>(slot_index) * kActionSlotStride;
  slot[0] = command_byte;
  slot[1] = slot_index;
  slot[2] = 0U;
  slot[3] = 0U;
  store_u32(slot, 4U, 1U);
  dependencies.dispatch_action_dialog_entry_dependencies(
      receiver, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(slot)));
}

}  // namespace caocao::native
