#include <caocao/native/trivial_calls.hpp>

#include <algorithm>
#include <array>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_record_operations.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_command_handlers.hpp>
#include <caocao/native/action_command_dispatch.hpp>
#include <caocao/native/action_commands.hpp>
#include <caocao/native/action_stats.hpp>
#include <caocao/native/character_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/image_memory.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/object_table_lifecycles.hpp>
#include <caocao/native/pixel_operations.hpp>
#include <caocao/native/runtime_primitives.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_layout.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/window_placement.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr int kVoid = 1;
constexpr int kU8 = 2;
constexpr int kU32 = 3;
constexpr int kU16 = 4;
constexpr int kPtrOffset = 5;
constexpr int kArgumentPointerOffset = 6;
constexpr int kPtrModuleOffset = 7;
constexpr int kObjectPointerOffset = 8;
constexpr int kArgument1PointerOffset = 9;
constexpr int kU64 = 11;
constexpr std::size_t kObjectSize = 0x4000;

std::uint32_t exit_registration_value = 0;
std::uint32_t differential_action_score_differential_action_score_hook = 0;
std::string action_value_events_record_action_value_event;
std::uint32_t action_value_attack_stat_capture_action_value_attack = 0;
std::uint32_t action_value_score_500_capture_action_value_score_500 = 0;
std::uint32_t action_value_score_250_capture_action_value_score_250 = 0;
std::uint32_t action_value_condition_capture_action_value_condition = 0;
std::uint32_t action_value_random_200_capture_action_value_random = 0;
std::uint32_t action_value_random_6_capture_action_value_random = 0;
std::string action_availability_events_capture_action_availability_marker;
std::uint32_t action_availability_marker_capture_action_availability_marker = 0;
std::uint32_t action_availability_selector_calls_capture_action_availability_selector = 0;
std::uint8_t action_availability_selector_first_capture_action_availability_selector = 0;
std::uint8_t action_availability_selector_second_capture_action_availability_selector = 0;
std::string action_availability_events_capture_action_availability_special;
std::uint32_t action_availability_special_capture_action_availability_special = 0;
std::uint8_t action_availability_value_capture_action_availability_value = 0;
std::uint8_t action_availability_random_mask_capture_action_availability_random_slot_1 = 0;
std::uint32_t action_availability_random_calls_capture_action_availability_random_slot_1 = 0;
std::string action_availability_events_capture_action_availability_value;
std::uint8_t action_availability_low_capture_action_availability_value = 0;
std::uint8_t action_availability_high_capture_action_availability_value = 0;
std::uint8_t action_availability_random_mask_capture_action_availability_random_slot_2 = 0;
std::uint32_t action_availability_random_calls_capture_action_availability_random_slot_2 = 0;
std::string action_command_events_capture_action_command_prepare;
std::string action_area_events_capture_action_area_occupant;
std::uint32_t action_area_scenario_capture_action_area_occupant = 0;
std::string action_dispatch_events_capture_action_dispatch_validation;
std::uint32_t action_dispatch_validation_capture_action_dispatch_validation = 0;
std::uint32_t action_dispatch_configuration_capture_action_dispatch_configuration = 0;
std::uint32_t action_dispatch_identity_capture_action_dispatch_identity = 0;
std::string action_handler_events_41;
std::uint32_t action_handler_delay_capture_action_handler_delay = 0;
std::uint32_t action_handler_reset_count_capture_action_handler_reset = 0;

bool is_action_command_handler_vector_41(std::uint32_t address) noexcept {
  return address == 0x00414EC4U || address == 0x00414F03U ||
         address == 0x00455FFDU || address == 0x00415795U ||
         address == 0x00415890U || address == 0x00415AD7U ||
         address == 0x00415B0FU || address == 0x00415C67U;
}

void __cdecl capture_action_handler_delay_invoke(
    std::uint32_t amount) noexcept {
  action_handler_delay_capture_action_handler_delay = amount;
  action_handler_events_41 +=
      "w=" + std::to_string(amount) + ';';
}

void __cdecl capture_action_handler_reset_invoke() noexcept {
  ++action_handler_reset_count_capture_action_handler_reset;
  action_handler_events_41 += "r;";
}

void record_action_value_event(const std::string& event) {
  action_value_events_record_action_value_event += event;
}

std::string action_value_hex(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t __cdecl capture_action_value_attack_invoke(
    const void* unit_record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_unit_record(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(unit_record) -
      reinterpret_cast<std::uintptr_t>(first);
  record_action_value_event(
      std::string(1, 'a') +
      action_value_hex(static_cast<std::uint32_t>(offset / 0x24U)));
  return action_value_attack_stat_capture_action_value_attack;
}

std::uint32_t __cdecl capture_action_value_quality_invoke(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'q'));
  return 200U;
}

std::uint32_t __cdecl capture_action_value_score_500_invoke(
    const void* record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_action_record(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(first);
  record_action_value_event(
      std::string(1, 'b') +
      action_value_hex(static_cast<std::uint32_t>(offset)));
  return action_value_score_500_capture_action_value_score_500;
}

std::uint32_t __cdecl capture_action_value_score_250_invoke(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'w'));
  return action_value_score_250_capture_action_value_score_250;
}

std::uint8_t __cdecl capture_action_value_condition_invoke(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'c'));
  return static_cast<std::uint8_t>(action_value_condition_capture_action_value_condition);
}

std::uint32_t __cdecl capture_action_value_random_invoke(
    std::uint32_t limit) noexcept {
  record_action_value_event(std::string(1, 'r') + std::to_string(limit));
  if (limit == 200U) return action_value_random_200_capture_action_value_random;
  if (limit == 6U) return action_value_random_6_capture_action_value_random;
  return 0;
}

std::uint32_t __cdecl capture_action_availability_marker_invoke(
    const void*, std::int32_t) noexcept {
  action_availability_events_capture_action_availability_marker += 'm';
  return action_availability_marker_capture_action_availability_marker;
}

std::uint8_t __cdecl capture_action_availability_selector_invoke(
    const void*, std::uint32_t) noexcept {
  action_availability_events_capture_action_availability_marker += 's';
  return action_availability_selector_calls_capture_action_availability_selector++ == 0U
             ? action_availability_selector_first_capture_action_availability_selector
             : action_availability_selector_second_capture_action_availability_selector;
}

std::uint8_t __cdecl capture_action_availability_subtract_invoke_slot_1(
    std::uint32_t first, std::uint32_t second) noexcept {
  action_availability_events_capture_action_availability_marker += 'u';
  const auto lhs = static_cast<std::uint8_t>(first);
  const auto rhs = static_cast<std::uint8_t>(second);
  return lhs > rhs ? static_cast<std::uint8_t>(lhs - rhs) : 0U;
}

std::uint32_t __fastcall capture_action_availability_special_invoke(
    const void*, void*) noexcept {
  action_availability_events_capture_action_availability_special +=
      std::string(1, 's') + '=' + std::to_string(
          action_availability_special_capture_action_availability_special) + ';';
  return action_availability_special_capture_action_availability_special;
}

std::uint8_t __fastcall capture_action_availability_value_invoke_slot_1(
    const void*, void*, std::uint32_t branch) noexcept {
  action_availability_events_capture_action_availability_special +=
      std::string(1, 'a') + '=' + std::to_string(branch) + ';';
  return action_availability_value_capture_action_availability_value;
}

std::uint8_t __cdecl capture_action_availability_random_invoke_slot_1(
    std::uint32_t threshold) noexcept {
  action_availability_events_capture_action_availability_special +=
      std::string(1, 'r') + '=' + std::to_string(threshold) + ';';
  const auto call = action_availability_random_calls_capture_action_availability_random_slot_1++;
  return static_cast<std::uint8_t>(
      (action_availability_random_mask_capture_action_availability_random_slot_1 >> call) & 1U);
}

std::uint8_t __cdecl capture_action_availability_subtract_invoke_slot_2(
    std::uint32_t first, std::uint32_t second) noexcept {
  action_availability_events_capture_action_availability_special +=
      std::string(1, 'u') + '=' + std::to_string(first) + ',' +
      std::to_string(second) + ';';
  const auto lhs = static_cast<std::uint8_t>(first);
  const auto rhs = static_cast<std::uint8_t>(second);
  return lhs > rhs ? static_cast<std::uint8_t>(lhs - rhs) : 0U;
}

void __cdecl capture_action_availability_update_invoke_slot_1(
    void*, std::uint32_t unit_identity, std::uint8_t group,
    std::uint8_t code, std::int32_t enabled) noexcept {
  action_availability_events_capture_action_availability_special +=
      std::string(1, 'o') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(group) +
      ',' + std::to_string(code) + ',' + std::to_string(enabled) + ';';
}

std::uint8_t __fastcall capture_action_availability_value_invoke_slot_2(
    const void*, void*, std::uint32_t branch) noexcept {
  action_availability_events_capture_action_availability_value +=
      std::string(1, 'a') + '=' + std::to_string(branch) + ';';
  return branch == 0U ? action_availability_low_capture_action_availability_value
                      : action_availability_high_capture_action_availability_value;
}

std::uint8_t __cdecl capture_action_availability_random_invoke_slot_2(
    std::uint32_t threshold) noexcept {
  action_availability_events_capture_action_availability_value +=
      std::string(1, 'r') + '=' + std::to_string(threshold) + ';';
  const auto call = action_availability_random_calls_capture_action_availability_random_slot_2++;
  return static_cast<std::uint8_t>(
      (action_availability_random_mask_capture_action_availability_random_slot_2 >> call) & 1U);
}

void __cdecl capture_action_availability_update_invoke_slot_2(
    void*, std::uint32_t unit_identity, std::uint8_t group,
    std::uint8_t code, std::int32_t enabled) noexcept {
  action_availability_events_capture_action_availability_value +=
      std::string(1, 'o') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(group) + ',' + std::to_string(code) + ',' +
      std::to_string(enabled) + ';';
}

void __cdecl capture_action_command_prepare_invoke(
    std::uint8_t unit_index, std::uint8_t command,
    std::uint8_t value) noexcept {
  action_command_events_capture_action_command_prepare +=
      std::string(1, 'p') + '=' + std::to_string(unit_index) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ';';
}

void __fastcall capture_action_command_refresh_invoke(
    const void* record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_unit_record(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(first);
  action_command_events_capture_action_command_prepare +=
      std::string(1, 'f') + '=' + std::to_string(offset / 0x24U) + ';';
}

void __cdecl capture_action_command_post_invoke(
    std::uint32_t action_index) noexcept {
  action_command_events_capture_action_command_prepare +=
      std::string(1, 'q') + '=' + std::to_string(action_index) + ';';
}

std::uint32_t __fastcall zero_action_command_score_limit_invoke(
    const void*, void*) noexcept {
  return 0;
}

std::uint8_t __cdecl capture_action_area_occupant_invoke(
    const std::uint8_t* coordinates) noexcept {
  const auto x = coordinates[0];
  const auto y = coordinates[1];
  std::uint8_t unit = 0xffU;
  switch (action_area_scenario_capture_action_area_occupant & 0xffU) {
    case 0: break;
    case 1: unit = 1; break;
    case 2: unit = 5; break;
    case 3: unit = 2; break;
    case 4: unit = 3; break;
    case 5: unit = 4; break;
    case 6: unit = 0; break;
    case 7:
      unit = x == 1U && y == 0U
          ? 5U
          : static_cast<std::uint8_t>(1U + (x + y) % 4U);
      break;
    default: break;
  }
  action_area_events_capture_action_area_occupant +=
      std::string(1, 'o') + '=' + std::to_string(x) + ',' +
      std::to_string(y) + ',' + std::to_string(unit) + ';';
  return unit;
}

void __fastcall capture_action_area_apply_invoke(
    void*, void*, std::uint32_t unit_identity, std::uint8_t command,
    std::uint8_t value, std::int32_t prepare_visual) noexcept {
  action_area_events_capture_action_area_occupant +=
      std::string(1, 'a') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ',' +
      std::to_string(prepare_visual) + ';';
}

void seed_action_area_records_invoke() {
  caocao::native::seed_differential_unit_records(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configuration,
                             std::uint8_t action_state) {
    auto* const record =
        caocao::native::differential_unit_record(index);
    if (record == nullptr) return;
    std::memcpy(record, &identity, sizeof(identity));
    record[0x0c] = configuration;
    record[0x05] = action_state;
  };
  set_record(0, 0x100, 2, 4);
  set_record(1, 0x101, 2, 0);
  set_record(2, 0x102, 2, 1);
  set_record(3, 0x103, 2, 2);
  set_record(4, 0x104, 2, 3);
  set_record(5, 0x105, 1, 0);
}

std::uint32_t __fastcall capture_action_dispatch_validation_invoke(
    const void* holder, void*) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_dispatch_action_command(
          fixed_global_size);
  action_dispatch_events_capture_action_dispatch_validation += 'v';
  if (holder != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_capture_action_dispatch_validation += '!';
  }
  action_dispatch_events_capture_action_dispatch_validation += ';';
  return action_dispatch_validation_capture_action_dispatch_validation;
}

std::uint32_t __fastcall capture_action_dispatch_configuration_invoke(
    const void*, void*) noexcept {
  action_dispatch_events_capture_action_dispatch_validation += 'c';
  action_dispatch_events_capture_action_dispatch_validation += ';';
  return action_dispatch_configuration_capture_action_dispatch_configuration;
}

std::uint32_t __fastcall capture_action_dispatch_identity_invoke(
    const void*, void*) noexcept {
  action_dispatch_events_capture_action_dispatch_validation += 'i';
  action_dispatch_events_capture_action_dispatch_validation += ';';
  return action_dispatch_identity_capture_action_dispatch_identity;
}

void __fastcall capture_action_dispatch_direct_invoke(
    void* receiver, void*, std::uint32_t identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_dispatch_action_command(
          fixed_global_size);
  action_dispatch_events_capture_action_dispatch_validation += 'd';
  if (receiver != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_capture_action_dispatch_validation += '!';
  }
  action_dispatch_events_capture_action_dispatch_validation += '=' + std::to_string(identity) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ',' +
      std::to_string(prepare_visual) + ';';
}

void __cdecl capture_action_dispatch_post_invoke(
    std::uint32_t action_index) noexcept {
  action_dispatch_events_capture_action_dispatch_validation +=
      std::string(1, 'q') + '=' + std::to_string(action_index) + ';';
}

void __fastcall capture_action_dispatch_area_invoke(
    void* receiver, void*, std::uint8_t x_begin, std::uint8_t y_begin,
    std::uint8_t x_end, std::uint8_t y_end, std::uint8_t action_group,
    std::uint8_t command, std::uint8_t value) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_dispatch_action_command(
          fixed_global_size);
  action_dispatch_events_capture_action_dispatch_validation += 'a';
  if (receiver != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_capture_action_dispatch_validation += '!';
  }
  action_dispatch_events_capture_action_dispatch_validation += '=' + std::to_string(x_begin) + ',' +
      std::to_string(y_begin) + ',' + std::to_string(x_end) + ',' +
      std::to_string(y_end) + ',' + std::to_string(action_group) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ';';
}

std::uint32_t __fastcall differential_action_score_hook_invoke(
    const void* record, void*, std::uint32_t) noexcept {
  auto* const bytes = const_cast<std::uint8_t*>(
      static_cast<const std::uint8_t*>(record));
  bytes[0x28] = static_cast<std::uint8_t>(differential_action_score_differential_action_score_hook);
  bytes[0x29] = static_cast<std::uint8_t>(bytes[0x29] + 1U);
  return differential_action_score_differential_action_score_hook;
}

std::int32_t __cdecl capture_exit_registration(
    std::uint32_t callback) noexcept {
  exit_registration_value = callback;
  return 0x13579BDF;
}

struct DifferentialListNode {
  std::uintptr_t next;
  std::uint32_t key;
  std::uint32_t value;
};

struct Row {
  std::uint32_t address{};
  int kind{};
  std::uint64_t value{};
};

struct Vector {
  std::string case_name;
  std::uint32_t address{};
  std::uint32_t argument0{};
  std::uint32_t argument1{};
  std::uint32_t argument2{};
  std::uint32_t argument3{};
  std::uint32_t argument4{};
  std::uint32_t argument5{};
  std::uint32_t argument6{};
  std::uint32_t object_pointer_offset{};
  std::uint32_t object_pointer_size{};
  std::array<std::uint32_t, 7> argument_buffer_sizes{};
  std::uint32_t object_edit_enabled{};
  std::uint32_t object_edit_offset{};
  std::uint32_t object_edit_value{};
  std::uint32_t global_edit_address{};
  std::uint32_t global_edit_value{};
  std::uint32_t object_edit2_enabled{};
  std::uint32_t object_edit2_offset{};
  std::uint32_t object_edit2_value{};
  std::uint32_t object_pointer_edit_enabled{};
  std::uint32_t object_pointer_edit_offset{};
  std::uint32_t object_pointer_edit_value{};
  std::array<std::uint32_t, 7> argument_edit_enabled{};
  std::array<std::uint32_t, 7> argument_edit_offset{};
  std::array<std::uint32_t, 7> argument_edit_value{};
  std::uint32_t argument0_indirect_target{};
  std::uint32_t argument1_indirect_argument0_offset{};
  std::uint32_t argument1_zero_offset{};
  std::string argument_buffer_edits;
  std::string object_bytes;
};

std::uint32_t parse_hex(const std::string& text) {
  std::size_t used = 0;
  const auto value = std::stoull(text, &used, 16);
  if (used != text.size()) throw 1;
  return static_cast<std::uint32_t>(value);
}

std::uint32_t pointer_delta(std::uintptr_t pointer, const void* object) {
  return static_cast<std::uint32_t>(
      pointer - reinterpret_cast<std::uintptr_t>(object));
}

std::uint32_t optional_field(const std::vector<std::string>& fields,
                             std::size_t index) {
  if (index >= fields.size() || fields[index].empty()) return 0;
  return parse_hex(fields[index]);
}

std::string optional_text(const std::vector<std::string>& fields,
                          std::size_t index) {
  if (index >= fields.size()) return {};
  return fields[index];
}

void apply_argument_buffer_edits(
    const std::string& specification,
    std::array<std::vector<std::uint8_t>, 7>& buffers) {
  if (specification.empty() ||
      (specification.size() == 1 && specification.front() == '0')) {
    return;
  }
  std::size_t item_begin = 0;
  while (item_begin < specification.size()) {
    const auto item_end = specification.find('|', item_begin);
    const auto item = specification.substr(
        item_begin, item_end == std::string::npos
                        ? std::string::npos
                        : item_end - item_begin);
    const auto argument_end = item.find(':');
    const auto offset_end = item.find(':', argument_end + 1);
    if (argument_end == std::string::npos || offset_end == std::string::npos) {
      throw 2;
    }
    const auto argument = static_cast<std::uint32_t>(std::stoul(
        item.substr(0, argument_end), nullptr, 10));
    const auto offset = static_cast<std::uint32_t>(std::stoul(
        item.substr(argument_end + 1, offset_end - argument_end - 1),
        nullptr, 10));
    const auto value = parse_hex(item.substr(offset_end + 1));
    if (argument >= buffers.size() ||
        offset > buffers[argument].size() ||
        sizeof(value) > buffers[argument].size() - offset) {
      throw 2;
    }
    std::memcpy(buffers[argument].data() + offset, &value, sizeof(value));
    if (item_end == std::string::npos) break;
    item_begin = item_end + 1;
  }
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::vector<std::string> fields;
    std::size_t begin = 0;
    while (begin <= line.size()) {
      const auto end = line.find('\t', begin);
      fields.push_back(line.substr(begin, end - begin));
      if (end == std::string::npos) break;
      begin = end + 1;
    }
    vectors.push_back({
        fields.empty() ? std::string() : fields[0],
        optional_field(fields, 1),
        optional_field(fields, 2),
        optional_field(fields, 3),
        optional_field(fields, 4),
        optional_field(fields, 30),
        optional_field(fields, 31),
        optional_field(fields, 32),
        optional_field(fields, 45),
        optional_field(fields, 5),
        optional_field(fields, 6),
        {optional_field(fields, 7), optional_field(fields, 8),
         optional_field(fields, 9), optional_field(fields, 33),
         optional_field(fields, 34), optional_field(fields, 35),
         optional_field(fields, 46)},
        optional_field(fields, 10),
        optional_field(fields, 11),
        optional_field(fields, 12),
        optional_field(fields, 13),
        optional_field(fields, 14),
        optional_field(fields, 15),
        optional_field(fields, 16),
        optional_field(fields, 17),
        optional_field(fields, 18),
        optional_field(fields, 19),
        optional_field(fields, 20),
        {optional_field(fields, 21), optional_field(fields, 24),
         optional_field(fields, 27), optional_field(fields, 36),
         optional_field(fields, 39), optional_field(fields, 42),
         optional_field(fields, 47)},
        {optional_field(fields, 22), optional_field(fields, 25),
         optional_field(fields, 28), optional_field(fields, 37),
         optional_field(fields, 40), optional_field(fields, 43),
         optional_field(fields, 48)},
        {optional_field(fields, 23), optional_field(fields, 26),
         optional_field(fields, 29), optional_field(fields, 38),
         optional_field(fields, 41), optional_field(fields, 44),
         optional_field(fields, 49)},
        optional_field(fields, 50),
        optional_field(fields, 51),
        optional_field(fields, 52),
        optional_text(fields, 53),
        optional_text(fields, 54),
    });
  }
  return vectors;
}

void apply_object_bytes(const std::string& text,
                        std::uint8_t* const object) {
  if (text.empty()) return;
  if ((text.size() & 1U) != 0U) throw 3;
  for (std::size_t index = 0; index < text.size(); index += 2) {
    const auto byte = std::stoul(text.substr(index, 2), nullptr, 16);
    object[index / 2] = static_cast<std::uint8_t>(byte);
  }
}

std::uint32_t callback_count_main_slot_1 = 0;
std::uint32_t callback_count_main_slot_2 = 0;
std::uint32_t callback_count_main_slot_3 = 0;
std::uint32_t callback_count_main_slot_4 = 0;
std::uint32_t callback_expected_callback = 0;
std::uint32_t callback_result_callback = 0;
std::uint32_t forward_special_return = 0;
std::uint32_t forward_fallback_return = 0;
std::uint8_t grid_test_width = 0;
std::uint8_t grid_test_height = 0;
std::uint8_t* grid_test_object = nullptr;

std::uint8_t grid_test_width_value() noexcept { return grid_test_width; }
std::uint8_t grid_test_height_value() noexcept { return grid_test_height; }
std::uint8_t* grid_test_cell(std::uint16_t x, std::uint16_t y,
                             std::uint16_t width) noexcept {
  return grid_test_object + 0x100U +
         static_cast<std::uint32_t>(y) * width + x;
}

void callback_main_slot_1() noexcept { ++callback_count_main_slot_1; }
void callback_main_slot_2() noexcept { ++callback_count_main_slot_2; }
void callback_invoke_slot_2() noexcept { ++callback_count_main_slot_3; }
void callback_main_slot_3() noexcept { ++callback_count_main_slot_4; }
int callback_invoke_slot_1(std::uint32_t argument) noexcept {
  return callback_result_callback != 0 &&
                 argument == callback_expected_callback
             ? 1
             : 0;
}
std::uint8_t fold_ascii_main(std::uint8_t value) noexcept {
  return static_cast<std::uint8_t>(
      value >= 0x41U && value <= 0x5aU ? value + 0x20U : value);
}

#if defined(_M_IX86)
__declspec(naked) void store_argument_38() {
  __asm {
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x38], eax
    ret 4
  }
}

__declspec(naked) void record_vtable_04_args3() {
  __asm {
    mov eax, dword ptr [esp + 4]
    add eax, dword ptr [esp + 8]
    add eax, dword ptr [esp + 12]
    mov dword ptr [ecx + 0x40], eax
    ret 12
  }
}

__declspec(naked) void record_vtable_10() {
  __asm {
    mov dword ptr [ecx + 0x3c], 0x11223344
    ret
  }
}

__declspec(naked) std::uint32_t record_forward_special_probe() {
  __asm {
    inc dword ptr [ecx + 0x60]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x64], eax
    mov eax, dword ptr [forward_special_return]
    ret 4
  }
}

__declspec(naked) std::uint32_t record_forward_fallback_probe() {
  __asm {
    inc dword ptr [ecx + 0x68]
    mov eax, dword ptr [esp + 4]
    mov dword ptr [ecx + 0x6c], eax
    mov eax, dword ptr [esp + 8]
    mov dword ptr [ecx + 0x70], eax
    mov eax, dword ptr [esp + 12]
    mov dword ptr [ecx + 0x74], eax
    mov eax, dword ptr [forward_fallback_return]
    ret 12
  }
}

__declspec(naked) std::uint32_t record_forward_nested_probe() {
  __asm {
    mov eax, dword ptr [esp + 4]
    inc dword ptr [eax + 0x80]
    mov dword ptr [eax + 0x84], eax
    mov ecx, dword ptr [esp + 8]
    mov dword ptr [eax + 0x88], ecx
    mov ecx, dword ptr [esp + 12]
    mov dword ptr [eax + 0x8c], ecx
    mov ecx, dword ptr [esp + 16]
    mov dword ptr [eax + 0x90], ecx
    mov eax, dword ptr [forward_special_return]
    ret 16
  }
}
#else
void store_argument_38(void* object, std::uint32_t argument) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x38, &argument,
              sizeof(argument));
}

void record_vtable_04_args3(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  const auto value = first + second + third;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x40, &value,
              sizeof(value));
}

void record_vtable_10(void* object) noexcept {
  constexpr std::uint32_t value = 0x11223344U;
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x3c, &value,
              sizeof(value));
}

std::uint32_t record_forward_special_probe(
    void* object, std::uint32_t argument) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  ++*reinterpret_cast<std::uint32_t*>(bytes + 0x60);
  std::memcpy(bytes + 0x64, &argument, sizeof(argument));
  return forward_special_return;
}

std::uint32_t record_forward_fallback_probe(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  ++*reinterpret_cast<std::uint32_t*>(bytes + 0x68);
  std::memcpy(bytes + 0x6c, &first, sizeof(first));
  std::memcpy(bytes + 0x70, &second, sizeof(second));
  std::memcpy(bytes + 0x74, &third, sizeof(third));
  return forward_fallback_return;
}

std::uint32_t record_forward_nested_probe(
    void*, std::uint32_t target, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept {
  auto* const bytes = reinterpret_cast<std::uint8_t*>(target);
  ++*reinterpret_cast<std::uint32_t*>(bytes + 0x80);
  std::memcpy(bytes + 0x84, &target, sizeof(target));
  std::memcpy(bytes + 0x88, &message, sizeof(message));
  std::memcpy(bytes + 0x8c, &wparam, sizeof(wparam));
  std::memcpy(bytes + 0x90, &lparam, sizeof(lparam));
  return forward_special_return;
}
#endif

void seed_registered_lookup(std::uint32_t count, std::uint32_t mode) {
  using namespace caocao::native;
  for (std::uint32_t index = 0; index < 10; ++index) {
    const auto base = 0x0048f348U + index * 12U;
    set_differential_registered_lookup_value(base, 0x100U + index);
    set_differential_registered_lookup_value(base + 4U, 0x200U + index);
    set_differential_registered_lookup_value(base + 8U, 0x400U + index);
  }
  if (mode == 1U) {
    set_differential_registered_lookup_value(0x0048f348U + 5U * 12U,
                                             0x102U);
    set_differential_registered_lookup_value(
        0x0048f348U + 6U * 12U + 4U, 0x203U);
  }
  set_differential_registered_lookup_value(0x0048f3c8U, count);
}

void seed_record_identity_search_main(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configured) {
    auto* const record =
        caocao::native::differential_unit_record(index);
    if (record == nullptr) return;
    std::memcpy(record, &identity, sizeof(identity));
    record[0x0C] = configured;
  };
  if (scenario == 1U) {
    set_record(0, 0x735U, 0);
    set_record(1, 0x735U, 1);
  } else if (scenario == 2U) {
    set_record(0, 0x735U, 1);
    set_record(1, 0x735U, 1);
  } else if (scenario == 3U) {
    set_record(0x72U, 0xABCU, 1);
  } else if (scenario == 4U) {
    set_record(0, 0x10000735U, 1);
  } else if (scenario == 5U) {
    set_record(0, 0x735U, 1);
  }
}

void seed_configured_unit_lookup_invoke(std::uint32_t identity,
                                         std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t value,
                             std::uint8_t configured) {
    auto* const record =
        caocao::native::differential_unit_record(index);
    if (record == nullptr) return;
    std::memcpy(record, &value, sizeof(value));
    record[0x0C] = configured;
  };
  if (scenario == 1U) {
    set_record(0, identity, 0);
  } else if (scenario == 2U) {
    set_record(0, identity, 1);
  } else if (scenario == 3U) {
    set_record(0, identity, 0);
    set_record(1, identity ^ 0x100000U, 1);
    set_record(2, identity, 1);
  } else if (scenario == 4U) {
    set_record(0x72U, identity, 1);
  }
}

void seed_configured_unit_validation_invoke(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configuration,
                             std::uint32_t value) {
    auto* const record =
        caocao::native::differential_unit_record(index);
    if (record == nullptr) return;
    std::memcpy(record, &identity, sizeof(identity));
    record[0x0C] = configuration;
    std::memcpy(record + 0x10, &value, sizeof(value));
  };
  if (scenario == 3U) {
    set_record(0, 0x735U, 2U, 0x11223344U);
  } else if (scenario == 4U) {
    set_record(0, 0x735U, 2U, 0U);
  } else if (scenario == 5U) {
    set_record(0, 0x735U, 0U, 0xFFFFFFFFU);
    set_record(1, 0x1735U, 2U, 0x55U);
    set_record(2, 0x735U, 2U, 0x66U);
  } else if (scenario == 6U) {
    set_record(0x72U, 0x735U, 2U, 0x77U);
  } else if (scenario == 7U) {
    set_record(0, 0x735U, 2U, 0x80000000U);
  } else if (scenario == 2U) {
    set_record(0, 0x735U, 1U, 0x44U);
  }
}

void seed_condition_action_main(std::uint32_t scenario) {
  auto& storage = caocao::native::object_table_storage();
  constexpr std::uint32_t condition_offset = 0U;
  constexpr std::uint32_t condition_bytes = 0x68U * 0x19U;
  constexpr std::uint32_t class_offset = 0x004ABFA0U - 0x004A1140U;
  constexpr std::uint32_t class_bytes = 0x35U * 0x1BU;
  std::memset(storage.data() + condition_offset, 0, condition_bytes);
  std::memset(storage.data() + class_offset, 0, class_bytes);
  const auto set_condition = [](std::uint32_t index, std::uint8_t state,
                                std::uint8_t tag) {
    auto& bytes = caocao::native::object_table_storage();
    const auto offset = index * 0x19U;
    bytes[offset + 0x11U] = state;
    bytes[offset + 0x17U] = tag;
  };
  const auto set_class_byte = [](std::uint32_t entry,
                                 std::uint32_t offset, std::uint8_t value) {
    auto& bytes = caocao::native::object_table_storage();
    bytes[(0x004ABFA0U - 0x004A1140U) + entry * 0x1BU + offset] = value;
  };
  if (scenario == 1U) {
    set_condition(1U, 0x3FU, 0U);
  } else if (scenario == 2U) {
    set_condition(2U, 0x20U, 5U);
  } else if (scenario == 3U) {
    set_condition(2U, 0x20U, 5U);
  } else if (scenario == 4U) {
    set_condition(2U, 0x20U, 0xFFU);
  } else if (scenario == 5U) {
    set_condition(2U, 0x0DU, 0U);
    set_class_byte(2U, 0x16U, 0xA5U);
  } else if (scenario == 6U) {
    set_condition(2U, 0x0FU, 0U);
    set_class_byte(3U, 0x18U, 0x5AU);
  }
}

Row invoke(const Vector& vector, std::array<std::uint8_t, kObjectSize>& object,
           const std::array<void*, 7>& argument_buffers) {
  const auto address = vector.address;
  if (address != 0x004150E7U && address != 0x00414EC4U &&
      address != 0x00414F03U && address != 0x00415B0FU &&
      address != 0x00415C67U && address != 0x0040FBA9U &&
      address != 0x004174A2U) {
    apply_object_bytes(vector.object_bytes, object.data());
  }
  void* self = object.data();
  using namespace caocao::native;
  if (address == 0x004143AEU) {
    set_differential_global_value(0x004b0772U, vector.argument0 & 0xffffU);
    set_differential_global_value(0x004ac63cU, vector.argument1 & 0xffU);
  }
  if (address == 0x0042B4A0U) {
    *fixed_owned_handle() = 0x685b4e41U;
  }
  switch (address) {
    case 0x00427B5C:
      initialize_triangle_table();
      return {address, kVoid, 0};
    case 0x00451C2A:
      initialize_primary_checkerboard(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00451CEA:
      initialize_secondary_checkerboard(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x004179A5: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(
            copy_text_until_line_marker(
                self, static_cast<std::uint8_t*>(argument_buffers[0]),
                static_cast<const std::uint8_t*>(argument_buffers[1]))),
            argument_buffers[0])};
    case 0x0042855F: return {address, kU16,
        classify_direction(
            static_cast<std::int16_t>(vector.argument0),
            static_cast<std::int16_t>(vector.argument1),
            static_cast<std::int16_t>(vector.argument2),
            static_cast<std::int16_t>(vector.argument3))};
    case 0x00453B6D: return {address, kU32,
        point_in_tile_rectangle(
            self, static_cast<std::int32_t>(vector.argument0),
            static_cast<std::int32_t>(vector.argument1))};
    case 0x004072FC: return {address, kU8,
        field_tier(self, vector.argument0)};
    case 0x004072BD:
    {
      auto& hooks = action_record_dependencies();
      const auto original_score = hooks.record_score;
      hooks.record_score = &differential_action_score_hook_invoke;
      differential_action_score_differential_action_score_hook = vector.argument0;
      const auto result = action_score_with_floor(self, nullptr);
      hooks.record_score = original_score;
      return {address, kU8, result};
    }
    case 0x004834D0: return {address, kU32,
        initialize_code_page(
            static_cast<std::int32_t>(vector.argument0))};
    case 0x004839B0:
      initialize_default_code_page();
      return {address, kVoid, 0};
    case 0x004837D0:
      rebuild_text_conversion_tables();
      return {address, kVoid, 0};
    case 0x004836E0: return {address, kU32,
        static_cast<std::uint32_t>(resolve_code_page(
            static_cast<std::int32_t>(vector.argument0)))};
    case 0x0047D723: {
      const auto index = vector.argument2;
      const auto mode = vector.argument1;
      set_differential_global_value(0x004bd044U, index);
      set_differential_global_value(0x004ba3e0U + index * 4U, mode);
      set_differential_global_value(0x004b9c70U + index * 4U,
          mode == 4U ? 0x11U : (mode == 5U ? 0x22U : 0x33U));
      set_differential_global_value(0x004b93b8U + index * 4U,
          mode == 4U ? 0x44U : (mode == 5U ? 0x55U : 0x66U));
      expand_palette_bitmask(vector.argument0);
      return {address, kVoid, 0};
    }
    case 0x00480788:
      stretch_palette_bytes(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<std::int32_t>(vector.argument1));
      return {address, kVoid, 0};
    case 0x004813C0: return {address, kU32,
        native_strlen(static_cast<const char*>(argument_buffers[0]))};
    case 0x00481280: return {address, kU32,
        static_cast<std::uint32_t>(native_memcmp(
            argument_buffers[0], argument_buffers[1], vector.argument2))};
    case 0x00484B60: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(native_strncpy(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]),
            vector.argument2)), argument_buffers[0])};
    case 0x00480B30: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(native_memset(
            argument_buffers[0], static_cast<std::int32_t>(vector.argument1),
            vector.argument2)), argument_buffers[0])};
    case 0x0040E240: empty_thiscall_invoke_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041799A: empty_thiscall_invoke_slot_2(self); return {address, kVoid, 0};
    case 0x0042B510: empty_thiscall_trivial_object_destructor(self); return {address, kVoid, 0};
    case 0x00451A44: empty_thiscall_invoke_slot_3(self); return {address, kVoid, 0};
    case 0x0046D42F: empty_thiscall_invoke_slot_4(self); return {address, kVoid, 0};
    case 0x0047C29F: empty_thiscall_invoke_slot_5(self); return {address, kVoid, 0};
    case 0x0047C5A9: empty_thiscall_load_thread_file(self); return {address, kVoid, 0};
    case 0x00426F52: age_game_status_slots(vector.argument0); return {address, kVoid, 0};
    case 0x00426BD5: reset_game_status_objects(); return {address, kVoid, 0};
    case 0x00426C32: reset_game_status(); return {address, kVoid, 0};
    case 0x00413652: return {address, kU32,
        reset_game_status_return_one()};
    case 0x00462765: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_object_initialize_text_object(self)), self)};
    case 0x0040E290: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_object(self)), self)};
    case 0x00472820: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_subobject(self)), self)};
    case 0x00463BAD: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_layout_object(self)), self)};
    case 0x00463322: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_window_image_object(self)), self)};
    case 0x0040E250: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_initialize_text_layout(self)), self)};
    case 0x0040E210: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_base_object(self)), self)};
    case 0x0040E410: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_subobject(self)), self)};
    case 0x0040E3E0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_construct_text_layout_composite(self)), self)};
    case 0x0040DF70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_window_base(self)), self)};
    case 0x0043E410: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_initialize_text_composite(self)), self)};
    case 0x0043E340: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_default_construct_composite(self)), self)};
    case 0x00472940: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_construct_nested_window(self)), self)};
    case 0x00472B40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_construct_layout_render_composite(self)), self)};
    case 0x00472D40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_construct_nested_text_layout_slot_1(
            self, nullptr)), self)};
    case 0x00472D80: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_construct_nested_text_layout_slot_2(
            self, nullptr)), self)};
    case 0x0041C3F0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_layout(
            self, nullptr)), self)};
    case 0x0047B3C0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_object_initialize_surface_composite(
            self, nullptr)), self)};
    case 0x00472ED0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_default_construct_text(self)), self)};
    case 0x00472E90: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_composite(
            self, nullptr)), self)};
    case 0x00473030: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_default_initialize_text_layout(self)), self)};
    case 0x00473060: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_initialize(self)), self)};
    case 0x00475600: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_vtable_object(self)), self)};
    case 0x00475810: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_main(self)), self)};
    case 0x00475750: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_construct_text_layout_pair_slot_1(self)), self)};
    case 0x00475770: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_construct_text_layout_pair_slot_2(self)), self)};
    case 0x0040E0B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_window_object(self)), self)};
    case 0x00462650: {
      std::uintptr_t head = 0;
      std::memcpy(&head, self, sizeof(head));
      return {address, kU32, lookup_linked_list_value(
          reinterpret_cast<const void*>(head), vector.argument0,
          static_cast<std::uint32_t*>(argument_buffers[1]))};
    }
    case 0x0047F96B: empty_cdecl_invoke_slot_1(); return {address, kVoid, 0};
    case 0x0040B913: return {address, kU8, empty_cdecl_invoke_slot_2()};
    case 0x004195A0: empty_cdecl_invoke_slot_3(); return {address, kVoid, 0};
    case 0x00426806: empty_cdecl_invoke_slot_4(); return {address, kVoid, 0};
    case 0x0042B0A0: empty_cdecl_invoke_slot_5(); return {address, kVoid, 0};
    case 0x0042B07F: empty_cdecl_invoke_default_step_slot_1(); return {address, kVoid, 0};
    case 0x0042B2C8: empty_cdecl_invoke_default_step_slot_2(); return {address, kVoid, 0};
    case 0x0042B2E9: empty_cdecl_invoke_slot_6(); return {address, kVoid, 0};
    case 0x004327E0: empty_cdecl_invoke_slot_7(); return {address, kVoid, 0};
    case 0x0042B4D0: empty_cdecl_destroy_default_selector(); return {address, kVoid, 0};
    case 0x0042C45A: empty_cdecl_invoke_slot_8(); return {address, kVoid, 0};
    case 0x004327EA: empty_cdecl_invoke_slot_9(); return {address, kVoid, 0};
    case 0x004431A0: empty_cdecl_invoke_slot_10(); return {address, kVoid, 0};
    case 0x00435AA8: empty_cdecl_invoke_slot_11(); return {address, kVoid, 0};
    case 0x004431AA: empty_cdecl_invoke_slot_12(); return {address, kVoid, 0};
    case 0x00453FFE: empty_cdecl_invoke_slot_13(); return {address, kVoid, 0};
    case 0x0045418A: empty_cdecl_invoke_slot_14(); return {address, kVoid, 0};
    case 0x004544CE: empty_cdecl_invoke_slot_15(); return {address, kVoid, 0};
    case 0x00449AC0: empty_cdecl_invoke_slot_16(); return {address, kVoid, 0};
    case 0x0044FA10: empty_cdecl_invoke_slot_17(); return {address, kVoid, 0};
    case 0x0043334A: empty_cdecl_invoke_slot_18(); return {address, kVoid, 0};
    case 0x00449AD9: empty_cdecl_invoke_slot_19(); return {address, kVoid, 0};
    case 0x0043515A: empty_cdecl_invoke_slot_20(); return {address, kVoid, 0};
    case 0x00435173: empty_cdecl_invoke_slot_21(); return {address, kVoid, 0};
    case 0x00455FD0: empty_cdecl_invoke_slot_22(); return {address, kVoid, 0};
    case 0x00455FDA: empty_cdecl_invoke_slot_23(); return {address, kVoid, 0};
    case 0x0045F880: empty_cdecl_invoke_slot_24(); return {address, kVoid, 0};
    case 0x0045F8BF: empty_cdecl_invoke_slot_25(); return {address, kVoid, 0};
    case 0x0047C50E: empty_cdecl_invoke_slot_26(); return {address, kVoid, 0};
    case 0x0047C638: empty_cdecl_invoke_slot_27(); return {address, kVoid, 0};
    case 0x0040E3D0: return {address, kU32, constant_invoke_slot_1(self)};
    case 0x00410598: return {address, kU32, constant_invoke_slot_2(self)};
    case 0x004108E9: return {address, kU32, constant_invoke_slot_3(self, vector.argument0)};
    case 0x004108FB: return {address, kU32, constant_invoke_slot_4(self)};
    case 0x00413EF1: return {address, kU32, constant_invoke_slot_5()};
    case 0x004143A4: return {address, kU32, constant_invoke_slot_6()};
    case 0x004143AE: return {address, kU32,
        select_zero_action_and_return_seven()};
    case 0x00416DFA: return {address, kU32,
        clear_flag_in_mode_three_and_return_one()};
    case 0x0041947E: return {address, kU32, constant_invoke_slot_7()};
    case 0x0041C3B0: return {address, kU8, constant_invoke_slot_8()};
    case 0x004758A0: return {address, kU32, ignored_return_finalize_dialog_message(
        self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x004805C9: return {address, kU32, constant_invoke_slot_9()};
    case 0x00480612: return {address, kU32, constant_block_slice_offset()};
    case 0x0048061D: return {address, kU32, constant_invoke_slot_10()};
    case 0x0047F96C: return {address, kU32, ignored_return_block_slice_offset(
        vector.argument0, vector.argument1)};
    case 0x00426871: return {address, kU32, byte_table_status_record_constructor(vector.argument0)};
    case 0x0042689A: return {address, kU32, record_index(vector.argument0)};
    case 0x004268AA: return {address, kU32, high_nibble_status_world_transition_dependencies(vector.argument0)};
    case 0x004268BC: return {address, kU32, low_twelve_bits(vector.argument0)};
    case 0x00426AA8: return {address, kU32, record_address(vector.argument0)};
    case 0x00406906: return {address, kU32, classify_byte(vector.argument0)};
    case 0x004284BC: return {address, kU16, constant_u16_main_slot_1()};
    case 0x004284C5: return {address, kU16, allocate_first_clear_bit()};
    case 0x00427040: return {address, kU16, select_highest_status_slot()};
    case 0x00427E77:
      select_status_objects();
      return {address, kVoid, 0};
    case 0x00427C37:
      sort_status_objects();
      return {address, kVoid, 0};
    case 0x0040F941:
      expand_bitmap_scanlines(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<std::int32_t>(vector.argument1));
      return {address, kVoid, 0};
    case 0x0040B8B0: return {address, kU8, first_byte(
        static_cast<const std::uint8_t*>(self))};
    case 0x0040B890:
      object.fill(0);
      destroy_surface_default_destroy_surface_slot_2(self, nullptr);
      return {address, kVoid, 0};
    case 0x0040E230: return {address, kU32, constant_pointer_main_slot_1(self)};
    case 0x0040E2B0: return {address, kU32, constant_pointer_main_slot_2(self)};
    case 0x0040E450: return {address, kU32, constant_pointer_main_slot_3(self)};
    case 0x0042A4E7: return {address, kU16, constant_u16_main_slot_2(self)};
    case 0x00410950: return {address, kU32, field_u32_reload_sequence_entries_slot_1(self)};
    case 0x00410970: return {address, kU32, field_u32_reload_sequence_entries_slot_2(self)};
    case 0x00410990: return {address, kU32, field_u32_poll_fixed_scene_count_slot_1(self)};
    case 0x0041A170: return {address, kU32, field_u32_default_field(self)};
    case 0x0041C2B0: return {address, kU8, field_u8_default_unit_is_friendly(self)};
    case 0x0041C2D0: return {address, kU8, field_u8_default_read_editor_value(self)};
    case 0x0041C310: return {address, kU8, field_u8_default_source_target_index(self)};
    case 0x0041C330: return {address, kU8, field_u8_default_action_mode(self)};
    case 0x0041DD70: return {address, kU8, field_u8_default_item_value(self)};
    case 0x0041DDB0: return {address, kU8, field_u8_default_entry_field_16(self)};
    case 0x0041DDF0: return {address, kU8, field_u8_scaled_state_value(self)};
    case 0x0041DF90: return {address, kU8, field_u8_default_field_18(self)};
    case 0x0041DFB0: return {address, kU8, field_u8_default_field_19(self)};
    case 0x0041DFD0: return {address, kU8, field_u8_default_byte_1a(self)};
    case 0x0041DFF0: return {address, kU8, field_u8_default_byte_1b(self)};
    case 0x0041E010: return {address, kU8, field_u8_default_byte_1c(self)};
    case 0x0041E030: return {address, kU8, field_u8_default_field_1e(self)};
    case 0x00425AB0: return {address, kU8, field_u8_default_action_state(self)};
    case 0x00425AD0: return {address, kU8, field_u8_default_unit_status(self)};
    case 0x00425B30: return {address, kU8, field_u8_default_byte_1d(self)};
    case 0x00425B50: return {address, kU8, field_u8_default_branch(self)};
    case 0x00425C26: return {address, kU32, field_u32_default_x(self)};
    case 0x00425C37: return {address, kU32, field_u32_default_y(self)};
    case 0x004262D2: return {address, kU32, field_u32_invoke_slot_1(self)};
    case 0x0042A950: return {address, kU8, field_u8_create_status_record_with_fallback(self)};
    case 0x0042A990: return {address, kU16, field_u16_default_read_word_slot_1(self)};
    case 0x004327A0: return {address, kU8, field_u8_sort_action_record_order(self)};
    case 0x004327C0: return {address, kU8, field_u8_default_record_byte_29(self)};
    case 0x0043E320: return {address, kU8, field_u8_default_state(self)};
    case 0x0043E480:
      initialize_unit_records();
      return {address, kVoid, 0};
    case 0x0043E48F:
      construct_unit_records();
      return {address, kVoid, 0};
    case 0x0043E4BE:
      destroy_unit_records();
      return {address, kVoid, 0};
    case 0x0043E515: return {address, kU32,
        unit_class_code(vector.argument0)};
    case 0x0044F7B0: return {address, kU32, field_u32_poll_fixed_scene_count_slot_2(self)};
    case 0x0044F9A0: return {address, kU8, field_u8_default_class_table_byte(self)};
    case 0x0044F9C0: return {address, kU8, field_u8_default_action_byte(self)};
    case 0x00451A4F: return {address, kU32, field_u32_default_camera_x_slot_1(self)};
    case 0x00451A60: return {address, kU32, field_u32_default_camera_y_slot_1(self)};
    case 0x0040DFD0: return {address, kU8, field_u8_default_class_byte(self)};
    case 0x0040E1D0: return {address, kU32, read_available_action_value(self)};
    case 0x0040FE0E: return {address, kU32, field_u32_invoke_slot_2(self)};
    case 0x00418E10: return {address, kU8, field_u8_refresh_sequence_record(self)};
    case 0x00419320: return {address, kU32, field_u32_invoke_slot_3(self)};
    case 0x00455D83: return {address, kU32, field_u32_default_mode(self)};
    case 0x0045F670: return {address, kU32, field_u32_add_available_actions(self)};
    case 0x0044F8F0: return {address, kU32, constant_pointer_invoke_slot_1(self)};
    case 0x00472860: return {address, kU32, constant_pointer_invoke_slot_2(self)};
    case 0x00472870: return {address, kU32, constant_pointer_invoke_slot_3(self)};
    case 0x0047B340: return {address, kU32, constant_pointer_main_slot_4(self)};
    case 0x0047B400: return {address, kU32, constant_pointer_invoke_slot_4(self)};
    case 0x00403360: return {address, kPtrOffset, pointer_delta(
        pointer_offset_default_coordinates(self), self)};
    case 0x0041EF20: return {address, kPtrOffset, pointer_delta(
        pointer_offset_invoke_slot_1(self), self)};
    case 0x00451A71: return {address, kPtrOffset, pointer_delta(
        pointer_offset_invoke_slot_2(self), self)};
    case 0x00451A82: return {address, kPtrOffset, pointer_delta(
        pointer_offset_invoke_slot_3(self), self)};
    case 0x00455DA8: return {address, kU32, field_u32_handle_window_size_message_slot_1(self)};
    case 0x00455DCF: return {address, kU32, field_u32_handle_window_size_message_slot_2(self)};
    case 0x00455DF6: return {address, kU32, field_u32_invoke_slot_4(self)};
    case 0x00455E1D: return {address, kU32, field_u32_invoke_slot_5(self)};
    case 0x00455E44: return {address, kU32, field_u32_default_width(self)};
    case 0x00455E6B: return {address, kU32, field_u32_default_height(self)};
    case 0x00455E92: return {address, kU32, field_u32_default_get_field_1c(self)};
    case 0x00455EB9: return {address, kU32, field_u32_default_get_field_20(self)};
    case 0x00455EE0: return {address, kU32, field_u32_reset_window_layout_slot_1(self)};
    case 0x00455F07: return {address, kU32, field_u32_reset_window_layout_slot_2(self)};
    case 0x00455F2E: return {address, kU32, field_u32_window_frame_bounds_slot_1(self)};
    case 0x00455F55: return {address, kU32, field_u32_window_frame_bounds_slot_2(self)};
    case 0x00455F7C: return {address, kU32, field_u32_initialize_map_render(self)};
    case 0x00455FA3: return {address, kU32, field_u32_initialize_map_window(self)};
    case 0x00455D93: store_u32_constrain_window_layout_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455DB9: store_u32_default_store_origin_x(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455DE0: store_u32_default_store_origin_y(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E07: store_u32_constrain_window_layout_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E2E: store_u32_constrain_window_layout_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E55: store_u32_handle_window_size_message_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E7C: store_u32_handle_window_size_message_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455EA3: store_u32_default_set_field_14(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455ECA: store_u32_default_set_field_18(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455EF1: store_u32_constrain_window_layout_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F18: store_u32_constrain_window_layout_slot_5(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F3F: store_u32_set_window_layout_origin_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F66: store_u32_set_window_layout_origin_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F8D: store_u32_constrain_window_layout_slot_6(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455FB4: store_u32_constrain_window_layout_slot_7(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041C2F0: store_u8_system_store_choice(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DD90: store_u8_invoke_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DDD0: store_u8_invoke_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE10: store_u8_invoke_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE50: store_u8_invoke_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE90: store_u8_invoke_slot_5(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DED0: store_u8_invoke_slot_6(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DF10: store_u8_main_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DF50: store_u8_main_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF70: return {address, kU16, field_u16_default_read_word_slot_2(self)};
    case 0x0042AFB0: return {address, kU16, field_u16_retire_status_record(self)};
    case 0x0042AFD0: return {address, kU16, field_u16_default_read_field_slot_1(self)};
    case 0x0042AFF0: return {address, kU16, field_u16_default_read_field_slot_2(self)};
    case 0x0042AF90: store_u16_initialize_status_record_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041C370: return {address, kPtrOffset, pointer_delta(
        pointer_offset_default_get_scene_title(self), self)};
    case 0x0042C430: store_u8_zero(self); return {address, kVoid, 0};
    case 0x00403320: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_first_u32_default_init_holder(self)), self)};
    case 0x0040B8C0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_first_u32_default_initialize_receiver_map(self)), self)};
    case 0x00409BF2: return {address, kU32,
        nested_word_value(self)};
    case 0x0040A778: return {address, kU32,
        nested_word_is_positive(self)};
    case 0x00409C11: return {address, kU32,
        nested_signed_absolute(self)};
    case 0x0045C0EE: return {address, kU32,
        field_reaches_two_thirds(self)};
    case 0x0044A1D4: return {address, kU8,
        direction_table_entry(self)};
    case 0x0044A1F9: return {address, kU8,
        direction_choice(self, vector.argument0)};
    case 0x0040DC60: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_bytes_to_object(
            self, static_cast<std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040DC97: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_object_bytes(
            self, static_cast<std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040FAC0: return {address, kU32,
        ascii_digit(vector.argument0)};
    case 0x0040FB00: return {address, kU8,
        uppercase_ascii(vector.argument0)};
    case 0x0040FB50: return {address, kU32,
        nested_indexed_u32(self)};
    case 0x0040FC87: return {address, kU32,
        nested_word_count(self)};
    case 0x0040FCB1: return {address, kU8,
        increment_state_and_consume_byte(self)};
    case 0x0040FCE2: return {address, kU16,
        consume_packed_word(self, nullptr)};
    case 0x004174A2: return {address, kU32,
        classify_packed_identity(self)};
    case 0x0044A842:
      set_pane_borders(
          self, static_cast<const std::int32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x0040B0B8: return {address, kU32,
        first_u32_equals_one(self)};
    case 0x0040B0E8: return {address, kU32, selector_value(self)};
    case 0x0040D9C4: return {address, kU8,
        keyboard_byte(vector.argument0)};
    case 0x0040E1A0:
      store_clamped_u32(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DBED:
      add_to_clamped_value(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DC23:
      subtract_from_clamped_value(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040FC3B:
      add_to_u32_pair(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A028: return {address, kU32,
        object_bit_is_clear(self, vector.argument0)};
    case 0x0041A058:
      clear_object_bit(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A07F:
      set_object_bit(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A0C0:
      set_low_four_bits(self, nullptr);
      return {address, kVoid, 0};
    case 0x0041A0F3:
      clear_low_four_bits(self, nullptr);
      return {address, kVoid, 0};
    case 0x00420B17: return {address, kU32,
        editable_key(vector.argument0)};
    case 0x00420B98: return {address, kU32,
        selection_key(vector.argument0)};
    case 0x00425AF0: return {address, kU32,
        byte_mask_is_set(self, vector.argument0)};
    case 0x00449C36: return {address, kU32,
        byte_equals_16(vector.argument0)};
    case 0x00449C55: return {address, kU32,
        byte_in_27_2b(vector.argument0)};
    case 0x00449C7A: return {address, kU32,
        byte_in_2c_2d(vector.argument0)};
    case 0x0046A75C:
      decrement_positive_u32(self);
      return {address, kVoid, 0};
    case 0x004735FE:
      decrement_nonzero_u8(self);
      return {address, kVoid, 0};
    case 0x0042697E: return {address, kU32,
        round_up_multiple(vector.argument0, vector.argument1)};
    case 0x0043FC1A: return {address, kU8,
        byte_if_at_most_three(self)};
    case 0x0044171E: return {address, kU8,
        range_class_2_or_3(vector.argument0)};
    case 0x00461C40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_three_fields(self)),
        self)};
    case 0x0040BE00: store_u8_invoke_slot_7(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040BE20: store_u8_default_store_condition_byte_01(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040BE40: return {address, kU32, field_u32_default_surface_field(self)};
    case 0x0040D261: return {address, kU16, field_u16_invoke_slot_2(self)};
    case 0x0040D277: store_u16_invoke(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040DFB0: store_u8_default_store_state(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040D955:
      decrement_record_key_binding(
          static_cast<std::uint8_t*>(self), vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DAFB:
      set_record_key_binding(
          static_cast<std::uint8_t*>(self), vector.argument0,
          vector.argument1);
      return {address, kVoid, 0};
    case 0x0040DAD3: return {address, kU32,
        record_key_binding_is_below_63(
            static_cast<const std::uint8_t*>(self), vector.argument0)};
    case 0x0040DB3E: return {address, kU8, record_key_binding(
        static_cast<const std::uint8_t*>(self), vector.argument0)};
    case 0x0040DCCE: {
      auto* const end = decode_binary_record_header(
          static_cast<std::uint8_t*>(self),
          static_cast<const std::uint8_t*>(argument_buffers[0]));
      return {address, kArgumentPointerOffset,
              pointer_delta(reinterpret_cast<std::uintptr_t>(end),
                            argument_buffers[0])};
    }
    case 0x0040DDAF: {
      auto* const end = decode_binary_record_body(
          static_cast<std::uint8_t*>(self),
          static_cast<const std::uint8_t*>(argument_buffers[0]));
      return {address, kArgumentPointerOffset,
              pointer_delta(reinterpret_cast<std::uintptr_t>(end),
                            argument_buffers[0])};
    }
    case 0x0040DFF0: store_u8_invoke_slot_8(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040E010: store_u8_invoke_slot_9(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040E180: store_u16_initialize_status_record_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x004184D1: store_indexed_u32_default_store_indexed_dword(
        self, vector.argument0, vector.argument1); return {address, kVoid, 0};
    case 0x004184EB: store_u32_main_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00418504: return {address, kU32, field_u32_compare_sequence_command_dword(self)};
    case 0x00418518: store_u32_store_sequence_command_dword(self, vector.argument0); return {address, kVoid, 0};
    case 0x00418531: return {address, kU32, field_u32_main_slot_2(self)};
    case 0x0041F980: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_u32_pair(self)), self)};
    case 0x0042A910: return {address, kU16, field_u16_compare_session_mode0(self)};
    case 0x0042A930: return {address, kU32, high_nibble_create_status_record_with_fallback(self)};
    case 0x0042AA40: store_u16_default_store_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC50: store_u16_default_store_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD90: store_u16_default_store_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ADB0: store_u16_default_store_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042C410: store_u8_invoke_slot_10(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443140: store_u8_default_store_unit_class(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F960: store_u32_default_store_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00453E81: store_u32_default_store_state(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045BA9E: store_u8_reset_settings_mode_controls(self, vector.argument0); return {address, kVoid, 0};
    case 0x00461C70: return {address, kPtrOffset, pointer_delta(
        pointer_offset_default_map_dimensions(self), self)};
    case 0x00461C90: return {address, kPtrOffset, pointer_delta(
        pointer_offset_reset_window_object_distance(self), self)};
    case 0x0046367B: store_u32_construct_title_window(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472880: store_u32_invoke_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x004728A0: store_u32_reset_game_status_objects(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472A30: store_u32_default_store_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472A10:
      store_nested_u32(self, nullptr, vector.argument0);
      return {address, kVoid, 0};
    case 0x00472DC0: return {address, kU32, nonnegative(vector.argument0)};
    case 0x00472FD0: store_u32_store(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472FF0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            initialize_render_block_construct_layout_render_composite(self, nullptr)), self)};
    case 0x004730F0: store_u32_open_dialog(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043327A: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_eight_records(self)), self)};
    case 0x00474AC0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_main_slot_2(self)), self)};
    case 0x0047C567: store_u32_start_thread_after_exit_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0047C57D: store_u32_invoke_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0047C593: store_u32_start_thread_after_exit_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x004350F0: store_u32_default_store_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x00435110: store_u32_default_store_dialog_38(self, vector.argument0); return {address, kVoid, 0};
    case 0x00435130: store_u32_default_store_dialog_40(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043E440: store_u32_invoke_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043E460: store_u32_invoke_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x00451C03: store_u32_default_set_map_mode(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455D6A: store_u32_main_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443100: store_u8_default_store_record_byte_29(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443120: store_u8_default_store_record_byte_0c(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443160: store_u8_invoke_slot_11(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443180: store_u8_default_store_action(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F980: store_u8_invoke_slot_12(self, vector.argument0); return {address, kVoid, 0};
    case 0x00451EA0: store_u8_main_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455D54: store_u8_invoke_slot_13(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B850: store_u8_apply_action_command_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B870: store_u8_apply_action_command_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B890: store_u8_apply_action_command_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8B0: store_u8_apply_action_command_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8D0: store_u8_apply_action_command_slot_5(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8F0: store_u8_apply_action_command_slot_6(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AA60: store_u16_default_store_slot_5(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC10: store_u16_initialize_status_record_slot_3(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC30: store_u16_initialize_status_record_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC70: store_u16_create_status_record(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ACB0: store_u16_configure_status_record_slot_1(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ACD0: store_u16_default_store_slot_6(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD30: store_u16_initialize_status_record_slot_5(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD50: store_u16_sort_status_objects(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AEF0: store_u16_default_store_slot(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF10: store_u16_default_store_offset(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF30: store_u16_configure_status_record_slot_2(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF50: store_u16_reset_game_status_objects(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F920: return {address, kU32, field_u32_default_read(self)};
    case 0x00451EB9: return {address, kU8, field_u8_main(self)};
    case 0x004036C0: return {address, kU32, product_fields(self)};
    case 0x0040BE7D: return {address, kU32, record_divisor(vector.argument0)};
    case 0x0040E070: return {address, kU32, measure_action_cost(self)};
    case 0x00418E30: increment_byte(self); return {address, kVoid, 0};
    case 0x0042A970: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_word_selector_entry_constructor(self)), self)};
    case 0x0042AAB0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(set_word_ffff(self)), self)};
    case 0x0042AA80: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            initialize_selector_word(self)), self)};
    case 0x0042ABF0: clear_word_reset_game_status_objects(self); return {address, kVoid, 0};
    case 0x0042B4F0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_byte(self)), self)};
    case 0x00443070: return {address, kU8, indexed_byte_default_indexed_class_byte(
        self, vector.argument0)};
    case 0x00443090: return {address, kU8, indexed_byte_unit_chance_stat(
        self, vector.argument0)};
    case 0x0044A421: clear_u32(self); return {address, kVoid, 0};
    case 0x0044F900: return {address, kU8, field_u8_invoke_slot_2(self)};
    case 0x00451CD8: set_byte_ff_default_clear_checkerboard(self); return {address, kVoid, 0};
    case 0x00451DAB: set_byte_ff_default_replace_camera_marker(self); return {address, kVoid, 0};
    case 0x00455FDF: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_ffff(self)),
        self)};
    case 0x0045D415: return {address, kU32, record_stride(
        vector.argument0)};
    case 0x0045F650: store_u32_default_store_slot_4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045F790: return {address, kU8, indexed_byte_default_read_indexed_byte(
        self, vector.argument0)};
    case 0x0045F7F0: return {address, kU32, indexed_u32(
        self, vector.argument0)};
    case 0x0045F810: store_indexed_u32_main(
        self, vector.argument0, vector.argument1); return {address, kVoid, 0};
    case 0x00472BD0: return {address, kU8, indexed_byte_invoke_slot_1(
        self, vector.argument0)};
    case 0x00472BF0: return {address, kU8, indexed_byte_invoke_slot_2(
        self, vector.argument0)};
    case 0x00472C10: return {address, kU8, indexed_byte_invoke_slot_3(
        self, vector.argument0)};
    case 0x00472C30: return {address, kU8, indexed_byte_main(
        self, vector.argument0)};
    case 0x00472C50: return {address, kU8, indexed_byte_invoke_slot_4(
        self, vector.argument0)};
    case 0x00480619: return {address, kU32, all_bits()};
    case 0x00451A93: return {address, kU32, field_u32_default_camera_x_slot_2(self)};
    case 0x00451AA4: return {address, kU32, field_u32_default_camera_y_slot_2(self)};
    case 0x00451C19: return {address, kU32, field_u32_main_slot_1(self)};
    case 0x00453E97: return {address, kU32, field_u32_refresh_map_state(self)};
    case 0x0045F7B0: return {address, kU8, field_u8_invoke_slot_1(self)};
    case 0x00472840: return {address, kU32, field_u32_default_movement_value(self)};
    case 0x00472C70: return {address, kU8, field_u8_default_color_field(self)};
    case 0x00472C90: return {address, kU32, field_u32_default_attack_value(self)};
    case 0x00472F30: return {address, kU32, read_object_controller_field(self)};
    case 0x00473140: return {address, kU32, field_u32_system_field(self)};
    case 0x0047C534: return {address, kU32, field_u32_invoke_slot_6(self)};
    case 0x0047C545: return {address, kU32, field_u32_invoke_slot_7(self)};
    case 0x0047C556: return {address, kU32, field_u32_invoke_slot_8(self)};
    case 0x00418E50: return {address, kU16, field_u16_select_status_objects(self)};
    case 0x00418E70: return {address, kU16, field_u16_maintain_status_records(self)};
    case 0x0042AA00: return {address, kU16, field_u16_invoke_slot_1(self)};
    case 0x0042AA20: return {address, kU16, field_u16_sort_status_objects_slot_1(self)};
    case 0x0042AC90: return {address, kU16, field_u16_lookup_status_record(self)};
    case 0x0042ACF0: return {address, kU16, field_u16_default_read_width(self)};
    case 0x0042AD10: return {address, kU16, field_u16_default_read_height(self)};
    case 0x0042AD70: return {address, kU16, field_u16_sort_status_objects_slot_2(self)};
    case 0x0042ADD0: return {address, kU16, field_u16_sort_status_objects_slot_3(self)};
    case 0x0042ADF0: return {address, kU16, field_u16_sort_status_objects_slot_4(self)};
    case 0x0047FA78: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_main_slot_1(
            self, vector.argument0)), self)};
    case 0x0047F9E2: return {address, kU32,
        block_slice_offset(
            self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FA40: return {address, kU32,
        container_extent_pointer(
            self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0040E090: return {address, kU32,
        container_initial_probe(self)};
    case 0x004112DF: return {address, kU32, constant_main()};
    case 0x0042AAD0: return {address, kPtrOffset, pointer_delta(
        pointer_offset_release_status_source(self), self)};
    case 0x0045F710: return {address, kPtrOffset, pointer_delta(
        pointer_self(self), self)};
    case 0x0047EABA: return {address, kU32, write_global_main_slot_1(
        vector.argument0)};
    case 0x0047F961: return {address, kU32, clear_global_main()};
    case 0x0047FB05: return {address, kU32, write_global_main_slot_2(
        vector.argument0)};
    case 0x00480FF0: return {address, kU32, exchange_global(
        vector.argument0)};
    case 0x00481000: {
      const auto previous = exchange_global(
          vector.argument2 == 3U ? 0U
                                 : static_cast<std::uint32_t>(
                                       reinterpret_cast<std::uintptr_t>(
                                           &callback_invoke_slot_1)));
      callback_expected_callback = vector.argument0;
      callback_result_callback = vector.argument2 == 1U ? 1U : 0U;
      const auto result = retry_heap_allocation(vector.argument0);
      exchange_global(previous);
      return {address, kU32, result};
    }
    case 0x0047D1A5:
      read_selected_surface_dimensions(
          static_cast<std::uint32_t*>(argument_buffers[0]),
          static_cast<std::uint32_t*>(argument_buffers[1]));
      return {address, kVoid, 0};
    case 0x0047D1CA:
      set_selected_surface_mode(vector.argument0);
      return {address, kVoid, 0};
    case 0x0047D1F1:
      configure_selected_primary_surface(
          vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047D239:
      configure_selected_secondary_surface(
          vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047D281:
      calculate_selected_surface_clip(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3));
      return {address, kVoid, 0};
    case 0x0047D308:
      return {address, kU32, selected_surface_pixel_address(
          vector.argument0, vector.argument1)};
    case 0x0047D38D:
      expand_draw_palette(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<const std::uint8_t*>(argument_buffers[2]));
      return {address, kVoid, 0};
    case 0x00483790:
      clear_text_conversion_state();
      return {address, kVoid, 0};
    case 0x0040B73E: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_initialize_window_image_object(
            self, vector.argument0, vector.argument1)), self)};
    case 0x0040D28F: return {address, kU32,
        unsigned_byte_half(self)};
    case 0x0040DB83: return {address, kU32,
        word_mask_nonzero(self, nullptr, vector.argument0)};
    case 0x0041023C: return {address, kU32,
        initialize_fields_main(self)};
    case 0x00410910: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_fields_initialize_control_window(self)),
        self)};
    case 0x00461448: return {address, kU32, initialize_three_default_configure_block(
        self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x004624A4: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_three_register_window_tracker(
            self, vector.argument0, vector.argument1)), self)};
    case 0x0047C260: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_u32_5(self)), self)};
    case 0x0047FAE7: return {address, kU32, next_random()};
    case 0x0047FB13: return {address, kU32,
        random_modulo(vector.argument0)};
    case 0x0047FB32: return {address, kU8,
        random_less_than(vector.argument0)};
    case 0x0047F5F9:
      fill_image(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          argument_buffers[2], static_cast<std::int32_t>(vector.argument3));
      return {address, kVoid, 0};
    case 0x0047F61D:
      fill_rows(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3), argument_buffers[4]);
      return {address, kVoid, 0};
    case 0x0047F649:
      copy_rows(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3), argument_buffers[4],
          argument_buffers[5]);
      return {address, kVoid, 0};
    case 0x0047F794:
      copy_rows_swapped_stride(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3), argument_buffers[4],
          argument_buffers[5]);
      return {address, kVoid, 0};
    case 0x0040B900:
      write_global_byte_set_startup_mode_slot_1(
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040B922: return {address, kU8,
        global_byte_4ac63c_equals_3() ? 1U : 0U};
    case 0x0040FD82: return {address, kU8,
        byte_from_object_pointer(self, vector.argument0)};
    case 0x0040FD9B: return {address, kU16,
        read_packed_adjacent_bytes(self, nullptr,
                                          vector.argument0)};
    case 0x0040FD1A: return {address, kU32,
        consume_two_packed_words(self, nullptr)};
    case 0x0040FDDA: return {address, kU32,
        read_two_packed_words(self, nullptr)};
    case 0x004183F7: {
      std::uintptr_t object_pointer = 0;
      if (vector.argument0 == 5U) {
        std::memcpy(&object_pointer,
                    static_cast<const std::uint8_t*>(self) +
                        vector.object_pointer_offset,
                    sizeof(object_pointer));
      }
      const auto result = select_packed_value(
          self, nullptr, vector.argument0);
      if (vector.argument0 == 5U) {
        return {address, 10, pointer_delta(result,
            reinterpret_cast<const void*>(object_pointer))};
      }
      return {address, 10, result};
    }
    case 0x00418C00:
      discard_packed_word(self, nullptr);
      return {address, kVoid, 0};
    case 0x0041A190: return {address, kU32,
        action_record_configuration_is_clear(
            vector.argument0) ? 1U : 0U};
    case 0x00477ADC: return {address, kU8,
        find_unit_index_by_action_identity(
            static_cast<const std::uint16_t*>(self), nullptr)};
    case 0x00456079:
      seed_configured_unit_lookup_invoke(vector.argument0,
                                         vector.argument1);
    {
      auto* const result =
          find_configured_unit_by_identity(vector.argument0);
      if (result == reinterpret_cast<std::uint8_t*>(
                        static_cast<std::uintptr_t>(~0U))) {
        return {address, kPtrModuleOffset, 0xFFFFFFFFU};
      }
      auto* const base = differential_unit_record(0);
      const auto index = static_cast<std::uintptr_t>(result - base) / 0x24U;
      return {address, kPtrModuleOffset,
              0x000B2C50U + static_cast<std::uint32_t>(index * 0x24U)};
    }
    case 0x0044FA7E: {
      std::size_t byte_count = 0;
      auto* const camera = differential_global_object_default_camera(byte_count);
      if (camera != nullptr && byte_count >= 0x0C) {
        std::memcpy(camera + 4, &vector.argument1,
                    sizeof(vector.argument1));
        std::memcpy(camera + 8, &vector.argument2,
                    sizeof(vector.argument2));
      }
      return {address, kU64,
          tile_origin_pixels(
              static_cast<std::uint16_t>(vector.argument0))};
    }
    case 0x00407907: return {address, kU32,
        evaluate_action_condition_value(
            self, static_cast<std::uint8_t>(vector.argument0))};
    case 0x0040BE60: {
      const auto entry = record_table_entry(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0040BE92: {
      const auto entry = small_record_table_entry(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0040E3A0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_vtable_construct_text_layout_pair(self)),
        self)};
    case 0x00402544: return {address, kU32,
        increment_and_read(self, vector.argument0)};
    case 0x004262A2:
      configure_update_game_window_cursor(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042B010: return {address, kU32, nested_record_offset(self)};
    case 0x00474290: return {address, kU32, progress_position(self)};
    case 0x00449B7B: return {address, kU8,
        pack_low_two_bits(vector.argument0)};
    case 0x0045C052:
      saturate_field(self);
      return {address, kVoid, 0};
    case 0x00426A3C:
      fill_byte(static_cast<std::uint8_t*>(argument_buffers[0]),
                       vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x00426A71:
      fill_word(static_cast<std::uint16_t*>(argument_buffers[0]),
                       vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0040C63A: return {address, kU8,
        nested_state_class(self)};
    case 0x0040C6EA: return {address, kU8,
        nested_state_band(self)};
    case 0x0040C72A: return {address, kU32,
        nested_state_band_is_not_three(self)};
    case 0x0040C74C: return {address, kU32,
        nested_state_band_is_below_two(self)};
    case 0x0040C76E: return {address, kU32,
        nested_early_state_flag(self)};
    case 0x0041A130: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_zero_state(self)),
        self)};
    case 0x0041C460: return {address, kU32,
        indexed_positive_or_tail(self, vector.argument0)};
    case 0x004269F6: return {address, kU16,
        round_word_down_to_multiple(
            vector.argument0, vector.argument1)};
    case 0x00427837: return {address, kU16,
        ceil_unsigned_word_div_eight(vector.argument0)};
    case 0x0042A9B0:
      set_word_bits_zero(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE10:
      set_word_bits_28(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x00435182: return {address, kU32,
        byte_in_12_16(vector.argument0)};
    case 0x00439576: return {address, kU8,
        byte_above_26_outside_40_43(vector.argument0)};
    case 0x0043B420: return {address, kU32, equal_first_two_bytes(
        static_cast<const std::uint8_t*>(argument_buffers[0]),
        static_cast<const std::uint8_t*>(argument_buffers[1]))};
    case 0x0043D0B1: return {address, kU32,
        mapped_value(vector.argument0)};
    case 0x0043F54C: return {address, kU32,
        adjusted_value(vector.argument0, vector.argument1)};
    case 0x00442718:
      set_byte_bits(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00449AE8: return {address, kU8,
        priority_kind(vector.argument0)};
    case 0x00449B27: return {address, kU32,
        kind_flag(vector.argument0)};
    case 0x0044F7F0: return {address, kU32,
        word_bit_and_value(self, vector.argument0)};
    case 0x00455C3A: return {address, kU32,
        command_is_five_or_six(vector.argument0)};
    case 0x00427F04: return {address, kU8, lookup_input_byte(
        static_cast<const std::uint8_t*>(argument_buffers[0]),
        static_cast<std::uint16_t*>(argument_buffers[1]))};
    case 0x00427F2E: return {address, kArgumentPointerOffset, pointer_delta(
        advance_by_lookup_byte(
            static_cast<const std::uint8_t*>(argument_buffers[0])),
        argument_buffers[0])};
    case 0x00427F54: return {address, kU16,
        quotient_or_remainder_word(
            vector.argument0, vector.argument1)};
    case 0x0042852F:
      clear_global_bit(vector.argument0);
      return {address, kVoid, 0};
    case 0x00435CD1: return {address, kU32,
        coordinate_within_global_limits(
            static_cast<const std::uint8_t*>(argument_buffers[0]))};
    case 0x0040D6E0: return {address, kU8,
        count_non_ff_entries(self)};
    case 0x0040D6BF: return {address, kU8,
        find_packed_triplet(self, vector.argument0)};
    case 0x0040D931: return {address, kU32,
        triplet_table_has_free_entry(self)};
    case 0x0040DBA3:
      enable_global_triplet_bits(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DBC6:
      disable_global_triplet_bits(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040D73B: return {address, kU8,
        count_matching_entries(self, vector.argument0)};
    case 0x00468C7D: return {address, kU32,
        threshold_from_remainder(
            vector.argument0, vector.argument1)};
    case 0x0041EDF7:
      reverse_copy_u16(
          static_cast<const std::uint8_t*>(argument_buffers[0]),
          static_cast<std::uint8_t*>(argument_buffers[1]),
          vector.argument2);
      return {address, kVoid, 0};
    case 0x004848C0: return {address, kU32,
        bounded_string_length(
            static_cast<const char*>(argument_buffers[0]),
            vector.argument1)};
    case 0x0040EA71: {
      auto* const pointer_field =
          static_cast<std::uint8_t*>(argument_buffers[0]);
      const std::uint8_t* cursor = nullptr;
      std::memcpy(&cursor, pointer_field, sizeof(cursor));
      const auto result = parse_digits_advancing(&cursor);
      std::memcpy(pointer_field, &cursor, sizeof(cursor));
      return {address, kU32, result};
    }
    case 0x0041F480: return {address, kU32,
        match_one_and_global_word(
            self, vector.argument0, vector.argument1)};
    case 0x00481190: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_c_string(
            static_cast<std::uint8_t*>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x00483730: return {address, kU32,
        map_code_page_to_windows_codepage(vector.argument0)};
    case 0x004826F0: return {address, kArgumentPointerOffset, pointer_delta(
        indexed_member_address(
            reinterpret_cast<std::uintptr_t>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1])),
        argument_buffers[0])};
    case 0x0047FB4C: return {address, kU32,
        parse_integer(
            static_cast<const char*>(argument_buffers[0]))};
    case 0x0042F840:
      initialize_six_fields_invoke(
          self, vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4);
      return {address, kVoid, 0};
    case 0x0042F810: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_six_fields_title_string_dialog_dependencies(
            self, vector.argument0, vector.argument1, vector.argument2,
            vector.argument3, vector.argument4)), self)};
    case 0x0047F905:
      unpack_nibbles(
          vector.argument0, vector.argument1,
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]));
      return {address, kVoid, 0};
    case 0x0047F677:
      and_pixels(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]));
      return {address, kVoid, 0};
    case 0x0047F6B7:
      or_pixels(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]));
      return {address, kVoid, 0};
    case 0x0047F6F7:
      xor_pixels(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]),
          static_cast<std::int32_t>(vector.argument6));
      return {address, kVoid, 0};
    case 0x0047F740:
      copy_nonzero_pixels(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]),
          static_cast<std::int32_t>(vector.argument6));
      return {address, kVoid, 0};
    case 0x0047F7C2:
      expand_bits_pair(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3),
          static_cast<std::uint8_t>(vector.argument4),
          static_cast<const std::uint8_t*>(argument_buffers[5]),
          static_cast<std::uint8_t*>(argument_buffers[6]));
      return {address, kVoid, 0};
    case 0x0047F83B:
      expand_bits_single(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3),
          vector.argument4,
          static_cast<const std::uint8_t*>(argument_buffers[5]),
          static_cast<std::uint8_t*>(argument_buffers[6]));
      return {address, kVoid, 0};
    case 0x0047F8AC:
      pack_nibbles(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]));
      return {address, kVoid, 0};
    case 0x0047E621:
      expand_bits(
          vector.argument0, vector.argument1,
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]),
          vector.argument4, vector.argument5);
      return {address, kVoid, 0};
    case 0x0040948A: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_blocks(
            self, static_cast<const std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040FD4A: {
      std::uintptr_t source = 0;
      std::memcpy(&source, object.data() + 0x0C, sizeof(source));
      return {address, kObjectPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(scan_zero_and_advance(self)),
          reinterpret_cast<const void*>(source))};
    }
    case 0x0047FD13:
      fill_u32(static_cast<std::uint8_t*>(argument_buffers[0]),
                      vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047FCC3: return {address, kU32, static_cast<std::uint32_t>(
        compare_zero_strings(
            static_cast<const std::uint8_t*>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1])))};
    case 0x00420AB6: return {address, kU8,
        first_range_is_enabled(vector.argument0)};
    case 0x00420B42: return {address, kU8,
        second_range_is_enabled(vector.argument0)};
    case 0x00449BAC: return {address, kU8,
        third_range_is_enabled(vector.argument0)};
    case 0x0043C548: {
      std::memset(object.data(), 0, sizeof(std::uint32_t));
      action_value_events_record_action_value_event.clear();
      action_value_attack_stat_capture_action_value_attack = vector.argument6 % 401U;
      action_value_score_500_capture_action_value_score_500 = vector.argument5;
      action_value_score_250_capture_action_value_score_250 = vector.argument3;
      action_value_condition_capture_action_value_condition = vector.argument5 & 0xFFU;
      action_value_random_200_capture_action_value_random = vector.argument3;
      action_value_random_6_capture_action_value_random = vector.argument4 % 6U;
      auto& hooks = caocao::native::action_value_dependencies();
      hooks = {
          &capture_action_value_attack_invoke,
          &capture_action_value_quality_invoke,
          &capture_action_value_score_500_invoke,
          &capture_action_value_score_250_invoke,
          &capture_action_value_condition_invoke,
          &capture_action_value_random_invoke,
      };
      const auto result = caocao::native::action_value_action_panel_main_render_dependencies(
          self, nullptr, static_cast<std::uint8_t>(vector.argument0),
          vector.argument1, static_cast<std::int32_t>(vector.argument2));
      caocao::native::reset_action_value_dependencies();
      return {address, kU32, result};
    }
    case 0x0043C738: {
      action_availability_events_capture_action_availability_marker.clear();
      action_availability_marker_capture_action_availability_marker = vector.argument1;
      action_availability_selector_calls_capture_action_availability_selector = 0;
      action_availability_selector_first_capture_action_availability_selector =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_selector_second_capture_action_availability_selector =
          static_cast<std::uint8_t>(vector.argument3);
      auto& hooks = caocao::native::action_availability_dependencies();
      hooks = {
          &capture_action_availability_marker_invoke,
          &capture_action_availability_selector_invoke,
          &capture_action_availability_subtract_invoke_slot_1,
      };
      const auto result = caocao::native::action_availability_value(
          self, nullptr, vector.argument0);
      caocao::native::reset_action_availability_dependencies();
      return {address, kU8, result};
    }
    case 0x0043C7D6: {
      auto* const bytes = static_cast<std::uint8_t*>(self);
      std::memcpy(bytes, &vector.argument0, sizeof(vector.argument0));
      bytes[0x0c] = static_cast<std::uint8_t>(vector.argument1);
      bytes[0x1e] = static_cast<std::uint8_t>(vector.argument1 >> 8);

      action_availability_events_capture_action_availability_special.clear();
      action_availability_special_capture_action_availability_special = vector.argument1 >> 16;
      action_availability_value_capture_action_availability_value =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_random_mask_capture_action_availability_random_slot_1 =
          static_cast<std::uint8_t>(vector.argument2 >> 8);
      action_availability_random_calls_capture_action_availability_random_slot_1 = 0;

      auto& hooks = caocao::native::action_availability_dispatch_dependencies();
      hooks.special_action = &capture_action_availability_special_invoke;
      hooks.availability = &capture_action_availability_value_invoke_slot_1;
      hooks.random_below = &capture_action_availability_random_invoke_slot_1;
      hooks.saturating_subtract =
          &capture_action_availability_subtract_invoke_slot_2;
      hooks.update_action = &capture_action_availability_update_invoke_slot_1;
      caocao::native::add_available_actions(self, nullptr);
      caocao::native::reset_action_availability_dispatch_dependencies();
      return {address, kVoid, 0};
    }
    case 0x0043C975: {
      auto* const bytes = static_cast<std::uint8_t*>(self);
      std::memcpy(bytes, &vector.argument0, sizeof(vector.argument0));
      bytes[0x0c] = static_cast<std::uint8_t>(vector.argument2 >> 24);
      for (std::uint32_t slot = 0; slot < 6U; ++slot) {
        bytes[0x18U + slot] = static_cast<std::uint8_t>(
            (vector.argument1 >> (slot * 4U)) & 0x0FU);
      }

      action_availability_events_capture_action_availability_value.clear();
      action_availability_low_capture_action_availability_value =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_high_capture_action_availability_value =
          static_cast<std::uint8_t>(vector.argument2 >> 8);
      action_availability_random_mask_capture_action_availability_random_slot_2 =
          static_cast<std::uint8_t>(vector.argument2 >> 16);
      action_availability_random_calls_capture_action_availability_random_slot_2 = 0;

      auto& hooks = caocao::native::action_availability_dispatch_dependencies();
      hooks.availability = &capture_action_availability_value_invoke_slot_2;
      hooks.random_below = &capture_action_availability_random_invoke_slot_2;
      hooks.update_action = &capture_action_availability_update_invoke_slot_2;
      caocao::native::cycle_unit_action_slots(self, nullptr);
      caocao::native::reset_action_availability_dispatch_dependencies();
      return {address, kVoid, 0};
    }
    case 0x0045AA5C: {
      const auto unit_identity = vector.argument0 & 0xffffU;
      const auto configuration =
          static_cast<std::uint8_t>(vector.argument0 >> 16);
      const auto prepare_visual = vector.argument0 >> 31;

      caocao::native::seed_differential_unit_records(0);
      auto* const record =
          caocao::native::differential_unit_record(3);
      if (record != nullptr && unit_identity != 0x777U) {
        std::memcpy(record, &unit_identity, sizeof(unit_identity));
        record[0x0c] = configuration;
        for (std::uint32_t slot = 0; slot < 6U; ++slot) {
          record[0x18U + slot] = static_cast<std::uint8_t>(0x11U + slot);
        }
        constexpr std::uint32_t first_axis = 20;
        constexpr std::uint32_t second_axis = 30;
        std::memcpy(record + 0x10, &first_axis, sizeof(first_axis));
        std::memcpy(record + 0x14, &second_axis, sizeof(second_axis));
        record[0x1e] = 0x30U;
      }
      auto* const action_record =
          caocao::native::differential_action_record(5);
      if (action_record != nullptr) {
        std::memset(action_record, 0, 0x48);
      }

      action_command_events_capture_action_command_prepare.clear();
      auto& hooks = caocao::native::action_command_dependencies();
      hooks.prepare = &capture_action_command_prepare_invoke;
      hooks.refresh = &capture_action_command_refresh_invoke;
      hooks.post_update = &capture_action_command_post_invoke;
      auto& record_hooks =
          caocao::native::action_record_operation_dependencies();
      record_hooks.score_limit_500 = &zero_action_command_score_limit_invoke;
      record_hooks.score_limit = &zero_action_command_score_limit_invoke;
      caocao::native::apply_action_command(
          nullptr, nullptr, unit_identity,
          static_cast<std::uint8_t>(vector.argument1),
          static_cast<std::uint8_t>(vector.argument2), prepare_visual);
      caocao::native::reset_action_record_operation_dependencies();
      caocao::native::reset_action_command_dependencies();
      return {address, kVoid, 0};
    }
    case 0x0045ADE5: {
      const auto x_begin = static_cast<std::uint8_t>(vector.argument0);
      const auto y_begin = static_cast<std::uint8_t>(vector.argument0 >> 8);
      const auto x_end = static_cast<std::uint8_t>(vector.argument0 >> 16);
      const auto y_end = static_cast<std::uint8_t>(vector.argument0 >> 24);
      const auto action_group = static_cast<std::uint8_t>(vector.argument1);
      const auto command = static_cast<std::uint8_t>(vector.argument1 >> 8);
      const auto value = static_cast<std::uint8_t>(vector.argument1 >> 16);
      seed_action_area_records_invoke();
      action_area_scenario_capture_action_area_occupant = vector.argument2;
      action_area_events_capture_action_area_occupant.clear();
      auto& hooks = caocao::native::action_command_area_dependencies();
      hooks.occupant = &capture_action_area_occupant_invoke;
      hooks.apply = &capture_action_area_apply_invoke;
      caocao::native::scan_action_command_area(
          self, nullptr, x_begin, y_begin, x_end, y_end, action_group,
          command, value);
      caocao::native::reset_action_command_area_dependencies();
      return {address, kVoid, 0};
    }
    case 0x004150E7: {
      action_dispatch_validation_capture_action_dispatch_validation = vector.argument0;
      action_dispatch_configuration_capture_action_dispatch_configuration =
          vector.argument1 & 0xffU;
      action_dispatch_identity_capture_action_dispatch_identity = vector.argument2;
      action_dispatch_events_capture_action_dispatch_validation.clear();
      auto& hooks = caocao::native::action_command_dispatch_dependencies();
      hooks.validate_configured_identity =
          &capture_action_dispatch_validation_invoke;
      hooks.unit_configuration =
          &capture_action_dispatch_configuration_invoke;
      hooks.unit_identity = &capture_action_dispatch_identity_invoke;
      hooks.apply_direct = &capture_action_dispatch_direct_invoke;
      hooks.post_update = &capture_action_dispatch_post_invoke;
      hooks.apply_area = &capture_action_dispatch_area_invoke;
      const auto result =
          caocao::native::dispatch_action_command(self);
      caocao::native::reset_action_command_dispatch_dependencies();
      return {address, kU32, result};
    }
    case 0x00414EC4:
      return {address, kU32,
          caocao::native::parse_condition_byte_04(self)};
    case 0x00414F03:
      return {address, kU32,
          caocao::native::parse_condition_byte_11(self)};
    case 0x00455FFD:
      return {address, kU32,
          caocao::native::store_mode_gated_condition_byte(
              static_cast<std::uint8_t>(vector.argument0))};
    case 0x00415795:
      return {address, kU32,
          caocao::native::store_condition_byte_two()};
    case 0x00415890:
      return {address, kU32,
          caocao::native::store_condition_byte_three()};
    case 0x00415AD7:
      return {address, kU32,
          caocao::native::clear_indexed_command_dwords(self)};
    case 0x00415B0F: {
      action_handler_events_41.clear();
      action_handler_delay_capture_action_handler_delay = 0;
      auto& hooks =
          caocao::native::action_command_handler_dependencies();
      hooks.wait_delay = &capture_action_handler_delay_invoke;
      const auto result =
          caocao::native::parse_delay_dword(self);
      caocao::native::reset_action_command_handler_dependencies();
      return {address, kU32, result};
    }
    case 0x00415C67: {
      action_handler_events_41.clear();
      action_handler_reset_count_capture_action_handler_reset = 0;
      auto& hooks =
          caocao::native::action_command_handler_dependencies();
      hooks.reset_status_objects = &capture_action_handler_reset_invoke;
      const auto result =
          caocao::native::parse_status_reset_word(self);
      caocao::native::reset_action_command_handler_dependencies();
      return {address, kU32, result};
    }
    case 0x0043B490: {
      auto* output = static_cast<std::uint16_t*>(argument_buffers[0]);
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(copy_word(self, output)),
          output)};
    }
    case 0x0040E030: {
      auto* output = static_cast<std::uint8_t*>(argument_buffers[0]);
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(copy_three(
              self, output, vector.argument1)), output)};
    }
    case 0x0045F830: return {address, kU32,
        u32_from_object_pointer(self, vector.argument0)};
    case 0x0040FC1A:
      copy_u32_5_from(
          self, static_cast<const std::uint32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x0040FC66:
      copy_u32_5_to(
          self, static_cast<std::uint32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x00426759:
      store_word_pair_main(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE60:
      store_word_pair_status_render_dependencies(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE90:
      copy_word_pair_status_record_coordinates(
          self, static_cast<std::uint16_t*>(argument_buffers[0]),
          static_cast<std::uint16_t*>(argument_buffers[1]));
      return {address, kVoid, 0};
    case 0x0042AEC0:
      store_word_pair_initialize_status_record(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042B040: copy_word_pair_status_render_dependencies(self); return {address, kVoid, 0};
    case 0x004184B2: return {address, kU32,
        indexed_u32_nonzero(self, vector.argument0)};
    case 0x0043FF54: return {address, kU32, byte_is_zero(self)};
    case 0x00474330: return {address, kU32, byte_nonzero_default_title_row_state(self)};
    case 0x0041C390: return {address, kU32, byte_nonzero_default_busy(self)};
    case 0x0042787C: return {address, kU16,
        word_divide_by_8(vector.argument0)};
    case 0x0045D3F4: return {address, kU32,
        unsigned_remainder(vector.argument0)};
    case 0x0047FAB5: return {address, kU32, saturating_byte_sum(
        vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FC3C: return {address, kU32,
        extended_ascii_range(vector.argument0)};
    case 0x004297A8:
      clear_initialization_globals();
      return {address, kVoid, 0};
    case 0x00426886: return {address, kU32,
        argument_is_zero(vector.argument0)};
    case 0x0047FA89: return {address, kU32, signed_saturating_sum(
        vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FA9E: return {address, kU32,
        unsigned_saturating_subtract(
            vector.argument0, vector.argument1)};
    case 0x0047FAD0: return {address, kU8,
        byte_saturating_subtract(
            vector.argument0, vector.argument1)};
    case 0x0041A0A4: return {address, kU32,
        first_u32_is_zero(self)};
    case 0x00426317: return {address, kU32,
        field_u32_equals_1(self)};
    case 0x00426334: return {address, kU32,
        field_u32_equals_3(self)};
    case 0x00426351: return {address, kU32,
        field_u32_equals_2(self)};
    case 0x0042636E: return {address, kU32,
        field_u32_equals_4(self)};
    case 0x0042638B: return {address, kU32,
        field_u32_equals_5(self)};
    case 0x004263A8: return {address, kU32,
        field_u32_equals_6(self)};
    case 0x00442669:
      store_byte_if_at_most_seven(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00455719: copy_u32_pair(self); return {address, kVoid, 0};
    case 0x00415C46: return {address, kU32, consume_global()};
    case 0x0041F690: return {address, kU32, global_497ae0_is_not_ffff()};
    case 0x0047F210:
      enqueue_input_byte(static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047F220:
      enqueue_input_word(static_cast<std::uint16_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047F24B:
      translate_key_to_input(static_cast<std::uint16_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047FEB5: return {address, kU32, static_cast<std::uint32_t>(
        repeat_character(enqueue_input_byte,
            static_cast<std::int32_t>(vector.argument1),
            static_cast<std::uint8_t>(vector.argument2)))};
    case 0x0047FE3C: return {address, kU32, static_cast<std::uint32_t>(
        write_padded_string(
            enqueue_input_byte,
            static_cast<const char*>(argument_buffers[1]),
            static_cast<std::int32_t>(vector.argument2)))};
    case 0x0047FE77: return {address, kU8,
        write_sign_prefix(
            enqueue_input_byte,
            static_cast<std::uint8_t>(vector.argument1),
            static_cast<std::uint8_t>(vector.argument2),
            static_cast<std::int32_t>(vector.argument3))};
    case 0x0047FEE2: return {address, kU32, static_cast<std::uint32_t>(
        format_number(
            enqueue_input_byte, vector.argument1, vector.argument2,
            static_cast<std::int32_t>(vector.argument3),
            static_cast<std::int32_t>(vector.argument4), vector.argument5,
            static_cast<std::int32_t>(vector.argument6)))};
    case 0x00480061: return {address, kU32, write_string_field(
        enqueue_input_byte,
        static_cast<const char*>(argument_buffers[1]), vector.argument2,
        static_cast<std::int32_t>(vector.argument3), vector.argument4)};
    case 0x00480138: return {address, kU32, static_cast<std::uint32_t>(
        format_message(
            enqueue_input_byte,
            static_cast<const char*>(argument_buffers[1]),
            static_cast<const std::uint32_t*>(argument_buffers[2])))};
    case 0x0047FBF4: return {address, kArgument1PointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(format_radix(
            vector.argument0,
            static_cast<std::uint8_t*>(argument_buffers[1]),
            vector.argument2)),
        argument_buffers[1])};
    case 0x0047FCA0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(append_zero_string_append(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x0047FBC3: return {address, kArgument1PointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(format_signed_radix_main(
            vector.argument0,
            static_cast<std::uint8_t*>(argument_buffers[1]),
            vector.argument2)),
        argument_buffers[1])};
    case 0x004758D0:
      return {address, kArgument1PointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(format_signed_radix_refresh_action_panel(
              vector.argument0,
              static_cast<std::uint8_t*>(argument_buffers[1]),
              vector.argument2)),
          argument_buffers[1])};
    case 0x0047FD40: return {address, kU32,
        scan_option_flags(
            static_cast<const char**>(argument_buffers[0]))};
    case 0x0047FDA3: return {address, kU32, static_cast<std::uint32_t>(
        scan_decimal_or_star(
            static_cast<const char**>(argument_buffers[0])))};
    case 0x0047FDE2: return {address, kU32, static_cast<std::uint32_t>(
        scan_optional_dot_decimal(
            static_cast<const char**>(argument_buffers[0])))};
    case 0x0047FDFF: return {address, kU32,
        scan_single_suffix(
            static_cast<const char**>(argument_buffers[0]))};
    case 0x0047FCFD:
      copy_bytes(argument_buffers[0], argument_buffers[1],
                        vector.argument2);
      return {address, kVoid, 0};
    case 0x004819E0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(move_bytes_copy_bytes(
            argument_buffers[0], argument_buffers[1], vector.argument2)),
        argument_buffers[0])};
    case 0x004807F0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(move_bytes_notice_record_text_dependencies(
            argument_buffers[0], argument_buffers[1], vector.argument2)),
        argument_buffers[0])};
    case 0x0047FC5A: return {address, kU32,
        string_length(static_cast<const char*>(argument_buffers[0]))};
    case 0x0047FC7D: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(string_copy(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x0040B118:
      clear_global_invoke_slot_1();
      return {address, kVoid, 0};
    case 0x0040B10E:
      clear_global_invoke_slot_2();
      return {address, kVoid, 0};
    case 0x0040B592:
      clear_global_invoke_default_step_slot_1();
      return {address, kVoid, 0};
    case 0x0042B47F:
      clear_global_invoke_default_step_slot_2();
      return {address, kVoid, 0};
    case 0x0042C88D: return {address, kU16,
        discard_word()};
    case 0x004036E0:
      fixed_identity_main_slot_1();
      return {address, kVoid, 0};
    case 0x004036EA:
      fixed_identity_main_slot_2();
      return {address, kVoid, 0};
    case 0x0041FEB0:
      fixed_identity_main_slot_3();
      return {address, kVoid, 0};
    case 0x0041FEBA:
      fixed_identity_main_slot_4();
      return {address, kVoid, 0};
    case 0x00473160:
      clear_fixed_six_stride_main_slot_1();
      return {address, kVoid, 0};
    case 0x0042B401:
      clear_fixed_u32_invoke_default_step_slot_1();
      return {address, kVoid, 0};
    case 0x0042B440:
      clear_fixed_u32_invoke_default_step_slot_2();
      return {address, kVoid, 0};
    case 0x0042B422:
      destroy_fixed_handle_invoke_slot_1();
      return {address, kVoid, 0};
    case 0x0042B461:
      destroy_fixed_handle_invoke_slot_2();
      return {address, kVoid, 0};
    case 0x0042B4A0:
      destroy_fixed_handle_invoke_slot_3();
      return {address, kVoid, 0};
    case 0x0047435F:
      initialize_fixed_window();
      return {address, kVoid, 0};
    case 0x0045F89E:
      initialize_fixed_fields();
      return {address, kVoid, 0};
    case 0x0041957F:
      initialize_fixed_zero_state();
      return {address, kVoid, 0};
    case 0x0041EF4F:
      initialize_fixed_string_state();
      return {address, kVoid, 0};
    case 0x0041EF8E:
      initialize_fixed_surface_invoke_default_step_slot_1();
      return {address, kVoid, 0};
    case 0x00425B7F:
      initialize_fixed_surface_invoke_default_step_slot_2();
      return {address, kVoid, 0};
    case 0x0041F838:
      match_fixed_string_state(
          vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x00449CD2:
      conditionally_store_seven();
      return {address, kVoid, 0};
    case 0x0047316A:
      (void)clear_fixed_six_stride_main_slot_2();
      return {address, kVoid, 0};
    case 0x0040E480:
      initialize_fixed_text_layout_main_slot_1();
      return {address, kVoid, 0};
    case 0x0040E48A:
      initialize_fixed_text_layout_main_slot_2();
      return {address, kVoid, 0};
    case 0x004269A5: return {address, kU16,
        round_up_word_multiple(vector.argument0, vector.argument1)};
    case 0x00426EFE: return {address, kU16,
        find_state_slot(vector.argument0)};
    case 0x0042702E: return {address, kU16,
        query_state_slot_sentinel()};
    case 0x00426FF1: return {address, kU16,
        assign_status_slot(vector.argument0)};
    case 0x00479694: return {address, kU16,
        find_dword_table_index(vector.argument0)};
    case 0x004796DC: {
      seed_differential_unit_records(0U);
      const auto set_identity = [](std::uint32_t index,
                                   std::uint32_t value) {
        auto* const record = differential_unit_record(index);
        std::memcpy(record, &value, sizeof(value));
      };
      if (vector.argument1 == 1U) {
        set_identity(vector.argument2, vector.argument0);
      } else if (vector.argument1 == 2U) {
        set_identity(5U, vector.argument0);
        set_identity(9U, vector.argument0);
      } else if (vector.argument1 == 3U) {
        set_identity(0x72U, 0xfffffffeU);
      }
      return {address, kU32,
          find_unit_index_by_field(vector.argument0)};
    }
    case 0x00482F90: return {address, kU32,
        font_attribute_test(
            vector.argument0, vector.argument1, vector.argument2) ? 1U : 0U};
    case 0x00482F70: return {address, kU32,
        test_low_font_attribute(vector.argument0) ? 1U : 0U};
    case 0x00482F20: {
      seed_registered_lookup(vector.argument2, vector.argument1);
      return {address, kPtrModuleOffset, registered_lookup_module_offset(
          find_registered_primary(vector.argument0))};
    }
    case 0x00484DE0: {
      seed_registered_lookup(vector.argument2, vector.argument1);
      return {address, kPtrModuleOffset, registered_lookup_module_offset(
          find_registered_secondary(vector.argument0))};
    }
    case 0x0040AF14: return {address, kPtrModuleOffset,
        initialization_block_pointer_offset(vector.argument0)};
    case 0x00433340:
      call_cleanup_invoke_slot_1();
      return {address, kVoid, 0};
    case 0x00435150:
      call_cleanup_invoke_slot_2();
      return {address, kVoid, 0};
    case 0x00435169:
      call_cleanup_invoke_slot_3();
      return {address, kVoid, 0};
    case 0x00449ACF:
      call_cleanup_invoke_slot_4();
      return {address, kVoid, 0};
    case 0x0047439E:
      initialize_global_invoke_default_step();
      return {address, kVoid, 0};
    case 0x0041C4D0:
      identity_global_invoke_slot_1();
      return {address, kVoid, 0};
    case 0x0041C4DA:
      identity_global_invoke_slot_2();
      return {address, kVoid, 0};
    case 0x0041DD50: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_identity_global(self)), self)};
    case 0x0042B520: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_byte_10(self)),
        self)};
    case 0x0042B302: initialize_global_invoke_slot_1(); return {address, kVoid, 0};
    case 0x0042B2F8: initialize_global_invoke_slot_2(); return {address, kVoid, 0};
    case 0x0042B31B: initialize_global_invoke_slot_3(); return {address, kVoid, 0};
    case 0x0042B311: initialize_global_invoke_slot_4(); return {address, kVoid, 0};
    case 0x0042B334: initialize_global_invoke_slot_5(); return {address, kVoid, 0};
    case 0x0042B32A: initialize_global_invoke_slot_6(); return {address, kVoid, 0};
    case 0x0042B34D: initialize_global_invoke_slot_7(); return {address, kVoid, 0};
    case 0x0042B343: initialize_global_invoke_slot_8(); return {address, kVoid, 0};
    case 0x0042B366: initialize_global_invoke_slot_9(); return {address, kVoid, 0};
    case 0x0042B35C: initialize_global_invoke_slot_10(); return {address, kVoid, 0};
    case 0x0042B37F: initialize_global_invoke_slot_11(); return {address, kVoid, 0};
    case 0x0042B375: initialize_global_invoke_slot_12(); return {address, kVoid, 0};
    case 0x0042B398: initialize_global_invoke_slot_13(); return {address, kVoid, 0};
    case 0x0042B38E: initialize_global_invoke_slot_14(); return {address, kVoid, 0};
    case 0x0042B3B1: initialize_global_invoke_slot_15(); return {address, kVoid, 0};
    case 0x0042B3A7: initialize_global_invoke_slot_16(); return {address, kVoid, 0};
    case 0x0042B3CA: initialize_global_invoke_slot_17(); return {address, kVoid, 0};
    case 0x0042B3C0: initialize_global_invoke_slot_18(); return {address, kVoid, 0};
    case 0x0042B3E3: initialize_global_invoke_slot_19(); return {address, kVoid, 0};
    case 0x0042B3D9: initialize_global_invoke_slot_20(); return {address, kVoid, 0};
    case 0x00403262: return {address, kU32,
        state_allows_action(self)};
    case 0x00403420: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_render_state(self)),
        self)};
    case 0x00403600: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_palette_state(self)),
        self)};
    case 0x004077D0: return {address, kU32,
        class_from_state(self)};
    case 0x00407D78:
      store_indexed_triplet_default_store(self, vector.argument0,
                                   vector.argument1, vector.argument2,
                                   vector.argument3);
      return {address, kVoid, 0};
    case 0x00407DC4:
      store_indexed(
          self, nullptr, static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040D4A7:
      store_indexed_triplet_fill_indexed_triplet_ff(self, vector.argument0,
                                   vector.argument1, vector.argument2,
                                   vector.argument3);
      return {address, kVoid, 0};
    case 0x0040D4F3:
      fill_indexed_triplet_ff(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0045D2BD: return {address, kU8,
        find_indexed_byte_session_item_column(self, vector.argument0)};
    case 0x0045D305: return {address, kU8,
        find_indexed_byte_main(self, vector.argument0)};
    case 0x0045D350: return {address, kU32,
        session_item_column(self, vector.argument0)};
    case 0x0045D37A: return {address, kU32,
        session_item_row(self, vector.argument0)};
    case 0x0045D3A2: return {address, kU32,
        session_drawable_column(self, vector.argument0)};
    case 0x0045D3CC: return {address, kU32,
        session_drawable_row(self, vector.argument0)};
    case 0x00474A70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_window_state(self)),
        self)};
    case 0x0042FA20:
      destroy_nested_records(self, nullptr);
      return {address, kVoid, 0};
    case 0x0042FA40:
      initialize_zero_rectangle(self, nullptr);
      return {address, kVoid, 0};
    case 0x00451A07: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_nested_objects(
            self, nullptr)), self)};
    case 0x0047B2B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout(
            self, nullptr)), self)};
    case 0x0044F9EF:
      initialize_nested_global();
      return {address, kVoid, 0};
    case 0x004785E5:
      initialize_layout_global();
      return {address, kVoid, 0};
    case 0x0041004D: {
      std::uintptr_t table = 0;
      std::memcpy(&table, object.data() + 0x1cU, sizeof(table));
      const auto source = reinterpret_cast<std::uintptr_t>(
          argument_buffers[0]);
      std::memcpy(reinterpret_cast<void*>(
                      table + vector.argument0 * sizeof(std::uint32_t)),
                  &source, sizeof(source));
      copy_indexed_table_value(
          self, nullptr, vector.argument0, argument_buffers[1],
          vector.argument2);
      return {address, kVoid, 0};
    }
    case 0x00410077: {
      std::uintptr_t table = 0;
      std::memcpy(&table, object.data() + 0x1cU, sizeof(table));
      const auto destination = reinterpret_cast<std::uintptr_t>(
          argument_buffers[0]);
      std::memcpy(reinterpret_cast<void*>(
                      table + vector.argument0 * sizeof(std::uint32_t)),
                  &destination, sizeof(destination));
      copy_to_indexed_table_value(
          self, nullptr, vector.argument0, argument_buffers[1],
          vector.argument2);
      return {address, kVoid, 0};
    }
    case 0x0044FA1F: {
      std::size_t byte_count = 0;
      auto* const camera = differential_global_object_default_camera(byte_count);
      if (camera == nullptr || byte_count < 0x0C) return {address, kVoid, 0};
      std::memcpy(camera + 4U, &vector.argument2, sizeof(vector.argument2));
      std::memcpy(camera + 8U, &vector.argument3, sizeof(vector.argument3));
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(camera_relative_tile(
              static_cast<std::uint16_t*>(argument_buffers[0]),
              vector.argument1)), argument_buffers[0])};
    }
    case 0x0045602B:
      seed_configured_unit_validation_invoke(vector.argument0);
      return {address, kU32,
              validate_unit_identity_in_first_field(self, nullptr)};
    case 0x004560F0:
      seed_configured_unit_validation_invoke(vector.argument0);
      return {address, kU32,
              validate_unit_identity_in_second_field(self, nullptr)};
    case 0x00453840: {
      grid_test_width = static_cast<std::uint8_t>(vector.argument2);
      grid_test_height = static_cast<std::uint8_t>(vector.argument2 >> 8U);
      set_differential_global_value(0x004b422cU, grid_test_width);
      set_differential_global_value(0x004b422dU, grid_test_height);
      grid_test_object = object.data();
      auto& hooks = grid_cell_dependencies();
      hooks.width = &grid_test_width_value;
      hooks.height = &grid_test_height_value;
      hooks.cell = &grid_test_cell;
      mark_map_cell(static_cast<std::uint8_t>(vector.argument0),
                          static_cast<std::uint8_t>(vector.argument1));
      reset_grid_cell_dependencies();
      grid_test_object = nullptr;
      return {address, kVoid, 0};
    }
    case 0x0042FAB0:
      initialize_rectangle_initialize_title_row(
          self, vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4, vector.argument5,
          vector.argument6);
      return {address, kVoid, 0};
    case 0x0042FA70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_rectangle_initialize_zero_rectangle(
            self, vector.argument0, vector.argument1, vector.argument2,
            vector.argument3, vector.argument4, vector.argument5,
            vector.argument6)), self)};
    case 0x0040B830: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_seven_dwords(self)),
        self)};
    case 0x004096F2: return {address, kU32,
        detach_and_destroy_surface(self, nullptr)};
    case 0x0040AC82: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_stride_blocks(
            self, nullptr, vector.argument0, vector.argument1)), self)};
    case 0x0040FB78:
      reset_nested_u32_cursor(self, nullptr);
      return {address, kVoid, 0};
    case 0x0040FBA9:
      read_sequence_words(
          self, nullptr, static_cast<std::int32_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x00418AE0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_control_window(
            self)), self)};
    case 0x004430B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_identity_object(
            self)), self)};
    case 0x00432AA1: return {address, kU8,
        find_stride_twelve_entry(self, vector.argument0)};
    case 0x0040D9EE: return {address, kU32,
        any_nonzero_byte(self)};
    case 0x0045D7F4:
      clear_list_state(self);
      return {address, kVoid, 0};
    case 0x00473179:
      clear_six_stride_state(self);
      return {address, kVoid, 0};
    case 0x00406D87: return {address, kU32,
        selector_byte_or_word(self, vector.argument0)};
    case 0x0040709A: return {address, kU8,
        doubled_selector_byte(self, vector.argument0,
                                     vector.argument1)};
    case 0x0041DE30: return {address, kU8,
        query_doubled_selector_0(self, vector.argument0)};
    case 0x0041DE70: return {address, kU8,
        query_doubled_selector_1(self, vector.argument0)};
    case 0x0041DEB0: return {address, kU8,
        query_doubled_selector_2(self, vector.argument0)};
    case 0x0041DEF0: return {address, kU8,
        query_doubled_selector_4(self, vector.argument0)};
    case 0x0041DF30: return {address, kU8,
        query_doubled_selector_3(self, vector.argument0)};
    case 0x00407757: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_nondigits(self)), self)};
    case 0x00430A07:
      masked_byte_copy(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<const std::uint8_t*>(argument_buffers[1]),
          vector.argument2, vector.argument3, vector.argument4);
      return {address, kVoid, 0};
    case 0x004742C0: return {address, kU32,
        clamped_progress(self, vector.argument0)};
    case 0x00409C47: return {address, kU32,
        nested_allocation_size(self)};
    case 0x0045C614: return {address, kU8,
        grid_byte_main_slot_1(self, vector.argument0, vector.argument1)};
    case 0x0042F090:
      append_decimal(static_cast<char*>(argument_buffers[0]),
                            vector.argument1);
      return {address, kVoid, 0};
    case 0x0042E42B:
      transform_palette_bytes(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          vector.argument1, vector.argument2, vector.argument3);
      return {address, kVoid, 0};
    case 0x00410506: return {address, kU32,
        import_short_fields(
            self, static_cast<const std::int16_t*>(argument_buffers[0]))};
    case 0x00410470: return {address, kU32,
        export_short_fields(
            self, static_cast<std::uint16_t*>(argument_buffers[0]))};
    case 0x0041ED5C:
      reverse_rows_default_reverse_vertical(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0040D623: return {address, kU8,
        find_triplet(self, vector.argument0, vector.argument1,
                            vector.argument2)};
    case 0x0041F8E0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_surface_state(self)),
        self)};
    case 0x0040EAB7: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_initialize_fixed_text_layout(self)),
        self)};
    case 0x0040EC84:
      set_text_surface_color(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040ECBC:
      set_text_surface_tail_color(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040ED36:
      set_text_surface_state(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x004093EF: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_record_prefix(
            self, static_cast<const std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0045C57A: return {address, kU8,
        grid_byte_main_slot_2(self, vector.argument0, vector.argument1)};
    case 0x004731EC: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            clear_six_stride_and_return(self)), self)};
    case 0x0044F940: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_and_return(self)), self)};
    case 0x004032B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            clear_first_u32_and_return(self)), self)};
    case 0x00418AC0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_four_and_return(self)), self)};
    case 0x00418AA0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_object(self)),
        self)};
    case 0x00425A90: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_2cb_and_return(self)), self)};
    case 0x00406580: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_425_and_return(self)), self)};
    case 0x0042B4B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            set_word_ffff_and_clear_byte(self)), self)};
    case 0x0044F860: return {address, kU32,
        query_word_bit_default_query_secondary_identity(self, vector.argument0)};
    case 0x0044F7D0: return {address, kU32,
        query_word_bit_default_query_unit_identity(self, vector.argument0)};
    case 0x004036A0:
      exchange_u32(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00472B60:
      dispatch_vtable_38(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00462987:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_window_message(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EA3D:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_main_slot_1(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EB1A:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_main_slot_2(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EE94:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_main_slot_3(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046CFC3:
      forward_fallback_return = vector.argument5;
      return {address, kU32, static_cast<std::uint32_t>(
          compare_via_context(
              vector.argument0, vector.argument1,
              static_cast<const std::uint32_t*>(argument_buffers[2])))};
    case 0x004031E8:
      return {address, kU32,
              selection_state_allowed(self, vector.argument0)};
    case 0x00403380:
      repeat_callback(
          vector.argument0, vector.argument1,
          static_cast<std::int32_t>(vector.argument2), &callback_main_slot_2);
      return {address, kVoid, 0};
    case 0x00481720: {
      static constexpr std::array<StartupCallback481720, 4> callbacks = {
          &callback_invoke_slot_2, &callback_invoke_slot_2,
          &callback_invoke_slot_2, &callback_invoke_slot_2};
      std::memcpy(argument_buffers[0], callbacks.data(), sizeof(callbacks));
      const std::array<std::size_t, 3> range_ends = {16, 8, 0};
      const auto range_end = vector.argument2 < range_ends.size()
                                 ? range_ends[vector.argument2]
                                 : 0;
      callback_count_main_slot_3 = 0;
      invoke_startup_callback_range(
          reinterpret_cast<const StartupCallback481720*>(
              argument_buffers[0]),
          reinterpret_cast<const StartupCallback481720*>(
              static_cast<std::uint8_t*>(argument_buffers[0]) + range_end));
      std::memset(argument_buffers[0], 0, 16);
      return {address, kVoid, 0};
    }
    case 0x00481600: {
      StartupCallbackTable481600 state;
      if (vector.argument0 == 0) state.optional = &callback_main_slot_3;
      for (const std::size_t offset : {0U, 2U, 5U, 10U}) {
        state.initializers_invoke_startup_initializers_slot_1[offset] = &callback_main_slot_3;
      }
      state.initializers_invoke_startup_initializers_slot_2[0] = &callback_main_slot_3;
      state.initializers_invoke_startup_initializers_slot_2[2] = &callback_main_slot_3;
      callback_count_main_slot_4 = 0;
      invoke_startup_initializers(state);
      return {address, kVoid, 0};
    }
    case 0x00481750: {
      static constexpr std::array<std::array<std::uint8_t, 16>, 5> strings = {{
          {0x41, 0x62, 0x43, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {0x61, 0x62, 0x63, 0, 0x61, 0x62, 0x64, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {0x61, 0x62, 0x64, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {0x5B, 0x5C, 0x7E, 0, 0x5B, 0x5C, 0x7E, 0, 0, 0, 0, 0, 0, 0, 0, 0},
          {0x41, 0x62, 0x43, 0, 0x61, 0x62, 0x63, 0, 0, 0, 0, 0, 0, 0, 0, 0},
      }};
      const auto& bytes = strings[vector.argument2 < strings.size()
                                      ? vector.argument2
                                      : 0];
      std::memcpy(argument_buffers[0], bytes.data(), bytes.size());
      const auto fold = vector.argument2 >= 4 ? &fold_ascii_main : nullptr;
      return {address, kU32, static_cast<std::uint32_t>(
          compare_case_insensitive(
              static_cast<const std::uint8_t*>(argument_buffers[0]),
              static_cast<const std::uint8_t*>(argument_buffers[0]) + 4,
              fold))};
    }
    case 0x0040E2C0:
      dispatch_vtable_04_args3(
          self, vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x00442613:
      initialize_unit_record(
          self, static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0046DBFC:
      dispatch_vtable_10(self);
      return {address, kVoid, 0};
    case 0x00480580:
      return {address, kU32, optional_callback()};
    case 0x0040BEB8: {
      const auto entry = small_record_entry(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0047980D: return {address, kU32,
        rebuild_action_identity_table(vector.argument0)};
    default:
      std::cerr << "unsupported address 0x" << std::hex << std::setw(8)
                << std::setfill('0') << address << std::dec << std::endl;
      throw 1;
  }
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2 && argc != 3 && argc != 5) return 2;
  const auto vectors = load_vectors(argv[1]);
  const std::string filter = argc == 3 ? argv[2] : std::string();
  std::uint32_t address_filter = 0;
  bool has_address_filter = false;
  if (argc == 5) {
    if (std::string(argv[3]) != "--address") return 2;
    address_filter = static_cast<std::uint32_t>(
        std::strtoul(argv[4], nullptr, 0));
    has_address_filter = true;
  }
  bool draw_palette_group_initialized = false;
  for (const Vector& vector : vectors) {
    if (!filter.empty() && vector.case_name != filter) continue;
    if (has_address_filter && vector.address != address_filter) continue;
    if (!filter.empty()) std::cerr << vector.case_name << std::endl;
    if (!draw_palette_group_initialized &&
        vector.case_name.rfind("palette-", 0) == 0) {
      caocao::native::reset_differential_draw_palette_state();
      draw_palette_group_initialized = true;
    }
    alignas(4) std::array<std::uint8_t, kObjectSize> object{};
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>((index * 7 + 3) & 0xff);
    }
    if (vector.address == 0x004096F2U) {
      std::memset(object.data(), 0, object.size());
    }
    if (vector.object_edit_enabled != 0) {
      std::memcpy(object.data() + vector.object_edit_offset,
                  &vector.object_edit_value, sizeof(vector.object_edit_value));
    }
    if (vector.object_edit2_enabled != 0) {
      std::memcpy(object.data() + vector.object_edit2_offset,
                  &vector.object_edit2_value, sizeof(vector.object_edit2_value));
    }
    if (vector.address == 0x0040FBA9U) {
      std::memset(object.data() + 0x04U, 0, sizeof(std::uint32_t));
      std::memset(object.data() + 0x30U, 0, sizeof(std::uint32_t));
    }
    if (vector.global_edit_address != 0) {
      caocao::native::set_differential_global_value(
          vector.global_edit_address, vector.global_edit_value);
    }
    std::vector<std::uint8_t> object_pointer_buffer(
        vector.object_pointer_size);
    std::array<std::uint8_t, sizeof(std::uintptr_t)> injected_pointer{};
    bool has_injected_pointer = false;
    for (std::size_t index = 0; index < object_pointer_buffer.size(); ++index) {
      object_pointer_buffer[index] =
          static_cast<std::uint8_t>((index * 11 + 5) & 0xff);
    }
    if (vector.address == 0x004150E7U ||
        vector.address == 0x00414EC4U ||
        vector.address == 0x00414F03U ||
        vector.address == 0x00415B0FU ||
        vector.address == 0x00415C67U ||
        vector.address == 0x0040FBA9U) {
      apply_object_bytes(vector.object_bytes, object_pointer_buffer.data());
    }
    if (vector.address == 0x004174A2U) {
      apply_object_bytes(vector.object_bytes, object_pointer_buffer.data());
    }
    if (vector.object_pointer_edit_enabled != 0) {
      std::memcpy(object_pointer_buffer.data() +
                      vector.object_pointer_edit_offset,
                  &vector.object_pointer_edit_value,
                  sizeof(vector.object_pointer_edit_value));
    }
    if (!object_pointer_buffer.empty()) {
      const auto pointer = reinterpret_cast<std::uintptr_t>(
          object_pointer_buffer.data());
      std::memcpy(injected_pointer.data(), &pointer, sizeof(pointer));
      std::memcpy(object.data() + vector.object_pointer_offset,
                  injected_pointer.data(), injected_pointer.size());
      has_injected_pointer = true;
    }
    std::array<std::vector<std::uint8_t>, 7> argument_buffers;
    std::array<void*, 7> argument_pointers{};
    for (std::size_t argument = 0; argument < 7; ++argument) {
      argument_buffers[argument].resize(vector.argument_buffer_sizes[argument]);
      for (std::size_t index = 0;
           index < argument_buffers[argument].size(); ++index) {
        argument_buffers[argument][index] =
            static_cast<std::uint8_t>((index * 11 + 5) & 0xff);
      }
      if (!argument_buffers[argument].empty()) {
        if (vector.argument_edit_enabled[argument] != 0) {
          std::memcpy(argument_buffers[argument].data() +
                          vector.argument_edit_offset[argument],
                      &vector.argument_edit_value[argument],
                      sizeof(vector.argument_edit_value[argument]));
        }
        argument_pointers[argument] = argument_buffers[argument].data();
      }
    }
    if (vector.argument1_zero_offset != 0 &&
        vector.argument1_zero_offset <= argument_buffers[1].size()) {
      argument_buffers[1][vector.argument1_zero_offset - 1] = 0;
    }
    apply_argument_buffer_edits(vector.argument_buffer_edits,
                                argument_buffers);
    const bool has_indirect_argument0 = vector.argument0_indirect_target != 0;
    if (has_indirect_argument0) {
      if (argument_buffers[0].size() < sizeof(std::uintptr_t) ||
          vector.argument0_indirect_target >
              argument_buffers[1].size()) {
        return 3;
      }
      const auto target = reinterpret_cast<std::uintptr_t>(
          argument_buffers[1].data() +
          (vector.argument0_indirect_target - 1));
      std::memcpy(argument_buffers[0].data(), &target, sizeof(target));
    }
    if (vector.argument1_indirect_argument0_offset != 0) {
      if (vector.argument1_indirect_argument0_offset >
          argument_buffers[0].size()) {
        return 3;
      }
      argument_pointers[1] = argument_buffers[0].data() +
          (vector.argument1_indirect_argument0_offset - 1);
    }
    if (vector.address == 0x00426F52U || vector.address == 0x00426BD5U ||
        vector.address == 0x00426C32U || vector.address == 0x00413652U ||
        vector.address == 0x00427040U || vector.address == 0x00426FF1U ||
        vector.address == 0x00427E77U || vector.address == 0x00427C37U) {
      caocao::native::seed_differential_game_status_state(
          vector.address,
          vector.address == 0x00426F52U ? vector.argument1
                                        : (vector.address == 0x00427040U
                                               ? vector.argument0
                                               : ((vector.address == 0x00426FF1U ||
                                                   vector.address == 0x00427E77U ||
                                                   vector.address == 0x00427C37U)
                                                      ? vector.argument1
                                                      : 0)));
    }
    DifferentialListNode list_first{};
    DifferentialListNode list_second{};
    if (vector.address == 0x00462650U) {
      if (vector.argument2 == 1U) {
        std::memset(object.data(), 0, 8);
      } else {
        list_second.key = 0x2222U;
        list_second.value = 0x5555aaaaU;
        list_first.next = reinterpret_cast<std::uintptr_t>(&list_second);
        list_first.key = 0x1111U;
        list_first.value = 0xaaaa5555U;
        const auto head = reinterpret_cast<std::uintptr_t>(&list_first);
        std::memcpy(object.data(), &head, sizeof(head));
      }
    }
    alignas(4) std::array<std::uint8_t, 0x40> fake_vtable{};
    alignas(4) std::array<std::uint8_t, 0x40> fake_nested_vtable{};
    caocao::native::seed_differential_wrapper_global_state(vector.address);
    if (is_action_command_handler_vector_41(vector.address)) {
      auto* const storage = caocao::native::global_state();
      for (std::size_t index = 0; index < 0x30U; ++index) {
        storage[index] = static_cast<std::uint8_t>(index * 13U + 0x41U);
      }
    }
    if (vector.address == 0x00472B60U) {
      const auto method = reinterpret_cast<std::uintptr_t>(&store_argument_38);
      std::memcpy(fake_vtable.data() + 0x38, &method, sizeof(method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
    }
    if (vector.address == 0x0040E2C0U) {
      const auto method = reinterpret_cast<std::uintptr_t>(
          &record_vtable_04_args3);
      std::memcpy(fake_vtable.data() + 0x04, &method, sizeof(method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
    }
    if (vector.address == 0x0046DBFCU) {
      const auto method = reinterpret_cast<std::uintptr_t>(&record_vtable_10);
      std::memcpy(fake_vtable.data() + 0x10, &method, sizeof(method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
    }
    if (vector.address == 0x00462987U) {
      std::memset(object.data() + 0x60, 0, 0x18);
      const auto special_method = reinterpret_cast<std::uintptr_t>(
          &record_forward_special_probe);
      const auto fallback_method = reinterpret_cast<std::uintptr_t>(
          &record_forward_fallback_probe);
      std::memcpy(fake_vtable.data() + 0x08, &special_method,
                  sizeof(special_method));
      std::memcpy(fake_vtable.data() + 0x04, &fallback_method,
                  sizeof(fallback_method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
    }
    if (vector.address == 0x0046EA3DU ||
        vector.address == 0x0046EB1AU ||
        vector.address == 0x0046EE94U) {
      std::memset(object.data() + 0x60, 0, 0x40);
      const auto fallback_method = reinterpret_cast<std::uintptr_t>(
          &record_forward_fallback_probe);
      std::memcpy(fake_vtable.data() + 0x04, &fallback_method,
                  sizeof(fallback_method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
      const auto self = reinterpret_cast<std::uintptr_t>(object.data());
      std::memcpy(object.data() + 4U, &self, sizeof(self));
      const auto nested_method = reinterpret_cast<std::uintptr_t>(
          &record_forward_nested_probe);
      std::memcpy(fake_nested_vtable.data() + 0x24, &nested_method,
                  sizeof(nested_method));
      const auto nested_table = reinterpret_cast<std::uintptr_t>(
          fake_nested_vtable.data());
      const auto nested_offset = vector.address == 0x0046EE94U ? 0x0cU : 0x24U;
      std::memcpy(object.data() + nested_offset, &nested_table,
                  sizeof(nested_table));
    }
    if (vector.address == 0x0046CFC3U) {
      if (vector.argument_buffer_sizes[2] < 12U) return 3;
      std::memset(object.data() + 0x60, 0, 0x18);
      const auto method = reinterpret_cast<std::uintptr_t>(
          &record_forward_fallback_probe);
      std::memcpy(fake_vtable.data() + 0x1c, &method, sizeof(method));
      const auto table = reinterpret_cast<std::uintptr_t>(fake_vtable.data());
      std::memcpy(object.data(), &table, sizeof(table));
      auto* const context =
          reinterpret_cast<std::uint32_t*>(argument_buffers[2].data());
      const auto self = static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(object.data()));
      std::memcpy(context, &self, sizeof(self));
      std::memcpy(context + 1, &vector.argument3, sizeof(vector.argument3));
      std::memcpy(context + 2, &vector.argument4, sizeof(vector.argument4));
    }
    if (vector.address == 0x004031E8U) {
      object[0] = 4;
      const auto object_address = static_cast<std::uintptr_t>(
          reinterpret_cast<std::uintptr_t>(object.data()));
      for (std::uint32_t index = 0; index < 4; ++index) {
        const auto entry_address = object_address + 0x240U + index * 0x20U;
        std::memcpy(object.data() + 0x14U + index * 4U, &entry_address,
                    sizeof(entry_address));
      }
      object[0x250] = vector.argument1 == 1U ? 3 :
                      vector.argument1 == 2U ? 1 : 2;
      object[0x270] = 3;
      object[0x290] = 2;
      object[0x2b0] = 1;
    }
    if (vector.address == 0x00480580U) {
      callback_count_main_slot_1 = 0;
      caocao::native::set_callback(&callback_main_slot_1);
    }
    if (vector.address == 0x00403380U) callback_count_main_slot_2 = 0;
    if (vector.address == 0x00416DFAU) {
      caocao::native::set_differential_global_value(
          0x004ac63cU, vector.argument0);
    }
    if (vector.address == 0x00477ADCU) {
      seed_record_identity_search_main(vector.argument0);
    }
    if (vector.address == 0x00407907U) {
      seed_condition_action_main(vector.argument1);
    }
    if (vector.address == 0x0043E480U ||
        vector.address == 0x0043E48FU ||
        vector.address == 0x0043E4BEU) {
      caocao::native::seed_differential_unit_records(
          static_cast<std::uint8_t>(vector.argument0));
    }
    if (vector.address == 0x0043E480U) {
      caocao::native::fixed_exit_registration_entry() =
          &capture_exit_registration;
      exit_registration_value = 0;
    }
    if (vector.address == 0x0047980DU) {
      caocao::native::seed_differential_unit_records(0U);
      if (vector.argument1 != 0U) {
        const std::uint32_t identities[] = {
            vector.argument2, 0x100U, 0x50U, 0x400U, 0x200U};
        const std::uint8_t below_status[] = {
            0x10U, 0x10U, 0x10U, 0x10U, 0x10U};
        const std::uint8_t above_status[] = {
            0x30U, 0x23U, 0x30U, 0x30U, 0x30U};
        const std::uint8_t mixed_status[] = {
            0x10U, 0x23U, 0x10U, 0x30U, 0x22U};
        const std::uint8_t mixed_configurations[] = {
            2U, 2U, 1U, 2U, 2U};
        for (std::uint32_t index = 0; index < 5U; ++index) {
          auto* const record =
              caocao::native::differential_unit_record(index);
          std::memcpy(record, &identities[index],
                      sizeof(identities[index]));
          record[0x04] = vector.argument1 == 1U
              ? below_status[index]
              : (vector.argument1 == 2U ? above_status[index]
                                        : mixed_status[index]);
          record[0x0c] = vector.argument1 == 3U
              ? mixed_configurations[index] : 2U;
        }
      }
    }
    Row row = invoke(vector, object, argument_pointers);
    if ((vector.address == 0x0041004DU ||
         vector.address == 0x00410077U) &&
        object_pointer_buffer.size() >= sizeof(std::uint32_t)) {
      std::memset(object_pointer_buffer.data(), 0,
                  object_pointer_buffer.size());
    }
    if (vector.address == 0x00462650U) {
      std::memset(object.data(), 0, 8);
    }
    if (vector.address == 0x00472B60U) {
      std::memset(object.data(), 0, sizeof(std::uint32_t));
    }
    if (vector.address == 0x0040E2C0U ||
        vector.address == 0x0046DBFCU ||
        vector.address == 0x00462987U) {
      std::memset(object.data(), 0, sizeof(std::uint32_t));
    }
    if (vector.address == 0x0046EA3DU ||
        vector.address == 0x0046EB1AU ||
        vector.address == 0x0046EE94U) {
      std::memset(object.data(), 0, 2U * sizeof(std::uint32_t));
      std::memset(object.data() + 0x84U, 0, sizeof(std::uint32_t));
      const auto nested_offset = vector.address == 0x0046EE94U ? 0x0cU : 0x24U;
      std::memset(object.data() + nested_offset, 0,
                  sizeof(std::uint32_t));
    }
    if (vector.address == 0x0046CFC3U) {
      std::memset(object.data(), 0, sizeof(std::uint32_t));
      std::memset(argument_buffers[2].data(), 0, sizeof(std::uint32_t));
    }
    if (vector.address == 0x004031E8U) {
      std::memset(object.data() + 0x14U, 0, 4U * sizeof(std::uintptr_t));
    }
    std::uint32_t indirect_argument0_offset_after_call = 0xffffffffU;
    if (has_indirect_argument0) {
      std::uintptr_t pointer_after_call = 0;
      std::memcpy(&pointer_after_call, argument_buffers[0].data(),
                  sizeof(pointer_after_call));
      const auto buffer_begin = reinterpret_cast<std::uintptr_t>(
          argument_buffers[1].data());
      if (pointer_after_call >= buffer_begin &&
          pointer_after_call - buffer_begin < argument_buffers[1].size()) {
        indirect_argument0_offset_after_call =
            static_cast<std::uint32_t>(pointer_after_call - buffer_begin);
      }
      for (std::size_t index = 0; index < sizeof(std::uintptr_t); ++index) {
        argument_buffers[0][index] =
            static_cast<std::uint8_t>((index * 11 + 5) & 0xff);
      }
    }
    bool pointer_preserved = true;
    std::uint32_t pointer_offset_after_call = 0xffffffffU;
    std::uint32_t secondary_pointer_offset_after_call = 0xffffffffU;
    if (has_injected_pointer) {
      std::uintptr_t pointer_after_call = 0;
      std::memcpy(&pointer_after_call,
                  object.data() + vector.object_pointer_offset,
                  sizeof(pointer_after_call));
      std::uintptr_t injected_pointer_value = 0;
      std::memcpy(&injected_pointer_value, injected_pointer.data(),
                  sizeof(injected_pointer_value));
      if (pointer_after_call >= injected_pointer_value &&
          pointer_after_call - injected_pointer_value <
              object_pointer_buffer.size()) {
        pointer_offset_after_call = static_cast<std::uint32_t>(
            pointer_after_call - injected_pointer_value);
      }
      pointer_preserved =
          std::memcmp(object.data() + vector.object_pointer_offset,
                      injected_pointer.data(), injected_pointer.size()) == 0;
      for (std::size_t index = 0; index < injected_pointer.size(); ++index) {
        object[vector.object_pointer_offset + index] =
            static_cast<std::uint8_t>(((vector.object_pointer_offset + index) *
                                       7U + 3U) &
                                      0xffU);
      }
      if (vector.address == 0x0040FB78U ||
          vector.address == 0x0040FBA9U) {
        std::uintptr_t secondary_pointer = 0;
        std::memcpy(&secondary_pointer, object.data() + 0x0cU,
                    sizeof(secondary_pointer));
        if (secondary_pointer >= injected_pointer_value &&
            secondary_pointer - injected_pointer_value <
                object_pointer_buffer.size()) {
          secondary_pointer_offset_after_call = static_cast<std::uint32_t>(
              secondary_pointer - injected_pointer_value);
        }
        for (std::size_t index = 0; index < sizeof(std::uintptr_t); ++index) {
          object[0x0cU + index] =
              static_cast<std::uint8_t>(((0x0cU + index) * 7U + 3U) & 0xffU);
        }
      }
    }
    std::cout << std::hex << std::setfill('0') << std::setw(8) << row.address;
    std::cout << '\t' << std::dec << row.kind << '\t' << std::hex
              << std::setw(8) << vector.argument0 << '\t'
              << std::setw(8) << vector.argument1 << '\t'
              << std::setw(8) << vector.argument2 << '\t'
              << std::setw(row.kind == kU64 ? 16 : 8) << row.value << '\t';
    for (const std::uint8_t byte : object) {
      std::cout << std::setw(2) << static_cast<unsigned>(byte);
    }
    const auto globals = caocao::native::global_state_snapshot();
    for (const std::uint32_t value : {
             globals.value_global_state_snapshot_slot_1, globals.value_global_state_snapshot_slot_2,
             globals.value_global_state_snapshot_slot_3, globals.value_global_state_snapshot_slot_4,
             globals.value_global_state_snapshot_slot_5, globals.value_global_state_snapshot_slot_6,
             globals.value_global_state_snapshot_slot_7}) {
      std::cout << std::setw(8) << value;
    }
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_main_slot_1);
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_8;
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_global_state_snapshot_slot_9);
    std::cout << std::setw(8) << globals.value_system_global_predicate;
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_10;
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_11;
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_12;
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_13;
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_global_state_snapshot_slot_14);
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_global_state_snapshot_slot_15);
    for (const std::uint8_t value : {
             globals.value_global_state_snapshot_slot_16, globals.value_global_state_snapshot_slot_17,
             globals.value_global_state_snapshot_slot_19, globals.value_global_state_snapshot_slot_20,
             globals.value_global_state_snapshot_slot_21, globals.value_global_state_snapshot_slot_22,
             globals.value_global_state_snapshot_slot_23, globals.value_global_state_snapshot_slot_24,
             globals.value_global_state_snapshot_slot_25, globals.value_global_state_snapshot_slot_26}) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_27;
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_default_map_width);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_default_map_height);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_global_state_snapshot_slot_28);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_global_state_snapshot_slot_29);
    std::cout << std::setw(8) << globals.value_global_state_snapshot_slot_30;
    std::cout << std::setw(8) << globals.value_main_slot_2;
    for (const std::uint8_t value :
         globals.fixed_six_stride_state) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    for (const std::uint8_t value :
         globals.fixed_text_layout_state) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    if (vector.address == 0x00416DFAU) {
      std::cout << std::setw(8)
                << caocao::native::flag_word();
    }
    if (vector.address == 0x00427B5CU) {
      for (const std::int16_t value :
           caocao::native::triangle_table_snapshot()) {
        std::cout << std::setw(4)
                  << static_cast<std::uint16_t>(value);
      }
    }
    if (vector.address == 0x0042B401U ||
        vector.address == 0x0042B440U ||
        vector.address == 0x0042B422U ||
        vector.address == 0x0042B461U ||
        vector.address == 0x0047435FU ||
        vector.address == 0x0045F89EU ||
        vector.address == 0x0041957FU ||
        vector.address == 0x0041EF4FU ||
        vector.address == 0x0041F838U ||
        vector.address == 0x0041EF8EU ||
        vector.address == 0x00425B7FU ||
        vector.address == 0x00449CD2U) {
      const auto wrapper =
          caocao::native::wrapper_global_state_snapshot();
      for (const std::uint8_t value : wrapper.state_wrapper_global_snapshot_slot_1) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.state_wrapper_global_snapshot_slot_2) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.window_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.field_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.zero_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.string_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.surface_state_main) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.surface_state_wrapper_global_snapshot) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.state_seed_differential_wrapper_global_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
    }
    if (vector.address == 0x0043E480U ||
        vector.address == 0x0043E48FU ||
        vector.address == 0x0043E4BEU) {
      std::size_t unit_record_bytes = 0;
      const auto* const unit_records =
          caocao::native::differential_unit_records(
              unit_record_bytes);
      for (std::size_t index = 0; index < unit_record_bytes; ++index) {
        std::cout << std::setw(2)
                  << static_cast<unsigned>(unit_records[index]);
      }
    }
    if (vector.address == 0x0043E480U) {
      std::cout << std::setw(8) << exit_registration_value;
    }
    if (vector.address == 0x00480580U) {
      std::cout << std::setw(8) << callback_count_main_slot_1;
    }
    if (vector.address == 0x00403380U) {
      std::cout << std::setw(8) << callback_count_main_slot_2;
    }
    if (vector.address == 0x00481720U) {
      std::cout << std::setw(8) << callback_count_main_slot_3;
    }
    if (vector.address == 0x00481600U) {
      std::cout << std::setw(8) << callback_count_main_slot_4;
    }
    const auto queue = caocao::native::input_queue_state_snapshot();
    std::cout << std::setw(8) << queue.count;
    std::cout << std::setw(8) << queue.write_index;
    std::cout << std::setw(8) << queue.read_index;
    for (const std::uint16_t value : queue.values) {
      std::cout << std::setw(4) << value;
    }
    if (has_indirect_argument0) {
      std::cout << std::setw(8) << indirect_argument0_offset_after_call;
    }
    if (has_injected_pointer) {
      std::cout << std::setw(2) << static_cast<unsigned>(pointer_preserved);
      std::cout << std::setw(8) << pointer_offset_after_call;
      if (vector.address == 0x0040FB78U ||
          vector.address == 0x0040FBA9U) {
        std::cout << std::setw(8) << secondary_pointer_offset_after_call;
      }
    }
    for (const std::uint8_t byte : object_pointer_buffer) {
      std::cout << std::setw(2) << static_cast<unsigned>(byte);
    }
    for (const auto& buffer : argument_buffers) {
      for (const std::uint8_t byte : buffer) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
    }
    const auto renderer = caocao::native::renderer_global_state_snapshot();
    std::cout << std::setw(8) << renderer.current_surface_index;
    std::cout << std::setw(8) << renderer.surface_width_renderer_global_snapshot;
    std::cout << std::setw(8) << renderer.surface_height_renderer_global_snapshot;
    std::cout << std::setw(8) << renderer.surface_mode;
    std::cout << std::setw(8) << renderer.surface_mask;
    std::cout << std::setw(8) << renderer.primary_surface_state;
    std::cout << std::setw(8) << renderer.secondary_surface_state;
    std::cout << std::setw(8) << renderer.primary_color;
    std::cout << std::setw(8) << renderer.primary_tail_color;
    std::cout << std::setw(8) << renderer.secondary_color;
    std::cout << std::setw(8) << renderer.secondary_tail_color;
    std::cout << std::setw(8) << renderer.clip_left;
    std::cout << std::setw(8) << renderer.clip_top;
    std::cout << std::setw(8) << renderer.clip_right;
    std::cout << std::setw(8) << renderer.clip_bottom;
    std::cout << std::setw(8) << renderer.vertical_orientation;
    std::cout << std::setw(8) << renderer.draw_base;
    if (vector.address == 0x0047D38DU) {
      for (const std::uint8_t byte : renderer.draw_palette_block) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      std::cout << std::setw(8) << renderer.draw_palette_count;
    }
    if (vector.address == 0x0047D723U) {
      for (const std::uint8_t byte : renderer.palette_bitmask) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
    }
    if (vector.address == 0x00483790U ||
        vector.address == 0x004837D0U ||
        vector.address == 0x004834D0U ||
        vector.address == 0x004839B0U) {
      for (const std::uint8_t byte :
           renderer.text_conversion_block) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      for (const std::uint8_t byte :
           renderer.text_case_mapping) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      for (const std::uint32_t value : {
               renderer.text_codepage,
               renderer.text_wide_encoding,
               renderer.text_default_char,
               renderer.text_lead_byte_1,
               renderer.text_lead_byte_2,
               renderer.text_lead_byte_3,
               renderer.text_mapping_api_mode,
               renderer.text_string_type_api_mode}) {
        std::cout << std::setw(8) << value;
      }
    }
    if (vector.address == 0x00426EFEU) {
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint8_t value : lookup.state_slots) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
    }
    if (vector.address == 0x00479694U ||
        vector.address == 0x0047980DU) {
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint32_t value : lookup.dword_table) {
        std::cout << std::setw(8) << value;
      }
    }
    if (vector.address == 0x00482F90U) {
      for (const std::uint8_t value :
           renderer.text_conversion_block) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint16_t value : lookup.font_mask_words) {
        std::cout << std::setw(4) << value;
      }
    }
    if (vector.address == 0x00482F20U || vector.address == 0x00484DE0U) {
      const auto lookup = caocao::native::registered_lookup_snapshot();
      std::cout << std::setw(8) << lookup.count;
      for (const auto& record : lookup.records) {
        std::cout << std::setw(8) << record.primary
                  << std::setw(8) << record.secondary
                  << std::setw(8) << record.payload;
      }
    }
    if (vector.address == 0x00426F52U || vector.address == 0x00426BD5U ||
        vector.address == 0x00426C32U || vector.address == 0x00413652U ||
        vector.address == 0x00427040U || vector.address == 0x00426FF1U ||
        vector.address == 0x00427E77U || vector.address == 0x00427C37U) {
      const auto status = caocao::native::game_status_snapshot();
      for (const std::uint8_t value : status.state_bytes) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : status.age_bytes) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : status.objects_game_status_snapshot) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      std::cout << std::setw(4) << status.selected_word;
      if (vector.address == 0x00427E77U ||
          vector.address == 0x00427C37U) {
        for (std::size_t index = 0; index < globals.value_main_slot_1; ++index) {
          std::cout << std::setw(8)
                    << status.selected_object_offsets[index];
        }
      }
    }
    if (vector.address == 0x00462765U || vector.address == 0x0040E290U ||
        vector.address == 0x00472820U || vector.address == 0x00463BADU ||
        vector.address == 0x00463322U ||
        vector.address == 0x0040E250U || vector.address == 0x0040E210U ||
        vector.address == 0x0040E410U || vector.address == 0x0040E3E0U ||
        vector.address == 0x0040DF70U || vector.address == 0x0043E410U ||
        vector.address == 0x00472940U || vector.address == 0x00472B40U ||
        vector.address == 0x00472ED0U || vector.address == 0x00473030U ||
        vector.address == 0x00473060U || vector.address == 0x00475600U ||
        vector.address == 0x00475810U ||
        vector.address == 0x00475750U || vector.address == 0x00475770U ||
        vector.address == 0x0040E0B0U ||
        vector.address == 0x0041C3F0U || vector.address == 0x00472D40U ||
        vector.address == 0x00472D80U || vector.address == 0x00472E90U ||
        vector.address == 0x0047B3C0U) {
      std::cout << std::setw(8)
                << caocao::native::global_object_count();
    }
    if (vector.address == 0x004785E5U) {
      std::size_t byte_count = 0;
      const auto* const object_bytes =
          caocao::native::differential_global_object_default_refresh_fixed_object(byte_count);
      for (std::size_t index = 0; index < byte_count; ++index) {
        std::cout << std::setw(2)
                  << static_cast<unsigned>(object_bytes[index]);
      }
      std::cout << std::setw(8)
                << caocao::native::global_object_count();
    }
    if (vector.address == 0x0043C738U) {
      std::cout << action_availability_events_capture_action_availability_marker;
    }
    if (vector.address == 0x0043C7D6U) {
      std::cout << action_availability_events_capture_action_availability_special;
    }
    if (vector.address == 0x0043C975U) {
      std::cout << action_availability_events_capture_action_availability_value;
    }
    if (vector.address == 0x0045AA5C) {
      std::cout << action_command_events_capture_action_command_prepare;
    }
    if (vector.address == 0x0045ADE5) {
      std::cout << action_area_events_capture_action_area_occupant;
    }
    if (vector.address == 0x004150E7) {
      std::cout << action_dispatch_events_capture_action_dispatch_validation;
    }
    if (is_action_command_handler_vector_41(vector.address)) {
      for (const std::uint8_t value :
           caocao::native::wrapper_global_state_snapshot().state_seed_differential_wrapper_global_state) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (std::size_t index = 0; index < 0x30U; ++index) {
        std::cout << std::setw(2) << static_cast<unsigned>(
            caocao::native::global_state()[index]);
      }
      std::cout << action_handler_events_41;
    }
    std::cout << '\n';
  }
  return 0;
}
