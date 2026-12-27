#include <caocao/native/action_panel_secondary.hpp>

#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_sound_dispatch.hpp>
#include <caocao/native/action_unit_card_draw.hpp>
#include <caocao/native/action_value_display.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitRecords = 0x004B2C50U;
constexpr std::uintptr_t kActionRecords = 0x004A1B68U;
constexpr std::uintptr_t kConfigurationState = 0x004B0770U;
constexpr std::uintptr_t kActionSoundState = 0x00497750U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

std::uint32_t __fastcall default_marker(
    void* record, void* unused_edx, std::int32_t marker) noexcept {
  (void)unused_edx;
  return record_has_marker(record, nullptr, marker);
}

void __fastcall default_set_bits(
    void* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  set_record_bits_1e(static_cast<std::uint8_t*>(record), mask);
}

std::uint8_t __fastcall default_record_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return record_byte_2b(static_cast<const std::uint8_t*>(record));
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

std::uint32_t __fastcall default_class_id(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_add_available_actions(record);
}

void __fastcall default_secondary_digit(
    void* record, void* unused_edx, std::uint32_t mode,
    std::int32_t value) noexcept {
  (void)unused_edx;
  set_action_secondary_digit(record, nullptr, mode, value);
}

std::uint32_t __fastcall default_state_zero(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return byte_is_zero(record);
}

std::uint8_t __fastcall default_binding(
    const void* record, void* unused_edx, std::uint32_t value) noexcept {
  (void)unused_edx;
  return record_key_binding(
      static_cast<const std::uint8_t*>(record), value);
}

void __fastcall default_clear_bits(
    void* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  clear_record_bits_0d(static_cast<std::uint8_t*>(record), mask);
}

const ActionPanelSecondaryDependencies kDefaultDependencies = {
    &default_marker,
    &default_set_bits,
    &default_record_state,
    &random_less_than,
    &draw_action_unit_card,
    &default_attack_value,
    &action_record_apply_score_cap_500,
    &default_movement_value,
    &action_record_apply_score_cap,
    &default_class_id,
    &default_secondary_digit,
    &default_state_zero,
    &default_binding,
    &dispatch_action_sound,
    &default_clear_bits,
};

ActionPanelSecondaryDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  return static_cast<std::uint32_t>(bytes[0]) |
      (static_cast<std::uint32_t>(bytes[1]) << 8U) |
      (static_cast<std::uint32_t>(bytes[2]) << 16U) |
      (static_cast<std::uint32_t>(bytes[3]) << 24U);
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object) + offset;
  const auto value = static_cast<std::uintptr_t>(bytes[0]) |
      (static_cast<std::uintptr_t>(bytes[1]) << 8U) |
      (static_cast<std::uintptr_t>(bytes[2]) << 16U) |
      (static_cast<std::uintptr_t>(bytes[3]) << 24U);
  return reinterpret_cast<void*>(value);
}

std::uint8_t* unit_record(std::uint8_t unit) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      kUnitRecords + static_cast<std::uint32_t>(unit) * kUnitRecordStride);
}

void* action_record(std::uint32_t class_id) noexcept {
  return reinterpret_cast<void*>(
      kActionRecords + class_id * kActionRecordStride);
}

}  // namespace

ActionPanelSecondaryDependencies&
action_panel_secondary_dependencies() noexcept {
  return dependencies;
}

void reset_action_panel_secondary_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall update_action_panel_secondary(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_panel_secondary_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto special_zero = bytes[0x424U] == 0U ? 1U : 0U;
  auto* const action_data_record = load_pointer(receiver, 0x08U);

  for (std::uint8_t index = 0U; bytes[0x10U + index] != 0xFFU; ++index) {
    bytes[1] = bytes[0x10U + index];
    const auto selected_unit = bytes[1];
    auto* const selected_record = unit_record(selected_unit);
    const auto attack = load_u32(receiver, 0x84U + index * 4U);
    const auto movement = load_u32(receiver, 0x254U + index * 4U);
    const auto score = load_u32(receiver, 0x430U + index * 4U);
    if (readable_runtime_trace_enabled()) {
      const auto selected_class = hooks.class_id(selected_record, nullptr);
      auto* const selected_action_record = action_record(selected_class);
      std::fprintf(stderr,
                   "action-panel-value index=%u unit=%u attack=%ld "
                   "movement=%ld score=%ld limit=%ld class=%u family=%02x "
                   "has-attack=%u\n",
                   static_cast<unsigned int>(index),
                   static_cast<unsigned int>(selected_unit),
                   static_cast<long>(attack), static_cast<long>(movement),
                   static_cast<long>(score),
                   static_cast<long>(hooks.attack_value(selected_record, nullptr) -
                                     attack),
                   static_cast<unsigned int>(selected_class),
                   static_cast<unsigned int>(
                       static_cast<const std::uint8_t*>(selected_action_record)[1]),
                   static_cast<unsigned int>(hooks.record_has_marker(
                       selected_action_record, nullptr, '>')));
      for (std::uint32_t marker_index = 0U; marker_index < 3U;
           ++marker_index) {
        const auto encoded = record_triple_2f(
            static_cast<const std::uint8_t*>(selected_action_record),
            marker_index);
        if (encoded == 0xFFU) continue;
        const auto* const marker_record = reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(
                0x004A1140U +
                static_cast<std::uint32_t>(encoded) * 0x19U));
        std::fprintf(stderr,
                     "action-marker-data index=%u encoded=%02x early=%u "
                     "byte11=%02x byte14=%02x\n",
                     static_cast<unsigned int>(marker_index),
                     static_cast<unsigned int>(encoded),
                     static_cast<unsigned int>(
                         nested_early_state_flag(marker_record) ? 1U : 0U),
                     static_cast<unsigned int>(
                         record_byte_11(marker_record)),
                     static_cast<unsigned int>(
                         record_byte_14(marker_record)));
      }
      std::fflush(stderr);
    }

    if (attack != 0U || movement != 0U) {
      if (hooks.record_has_marker(
              action_data_record, nullptr, '#') != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 8U);
      }
      if (hooks.record_byte_2b(
              action_data_record, nullptr) == '2' &&
          hooks.random_less_than(0x3CU) != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 8U);
      }
      if (hooks.record_has_marker(
              action_data_record, nullptr, '$') != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 0x10U);
      }
      if (hooks.record_byte_2b(
              action_data_record, nullptr) == '1' &&
          hooks.random_less_than(0x3CU) != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 0x10U);
      }
      if (hooks.record_has_marker(
              action_data_record, nullptr, '%') != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 2U);
      }
      if (hooks.record_byte_2b(
              action_data_record, nullptr) == '*' &&
          hooks.random_less_than(0x3CU) != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 2U);
      }
      if (hooks.record_has_marker(
              action_data_record, nullptr, '&') != 0U) {
        hooks.set_bits_update_action_panel_secondary(selected_record, nullptr, 4U);
      }
    }

    hooks.draw_action_panel_secondary_dependencies(selected_unit, bytes[0], attack, movement, 0U, 0U,
                      score, special_zero);
    const auto attack_before = hooks.attack_value(selected_record, nullptr);
    hooks.apply_attack_limit(
        reinterpret_cast<std::uint32_t*>(selected_record), nullptr,
        attack_before - attack);
    if (readable_runtime_trace_enabled() && attack != 0U) {
      std::fprintf(stderr,
                   "action-panel-attack-damage attacker=%u defender=%u "
                   "before=%lu requested=%lu after=%lu\n",
                   static_cast<unsigned int>(bytes[0]),
                   static_cast<unsigned int>(selected_unit),
                   static_cast<unsigned long>(attack_before),
                   static_cast<unsigned long>(attack),
                   static_cast<unsigned long>(
                       hooks.attack_value(selected_record, nullptr)));
      std::fflush(stderr);
    }
    hooks.apply_movement_limit(
        reinterpret_cast<std::uint32_t*>(selected_record), nullptr,
        hooks.movement_value(selected_record, nullptr) - movement);

    const auto selected_class = hooks.class_id(
        selected_record, nullptr);
    auto* const selected_action_record = action_record(selected_class);
    hooks.set_secondary_digit(
        selected_action_record, nullptr, 1U,
        static_cast<std::int32_t>(score));

    if (static_cast<std::int32_t>(attack) > 0) {
      const auto attack_value = hooks.attack_value(
          selected_record, nullptr);
      if (attack_value != 0U) {
        const auto sound_class = hooks.class_id(
            selected_record, nullptr);
        auto* const sound_action_record = action_record(sound_class);
        if (hooks.record_has_marker(
                sound_action_record, nullptr, '>') == 0U) {
          hooks.clear_bits(selected_record, nullptr, 0x20U);
          continue;
        }
        if (hooks.record_byte_5_is_zero(
                selected_record, nullptr) == 0U) {
          (void)hooks.dispatch_sound(
              reinterpret_cast<void*>(kActionSoundState), nullptr, 0x57U,
              selected_unit, 0, 1);
        } else if (hooks.configuration_binding(
                       reinterpret_cast<void*>(kConfigurationState), nullptr,
                       0x57U) != 0U) {
          (void)hooks.dispatch_sound(
              reinterpret_cast<void*>(kActionSoundState), nullptr, 0x57U,
              selected_unit, 0, 0);
        }
      }
    }
    hooks.clear_bits(selected_record, nullptr, 0x20U);
  }
}

}  // namespace caocao::native
