#include <caocao/native/unit_action_growth.hpp>

#include <caocao/native/action_growth_accumulator.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionRecordBase = 0x004a1b68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kGlobalModeRecord = 0x004b0770U;

void __fastcall default_store_class_row(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_8(record, value);
}

void __fastcall default_store_growth_count(
    void* record, void*, std::uint32_t value) noexcept {
  store_u8_invoke_slot_9(record, value);
}

std::uint8_t __fastcall default_action_record_class(
    const void* unit_record, void* unused_edx) noexcept {
  return action_record_class(unit_record, unused_edx);
}

std::uint8_t __fastcall default_global_mode_byte(
    const void* record, void*) noexcept {
  return record_byte_06(static_cast<const std::uint8_t*>(record));
}

std::int32_t __fastcall default_calculate_growth(
    const void* record, void* unused_edx, std::uint32_t lane) noexcept {
  return calculate_action_growth(record, unused_edx, lane);
}

void __fastcall default_increment_value(
    void* record, void* unused_edx, std::uint8_t lane,
    std::int32_t amount) noexcept {
  increment_action_value(record, unused_edx, lane, amount);
}

constexpr UnitActionGrowthDependencies kDefaultDependencies = {
    &default_store_class_row,
    &default_store_growth_count,
    &default_action_record_class,
    &default_global_mode_byte,
    &default_calculate_growth,
    &default_increment_value,
};

UnitActionGrowthDependencies dependencies = kDefaultDependencies;

void* fixed_action_record(std::uint32_t action_index) noexcept {
  const auto value = static_cast<std::uint32_t>(
      kActionRecordBase + action_index * kActionRecordStride);
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(value));
}

}  // namespace

UnitActionGrowthDependencies& unit_action_growth_dependencies() noexcept {
  return dependencies;
}

void reset_unit_action_growth_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_unit_action_growth(
    void* unit_record, void*, std::uint32_t mode,
    std::uint32_t growth_count) noexcept {
  auto& hooks = dependencies;
  const auto action_index =
      *static_cast<const std::uint32_t*>(unit_record);
  void* const action_record = fixed_action_record(action_index);
  const auto class_row = hooks.action_record_class(unit_record, nullptr);
  auto byte_mode = static_cast<std::uint8_t>(mode);

  if (action_index >= 0xaeU) {
    const auto configured = static_cast<std::uint8_t>(
        hooks.global_mode_byte(
            reinterpret_cast<const void*>(kGlobalModeRecord), nullptr));
    switch (configured) {
      case 0:
        byte_mode = 0U;
        break;
      case 1:
        byte_mode = 1U;
        break;
      case 2:
      case 3:
        byte_mode = 2U;
        break;
      default:
        break;
    }
  }

  const auto count = static_cast<std::uint8_t>(growth_count);
  if (byte_mode == 1U) {
    if (class_row < 0x27U && count >= 0x0fU) {
      hooks.store_class_row(action_record, nullptr, class_row + 1U);
    }
  } else if (byte_mode == 2U) {
    if (class_row < 0x27U) {
      if (count >= 0x1eU) {
        hooks.store_class_row(action_record, nullptr, class_row + 2U);
      } else if (count >= 0x0fU) {
        hooks.store_class_row(action_record, nullptr, class_row + 1U);
      }
    }
  }

  hooks.store_growth_count(action_record, nullptr, count);
  for (std::uint8_t lane = 0U; lane < 7U; ++lane) {
    const auto amount = hooks.calculate_growth(
        action_record, nullptr, lane);
    hooks.increment_value(action_record, nullptr, lane, amount);
  }
}

}  // namespace caocao::native
