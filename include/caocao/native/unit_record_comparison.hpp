#pragma once

#include <cstdint>

namespace caocao::native {

using UnitRecordPredicateEntry = bool(__cdecl*)(const std::uint8_t*) noexcept;
using UnitRecordByteEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using UnitRecordCostEntry = std::uint32_t(__cdecl*)(const std::uint8_t*) noexcept;
using UnitClassByteEntry = std::uint8_t(__cdecl*)(std::uint8_t) noexcept;
using UnitClassQuantityEntry = std::uint32_t(__cdecl*)(std::uint8_t) noexcept;
using UnitRecordConditionEntry = std::uint32_t(__cdecl*)(const std::uint8_t*) noexcept;
using UnitRecordFlagEntry = std::uint32_t(__cdecl*)(const std::uint8_t*) noexcept;

struct UnitRecordComparisonDependencies {
  UnitRecordPredicateEntry unit_band_below_two;
  UnitRecordPredicateEntry unit_band_not_three;
  UnitRecordByteEntry unit_record_state;
  UnitRecordByteEntry scaled_unit_value;
  UnitClassQuantityEntry formatted_unit_quantity;
  UnitRecordCostEntry unit_action_cost;
  UnitClassByteEntry mapped_class_value;
  UnitClassByteEntry class_record_count;
  UnitClassByteEntry action_record_count;
  UnitRecordConditionEntry unit_condition_total;
  UnitRecordFlagEntry early_unit_state;
};

UnitRecordComparisonDependencies&
unit_record_comparison_dependencies() noexcept;
void reset_unit_record_comparison_dependencies() noexcept;

// Compare two unit records with the native sorter's thirteen modes. The unit
// byte zero selects a 0x19-byte class record. Modes one and two select bytes two
// and three, modes three and four select class byte 0x11, mode five selects the
// scaled or formatted quantity, mode six uses class byte 0x12 times one hundred,
// and mode seven adds the mapped/count values to the action-record count.
// Mode eight reverses the operand order for dword four; mode nine selects the
// condition value from byte two; mode ten reverses the early-state result; mode
// eleven omits the action-record count; and mode twelve subtracts dword eight in
// forward order. Unsigned subtraction is retained before the signed result is
// returned.
std::int32_t __stdcall compare_unit_records(
    const std::uint8_t* first_unit, const std::uint8_t* second_unit,
    std::int32_t mode) noexcept;
std::int32_t __stdcall compare_unit_records_with_dependencies(
    const std::uint8_t* first_unit, const std::uint8_t* second_unit,
    std::int32_t mode,
    const UnitRecordComparisonDependencies& hooks) noexcept;

}  // namespace caocao::native
