#include <caocao/native/action_growth_row.hpp>

#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kClassRowBase = 0x004ABFA0U;
constexpr std::uint32_t kClassRowStride = 0x1BU;

constexpr std::array<std::uint8_t, 21> kLowGrowthTable = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
    17, 18, 19, 20,
};

constexpr std::array<std::uint8_t, 6> kMiddleGrowthTable = {
    0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B,
};

std::uint8_t __fastcall default_indexed_byte(
    const void* class_row, void*, std::int32_t index) noexcept {
  return record_indexed_byte_09(
      static_cast<const std::uint8_t*>(class_row), index);
}

std::uint8_t __cdecl default_subtract(
    std::uint32_t value, std::uint32_t amount) noexcept {
  return byte_saturating_subtract_47fad0(value, amount);
}

constexpr ActionGrowthRowDependencies kDefaultDependencies = {
    &default_indexed_byte,
    &default_subtract,
};

ActionGrowthRowDependencies dependencies = kDefaultDependencies;

const void* class_row_address(std::uint8_t class_index) noexcept {
  const auto address = kClassRowBase + class_index * kClassRowStride;
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

std::uint8_t completion_flags(std::uint8_t value) noexcept {
  return value < 3U ? 0U : 0xFFU;
}

}  // namespace

ActionGrowthRowDependencies& action_growth_row_dependencies() noexcept {
  return dependencies;
}

void reset_action_growth_row_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_action_growth_row_407fe7(
    void* action_record, void* unused_edx, std::uint32_t selector,
    std::int32_t decrement) noexcept {
  prepare_action_growth_row_407fe7_with_dependencies(
      action_record, unused_edx, selector, decrement, dependencies);
}

void __fastcall prepare_action_growth_row_407fe7_with_dependencies(
    void* action_record, void*, std::uint32_t selector, std::int32_t decrement,
    const ActionGrowthRowDependencies& hooks) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(action_record);
  const auto progress = bytes[0x2C];
  std::uint8_t group = static_cast<std::uint8_t>(progress / 12U);
  if (group >= 3U) group = 2U;
  std::uint8_t tier = progress < 0x24U
      ? static_cast<std::uint8_t>((progress % 12U) / 4U + 1U)
      : 3U;

  if (decrement != 0) {
    tier = hooks.subtract(tier, 1U);
    if (tier < 1U) {
      if (group < 1U) {
        tier = 1U;
        group = 0U;
      } else {
        tier = 3U;
        group = hooks.subtract(group, 1U);
      }
    }
  }

  const auto selector_byte = static_cast<std::uint8_t>(selector);
  if (selector_byte > 1U) return;

  const auto* const row = class_row_address(bytes[0x2B]);
  std::uint8_t scan = selector_byte == 0U ? 0U : 0x0EU;
  const std::uint8_t limit = selector_byte == 0U ? 0x0EU : 0x12U;
  while (scan < limit && hooks.indexed_byte(row, nullptr, scan) == 0U) {
    ++scan;
  }
  if (scan >= limit) return;

  const std::uint8_t table_offset = static_cast<std::uint8_t>(
      group + (selector_byte == 0U ? (scan / 2U) * 3U
                                   : ((scan - 0x0EU) / 2U) * 3U));
  const std::uint8_t first = selector_byte == 0U
      ? kLowGrowthTable[table_offset]
      : kMiddleGrowthTable[table_offset];
  const auto base_offset = selector_byte == 0U ? 0x2EU : 0x31U;
  bytes[base_offset] = first;
  bytes[base_offset + 1U] = tier;
  bytes[base_offset + 2U] = completion_flags(tier);
}

}  // namespace caocao::native
