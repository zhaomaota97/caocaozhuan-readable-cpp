#include <caocao/native/action_commands.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

void __cdecl default_prepare(std::uint8_t, std::uint8_t,
                             std::uint8_t) noexcept {}

void __fastcall default_refresh(const void*, void*) noexcept {}

void __cdecl default_post_update(std::uint32_t action_index) noexcept {
  toggle_action_selection_479a01(action_index);
}

std::uint8_t __cdecl default_area_occupant(
    const std::uint8_t* coordinates) noexcept {
  return action_occupant_at_tile_435884(coordinates);
}

void __fastcall default_area_apply(
    void* receiver, void*, std::uint32_t unit_identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept {
  apply_action_command_45aa5c(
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

void __fastcall apply_action_command_45aa5c(
    void*, void*, std::uint32_t unit_identity, std::uint8_t command,
    std::uint8_t value, std::int32_t prepare_visual) noexcept {
  if (unit_identity > 0x200U) return;

  const auto index_word = unit_index_by_field_43e4d6(unit_identity);
  const auto unit_index = static_cast<std::uint8_t>(index_word);
  if (unit_index == 0xffU) return;

  auto* const record = differential_unit_record_4b2c50(unit_index);
  if (configuration_byte_0c(record) != 2U) return;

  auto& hooks = action_command_dependencies();
  if (prepare_visual != 0 && command <= 6U) {
    hooks.prepare(unit_index, command, value);
  }

  switch (command) {
    case 0: store_u8_45b850(record, value); break;
    case 1: store_u8_45b870(record, value); break;
    case 2: store_u8_45b890(record, value); break;
    case 3: store_u8_45b8b0(record, value); break;
    case 4: store_u8_45b8d0(record, value); break;
    case 5: store_u8_45b8f0(record, value); break;
    case 6:
      if ((value & 0x80U) == 0U) {
        set_record_bits_1e(record, value);
      } else {
        clear_configuration_bits_1e(record, value);
      }
      break;
    case 7: {
      const auto current = field_u32_472c90(record);
      const auto limit = limited_axis_score(current, value);
      action_record_apply_score_cap_500_43f6cd(
          reinterpret_cast<std::uint32_t*>(record), nullptr, limit);
      break;
    }
    case 8: {
      const auto current = field_u32_472840(record);
      const auto limit = limited_axis_score(current, value);
      action_record_apply_score_cap_43f70e(
          reinterpret_cast<std::uint32_t*>(record), nullptr, limit);
      break;
    }
    default: break;
  }

  hooks.refresh(record, nullptr);
  hooks.post_update(field_u32_45f670(record));
}

void __fastcall scan_action_command_area_45ade5(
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
        auto* const record = differential_unit_record_4b2c50(unit_index);
        if (record != nullptr && configuration_byte_0c(record) == 2U) {
          const auto action_state = byte_if_at_most_three_43fc1a(record);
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
            hooks.apply(
                receiver, nullptr, field_u32_45f670(record), command,
                value, 1);
          }
        }
      }
      ++x;
    }
    ++y;
  }
}

}  // namespace caocao::native
