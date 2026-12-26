#include <caocao/native/action_commands.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_map_refresh.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_effect_dispatch.hpp>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

void __cdecl default_prepare(
    std::uint8_t unit_index, std::uint8_t command,
    std::uint8_t value) noexcept {
  dispatch_unit_effect(unit_index, command, value);
}

void __fastcall default_refresh(
    const void* record, void* unused_edx) noexcept {
  refresh_action_map(record, unused_edx);
}

void __cdecl default_post_update(std::uint32_t action_index) noexcept {
  toggle_action_selection(action_index);
}

std::uint8_t __cdecl default_area_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile(coordinates);
}

void __fastcall default_area_apply(
    void* receiver, void*, std::uint32_t unit_identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept {
  apply_action_command(
      receiver, nullptr, unit_identity, command, value, prepare_visual);
}

constexpr ActionCommandDependencies kDefaultDependencies = {
    &default_prepare,
    &default_refresh,
    &default_post_update,
};

ActionCommandDependencies dependencies = kDefaultDependencies;

constexpr ActionCommandAreaDependencies kDefaultAreaDependencies = {
    &default_area_occupant,
    &default_area_apply,
};

ActionCommandAreaDependencies area_dependencies = kDefaultAreaDependencies;

std::uint32_t limited_axis_score(
    std::uint32_t current, std::uint32_t requested) noexcept {
  const auto selected = static_cast<std::int32_t>(current) <
                                static_cast<std::int32_t>(requested)
                            ? current
                            : requested;
  const auto remaining = current - selected;
  return remaining <= 1U ? 1U : remaining;
}

}  // namespace

ActionCommandDependencies& action_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionCommandAreaDependencies& action_command_area_dependencies() noexcept {
  return area_dependencies;
}

void reset_action_command_area_dependencies() noexcept {
  area_dependencies = kDefaultAreaDependencies;
}

void __fastcall apply_action_command(
    void*, void*, std::uint32_t unit_identity, std::uint8_t command,
    std::uint8_t value, std::int32_t prepare_visual) noexcept {
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-apply-start identity=%lu command=%u value=%u visual=%ld\n", static_cast<unsigned long>(unit_identity), static_cast<unsigned int>(command), static_cast<unsigned int>(value), static_cast<long>(prepare_visual));
    std::fflush(stderr);
  }
  if (unit_identity > 0x200U) return;

  const auto index_word = unit_index_by_field(unit_identity);
  const auto unit_index = static_cast<std::uint8_t>(index_word);
  if (unit_index == 0xffU) return;

  auto* const record = differential_unit_record(unit_index);
  if (configuration_byte_0c(record) != 2U) return;

  auto& hooks = action_command_dependencies();
  if (prepare_visual != 0 && command <= 6U) {
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-apply-stage=prepare unit=%u\n", static_cast<unsigned int>(unit_index));
      std::fflush(stderr);
    }
    hooks.prepare(unit_index, command, value);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(stderr, "action-apply-stage=prepare-complete unit=%u\n", static_cast<unsigned int>(unit_index));
      std::fflush(stderr);
    }
  }

  switch (command) {
    case 0: store_u8_apply_action_command_slot_1(record, value); break;
    case 1: store_u8_apply_action_command_slot_2(record, value); break;
    case 2: store_u8_apply_action_command_slot_3(record, value); break;
    case 3: store_u8_apply_action_command_slot_4(record, value); break;
    case 4: store_u8_apply_action_command_slot_5(record, value); break;
    case 5: store_u8_apply_action_command_slot_6(record, value); break;
    case 6:
      if ((value & 0x80U) == 0U) {
        set_record_bits_1e(record, value);
      } else {
        clear_configuration_bits_1e(record, value);
      }
      break;
    case 7: {
      const auto current = field_u32_default_attack_value(record);
      const auto limit = limited_axis_score(current, value);
      action_record_apply_score_cap_500(
          reinterpret_cast<std::uint32_t*>(record), nullptr, limit);
      break;
    }
    case 8: {
      const auto current = field_u32_default_movement_value(record);
      const auto limit = limited_axis_score(current, value);
      action_record_apply_score_cap(
          reinterpret_cast<std::uint32_t*>(record), nullptr, limit);
      break;
    }
    default: break;
  }
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-apply-stage=record-complete unit=%u\n", static_cast<unsigned int>(unit_index));
    std::fflush(stderr);
  }

  hooks.refresh(record, nullptr);
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-apply-stage=refresh-complete unit=%u\n", static_cast<unsigned int>(unit_index));
    std::fflush(stderr);
  }
  hooks.post_update(field_u32_add_available_actions(record));
  if (readable_runtime_trace_enabled()) {
    std::fprintf(stderr, "action-apply-stage=complete unit=%u\n", static_cast<unsigned int>(unit_index));
    std::fflush(stderr);
  }
}

void __fastcall scan_action_command_area(
    void* receiver, void*, std::uint8_t x_begin, std::uint8_t y_begin,
    std::uint8_t x_end, std::uint8_t y_end, std::uint8_t action_group,
    std::uint8_t command, std::uint8_t value) noexcept {
  auto& hooks = action_command_area_dependencies();

  auto y = y_begin;
  while (static_cast<std::uint32_t>(y) <=
         static_cast<std::uint32_t>(y_end)) {
    auto x = x_begin;
    while (static_cast<std::uint32_t>(x) <=
           static_cast<std::uint32_t>(x_end)) {
      const std::uint8_t coordinates[2] = {x, y};
      const auto unit_index = hooks.occupant(coordinates);
      if (unit_index != 0xffU) {
        auto* const record = differential_unit_record(unit_index);
        if (record != nullptr && configuration_byte_0c(record) == 2U) {
          const auto action_state = byte_if_at_most_three(record);
          bool matched = false;
          if (action_group <= 3U) {
            matched = action_group == action_state;
          } else if (action_group == 4U) {
            matched = action_state <= 1U;
          } else if (action_group == 5U) {
            matched = action_state == 2U || action_state == 3U;
          } else if (action_group == 6U) {
            matched = true;
          }
          if (matched) {
            if (readable_runtime_trace_enabled()) {
              std::fprintf(stderr, "action-area-apply x=%u y=%u unit=%u group=%u command=%u value=%u state=%u\n", static_cast<unsigned int>(x), static_cast<unsigned int>(y), static_cast<unsigned int>(unit_index), static_cast<unsigned int>(action_group), static_cast<unsigned int>(command), static_cast<unsigned int>(value), static_cast<unsigned int>(action_state));
              std::fflush(stderr);
            }
            hooks.apply(
                receiver, nullptr, field_u32_add_available_actions(record), command,
                value, 1);
            if (readable_runtime_trace_enabled()) {
              std::fprintf(stderr, "action-area-apply-complete x=%u y=%u unit=%u\n", static_cast<unsigned int>(x), static_cast<unsigned int>(y), static_cast<unsigned int>(unit_index));
              std::fflush(stderr);
            }
          }
        }
      }
      ++x;
    }
    ++y;
  }
}

}  // namespace caocao::native
