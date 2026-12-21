#include <caocao/native/action_growth_selection.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionRecordBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordStride = 0x19U;

std::uint8_t __fastcall default_condition_band(
    const void* condition_record) noexcept {
  return nested_state_band_40c6ea(condition_record);
}

std::uint32_t default_predicate(
    const void* action_record, std::uint8_t condition_index) noexcept {
  return evaluate_condition_action_407907(
      action_record, condition_index);
}

bool __fastcall default_active(const void* condition_record) noexcept {
  return nested_early_state_flag_40c76e(condition_record);
}

void default_store(
    void* action_record, std::uint32_t lane, std::uint32_t index,
    std::uint32_t value, std::uint32_t completion_flags) noexcept {
  store_indexed_triplet_407d78(
      action_record, lane, index, value, completion_flags);
}

std::uint16_t __fastcall default_selected_record(
    const void* action_record) noexcept {
  return record_word_mask_0fff(
      static_cast<const std::uint8_t*>(action_record));
}

bool default_configuration_clear(std::uint32_t action_index) noexcept {
  return action_record_configuration_is_clear_41a190(action_index);
}

std::uint8_t __fastcall default_record_byte_18(
    const void* condition_record) noexcept {
  return record_byte_18(static_cast<const std::uint8_t*>(condition_record));
}

void default_apply_fixed_value(
    std::uint32_t index, std::uint32_t value) noexcept {
  using RawEntry = void(__cdecl*)(std::uint32_t, std::uint32_t);
  reinterpret_cast<RawEntry>(
      static_cast<std::uintptr_t>(0x0041A1B0U))(index, value);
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

const void* condition_record_address(std::uint32_t index) noexcept {
  const auto address = kConditionRecordBase + index * kConditionRecordStride;
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

}  // namespace

ActionGrowthSelectionDependencies&
action_growth_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_growth_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall select_action_growth_407dec(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t index, std::uint8_t requested) noexcept {
  select_action_growth_407dec_with_dependencies(
      action_record, unused_edx, selector, index, requested, dependencies);
}

void __fastcall select_action_growth_407dec_with_dependencies(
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

}  // namespace caocao::native
