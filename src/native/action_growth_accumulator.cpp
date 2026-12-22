#include <caocao/native/action_growth_accumulator.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kClassRows = 0x004ABFA0U;
constexpr std::uint32_t kClassRowStride = 0x1BU;

std::uint8_t __fastcall default_indexed_byte(
    const void* row, void*, std::uint32_t index) noexcept {
  return record_indexed_byte_02(static_cast<const std::uint8_t*>(row), index);
}

std::uint8_t __fastcall default_tier(
    const void* record, void*, std::uint32_t index) noexcept {
  return field_tier(record, index);
}

std::uint32_t __cdecl default_subtract(
    std::uint32_t value, std::uint32_t amount) noexcept {
  return unsigned_saturating_subtract(value, amount);
}

constexpr ActionGrowthAccumulatorDependencies kDefaultDependencies = {
    &default_indexed_byte,
    &default_tier,
    &default_subtract,
};

ActionGrowthAccumulatorDependencies dependencies = kDefaultDependencies;

std::uint32_t read_row_value(
    const void* record, std::uint32_t row_index, std::uint32_t index,
    const ActionGrowthAccumulatorDependencies& hooks) noexcept {
  const auto row = reinterpret_cast<const void*>(
      kClassRows + row_index * kClassRowStride);
  std::uint32_t value = hooks.indexed_byte_action_growth_accumulator_dependencies(row, nullptr, index);
  value &= 0xFFU;
  if (index < 5U) {
    value = (value +
        static_cast<std::uint32_t>(hooks.tier(
            record, nullptr, index))) >> 1U;
  }
  return value;
}

}  // namespace

ActionGrowthAccumulatorDependencies&
action_growth_accumulator_dependencies() noexcept {
  return dependencies;
}

void reset_action_growth_accumulator_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall calculate_action_growth(
    const void* record, void* unused_edx, std::uint32_t index) noexcept {
  return calculate_action_growth_4089cb_with_dependencies(
      record, unused_edx, index, dependencies);
}

std::int32_t __fastcall calculate_action_growth_4089cb_with_dependencies(
    const void* record, void*, std::uint32_t index,
    const ActionGrowthAccumulatorDependencies& hooks) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(record);
  std::uint32_t result = 0U;
  std::uint32_t remaining = static_cast<std::uint32_t>(bytes[0x2C]) - 1U;
  const std::uint8_t original_row = bytes[0x2B];

  if (original_row <= 0x26U) {
    const auto remainder = static_cast<std::uint32_t>(original_row % 3U);
    if (remainder == 2U && remaining + 1U >= 30U) {
      const auto value = read_row_value(
          record, static_cast<std::uint32_t>(original_row - 1U), index, hooks);
      result += value * 15U;
      remaining = hooks.saturating_subtract_calculate_action_growth_4089cb_with_dependencies(remaining, 15U);
    }
    if (remainder != 0U && remaining + 1U >= 15U) {
      const auto value = read_row_value(
          record, static_cast<std::uint32_t>(original_row - 1U), index, hooks);
      result += value * 15U;
      remaining = hooks.saturating_subtract_calculate_action_growth_4089cb_with_dependencies(remaining, 15U);
    }
  }

  const auto value = read_row_value(record, original_row, index, hooks);
  result += remaining * value;
  return static_cast<std::int32_t>(result);
}

}  // namespace caocao::native
