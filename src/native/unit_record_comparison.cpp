#include <caocao/native/unit_record_comparison.hpp>

#include <caocao/native/action_record_count.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_label.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassRecordBase = 0x004A1140U;
constexpr std::uintptr_t kClassMapTable = 0x004B0770U;
constexpr std::size_t kClassRecordStride = 0x19U;
constexpr std::size_t kClassMapValueOffset = 0x26bU;
constexpr std::size_t kClassMapEntryStride = 3U;
constexpr std::uint32_t kClassMapEntries = 200U;
constexpr std::uint8_t kFirstMappedClass = 0x57U;

const std::uint8_t* unit_class_record(
    const std::uint8_t* unit) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kClassRecordBase + static_cast<std::uintptr_t>(unit[0]) *
                             kClassRecordStride);
}

bool default_unit_band_below_two(const std::uint8_t* unit) noexcept {
  return nested_state_band_is_below_two(unit_class_record(unit));
}

bool default_unit_band_not_three(const std::uint8_t* unit) noexcept {
  return nested_state_band_is_not_three(unit_class_record(unit));
}

std::uint8_t default_unit_record_state(const std::uint8_t* unit) noexcept {
  return record_byte_11(unit_class_record(unit));
}

std::uint8_t default_scaled_unit_value(const std::uint8_t* unit) noexcept {
  return scaled_state_value(
      const_cast<std::uint8_t*>(unit_class_record(unit)), nullptr, unit[2]);
}

std::uint32_t default_formatted_unit_quantity(std::uint8_t unit_class) noexcept {
  return format_item_quantity(unit_class, nullptr);
}

std::uint32_t default_unit_action_cost(const std::uint8_t* unit) noexcept {
  return measure_action_cost(unit_class_record(unit));
}

std::uint8_t default_mapped_class_value(std::uint8_t unit_class) noexcept {
  if (unit_class < kFirstMappedClass) return 0xffU;
  const auto* table = reinterpret_cast<const std::uint8_t*>(
      kClassMapTable + kClassMapValueOffset +
      static_cast<std::size_t>(unit_class - kFirstMappedClass));
  return table[0];
}

std::uint8_t default_class_record_count(std::uint8_t unit_class) noexcept {
  const auto* table = reinterpret_cast<const std::uint8_t*>(
      kClassMapTable + 0x13U);
  std::uint8_t count = 0;
  for (std::uint32_t index = 0; index < kClassMapEntries; ++index) {
    if (table[index * kClassMapEntryStride] == unit_class) ++count;
  }
  return count;
}

std::uint8_t default_action_record_count(std::uint8_t unit_class) noexcept {
  return count_action_records(unit_class);
}

std::uint32_t default_unit_condition_total(
    const std::uint8_t* unit) noexcept {
  return unit_condition_value(unit_class_record(unit), unit[2]);
}

std::uint32_t default_early_unit_state(const std::uint8_t* unit) noexcept {
  return nested_early_state_flag(unit_class_record(unit)) ? 1U : 0U;
}

constexpr UnitRecordComparisonDependencies kDefaultDependencies = {
    &default_unit_band_below_two,
    &default_unit_band_not_three,
    &default_unit_record_state,
    &default_scaled_unit_value,
    &default_formatted_unit_quantity,
    &default_unit_action_cost,
    &default_mapped_class_value,
    &default_class_record_count,
    &default_action_record_count,
    &default_unit_condition_total,
    &default_early_unit_state,
};

UnitRecordComparisonDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const std::uint8_t* record,
                       std::size_t offset) noexcept {
  std::uint32_t value = 0;
  const auto* bytes = record + offset;
  value |= static_cast<std::uint32_t>(bytes[0]);
  value |= static_cast<std::uint32_t>(bytes[1]) << 8U;
  value |= static_cast<std::uint32_t>(bytes[2]) << 16U;
  value |= static_cast<std::uint32_t>(bytes[3]) << 24U;
  return value;
}

}  // namespace

UnitRecordComparisonDependencies&
unit_record_comparison_dependencies() noexcept {
  return dependencies;
}

void reset_unit_record_comparison_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __stdcall compare_unit_records(
    const std::uint8_t* first_unit, const std::uint8_t* second_unit,
    std::int32_t mode) noexcept {
  return compare_unit_records_with_dependencies(
      first_unit, second_unit, mode, dependencies);
}

std::int32_t __stdcall compare_unit_records_with_dependencies(
    const std::uint8_t* first_unit, const std::uint8_t* second_unit,
    std::int32_t mode,
    const UnitRecordComparisonDependencies& hooks) noexcept {
  std::uint32_t result = 0;
  switch (mode) {
    case 0:
      result = static_cast<std::uint32_t>(first_unit[0]) -
               static_cast<std::uint32_t>(second_unit[0]);
      break;
    case 1:
      result = hooks.unit_band_below_two(second_unit)
                   ? static_cast<std::uint32_t>(second_unit[2])
                   : 0xffffffffU;
      if (hooks.unit_band_below_two(first_unit)) {
        result -= static_cast<std::uint32_t>(first_unit[2]);
      } else {
        ++result;
      }
      break;
    case 2:
      result = hooks.unit_band_below_two(second_unit)
                   ? static_cast<std::uint32_t>(second_unit[3])
                   : 0xffffffffU;
      if (hooks.unit_band_below_two(first_unit)) {
        result -= static_cast<std::uint32_t>(first_unit[3]);
      } else {
        ++result;
      }
      break;
    case 3:
    case 4: {
      const auto first_state = hooks.unit_record_state(first_unit);
      const auto second_state = hooks.unit_record_state(second_unit);
      result = static_cast<std::uint32_t>(first_state) -
               static_cast<std::uint32_t>(second_state);
      break;
    }
    case 5:
      result = hooks.unit_band_below_two(second_unit)
                   ? static_cast<std::uint32_t>(
                         hooks.scaled_unit_value(second_unit))
                   : hooks.formatted_unit_quantity(second_unit[0]);
      if (hooks.unit_band_below_two(first_unit)) {
        result -= static_cast<std::uint32_t>(
            hooks.scaled_unit_value(first_unit));
      } else {
        result -= hooks.formatted_unit_quantity(first_unit[0]);
      }
      break;
    case 6: {
      const auto first_cost = hooks.unit_action_cost(first_unit);
      const auto second_cost = hooks.unit_action_cost(second_unit);
      result = first_cost - second_cost;
      break;
    }
    case 7:
      if (hooks.unit_band_not_three(second_unit)) {
        const auto second_class_count =
            hooks.class_record_count(second_unit[0]);
        const auto second_action_count =
            hooks.action_record_count(second_unit[0]);
        result = static_cast<std::uint32_t>(second_class_count) +
                 static_cast<std::uint32_t>(second_action_count);
      } else {
        result = hooks.mapped_class_value(second_unit[0]);
      }
      if (hooks.unit_band_not_three(first_unit)) {
        const auto first_class_count = hooks.class_record_count(first_unit[0]);
        const auto first_action_count = hooks.action_record_count(first_unit[0]);
        result -= static_cast<std::uint32_t>(first_class_count) +
                  static_cast<std::uint32_t>(first_action_count);
      } else {
        result -= hooks.mapped_class_value(first_unit[0]);
      }
      break;
    case 8:
      result = load_u32(second_unit, 4U) - load_u32(first_unit, 4U);
      break;
    case 9: {
      const auto first_condition = hooks.unit_condition_total(first_unit);
      const auto second_condition = hooks.unit_condition_total(second_unit);
      result = first_condition - second_condition;
      break;
    }
    case 10: {
      const auto second_state = hooks.early_unit_state(second_unit);
      const auto first_state = hooks.early_unit_state(first_unit);
      result = second_state - first_state;
      break;
    }
    case 11:
      result = hooks.unit_band_not_three(second_unit)
                   ? hooks.class_record_count(second_unit[0])
                   : hooks.mapped_class_value(second_unit[0]);
      if (hooks.unit_band_not_three(first_unit)) {
        result -= hooks.class_record_count(first_unit[0]);
      } else {
        result -= hooks.mapped_class_value(first_unit[0]);
      }
      break;
    case 12:
      result = load_u32(first_unit, 8U) - load_u32(second_unit, 8U);
      break;
    default:
      return 0;
  }
  return static_cast<std::int32_t>(result);
}

}  // namespace caocao::native
