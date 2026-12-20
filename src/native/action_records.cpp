#include <caocao/native/action_records.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kUnitRecordCount = 0x73U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConditionEntryBase = 0x004A1140U;
constexpr std::uint32_t kConditionEntryStride = 0x19U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* action_record(std::int32_t selection) noexcept {
  const auto index = static_cast<std::uint32_t>(selection);
  return address_pointer(
      kActionRecordBase + index * kActionRecordStride);
}

const void* unit_record(std::uint32_t index) noexcept {
  return differential_unit_record_4b2c50(index);
}

const void* condition_entry(std::uint32_t index) noexcept {
  return address_pointer(
      kConditionEntryBase + index * kConditionEntryStride);
}

void* __fastcall construct_unit_record_4430b0(void* object) noexcept {
  return initialize_identity_object_4430b0(object);
}

void __fastcall destroy_unit_record_42b510(void*) noexcept {}

std::uint32_t load_u32(const void* object, std::uint32_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[offset]) |
      (static_cast<std::uint32_t>(bytes[offset + 1]) << 8) |
      (static_cast<std::uint32_t>(bytes[offset + 2]) << 16) |
      (static_cast<std::uint32_t>(bytes[offset + 3]) << 24);
}

std::uint8_t __fastcall default_record_byte_2c(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_unit_field_00(
    const void* record, void*) noexcept {
  return field_u32_45f670(record);
}

std::uint8_t __fastcall default_entry_byte_11(
    const void* entry, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(entry));
}

std::uint8_t __fastcall default_entry_byte_14(
    const void* entry, void*) noexcept {
  return record_byte_14(static_cast<const std::uint8_t*>(entry));
}

std::uint8_t __fastcall default_record_triple_2e(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_record_triple_2f(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(record), index);
}

std::uint8_t __fastcall default_scaled_state_value(
    void* entry, void*, std::uint32_t count) noexcept {
  return scaled_state_value_40c674(entry, nullptr, count);
}

std::uint32_t __fastcall default_early_state_flag(
    const void* entry, void*) noexcept {
  return nested_early_state_flag_40c76e(entry) ? 1U : 0U;
}

std::uint8_t __fastcall default_entry_field_15(
    const void* entry, void*) noexcept {
  return field_u8_41dd70(entry);
}

std::uint8_t __fastcall default_entry_field_16(
    const void* entry, void*) noexcept {
  return field_u8_41ddb0(entry);
}

constexpr ActionRecordDependencies kDefaultDependencies = {
    &default_record_byte_2c,
    &default_unit_field_00,
    &default_entry_byte_11,
    &default_entry_byte_14,
    &default_record_triple_2e,
    &default_record_triple_2f,
    &default_scaled_state_value,
    &default_early_state_flag,
    &default_entry_field_15,
    &default_entry_field_16,
    &action_record_score_407c0e,
    &action_condition_class_40681a,
    &action_branch_class_40678e,
};

ActionRecordDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionRecordDependencies& action_record_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall selected_action_record_byte_43e3f0(
    const std::int32_t* selection) noexcept {
  auto& hooks = action_record_dependencies();
  const auto* const record = action_record(selection[0]);
  const auto byte = hooks.record_byte_2c(record, nullptr);
  const auto selection_low = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(selection));
  return (selection_low & 0xFFFFFF00U) | byte;
}

std::uint32_t __cdecl unit_index_by_field_43e4d6(
    std::uint32_t value) noexcept {
  auto& hooks = action_record_dependencies();
  for (std::uint32_t index = 0; index < kUnitRecordCount; ++index) {
    const auto field = hooks.unit_field_00(unit_record(index), nullptr);
    if (field == value) {
      return (field & 0xFFFFFF00U) | index;
    }
  }
  return 0xFFU;
}

void construct_unit_records_43e48f() noexcept {
  construct_object_range_forward_481440(
      differential_unit_record_4b2c50(0U), kUnitRecordStride,
      static_cast<std::int32_t>(kUnitRecordCount),
      &construct_unit_record_4430b0, &destroy_unit_record_42b510);
}

void destroy_unit_records_43e4be() noexcept {
  destroy_object_range_reverse_4814e0(
      differential_unit_record_4b2c50(0U), kUnitRecordStride,
      static_cast<std::int32_t>(kUnitRecordCount),
      &destroy_unit_record_42b510);
}

void initialize_unit_records_43e480() noexcept {
  construct_unit_records_43e48f();
  register_exit_callback_0043E4AC();
}

std::uint32_t __cdecl unit_class_code_43e515(
    std::uint32_t unit_index) noexcept {
  const auto value = field_u8_43e320(unit_record(unit_index));
  switch (value) {
    case 0U: return 1U;
    case 1U:
    case 3U: return 2U;
    default: return 0U;
  }
}

std::uint32_t __cdecl action_condition_class_40681a(
    std::uint32_t entry_index) noexcept {
  const auto value = action_record_dependencies().entry_byte_11(
      condition_entry(entry_index), nullptr);
  if (value < 10U || value == 0x18U) return 0;
  if (value < 0x0EU || value == 0x19U) return 2;
  if (value < 0x12U || value == 0x1AU) return 1;
  if (value == 0x1BU) return 3;
  if (value == 0x1CU) return 4;
  if (value == 0x1DU) return 5;
  if (value == 0x1EU) return 6;
  if (value == 0x20U) return 7;
  if (value == 0x1FU) return 8;
  return 0xFFU;
}

std::uint32_t __cdecl action_branch_class_40678e(
    std::uint32_t entry_index) noexcept {
  const auto value = action_record_dependencies().entry_byte_14(
      condition_entry(entry_index), nullptr);
  switch (value) {
    case 0x18U: return 0;
    case 0x19U: return 2;
    case 0x1AU: return 1;
    case 0x1BU: return 3;
    case 0x1CU: return 4;
    case 0x1DU: return 5;
    case 0x1EU: return 6;
    case 0x1FU: return 8;
    case 0x20U: return 7;
    default: return 0xFFU;
  }
}

std::uint32_t __fastcall action_record_score_407c0e(
    const void* record, void*, std::uint32_t class_code) noexcept {
  auto& hooks = action_record_dependencies();
  std::uint8_t total = 0;
  for (std::uint8_t index = 0; index < 2U; ++index) {
    const auto entry_index =
        hooks.record_triple_2e(record, nullptr, index);
    if (entry_index == 0xFFU) continue;
    const auto* const entry = condition_entry(entry_index);
    if ((hooks.condition_class(entry_index) & 0xFFU) ==
        (class_code & 0xFFU)) {
      const auto count = hooks.record_triple_2f(record, nullptr, index);
      total = static_cast<std::uint8_t>(
          total + hooks.scaled_state_value(
                      const_cast<void*>(entry), nullptr, count));
    }
    if (hooks.early_state_flag(entry, nullptr) != 0U &&
        (hooks.branch_class(entry_index) & 0xFFU) ==
            (class_code & 0xFFU)) {
      total = static_cast<std::uint8_t>(
          total + hooks.entry_field_16(entry, nullptr));
    }
  }

  const auto entry_index = hooks.record_triple_2e(record, nullptr, 2U);
  if (entry_index != 0xFFU &&
      (hooks.condition_class(entry_index) & 0xFFU) ==
          (class_code & 0xFFU)) {
    total = static_cast<std::uint8_t>(
        total + hooks.entry_field_15(condition_entry(entry_index), nullptr));
  }
  return total;
}

std::uint8_t __fastcall action_score_with_floor_4072bd(
    const void* record, void*) noexcept {
  auto& hooks = action_record_dependencies();
  const auto score = hooks.record_score(record, nullptr, 8U) & 0xFFU;
  if (score < 10U) return 10U;
  return static_cast<std::uint8_t>(
      hooks.record_score(record, nullptr, 8U) & 0xFFU);
}

std::uint32_t __fastcall action_score_limit_500_40721b(
    const void* record, void*) noexcept {
  auto& hooks = action_record_dependencies();
  const auto score = hooks.record_score(record, nullptr, 5U) & 0xFFU;
  return signed_saturating_sum_47fa89(load_u32(record, 0x1CU), score, 500U);
}

std::uint32_t __fastcall action_score_limit_250_40724a(
    const void* record, void*) noexcept {
  auto& hooks = action_record_dependencies();
  const auto score = hooks.record_score(record, nullptr, 6U) & 0xFFU;
  const auto value = static_cast<const std::uint8_t*>(record)[0x20];
  return signed_saturating_sum_47fa89(value, score, 250U);
}

}  // namespace caocao::native
