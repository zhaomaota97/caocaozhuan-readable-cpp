#include <caocao/native/action_dialog_predicates.hpp>

#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kConditionTableBase = 0x004A1140U;
constexpr std::uint32_t kConditionRecordSize = 0x19U;

std::int32_t signed_u32(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

const std::uint8_t* __fastcall default_lookup_record(
    void* object, void*, std::int32_t action_index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(
          lookup_action_record(object, nullptr, action_index)));
}

std::uint8_t default_nested_state_is_not_three(
    const void* object) noexcept {
  return nested_state_band_is_not_three(object) ? 1U : 0U;
}

constexpr ActionDialogPredicateDependencies kDefaultDependencies = {
    &default_lookup_record,
    &default_nested_state_is_not_three,
};

ActionDialogPredicateDependencies dependencies = kDefaultDependencies;

const std::uint8_t* action_state_record(std::int32_t index) noexcept {
  std::size_t size = 0;
  const auto* const table = differential_action_equipment_table(size);
  (void)size;
  return table + static_cast<std::uint32_t>(index) * 0x46U;
}

}  // namespace

ActionDialogPredicateDependencies&
action_dialog_predicate_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_predicate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall compare_action_state_values(
    void*, void*, std::int32_t left, std::int32_t right,
    std::int32_t mode) noexcept {
  switch (mode) {
    case 0:
      return signed_u32(static_cast<std::uint32_t>(left) -
                        static_cast<std::uint32_t>(right));
    case 1:
      return static_cast<std::int32_t>(
          static_cast<std::uint32_t>(field_u8_default_state(
              action_state_record(left))) -
          static_cast<std::uint32_t>(field_u8_default_state(
              action_state_record(right))));
    case 2:
      return static_cast<std::int32_t>(
          static_cast<std::uint32_t>(field_u8_default_unit_status(
              action_state_record(left))) -
          static_cast<std::uint32_t>(field_u8_default_unit_status(
              action_state_record(right))));
    default:
      return 0;
  }
}

std::uint32_t __fastcall action_record_is_selectable(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return 0U;
  auto& hooks = dependencies;
  const auto* const record = hooks.lookup_record(object, nullptr, action_index);
  std::uint32_t value = 0;
  std::memcpy(&value, record + 4U, sizeof(value));
  if (value != 0U) return 1U;

  const auto* const condition = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(
          kConditionTableBase +
          static_cast<std::uint32_t>(record[0]) * kConditionRecordSize));
  return hooks.nested_state_is_not_three(condition) != 0U ? 0U : 1U;
}

}  // namespace caocao::native
