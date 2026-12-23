#include <caocao/native/action_growth_selection.hpp>

#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/action_growth_row.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionRecordBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordStride = 0x19U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint8_t __fastcall default_condition_band(
    const void* condition_record) noexcept {
  return nested_state_band(condition_record);
}

std::uint32_t default_predicate(
    const void* action_record, std::uint8_t condition_index) noexcept {
  return evaluate_action_condition_value(
      action_record, condition_index);
}

bool __fastcall default_active(const void* condition_record) noexcept {
  return nested_early_state_flag(condition_record);
}

void default_store(
    void* action_record, std::uint32_t lane, std::uint32_t index,
    std::uint32_t value, std::uint32_t completion_flags) noexcept {
  store_indexed_triplet_default_store(
      action_record, lane, index, value, completion_flags);
}

std::uint16_t __fastcall default_selected_record(
    const void* action_record) noexcept {
  return record_word_mask_0fff(
      static_cast<const std::uint8_t*>(action_record));
}

bool default_configuration_clear(std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear(action_index);
}

std::uint8_t __fastcall default_record_byte_18(
    const void* condition_record) noexcept {
  return record_byte_18(static_cast<const std::uint8_t*>(condition_record));
}

void default_apply_fixed_value(
    std::uint32_t index, std::uint32_t value) noexcept {
  write_configuration_block(index, static_cast<std::uint8_t>(value));
}

std::uint8_t __fastcall default_request_configuration(
    const void* object) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(object));
}

void __fastcall default_request_prepare(
    void* action_record, void* unused_edx, std::uint8_t selector,
    std::int32_t decrement) noexcept {
  prepare_action_growth_row(
      action_record, unused_edx, selector, decrement);
}

void __fastcall default_request_select(
    void* action_record, void* unused_edx, std::uint8_t selector,
    std::int32_t index, std::uint8_t requested) noexcept {
  select_action_growth(
      action_record, unused_edx, selector, index, requested);
}

constexpr ActionGrowthSelectionDependencies kDefaultDependencies = {
    &default_condition_band,
    &default_predicate,
    &default_active,
    &default_store,
    &default_selected_record,
    &default_configuration_clear,
    &default_record_byte_18,
    &default_apply_fixed_value,
};

ActionGrowthSelectionDependencies dependencies = kDefaultDependencies;

constexpr ActionGrowthRequestDependencies kDefaultRequestDependencies = {
    &default_request_configuration,
    &default_request_prepare,
    &store_indexed,
    &default_request_select,
    &toggle_action_selection,
};

ActionGrowthRequestDependencies request_dependencies =
    kDefaultRequestDependencies;

const void* condition_record_address(std::uint32_t index) noexcept {
  const auto address = kConditionRecordBase + index * kConditionRecordStride;
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t action_record_address(std::uint32_t action_index) noexcept {
  return kActionRecordBase + action_index * kActionRecordStride;
}

}  // namespace

ActionGrowthSelectionDependencies&
action_growth_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_growth_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionGrowthRequestDependencies&
action_growth_request_dependencies() noexcept {
  return request_dependencies;
}

void reset_action_growth_request_dependencies() noexcept {
  request_dependencies = kDefaultRequestDependencies;
}

void __fastcall select_action_growth(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t index, std::uint8_t requested) noexcept {
  select_action_growth_with_hooks(
      action_record, unused_edx, selector, index, requested, dependencies);
}

void __fastcall select_action_growth_with_hooks(
    void* action_record, void*, std::uint32_t selector, std::int32_t index,
    std::uint8_t requested,
    const ActionGrowthSelectionDependencies& hooks) noexcept {
  const auto selector_byte = static_cast<std::uint8_t>(selector);
  std::uint32_t effective_index = static_cast<std::uint32_t>(index);
  if (selector_byte == 0U) {
    effective_index -= 2U;
  } else if (selector_byte == 1U) {
    effective_index += 0x24U;
  } else if (selector_byte == 2U) {
    effective_index += 0x33U;
  } else {
    return;
  }

  const auto* const condition = condition_record_address(effective_index);
  if (hooks.condition_band(condition) != selector_byte) return;
  if (hooks.predicate(
          action_record, static_cast<std::uint8_t>(effective_index)) == 0U) {
    return;
  }

  const auto active = hooks.active(condition);
  const std::uint8_t limit = active ? 9U : 3U;
  std::uint8_t value = requested;
  if (requested == 0U) {
    if (hooks.active(condition)) {
      const auto progress = static_cast<const std::uint8_t*>(
          action_record)[0x2C];
      value = static_cast<std::uint8_t>(
          progress / 4U + 1U < 10U ? progress / 4U + 1U : 9U);
    } else {
      const auto progress = static_cast<const std::uint8_t*>(
          action_record)[0x2C];
      value = progress < 0x24U
          ? static_cast<std::uint8_t>((progress % 12U) / 4U + 1U)
          : 3U;
    }
  } else if (requested != 0xFFU && requested > limit) {
    value = limit;
  }

  const std::uint8_t completion_flags = value < limit ? 0U : 0xFFU;
  const std::uint8_t stored_value = selector_byte == 2U ? 0xFFU : value;
  hooks.store(action_record, selector_byte,
              static_cast<std::uint8_t>(effective_index), stored_value,
              completion_flags);

  const auto selected = hooks.selected_record(action_record);
  if (hooks.configuration_clear(selected) &&
      hooks.record_byte_18(condition) != 0U) {
    hooks.apply_fixed_value(effective_index + 3U, 1U);
  }
}

std::uint32_t __fastcall apply_action_growth_request(
    void* controller, void* unused_edx, std::uint32_t selector,
    std::uint32_t index, std::uint32_t requested) noexcept {
  return apply_action_growth_request_with_hooks(
      controller, unused_edx, selector, index, requested,
      request_dependencies);
}

std::uint32_t __fastcall apply_action_growth_request_with_hooks(
    void* controller, void*, std::uint32_t selector, std::uint32_t index,
    std::uint32_t requested,
    const ActionGrowthRequestDependencies& hooks) noexcept {
  if (index == 0xFFU || index >= 0x68U) return 0U;

  const auto selector_byte = static_cast<std::uint8_t>(selector);
  if (selector_byte > 2U) return 0U;
  if (hooks.configuration(controller) == 0U) return 0U;

  const auto action_index =
      *static_cast<const std::uint32_t*>(controller);
  if (action_index == 0xFFFFU) return 0U;

  auto* const action_record = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(action_record_address(action_index)));
  if (index == 0U) {
    hooks.prepare_row(action_record, nullptr, selector_byte, 0);
  } else if (index == 1U) {
    hooks.fill_row(action_record, nullptr, selector_byte);
  } else {
    hooks.select_value(action_record, nullptr, selector_byte,
                       static_cast<std::int32_t>(index),
                       static_cast<std::uint8_t>(requested));
  }
  hooks.toggle_selection(action_index);
  return 1U;
}

}  // namespace caocao::native
