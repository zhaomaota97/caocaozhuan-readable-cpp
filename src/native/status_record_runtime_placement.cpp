#include <caocao/native/status_record_runtime_placement.hpp>

#include <caocao/native/action_range_cost_map.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/status_occupancy.hpp>
#include <caocao/native/status_record_word_accessors.hpp>
#include <caocao/native/status_records.hpp>

#include <cstdio>

namespace caocao::native {
namespace {

void diagnostic_hex(char label, std::uint32_t value) noexcept {
  std::fputc(label, stderr);
  std::fputc('=', stderr);
  for (int shift = 28; shift >= 0; shift -= 4) {
    const auto digit = static_cast<unsigned>((value >> shift) & 0x0fU);
    std::fputc(static_cast<int>(digit < 10U ? '0' + digit : 'a' + digit - 10U),
               stderr);
  }
  std::fputc('\n', stderr);
}

std::uint32_t __cdecl default_find_identifier(
    std::int16_t identifier) noexcept {
  return lookup_status_record(identifier);
}

void* __cdecl default_look_up_record(std::uint32_t index) noexcept {
  return status_record_object(static_cast<std::uint16_t>(index));
}

std::uint32_t __cdecl default_place_path(
    std::uint32_t target_x, std::uint32_t target_y,
    std::uint16_t range_x, std::uint16_t range_y,
    std::uint16_t start_x, std::uint16_t start_y,
    std::uint32_t direct_target,
    std::uint32_t occupancy_context) noexcept {
  return build_action_range_cost_map(
      target_x, target_y, range_x, range_y, start_x, start_y,
      direct_target, occupancy_context);
}

std::uint32_t __cdecl default_initialize_payload(
    void* record, std::uint16_t terminal, std::uint32_t keep) noexcept {
  return build_status_path(record, terminal, keep);
}

void __fastcall default_update_payload_marker(
    void* record, std::uint16_t value) noexcept {
  assign_status_record_template(record, value);
}

const StatusRecordRuntimePlacementDependencies kDefaultDependencies = {
    &default_find_identifier,
    &default_look_up_record,
    &read_status_record_state,
    &read_status_record_field_04,
    &read_status_record_field_06,
    &read_status_record_field_0a,
    &read_status_record_field_0c,
    &default_place_path,
    &default_initialize_payload,
    &write_status_record_state,
    &write_status_record_field_2c,
    &default_update_payload_marker,
    &write_status_record_first_word,
};

StatusRecordRuntimePlacementDependencies dependencies = kDefaultDependencies;

}  // namespace

StatusRecordRuntimePlacementDependencies&
status_record_runtime_placement_dependencies() noexcept {
  return dependencies;
}

void reset_status_record_runtime_placement_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl place_status_record_at_runtime_location(
    std::int16_t identifier, std::uint16_t destination_x,
    std::uint16_t destination_y, std::uint16_t payload_selector) noexcept {
  auto& hooks = status_record_runtime_placement_dependencies();
  if (payload_selector > 3U) payload_selector = 0U;

  const auto index =
      static_cast<std::uint16_t>(hooks.find_identifier(identifier));
  if (index >= 0x80U) return 0xffffU;

  auto* record = hooks.look_up_record(index);
  if ((hooks.read_state(record) & 0xffffU) != 4U) return 0xffffU;

  const auto field_c = hooks.read_field_c(record);
  const auto field_a = hooks.read_field_a(record);
  const auto field_6 = hooks.read_field_6(record);
  const auto field_4 = hooks.read_field_4(record);
  const auto path_result = hooks.place_path(
      field_4, field_6, static_cast<std::uint16_t>(field_a),
      static_cast<std::uint16_t>(field_c), destination_x, destination_y,
      1U, 0U);
  if (readable_native_diagnostic_enabled()) {
    diagnostic_hex('I', static_cast<std::uint16_t>(identifier));
    diagnostic_hex('R', index);
    diagnostic_hex('P', path_result);
    diagnostic_hex('X', destination_x);
    diagnostic_hex('Y', destination_y);
    diagnostic_hex('A', field_a);
    diagnostic_hex('C', field_c);
  }
  if (path_result != 1U) {
    return 0xffffU;
  }

  const auto payload_result =
      hooks.initialize_payload(record, payload_selector, 0U);
  if (readable_native_diagnostic_enabled()) {
    diagnostic_hex('H', payload_result);
  }
  if ((payload_result & 0xffffU) == 0xffffU) {
    return 0xffffU;
  }

  hooks.write_state(record, 2U);
  hooks.write_field_2c(record, 0U);
  hooks.update_payload_marker(record, 0U);
  hooks.write_first_word(record, 0U);
  if (readable_native_diagnostic_enabled()) {
    diagnostic_hex('Z', hooks.read_state(record));
  }
  return 0U;
}

}  // namespace caocao::native
