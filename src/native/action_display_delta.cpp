#include <caocao/native/action_display_delta.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kItemRecords_4a1140 = 0x004A1140U;
constexpr std::uint32_t kItemStride = 0x19U;

const void* __fastcall default_select_action_record(
    const void* object, void*) noexcept {
  std::uint32_t index = 0U;
  std::memcpy(&index, object, sizeof(index));
  return differential_action_record_4a1b68(index);
}

std::uint8_t __fastcall default_item_condition(
    const void* record, void*) noexcept {
  return record_byte_11(static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_item_value(
    const void* record, void*) noexcept {
  return field_u8_41dd70(record);
}

std::uint32_t __fastcall default_limit_500(
    const void* record, void*) noexcept {
  return action_score_limit_500_40721b(record, nullptr);
}

std::uint32_t __fastcall default_limit_250(
    const void* record, void*) noexcept {
  return action_score_limit_250_40724a(record, nullptr);
}

constexpr ActionDisplayDeltaDependencies kDefaultDependencies = {
    &default_select_action_record,
    &default_item_condition,
    &default_item_value,
    &default_limit_500,
    &default_limit_250,
};

ActionDisplayDeltaDependencies dependencies = kDefaultDependencies;

std::uint32_t field_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const void* item_record(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(
      kItemRecords_4a1140 + (index & 0xffU) * kItemStride);
}

}  // namespace

ActionDisplayDeltaDependencies& action_display_delta_dependencies() noexcept {
  return dependencies;
}

void reset_action_display_delta_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_display_delta_43c42e(
    const void* object, void*, std::uint32_t item_index) noexcept {
  auto& hooks = action_display_delta_dependencies();
  const auto* const action_record = hooks.select_action_record(object, nullptr);
  const auto* const item = item_record(item_index);
  const auto condition = hooks.item_condition_409540(item, nullptr);
  std::uint32_t value = hooks.item_value_41dd70(item, nullptr);

  if (condition == 0x3fU) {
    if (value == 0xffU) {
      value = hooks.limit_500_40721b(action_record, nullptr) -
              field_u32(object, 0x10);
    } else {
      const auto available = hooks.limit_500_40721b(
          action_record, nullptr) - field_u32(object, 0x10);
      if (available < value) {
        value = hooks.limit_500_40721b(action_record, nullptr) -
                field_u32(object, 0x10);
      }
    }
  } else if (condition == 0x40U) {
    if (value == 0xffU) {
      value = hooks.limit_250_40724a(action_record, nullptr) -
              field_u32(object, 0x14);
    } else {
      const auto available = hooks.limit_250_40724a(
          action_record, nullptr) - field_u32(object, 0x14);
      if (available < value) {
        value = hooks.limit_250_40724a(action_record, nullptr) -
                field_u32(object, 0x14);
      }
    }
  }
  return value;
}

}  // namespace caocao::native
