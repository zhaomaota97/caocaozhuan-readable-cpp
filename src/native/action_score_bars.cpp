#include <caocao/native/action_score_bars.hpp>

#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uintptr_t kSpecialRecord = 0x00492F90U;

const void* address_pointer(std::uintptr_t address) noexcept {
  return reinterpret_cast<const void*>(address);
}

std::uint32_t load_u32(const void* object, std::uint32_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  return static_cast<std::uint32_t>(bytes[offset]) |
      (static_cast<std::uint32_t>(bytes[offset + 1U]) << 8U) |
      (static_cast<std::uint32_t>(bytes[offset + 2U]) << 16U) |
      (static_cast<std::uint32_t>(bytes[offset + 3U]) << 24U);
}

std::uint8_t load_u8(const void* object, std::uint32_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

const void* __cdecl default_unit_record(
    std::uint32_t unit_index) noexcept {
  return differential_unit_record(unit_index);
}

std::uint8_t __fastcall default_record_byte_2c(
    const void* record, void*) noexcept {
  return record_byte_2c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_unit_entry_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

const void* __cdecl default_action_entry(
    std::uint32_t entry_index) noexcept {
  return address_pointer(
      kActionRecordBase +
      static_cast<std::uintptr_t>(entry_index) * kActionRecordStride);
}

std::uint8_t __fastcall default_record_triple_2e(
    const void* record, void*, std::uint32_t index) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(record), index);
}

std::uint16_t __fastcall default_special_word(
    const void* record, void*) noexcept {
  return record_word_3d06(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_receiver_predicate(
    const void* record, void*) noexcept {
  return byte_is_zero(record);
}

const ActionScoreBarDependencies kDefaultDependencies = {
    &default_unit_record,
    &default_record_byte_2c,
    &default_unit_entry_index,
    &default_action_entry,
    &default_record_triple_2e,
    &action_condition_class,
    &action_score_with_floor,
    &unsigned_saturating_subtract,
    &default_special_word,
    &default_receiver_predicate,
};

ActionScoreBarDependencies dependencies = kDefaultDependencies;

std::uint32_t projected_score(
    std::uint32_t projected, std::uint32_t threshold) noexcept {
  const auto difference = projected - threshold;
  if (difference * 8U + 0x20U <= 0xC8U) {
    return difference * 8U + 0x20U;
  }
  return 0xC8U;
}

std::uint32_t suppressed_large_score(
    std::uint32_t projected, std::uint32_t threshold,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto difference = projected - threshold;
  const auto first = hooks.saturating_subtract(0x20U, difference * 4U);
  if (first < 10U) return 10U;
  return hooks.saturating_subtract(0x20U, difference * 4U);
}

std::uint32_t suppressed_small_score(
    std::uint32_t projected, std::uint32_t threshold) noexcept {
  const auto difference = projected - threshold;
  if (difference * 2U + 8U <= 0x64U) {
    return difference * 2U + 8U;
  }
  return 0x64U;
}

std::uint32_t fully_suppressed_score(
    std::uint32_t projected, std::uint32_t threshold,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto difference = projected - threshold;
  const auto first = hooks.saturating_subtract(8U, difference);
  if (first == 0U) return 1U;
  return hooks.saturating_subtract(8U, difference);
}

std::uint32_t scale_action_score(
    const void* action_record, std::uint32_t factor,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto score = static_cast<std::uint32_t>(
      hooks.score(action_record, nullptr));
  return (score * factor) / 10U;
}

}  // namespace

ActionScoreBarDependencies& action_score_bar_dependencies() noexcept {
  return dependencies;
}

void reset_action_score_bar_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_1(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept {
  return action_panel_score_bar_40379b_with_dependencies(
      receiver, unused_edx, unit_index, dependencies);
}

std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_2(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept {
  return action_panel_score_bar_40397d_with_dependencies(
      receiver, unused_edx, unit_index, dependencies);
}

std::uint32_t __fastcall action_panel_score_bar_action_score_bars_slot_3(
    const void* receiver, void* unused_edx,
    std::uint32_t unit_index) noexcept {
  return action_panel_score_bar_403a85_with_dependencies(
      receiver, unused_edx, unit_index, dependencies);
}

std::uint32_t __fastcall action_panel_score_bar_40379b_with_dependencies(
    const void* receiver, void*, std::uint32_t unit_index,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto action_record = address_pointer(load_u32(receiver, 8U));
  const auto receiver_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(action_record, nullptr));

  const auto selected_unit = hooks.unit_record(load_u8(receiver, 1U));
  const auto unit_entry = hooks.unit_entry_index(selected_unit, nullptr);
  const auto entry = hooks.action_entry(unit_entry);
  const auto entry_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(entry, nullptr));

  if (load_u32(receiver, 0x600U) == 0U) return 0U;

  const auto indexed = unit_index & 0xFFU;
  const auto projected = load_u32(receiver, indexed * 4U + 0x84U);
  const auto current_field = field_u32_default_attack_value(selected_unit);

  std::uint32_t factor = 0U;
  if (projected < current_field) {
    if (receiver_byte < entry_byte) {
      factor = suppressed_small_score(entry_byte, receiver_byte);
    } else {
      factor = fully_suppressed_score(
          receiver_byte, entry_byte, hooks);
    }
  } else {
    if (receiver_byte < entry_byte) {
      factor = projected_score(entry_byte, receiver_byte);
    } else {
      factor = suppressed_large_score(
          receiver_byte, entry_byte, hooks);
    }
    const auto special_threshold =
        hooks.unit_entry_index(selected_unit, nullptr);
    if (special_threshold == static_cast<std::uint32_t>(
            hooks.special_word(address_pointer(kSpecialRecord), nullptr))) {
      factor <<= 1U;
    }
  }

  return scale_action_score(
      action_record, factor, hooks);
}

std::uint32_t __fastcall action_panel_score_bar_40397d_with_dependencies(
    const void* receiver, void*, std::uint32_t unit_index,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto action_record = address_pointer(load_u32(receiver, 8U));
  const auto receiver_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(action_record, nullptr));

  const auto selected_unit = hooks.unit_record(load_u8(receiver, 1U));
  const auto unit_entry = hooks.unit_entry_index(selected_unit, nullptr);
  const auto entry = hooks.action_entry(unit_entry);
  const auto entry_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(entry, nullptr));

  if (load_u32(receiver, 0x600U) == 0U) return 0U;

  const auto condition_entry = hooks.record_triple_2e(
      action_record, nullptr, 0U);
  if ((hooks.condition_class(condition_entry) & 0xFFU) != 0U) return 0U;

  const auto indexed = unit_index & 0xFFU;
  std::uint32_t factor = 0U;
  if (load_u32(receiver, indexed * 4U + 0x84U) == 0U &&
      load_u32(receiver, indexed * 4U + 0x254U) == 0U) {
    factor = 1U;
  } else {
    factor = 3U;
    if (entry_byte < receiver_byte) factor = 2U;
  }
  return scale_action_score(action_record, factor, hooks);
}

std::uint32_t __fastcall action_panel_score_bar_403a85_with_dependencies(
    const void* receiver, void*, std::uint32_t unit_index,
    ActionScoreBarDependencies& hooks) noexcept {
  const auto action_record = address_pointer(load_u32(receiver, 8U));
  const auto receiver_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(action_record, nullptr));

  const auto selected_unit = hooks.unit_record(load_u8(receiver, 1U));
  const auto unit_entry = hooks.unit_entry_index(selected_unit, nullptr);
  const auto entry = hooks.action_entry(unit_entry);
  const auto entry_byte = static_cast<std::uint32_t>(
      hooks.record_byte_2c(entry, nullptr));

  if (hooks.receiver_predicate(selected_unit, nullptr) == 0U) return 0U;

  const auto indexed = unit_index & 0xFFU;
  std::uint32_t factor = 0U;
  if (load_u32(receiver, indexed * 4U + 0x84U) == 0U &&
      load_u32(receiver, indexed * 4U + 0x254U) == 0U) {
    factor = 1U;
  } else {
    factor = 4U;
    if (receiver_byte < entry_byte) factor = 3U;
  }
  const auto score_entry =
      hooks.unit_entry_index(selected_unit, nullptr);
  const auto score_record = hooks.action_entry(score_entry);
  return scale_action_score(
      score_record, factor, hooks);
}

}  // namespace caocao::native
