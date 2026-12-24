#include <caocao/native/configuration_stream_loading.hpp>

#include <caocao/native/action_record_average_level.hpp>
#include <caocao/native/campaign_transition_followup_actions.hpp>
#include <caocao/native/campaign_transition_overlay.hpp>
#include <caocao/native/configuration_block_access.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_use_commit.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_scene.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kEntryTable = 0x004A1140U;
constexpr std::uintptr_t kDrawTable = 0x004B0770U;
constexpr std::uintptr_t kTransitionRenderState = 0x004B3D08U;
constexpr std::uintptr_t kTransitionTable = 0x004B5DF0U;
constexpr std::uintptr_t kActionRecord = 0x004A1B68U;
constexpr std::uintptr_t kUnitMessage = 0x0048B3B8U;
constexpr std::uint32_t kEntryStride = 0x19U;

std::uint32_t __cdecl default_record_is_available(
    std::uintptr_t record) noexcept {
  return nested_state_band_is_below_two(
             reinterpret_cast<const void*>(record))
             ? 1U
             : 0U;
}

std::uint32_t __cdecl default_record_uses_early_value(
    std::uintptr_t record) noexcept {
  return nested_early_state_flag(reinterpret_cast<const void*>(record))
             ? 1U
             : 0U;
}

std::uint32_t __cdecl default_editor_mode_is_three() noexcept {
  return configuration_byte_is_three() ? 1U : 0U;
}

std::uintptr_t __cdecl default_record_entry(std::uint32_t identity) noexcept {
  return small_record_entry(identity);
}

void __cdecl default_show_unit_message(
    std::uint32_t mode, std::uintptr_t text,
    std::uint32_t value) noexcept {
  const std::array<std::uint32_t, 2> arguments = {
      static_cast<std::uint32_t>(text), value};
  (void)execute_title_menu_action(mode, arguments.data());
}

std::uint8_t __cdecl default_record_state_band(
    std::uintptr_t record) noexcept {
  return nested_state_band(reinterpret_cast<const void*>(record));
}

std::uint8_t __cdecl default_adjust_record(
    std::uint32_t identity) noexcept {
  return adjust_record_key_or_condition(
      reinterpret_cast<std::uint8_t*>(kDrawTable),
      reinterpret_cast<const std::uint8_t*>(kEntryTable), identity);
}

std::uint8_t __cdecl default_insert_request(
    std::uint8_t identity, std::uint8_t selection_x,
    std::uint8_t selection_y) noexcept {
  return insert_campaign_transition_request(
      reinterpret_cast<void*>(kDrawTable), nullptr, identity,
      selection_x, selection_y);
}

void __cdecl default_commit_item(
    std::uint32_t identity, std::uint8_t amount, std::uint32_t show_item,
    std::uint32_t target_identity, std::uint32_t play_secondary) noexcept {
  commit_item_use(
      reinterpret_cast<void*>(kTransitionTable), nullptr, identity, amount,
      static_cast<std::int32_t>(show_item), target_identity,
      static_cast<std::int32_t>(play_secondary));
}

std::uint8_t __cdecl default_record_byte_18(
    std::uintptr_t record) noexcept {
  return record_byte_18(reinterpret_cast<const std::uint8_t*>(record));
}

void __cdecl default_write_configuration_block(
    std::uint32_t selector, std::uint8_t value) noexcept {
  write_configuration_block(selector, value);
}

std::uint8_t __cdecl default_action_level_byte(
    std::uintptr_t record) noexcept {
  return record_byte_2c(reinterpret_cast<const std::uint8_t*>(record));
}

void __cdecl default_render_transition(
    std::uint32_t reward, const std::uint8_t* slots,
    std::int32_t alternate_path) noexcept {
  render_campaign_transition(
      reinterpret_cast<void*>(kTransitionRenderState), nullptr, reward, slots,
      alternate_path);
}

void __cdecl default_set_transition(std::uint32_t reward) noexcept {
  add_to_clamped_value(reinterpret_cast<void*>(kDrawTable), reward);
}

std::uint8_t __cdecl default_average_record_level() noexcept {
  return average_action_record_level();
}

const ConfigurationStreamLoadingDependencies kDefaultDependencies = {
    &select_packed_value,
    &default_average_record_level,
    &default_record_is_available,
    &default_record_uses_early_value,
    &default_editor_mode_is_three,
    &default_record_entry,
    &default_show_unit_message,
    &default_record_state_band,
    &default_adjust_record,
    &default_insert_request,
    &default_commit_item,
    &default_record_byte_18,
    &default_write_configuration_block,
    &default_action_level_byte,
    &default_render_transition,
    &default_set_transition,
};

ConfigurationStreamLoadingDependencies stream_dependencies =
    kDefaultDependencies;

std::uint32_t read_low_word(
    void* stream, std::uint32_t selector) noexcept {
  return static_cast<std::uint16_t>(
      configuration_stream_loading_dependencies().read_packed(
          stream, nullptr, selector));
}

std::uint32_t read_dword(
    void* stream, std::uint32_t selector) noexcept {
  return configuration_stream_loading_dependencies().read_packed(
      stream, nullptr, selector);
}

std::uintptr_t record_address(std::uint32_t identity) noexcept {
  return kEntryTable + (identity & 0xFFU) * kEntryStride;
}

std::uint8_t class_amount(
    std::uint8_t average_level, bool early_value) noexcept {
  if (early_value) {
    return static_cast<std::uint8_t>(
        std::min<std::uint32_t>(average_level / 4U + 1U, 9U));
  }
  if (average_level < 0x24U) {
    return static_cast<std::uint8_t>(
        ((average_level % 12U) >> 2U) + 1U);
  }
  return 3U;
}

std::uint8_t normalized_identity_byte(std::uint32_t word) noexcept {
  return static_cast<std::uint16_t>(word) == 0xFFFFU
             ? 0xFFU
             : static_cast<std::uint8_t>(word);
}

std::uint8_t normalized_parameter_byte(std::uint32_t word) noexcept {
  return static_cast<std::uint16_t>(word) == 0xFFFFU
             ? 0U
             : static_cast<std::uint8_t>(word);
}

}  // namespace

ConfigurationStreamLoadingDependencies&
configuration_stream_loading_dependencies() noexcept {
  return stream_dependencies;
}

void reset_configuration_stream_loading_dependencies() noexcept {
  stream_dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl configure_single_unit_from_stream(
    void* stream) noexcept {
  const auto identity = read_low_word(stream, 0x17U);
  if (identity == 0x8000U) return 5U;
  auto secondary = read_low_word(stream, 0x49U);
  if (secondary == 0x8000U) return 5U;
  auto condition = read_low_word(stream, 0x26U);
  if (condition == 0x8000U) return 5U;
  const auto tail = read_low_word(stream, 2U);
  if (tail == 0x8000U) return 5U;
  if (identity == 0xFFFFU || identity >= 0x68U) return 0U;

  if (secondary == 0xFFFFU) secondary = 0U;
  if (condition == 0xFFFFU) condition = 0U;

  auto& hooks = configuration_stream_loading_dependencies();
  const auto record = record_address(identity);
  auto amount = static_cast<std::uint8_t>(secondary);
  const auto average_level = hooks.average_record_level();
  const bool available = hooks.record_is_available(record) != 0U;
  bool early_value = false;
  if (available && secondary == 0U) {
    early_value = hooks.record_uses_early_value(record) != 0U;
    amount = class_amount(average_level, early_value);
  }

  if (hooks.editor_mode_is_three() != 0U) {
    hooks.commit_item(identity, amount, condition, tail, 1U);
  } else {
    hooks.show_unit_message(
        2U, kUnitMessage, hooks.record_entry(identity));
    const auto state_band = hooks.record_state_band(record);
    if (state_band == 3U) {
      (void)hooks.adjust_record(identity);
    } else {
      const auto insertion_early_value =
          hooks.record_uses_early_value(record) != 0U;
      const auto maximum = insertion_early_value ? 9U : 3U;
      std::uint8_t clamped = 0U;
      if (amount >= maximum) {
        amount = static_cast<std::uint8_t>(maximum);
        clamped = 0xFFU;
      }
      const auto first_extra = static_cast<std::uint8_t>(
          hooks.record_state_band(record) == 2U ? 0xFFU : clamped);
      const auto second_extra = static_cast<std::uint8_t>(
          hooks.record_state_band(record) == 2U ? 0xFFU : amount);
      (void)hooks.insert_request(
          static_cast<std::uint8_t>(identity), second_extra, first_extra);
    }
  }

  if (hooks.record_byte_18(record) != 0U) {
    hooks.write_configuration_block(identity + 3U, 1U);
  }
  return 1U;
}

std::uint32_t __cdecl configure_unit_group_from_stream(
    void* stream) noexcept {
  const auto reward_base = read_dword(stream, 4U);
  if (reward_base == 0x80000000U) return 5U;
  const auto first_identity = read_low_word(stream, 0x17U);
  if (first_identity == 0x8000U) return 5U;
  const auto first_parameter = read_low_word(stream, 0x49U);
  if (first_parameter == 0x8000U) return 5U;
  const auto second_identity = read_low_word(stream, 0x17U);
  if (second_identity == 0x8000U) return 5U;
  const auto second_parameter = read_low_word(stream, 0x49U);
  if (second_parameter == 0x8000U) return 5U;
  const auto third_identity = read_low_word(stream, 0x17U);
  if (third_identity == 0x8000U) return 5U;
  const auto third_parameter = read_low_word(stream, 0x49U);
  if (third_parameter == 0x8000U) return 5U;
  auto condition = read_low_word(stream, 0x26U);
  if (condition == 0x8000U) return 5U;
  if (condition == 0xFFFFU) condition = 0U;

  auto& hooks = configuration_stream_loading_dependencies();
  std::array<std::uint8_t, 3> identities = {
      normalized_identity_byte(first_identity),
      normalized_identity_byte(second_identity),
      normalized_identity_byte(third_identity),
  };
  std::array<std::uint8_t, 3> parameters = {
      normalized_parameter_byte(first_parameter),
      normalized_parameter_byte(second_parameter),
      normalized_parameter_byte(third_parameter),
  };
  const auto reward =
      static_cast<std::uint32_t>(hooks.action_level_byte(kActionRecord)) *
          100U +
      700U + reward_base;
  hooks.render_transition(
      reward, identities.data(), condition == 0U ? 0 : 1);
  hooks.set_transition(reward);

  const auto action_level = hooks.action_level_byte(kActionRecord);
  for (std::size_t index = 0; index < identities.size(); ++index) {
    const auto identity = identities[index];
    if (identity == 0xFFU) continue;
    const auto record = record_address(identity);
    if (hooks.record_is_available(record) != 0U &&
        parameters[index] == 0U) {
      parameters[index] = class_amount(
          action_level, hooks.record_uses_early_value(record) != 0U);
    }
    hooks.commit_item(identity, parameters[index], 0U, 0xFFFFU, 0U);
    if (hooks.record_byte_18(record) != 0U) {
      hooks.write_configuration_block(identity + 3U, 1U);
    }
  }
  return 1U;
}

}  // namespace caocao::native
