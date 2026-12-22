#include <caocao/native/action_record_availability.hpp>

#include <caocao/native/action_dialog_predicates.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionDefinitionTable = 0x004A1140U;
constexpr std::uintptr_t kSharedActionState = 0x004B0770U;

const std::uint8_t* default_select(void* object, std::int32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          lookup_action_record(object, nullptr, index)));
}

std::uint32_t default_predicate(void* object, std::int32_t index) noexcept {
  return action_record_is_selectable(object, nullptr, index);
}

std::uint32_t default_measure(const void* entry) noexcept {
  return measure_action_cost(entry);
}

std::uint32_t default_current(const void* state) noexcept {
  return read_available_action_value(state);
}

constexpr ActionRecordAvailabilityDependencies kDefaultDependencies = {
    &default_select,
    &default_predicate,
    &default_measure,
    &default_current,
};

ActionRecordAvailabilityDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordAvailabilityDependencies&
action_record_availability_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_availability_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_record_is_available(
    void* receiver, void*, std::int32_t index) noexcept {
  if (index < 0) return 0U;
  auto& hooks = action_record_availability_dependencies();
  const std::uint8_t* const record = hooks.select_action_dialog_entry_dependencies(receiver, index);
  if (hooks.predicate_action_record_availability_dependencies(receiver, index) == 0U) return 0U;
  const auto cost = hooks.measure(reinterpret_cast<const void*>(
      kActionDefinitionTable +
      static_cast<std::uint32_t>(record[0]) * 0x19U));
  const auto current = hooks.current_validate_action_record(
      reinterpret_cast<const void*>(kSharedActionState));
  return cost <= current ? 1U : 0U;
}

}  // namespace caocao::native
