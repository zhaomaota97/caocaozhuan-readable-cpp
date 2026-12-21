#include <caocao/native/action_dispatch_helpers.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordsBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

const std::uint8_t* __cdecl default_unit_coordinates(
    const void* record) noexcept {
  return reinterpret_cast<const std::uint8_t*>(pointer_offset_403360(record));
}

std::uint32_t __cdecl default_first_range(std::uint32_t value) noexcept {
  return first_range_is_enabled_420ab6(value);
}

std::uint32_t __cdecl default_second_range(std::uint32_t value) noexcept {
  return second_range_is_enabled_420b42(value);
}

void __fastcall default_set_record_bits(
    std::uint8_t* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  set_record_bits_1e(record, mask);
}

void __fastcall default_clear_record_bits(
    std::uint8_t* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  clear_configuration_bits_1e(record, mask);
}

std::uint32_t __fastcall default_record_action_index(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_45f670(record);
}

const ActionDispatchHelperDependencies kDefaultDependencies = {
    &default_unit_coordinates,
    &action_code_at_tile_435991,
    &default_first_range,
    &editable_key_420b17,
    &default_second_range,
    &selection_key_420b98,
    &default_set_record_bits,
    &default_clear_record_bits,
    &default_record_action_index,
    &toggle_action_selection_479a01,
};

ActionDispatchHelperDependencies dependencies = kDefaultDependencies;

std::uint8_t* unit_record(std::uint32_t unit_index) noexcept {
  const auto offset = (unit_index & 0xFFU) * kUnitRecordStride;
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(kUnitRecordsBase + offset));
}

std::uint32_t tile_code_for_unit(std::uint32_t unit_index) noexcept {
  auto& hooks = action_dispatch_helper_dependencies();
  const auto coordinates = hooks.unit_coordinates_403360(
      unit_record(unit_index));
  return hooks.tile_action_code_435991(coordinates);
}

}  // namespace

ActionDispatchHelperDependencies&
action_dispatch_helper_dependencies() noexcept {
  return dependencies;
}

void reset_action_dispatch_helper_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl action_condition_matches_42097a(
    std::uint32_t action, std::uint32_t unit_index) noexcept {
  auto& hooks = action_dispatch_helper_dependencies();
  const auto value = action & 0xFFU;
  if (value <= 4U) {
    return hooks.first_range_420ab6(tile_code_for_unit(unit_index)) != 0U;
  }
  if (value >= 5U && value <= 9U) {
    return hooks.editable_key_420b17(tile_code_for_unit(unit_index)) != 0U;
  }
  if (value >= 10U && value <= 14U) {
    return hooks.second_range_420b42(tile_code_for_unit(unit_index)) != 0U;
  }
  if (value >= 15U && value <= 19U) {
    return hooks.selection_key_420b98(tile_code_for_unit(unit_index)) != 0U;
  }
  return 1U;
}

void __cdecl apply_action_properties_420e25(
    std::uint32_t action, std::uint32_t unit_index) noexcept {
  auto& hooks = action_dispatch_helper_dependencies();
  auto* const record = unit_record(unit_index);
  switch (action & 0xFFU) {
    case 0x1F:
    case 0x20:
      hooks.set_record_bits_4066c0(record, nullptr, 8U);
      break;
    case 0x21:
    case 0x22:
      hooks.set_record_bits_4066c0(record, nullptr, 0x10U);
      break;
    case 0x23:
    case 0x24:
      hooks.set_record_bits_4066c0(record, nullptr, 2U);
      break;
    case 0x25:
      hooks.set_record_bits_4066c0(record, nullptr, 4U);
      break;
    case 0x2E:
    case 0x2F:
    case 0x43:
      hooks.clear_record_bits_418da0(record, nullptr, 0x1EU);
      break;
    default:
      break;
  }
  hooks.refresh_action_selection_479a01(
      hooks.record_action_index_45f670(record, nullptr));
}

}  // namespace caocao::native
