#include <caocao/native/action_record_refresh.hpp>

#include <caocao/native/action_dialog_predicates.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void __fastcall default_reset_selection_state(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00465392U))(
      receiver, nullptr);
}

void* __fastcall default_resolve_selected_record(
    void* receiver, void*, std::int32_t index) noexcept {
  using Entry = void*(__fastcall*)(void*, void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463F9CU))(
      receiver, nullptr, index);
}

void __fastcall default_apply_selected_record(
    void* receiver, void*, void* record) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004688EBU))(
      receiver, nullptr, record);
}

constexpr ActionRecordSelectionRefreshDependencies
    kDefaultSelectionDependencies = {
        &default_reset_selection_state,
        &default_resolve_selected_record,
        &default_apply_selected_record,
};

constexpr std::uintptr_t kActionDefinitionTable = 0x004A1140U;
constexpr std::uintptr_t kSharedActionState = 0x004B0770U;
constexpr std::size_t kActionStride = 0x19U;
constexpr std::size_t kControllerOffset = 0x50U;
constexpr std::size_t kActionSlotOffset = 0x54U;
constexpr std::size_t kActionSlotStride = 8U;
constexpr std::size_t kActionSlotCount = 16U;

std::uint32_t __fastcall default_controller_field(
    const void* object, void*) noexcept {
  return read_object_controller_field(object);
}

std::uint32_t __fastcall default_evaluate(
    const void* controller, void*, std::uint32_t action) noexcept {
  return evaluate_action_condition_value(
      controller, static_cast<std::uint8_t>(action));
}

void __fastcall default_notify(void* receiver, void*) noexcept {
  notify_action_panel_changed(receiver, nullptr);
}

std::uint32_t __fastcall default_select(
    void* receiver, void*, std::int32_t index) noexcept {
  return lookup_action_record(receiver, nullptr, index);
}

std::uint32_t __fastcall default_predicate(
    void* receiver, void*, std::int32_t index) noexcept {
  return action_record_is_selectable(receiver, nullptr, index);
}

std::uint32_t __fastcall default_measure(
    const void* object, void*) noexcept {
  return measure_action_cost(object);
}

std::uint32_t __fastcall default_current(
    const void* object, void*) noexcept {
  return read_available_action_value(object);
}

constexpr ActionRecordConditionDependencies kDefaultConditionDependencies = {
    &default_controller_field,
    &default_evaluate,
    &default_notify,
    &default_select,
    &default_predicate,
    &default_measure,
    &default_current,
};

ActionRecordSelectionRefreshDependencies selection_dependencies =
    kDefaultSelectionDependencies;
ActionRecordConditionDependencies condition_dependencies =
    kDefaultConditionDependencies;

template <typename Value>
Value load_value(const void* object, std::size_t offset) noexcept {
  Value value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_value(
    void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

const void* action_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionDefinitionTable +
      static_cast<std::uintptr_t>(action) * kActionStride);
}

}  // namespace

ActionRecordSelectionRefreshDependencies&
action_record_refresh_dependencies() noexcept {
  return selection_dependencies;
}

void reset_action_record_refresh_dependencies() noexcept {
  selection_dependencies = kDefaultSelectionDependencies;
}

ActionRecordConditionDependencies&
action_record_condition_dependencies() noexcept {
  return condition_dependencies;
}

void reset_action_record_condition_dependencies() noexcept {
  condition_dependencies = kDefaultConditionDependencies;
}

void __fastcall refresh_selected_action_record(
    void* receiver, void*, std::int32_t index) noexcept {
  if (index < 0) return;
  auto& hooks = selection_dependencies;
  hooks.reset_selection_state(receiver, nullptr);
  void* const record = hooks.resolve_selected_record(receiver, nullptr, index);
  hooks.apply_selected_record(receiver, nullptr, record);
}

void __fastcall refresh_action_record_condition_values(
    void* receiver, void*) noexcept {
  auto& hooks = condition_dependencies;
  void* const nested = load_value<void*>(receiver, kControllerOffset);
  const auto controller = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(hooks.controller_field_reader(nested, nullptr)));
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  for (std::size_t index = 0; index < kActionSlotCount; ++index) {
    const auto offset = kActionSlotOffset + index * kActionSlotStride;
    const auto action = bytes[offset];
    if (action != 0xFFU) {
      store_value(receiver, offset + 4U,
                  hooks.condition_value_evaluator(controller, nullptr, action));
    }
  }
  hooks.panel_change_notifier(receiver, nullptr);
}

std::uint32_t __fastcall action_record_is_affordable(
    void* receiver, void*, std::int32_t index) noexcept {
  if (index < 0) return 0U;
  auto& hooks = condition_dependencies;
  const auto* const record = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.selected_record_resolver(
          receiver, nullptr, index)));
  if (hooks.selection_eligibility_check(receiver, nullptr, index) == 0U) {
    return 0U;
  }
  const auto cost = hooks.action_cost_reader(action_entry(record[0]), nullptr);
  const auto current = hooks.available_value_reader(
      reinterpret_cast<const void*>(kSharedActionState), nullptr);
  return cost <= current ? 1U : 0U;
}

}  // namespace caocao::native
