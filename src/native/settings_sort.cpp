#include <caocao/native/settings_sort.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kItemParameter4b28 = 0x00486B28U;

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

std::uintptr_t __cdecl default_item_parameter() noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, reinterpret_cast<const void*>(kItemParameter4b28),
              sizeof(value));
  return value;
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* identifier, void* unused_edx) noexcept {
  return find_unit_index_by_action_identity(identifier, unused_edx);
}

std::uint16_t __fastcall default_record_identity(
    const std::uint8_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_word_mask_0fff(record);
}

std::uint32_t __fastcall default_action_rank(
    const void* record, void* unused_edx) noexcept {
  return action_rank(record, unused_edx);
}

std::uint8_t __fastcall default_record_byte_2c(
    const std::uint8_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2c(record);
}

std::uint8_t __fastcall default_record_byte_2d(
    const std::uint8_t* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2d(record);
}

std::uint32_t __fastcall default_unit_field_10(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(unit_record);
}

std::uint32_t __fastcall default_unit_field_14(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_movement_value(unit_record);
}

const void* __fastcall default_unit_record(
    std::uint8_t unit_index, void* unused_edx) noexcept {
  (void)unused_edx;
  return differential_unit_record(unit_index);
}

std::uint32_t __fastcall default_score_0(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_500(record, unused_edx);
}

std::uint32_t __fastcall default_score_1(
    const void* record, void* unused_edx) noexcept {
  return action_score_limit_250(record, unused_edx);
}

std::uint32_t __fastcall default_score_2(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_1(record, unused_edx);
}

std::uint32_t __fastcall default_score_3(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_3(record, unused_edx);
}

std::uint32_t __fastcall default_score_4(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_2(record, unused_edx);
}

std::uint32_t __fastcall default_score_5(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_4(record, unused_edx);
}

std::uint32_t __fastcall default_score_6(
    const void* record, void* unused_edx) noexcept {
  return action_stat_default_action_score_slot_5(record, unused_edx);
}

std::uint32_t __fastcall default_unit_stat_0(
    const void* record, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_slot_1(record, unused_edx);
}

std::uint32_t __fastcall default_unit_stat_1(
    const void* record, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_2(record, unused_edx);
}

std::uint32_t __fastcall default_unit_stat_2(
    const void* record, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_slot_2(record, unused_edx);
}

std::uint32_t __fastcall default_unit_stat_3(
    const void* record, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_3(record, unused_edx);
}

std::uint32_t __fastcall default_unit_stat_4(
    const void* record, void* unused_edx) noexcept {
  return unit_stat_default_unit_stat_4(record, unused_edx);
}

const SettingsSortDependencies kDefaultDependencies = {
    &system_send_message,
    &default_item_parameter,
    &default_find_unit,
    &default_record_identity,
    &default_action_rank,
    &default_record_byte_2c,
    &default_record_byte_2d,
    &default_unit_field_10,
    &default_unit_field_14,
    &default_unit_record,
    {
        &default_score_0,
        &default_score_1,
        &default_score_2,
        &default_score_3,
        &default_score_4,
        &default_score_5,
        &default_score_6,
    },
    {
        &default_unit_stat_0,
        &default_unit_stat_1,
        &default_unit_stat_2,
        &default_unit_stat_3,
        &default_unit_stat_4,
    },
};

SettingsSortDependencies current_dependencies = kDefaultDependencies;

std::uint32_t load_u32_unaligned(const void* pointer) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, pointer, sizeof(value));
  return value;
}

std::int32_t wrapped_difference(std::uint32_t right,
                                std::uint32_t left) noexcept {
  return static_cast<std::int32_t>(right - left);
}

std::int32_t compare_unit_stat(
    SettingsSortDependencies& hooks, std::uint8_t left_unit,
    std::uint8_t right_unit, std::size_t index,
    const void* left, const void* right) noexcept {
  if (left_unit == 0xFFU || right_unit == 0xFFU) {
    const auto right_value = hooks.action_score[index + 2U](right, nullptr);
    const auto left_value = hooks.action_score[index + 2U](left, nullptr);
    return wrapped_difference(right_value, left_value);
  }
  const auto* const right_record =
      hooks.unit_record(right_unit, nullptr);
  const auto* const left_record =
      hooks.unit_record(left_unit, nullptr);
  const auto right_value = hooks.unit_stat[index](right_record, nullptr);
  const auto left_value = hooks.unit_stat[index](left_record, nullptr);
  return wrapped_difference(right_value, left_value);
}

}  // namespace

SettingsSortDependencies& settings_sort_dependencies() noexcept {
  return current_dependencies;
}

void reset_settings_sort_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

std::int32_t __fastcall get_settings_sort_spacing(
    const void* object, void* unused_edx, std::uint32_t index) noexcept {
  (void)unused_edx;
  auto& hooks = current_dependencies;
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto kind_table = load_u32_unaligned(bytes + 0x18U);
  const auto kind = load_u32_unaligned(
      reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(kind_table) + index * 4U));

  std::uintptr_t parameter = 0;
  std::int32_t offset = 0;
  switch (kind) {
    case 0:
      parameter = 0x00486BF0U;
      offset = 0xC;
      break;
    case 1:
      parameter = 0x00486AB8U;
      offset = 0xC;
      break;
    case 2:
      parameter = 0x00486AC4U;
      offset = 0xC;
      break;
    case 3:
      parameter = 0x00486AD4U;
      offset = 0xA;
      break;
    case 4:
      parameter = 0x00486C00U;
      offset = 0xA;
      break;
    case 5:
      parameter = 0x00486C00U;
      offset = 0xA;
      break;
    case 6:
      parameter = 0x00486AE8U;
      offset = 0xC;
      break;
    case 7:
      parameter = 0x00486AF8U;
      offset = 0xC;
      break;
    case 8:
      parameter = 0x00486B08U;
      offset = 0xC;
      break;
    case 9:
      parameter = 0x00486B18U;
      offset = 0xC;
      break;
    case 10:
      parameter = hooks.item_parameter();
      offset = 0xC;
      break;
    default:
      return 0;
  }

  const auto window = load_u32_unaligned(bytes + 0x10U);
  const auto result = hooks.send_message(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(window)),
      0x1011U, 0, static_cast<std::intptr_t>(parameter));
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(result) +
      static_cast<std::uint32_t>(offset));
}

std::int32_t __cdecl compare_settings_action_records(
    const void* left, const void* right, std::uint32_t mode) noexcept {
  auto& hooks = current_dependencies;
  const auto left_unit = hooks.find_unit(
      static_cast<const std::uint16_t*>(left), nullptr);
  const auto right_unit = hooks.find_unit(
      static_cast<const std::uint16_t*>(right), nullptr);

  switch (mode) {
    case 0: {
      const auto left_value = static_cast<std::int32_t>(hooks.record_identity(
          static_cast<const std::uint8_t*>(left), nullptr));
      const auto right_value = static_cast<std::int32_t>(hooks.record_identity(
          static_cast<const std::uint8_t*>(right), nullptr));
      return left_value - right_value;
    }
    case 1: {
      const auto right_value =
          static_cast<std::int32_t>(hooks.action_rank(right, nullptr) & 0xFFU);
      const auto left_value =
          static_cast<std::int32_t>(hooks.action_rank(left, nullptr) & 0xFFU);
      return right_value - left_value;
    }
    case 2: {
      const auto right_value = static_cast<std::int32_t>(hooks.record_byte_2c(
          static_cast<const std::uint8_t*>(right), nullptr));
      const auto left_value = static_cast<std::int32_t>(hooks.record_byte_2c(
          static_cast<const std::uint8_t*>(left), nullptr));
      return right_value - left_value;
    }
    case 3: {
      const auto right_value = static_cast<std::int32_t>(hooks.record_byte_2d(
          static_cast<const std::uint8_t*>(right), nullptr));
      const auto left_value = static_cast<std::int32_t>(hooks.record_byte_2d(
          static_cast<const std::uint8_t*>(left), nullptr));
      return right_value - left_value;
    }
    case 4: {
      if (left_unit == 0xFFU || right_unit == 0xFFU) {
        const auto right_value = hooks.action_score[0](right, nullptr);
        const auto left_value = hooks.action_score[0](left, nullptr);
        return wrapped_difference(right_value, left_value);
      }
      const auto right_value = hooks.unit_field_10(
          hooks.unit_record(right_unit, nullptr), nullptr);
      const auto left_value = hooks.unit_field_10(
          hooks.unit_record(left_unit, nullptr), nullptr);
      return wrapped_difference(right_value, left_value);
    }
    case 5: {
      if (left_unit == 0xFFU || right_unit == 0xFFU) {
        const auto right_value = hooks.action_score[1](right, nullptr);
        const auto left_value = hooks.action_score[1](left, nullptr);
        return wrapped_difference(right_value, left_value);
      }
      const auto right_value = hooks.unit_field_14(
          hooks.unit_record(right_unit, nullptr), nullptr);
      const auto left_value = hooks.unit_field_14(
          hooks.unit_record(left_unit, nullptr), nullptr);
      return wrapped_difference(right_value, left_value);
    }
    case 6:
      return compare_unit_stat(hooks, left_unit, right_unit, 0, left, right);
    case 7:
      return compare_unit_stat(hooks, left_unit, right_unit, 1, left, right);
    case 8:
      return compare_unit_stat(hooks, left_unit, right_unit, 2, left, right);
    case 9:
      return compare_unit_stat(hooks, left_unit, right_unit, 3, left, right);
    case 10:
      return compare_unit_stat(hooks, left_unit, right_unit, 4, left, right);
    default:
      return 0;
  }
}

}  // namespace caocao::native
