#include <caocao/native/action_panel_update.hpp>

#include <caocao/native/action_condition_ratios.hpp>
#include <caocao/native/action_score_bars.hpp>
#include <caocao/native/combat_score.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/record_validation.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kActionGate = 0x00492E04U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kCandidateLaneSize = 0x74U;

void* __cdecl default_fill(
    void* destination, std::size_t count, int value) noexcept {
  return std::memset(destination, value, count);
}

const void* __cdecl default_unit_record(
    std::uint32_t unit_index) noexcept {
  return differential_unit_record(unit_index);
}

std::uint32_t __fastcall default_class_id(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

std::uint32_t __fastcall default_marker(
    void* record, void* unused_edx, std::int32_t marker) noexcept {
  (void)unused_edx;
  return record_has_marker(record, nullptr, marker);
}

std::uint32_t __fastcall default_combat_score(
    const void* source_record, void* unused_edx,
    const void* target_record, std::int32_t probability_enabled,
    std::int32_t reduce_score) noexcept {
  (void)unused_edx;
  return combat_score(
      source_record, nullptr, target_record, probability_enabled,
      reduce_score);
}

std::uint32_t __fastcall default_attack_value(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_movement_value(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_movement_value(record);
}

std::uint32_t __cdecl default_global_gate() noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, reinterpret_cast<const void*>(kActionGate),
              sizeof(value));
  return value;
}

const ActionPanelScoreUpdateDependencies kDefaultDependencies = {
    &default_fill,
    &default_unit_record,
    &default_class_id,
    &default_marker,
    &default_combat_score,
    &default_attack_value,
    &default_movement_value,
    &action_condition_marker_ratio,
    &random_less_than,
    &action_panel_score_bar_action_score_bars_slot_1,
    &action_panel_score_bar_action_score_bars_slot_2,
    &action_panel_score_bar_action_score_bars_slot_3,
    &default_global_gate,
};

ActionPanelScoreUpdateDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object) + offset;
  bytes[0] = static_cast<std::uint8_t>(value);
  bytes[1] = static_cast<std::uint8_t>(value >> 8U);
  bytes[2] = static_cast<std::uint8_t>(value >> 16U);
  bytes[3] = static_cast<std::uint8_t>(value >> 24U);
}

const void* load_pointer(const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

void* action_record(std::uint32_t class_id) noexcept {
  return reinterpret_cast<void*>(
      kActionRecords + class_id * kActionRecordStride);
}

}  // namespace

ActionPanelScoreUpdateDependencies&
action_panel_score_update_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_score_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_panel_default_update(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_score_update_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  hooks.fill_initialize_action_panel(bytes + 0x84U, kCandidateLaneSize, 0);
  hooks.fill_initialize_action_panel(bytes + 0x254U, kCandidateLaneSize, 0);

  for (std::uint8_t index = 0U;; ++index) {
    const auto candidate = bytes[0x10U + index];
    if (candidate == 0xFFU) return;
    bytes[1] = candidate;

    const auto* const selected_record = hooks.unit_record(candidate);
    const auto class_id = hooks.class_id(selected_record, nullptr);
    auto* const selected_action_record = action_record(class_id);
    const auto probability_enabled = 1;
    const auto reduce_score = hooks.read_global_action_panel_tail_dependencies() != 0U ? 1 : 0;
    auto attack = hooks.combat_score(
        load_pointer(receiver, 0x0CU), nullptr, selected_action_record,
        probability_enabled, reduce_score);
    store_u32(receiver, 0x84U + static_cast<std::size_t>(index) * 4U,
              attack);

    if (index == 0U && hooks.attack_value(
                            selected_record, nullptr) != 0U) {
      const auto threshold = static_cast<std::uint8_t>(
          hooks.marker_ratio(receiver, nullptr));
      if (hooks.random_less_than(threshold) != 0U) {
        if (hooks.record_has_marker(
                selected_action_record, nullptr, '9') == 0U) {
          const auto signed_score = static_cast<std::int32_t>(attack);
          const auto product = static_cast<std::uint32_t>(signed_score) * 3U;
          const auto truncated = static_cast<std::int32_t>(product) / 2;
          attack = static_cast<std::uint32_t>(truncated);
        } else {
          attack = 0U;
        }
        store_u32(receiver, 0x84U + static_cast<std::size_t>(index) * 4U,
                  attack);
        store_u32(receiver, 0x604U, 1U);
      }
    }

    if (bytes[0x608U] != 0U &&
        hooks.record_has_marker(
            selected_action_record, nullptr, ':') != 0U) {
      attack = 0U;
      store_u32(receiver, 0x84U + static_cast<std::size_t>(index) * 4U,
                attack);
    }

    if (hooks.record_has_marker(
            selected_action_record, nullptr, '<') != 0U &&
        hooks.movement_value(selected_record, nullptr) != 0U) {
      auto movement = hooks.movement_value(
          selected_record, nullptr);
      if (movement < attack) {
        movement = hooks.movement_value(selected_record, nullptr);
      } else {
        movement = attack;
      }
      store_u32(
          receiver, 0x254U + static_cast<std::size_t>(index) * 4U,
          movement);
      attack = 0U;
      store_u32(receiver, 0x84U + static_cast<std::size_t>(index) * 4U,
                attack);
    } else {
      const auto limit = hooks.attack_value(
          selected_record, nullptr);
      if (limit < attack) {
        attack = hooks.attack_value(selected_record, nullptr);
      }
      store_u32(receiver, 0x84U + static_cast<std::size_t>(index) * 4U,
                attack);
    }

    auto first_bar = hooks.score_bar_update_action_panel_slot_1(receiver, nullptr, index);
    if (load_u32(receiver, 0x428U) < first_bar) {
      first_bar = hooks.score_bar_update_action_panel_slot_1(receiver, nullptr, index);
    } else {
      first_bar = load_u32(receiver, 0x428U);
    }
    store_u32(receiver, 0x428U, first_bar);

    auto second_bar = hooks.score_bar_update_action_panel_slot_2(receiver, nullptr, index);
    if (load_u32(receiver, 0x42CU) < second_bar) {
      second_bar = hooks.score_bar_update_action_panel_slot_2(receiver, nullptr, index);
    } else {
      second_bar = load_u32(receiver, 0x42CU);
    }
    store_u32(receiver, 0x42CU, second_bar);

    store_u32(
        receiver, 0x430U + static_cast<std::size_t>(index) * 4U,
        hooks.score_bar_action_panel_score_update_dependencies(receiver, nullptr, index));
  }
}

}  // namespace caocao::native
