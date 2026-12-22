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
std::uint32_t differential_action_score_4072bd = 0;
std::string action_value_events_43c548;
std::uint32_t action_value_attack_stat_43c548 = 0;
std::uint32_t action_value_score_500_43c548 = 0;
std::uint32_t action_value_score_250_43c548 = 0;
std::uint32_t action_value_condition_43c548 = 0;
std::uint32_t action_value_random_200_43c548 = 0;
std::uint32_t action_value_random_6_43c548 = 0;
std::string action_availability_events_43c738;
std::uint32_t action_availability_marker_43c738 = 0;
std::uint32_t action_availability_selector_calls_43c738 = 0;
std::uint8_t action_availability_selector_first_43c738 = 0;
std::uint8_t action_availability_selector_second_43c738 = 0;
std::string action_availability_events_43c7d6;
std::uint32_t action_availability_special_43c7d6 = 0;
std::uint8_t action_availability_value_43c7d6 = 0;
std::uint8_t action_availability_random_mask_43c7d6 = 0;
std::uint32_t action_availability_random_calls_43c7d6 = 0;
std::string action_availability_events_43c975;
std::uint8_t action_availability_low_43c975 = 0;
std::uint8_t action_availability_high_43c975 = 0;
std::uint8_t action_availability_random_mask_43c975 = 0;
std::uint32_t action_availability_random_calls_43c975 = 0;
std::string action_command_events_45aa5c;
std::string action_area_events_45ade5;
std::uint32_t action_area_scenario_45ade5 = 0;
std::string action_dispatch_events_4150e7;
std::uint32_t action_dispatch_validation_4150e7 = 0;
std::uint32_t action_dispatch_configuration_4150e7 = 0;
std::uint32_t action_dispatch_identity_4150e7 = 0;
std::string action_handler_events_41;
std::uint32_t action_handler_delay_415b0f = 0;
std::uint32_t action_handler_reset_count_415c67 = 0;

bool is_action_command_handler_vector_41(std::uint32_t address) noexcept {
  return address == 0x00414EC4U || address == 0x00414F03U ||
         address == 0x00455FFDU || address == 0x00415795U ||
         address == 0x00415890U || address == 0x00415AD7U ||
         address == 0x00415B0FU || address == 0x00415C67U;
}

void __cdecl capture_action_handler_delay_415b0f(
    std::uint32_t amount) noexcept {
  action_handler_delay_415b0f = amount;
  action_handler_events_41 +=
      "w=" + std::to_string(amount) + ';';
}

void __cdecl capture_action_handler_reset_415c67() noexcept {
  ++action_handler_reset_count_415c67;
  action_handler_events_41 += "r;";
}

void record_action_value_event(const std::string& event) {
  action_value_events_43c548 += event;
}

std::string action_value_hex(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

std::uint32_t __cdecl capture_action_value_attack_43c548(
    const void* unit_record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_unit_record_4b2c50(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(unit_record) -
      reinterpret_cast<std::uintptr_t>(first);
  record_action_value_event(
      std::string(1, 'a') +
      action_value_hex(static_cast<std::uint32_t>(offset / 0x24U)));
  return action_value_attack_stat_43c548;
}

std::uint32_t __cdecl capture_action_value_quality_43c548(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'q'));
  return 200U;
}

std::uint32_t __cdecl capture_action_value_score_500_43c548(
    const void* record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_action_record_4a1b68(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(first);
  record_action_value_event(
      std::string(1, 'b') +
      action_value_hex(static_cast<std::uint32_t>(offset)));
  return action_value_score_500_43c548;
}

std::uint32_t __cdecl capture_action_value_score_250_43c548(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'w'));
  return action_value_score_250_43c548;
}

std::uint8_t __cdecl capture_action_value_condition_43c548(
    const void*, void*) noexcept {
  record_action_value_event(std::string(1, 'c'));
  return static_cast<std::uint8_t>(action_value_condition_43c548);
}

std::uint32_t __cdecl capture_action_value_random_43c548(
    std::uint32_t limit) noexcept {
  record_action_value_event(std::string(1, 'r') + std::to_string(limit));
  if (limit == 200U) return action_value_random_200_43c548;
  if (limit == 6U) return action_value_random_6_43c548;
  return 0;
}

std::uint32_t __cdecl capture_action_availability_marker_43c738(
    const void*, std::int32_t) noexcept {
  action_availability_events_43c738 += 'm';
  return action_availability_marker_43c738;
}

std::uint8_t __cdecl capture_action_availability_selector_43c738(
    const void*, std::uint32_t) noexcept {
  action_availability_events_43c738 += 's';
  return action_availability_selector_calls_43c738++ == 0U
             ? action_availability_selector_first_43c738
             : action_availability_selector_second_43c738;
}

std::uint8_t __cdecl capture_action_availability_subtract_43c738(
    std::uint32_t first, std::uint32_t second) noexcept {
  action_availability_events_43c738 += 'u';
  const auto lhs = static_cast<std::uint8_t>(first);
  const auto rhs = static_cast<std::uint8_t>(second);
  return lhs > rhs ? static_cast<std::uint8_t>(lhs - rhs) : 0U;
}

std::uint32_t __fastcall capture_action_availability_special_43c7d6(
    const void*, void*) noexcept {
  action_availability_events_43c7d6 +=
      std::string(1, 's') + '=' + std::to_string(
          action_availability_special_43c7d6) + ';';
  return action_availability_special_43c7d6;
}

std::uint8_t __fastcall capture_action_availability_value_43c7d6(
    const void*, void*, std::uint32_t branch) noexcept {
  action_availability_events_43c7d6 +=
      std::string(1, 'a') + '=' + std::to_string(branch) + ';';
  return action_availability_value_43c7d6;
}

std::uint8_t __cdecl capture_action_availability_random_43c7d6(
    std::uint32_t threshold) noexcept {
  action_availability_events_43c7d6 +=
      std::string(1, 'r') + '=' + std::to_string(threshold) + ';';
  const auto call = action_availability_random_calls_43c7d6++;
  return static_cast<std::uint8_t>(
      (action_availability_random_mask_43c7d6 >> call) & 1U);
}

std::uint8_t __cdecl capture_action_availability_subtract_43c7d6(
    std::uint32_t first, std::uint32_t second) noexcept {
  action_availability_events_43c7d6 +=
      std::string(1, 'u') + '=' + std::to_string(first) + ',' +
      std::to_string(second) + ';';
  const auto lhs = static_cast<std::uint8_t>(first);
  const auto rhs = static_cast<std::uint8_t>(second);
  return lhs > rhs ? static_cast<std::uint8_t>(lhs - rhs) : 0U;
}

void __cdecl capture_action_availability_update_43c7d6(
    void*, std::uint32_t unit_identity, std::uint8_t group,
    std::uint8_t code, std::int32_t enabled) noexcept {
  action_availability_events_43c7d6 +=
      std::string(1, 'o') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(group) +
      ',' + std::to_string(code) + ',' + std::to_string(enabled) + ';';
}

std::uint8_t __fastcall capture_action_availability_value_43c975(
    const void*, void*, std::uint32_t branch) noexcept {
  action_availability_events_43c975 +=
      std::string(1, 'a') + '=' + std::to_string(branch) + ';';
  return branch == 0U ? action_availability_low_43c975
                      : action_availability_high_43c975;
}

std::uint8_t __cdecl capture_action_availability_random_43c975(
    std::uint32_t threshold) noexcept {
  action_availability_events_43c975 +=
      std::string(1, 'r') + '=' + std::to_string(threshold) + ';';
  const auto call = action_availability_random_calls_43c975++;
  return static_cast<std::uint8_t>(
      (action_availability_random_mask_43c975 >> call) & 1U);
}

void __cdecl capture_action_availability_update_43c975(
    void*, std::uint32_t unit_identity, std::uint8_t group,
    std::uint8_t code, std::int32_t enabled) noexcept {
  action_availability_events_43c975 +=
      std::string(1, 'o') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(group) + ',' + std::to_string(code) + ',' +
      std::to_string(enabled) + ';';
}

void __cdecl capture_action_command_prepare_45aa5c(
    std::uint8_t unit_index, std::uint8_t command,
    std::uint8_t value) noexcept {
  action_command_events_45aa5c +=
      std::string(1, 'p') + '=' + std::to_string(unit_index) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ';';
}

void __fastcall capture_action_command_refresh_45aa5c(
    const void* record, void*) noexcept {
  const auto* const first =
      caocao::native::differential_unit_record_4b2c50(0);
  const auto offset = reinterpret_cast<std::uintptr_t>(record) -
      reinterpret_cast<std::uintptr_t>(first);
  action_command_events_45aa5c +=
      std::string(1, 'f') + '=' + std::to_string(offset / 0x24U) + ';';
}

void __cdecl capture_action_command_post_45aa5c(
    std::uint32_t action_index) noexcept {
  action_command_events_45aa5c +=
      std::string(1, 'q') + '=' + std::to_string(action_index) + ';';
}

std::uint32_t __fastcall zero_action_command_score_limit_45aa5c(
    const void*, void*) noexcept {
  return 0;
}

std::uint8_t __cdecl capture_action_area_occupant_45ade5(
    const std::uint8_t* coordinates) noexcept {
  const auto x = coordinates[0];
  const auto y = coordinates[1];
  std::uint8_t unit = 0xffU;
  switch (action_area_scenario_45ade5 & 0xffU) {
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
  action_area_events_45ade5 +=
      std::string(1, 'o') + '=' + std::to_string(x) + ',' +
      std::to_string(y) + ',' + std::to_string(unit) + ';';
  return unit;
}

void __fastcall capture_action_area_apply_45ade5(
    void*, void*, std::uint32_t unit_identity, std::uint8_t command,
    std::uint8_t value, std::int32_t prepare_visual) noexcept {
  action_area_events_45ade5 +=
      std::string(1, 'a') + '=' + std::to_string(unit_identity) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ',' +
      std::to_string(prepare_visual) + ';';
}

void seed_action_area_records_45ade5() {
  caocao::native::seed_differential_unit_records_4b2c50(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configuration,
                             std::uint8_t action_state) {
    auto* const record =
        caocao::native::differential_unit_record_4b2c50(index);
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

std::uint32_t __fastcall capture_action_dispatch_validation_4150e7(
    const void* holder, void*) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_4b5df0(
          fixed_global_size);
  action_dispatch_events_4150e7 += 'v';
  if (holder != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_4150e7 += '!';
  }
  action_dispatch_events_4150e7 += ';';
  return action_dispatch_validation_4150e7;
}

std::uint32_t __fastcall capture_action_dispatch_configuration_4150e7(
    const void*, void*) noexcept {
  action_dispatch_events_4150e7 += 'c';
  action_dispatch_events_4150e7 += ';';
  return action_dispatch_configuration_4150e7;
}

std::uint32_t __fastcall capture_action_dispatch_identity_4150e7(
    const void*, void*) noexcept {
  action_dispatch_events_4150e7 += 'i';
  action_dispatch_events_4150e7 += ';';
  return action_dispatch_identity_4150e7;
}

void __fastcall capture_action_dispatch_direct_4150e7(
    void* receiver, void*, std::uint32_t identity,
    std::uint8_t command, std::uint8_t value,
    std::int32_t prepare_visual) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_4b5df0(
          fixed_global_size);
  action_dispatch_events_4150e7 += 'd';
  if (receiver != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_4150e7 += '!';
  }
  action_dispatch_events_4150e7 += '=' + std::to_string(identity) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ',' +
      std::to_string(prepare_visual) + ';';
}

void __cdecl capture_action_dispatch_post_4150e7(
    std::uint32_t action_index) noexcept {
  action_dispatch_events_4150e7 +=
      std::string(1, 'q') + '=' + std::to_string(action_index) + ';';
}

void __fastcall capture_action_dispatch_area_4150e7(
    void* receiver, void*, std::uint8_t x_begin, std::uint8_t y_begin,
    std::uint8_t x_end, std::uint8_t y_end, std::uint8_t action_group,
    std::uint8_t command, std::uint8_t value) noexcept {
  std::size_t fixed_global_size = 0;
  const auto* const fixed_global =
      caocao::native::differential_global_object_4b5df0(
          fixed_global_size);
  action_dispatch_events_4150e7 += 'a';
  if (receiver != fixed_global || fixed_global_size == 0U) {
    action_dispatch_events_4150e7 += '!';
  }
  action_dispatch_events_4150e7 += '=' + std::to_string(x_begin) + ',' +
      std::to_string(y_begin) + ',' + std::to_string(x_end) + ',' +
      std::to_string(y_end) + ',' + std::to_string(action_group) + ',' +
      std::to_string(command) + ',' + std::to_string(value) + ';';
}

std::uint32_t __fastcall differential_action_score_hook_4072bd(
    const void* record, void*, std::uint32_t) noexcept {
  auto* const bytes = const_cast<std::uint8_t*>(
      static_cast<const std::uint8_t*>(record));
  bytes[0x28] = static_cast<std::uint8_t>(differential_action_score_4072bd);
  bytes[0x29] = static_cast<std::uint8_t>(bytes[0x29] + 1U);
  return differential_action_score_4072bd;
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

std::uint32_t callback_count_480580 = 0;
std::uint32_t callback_count_403380 = 0;
std::uint32_t callback_count_481720 = 0;
std::uint32_t callback_count_481600 = 0;
std::uint32_t callback_expected_481000 = 0;
std::uint32_t callback_result_481000 = 0;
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

void callback_480580() noexcept { ++callback_count_480580; }
void callback_403380() noexcept { ++callback_count_403380; }
void callback_481720() noexcept { ++callback_count_481720; }
void callback_481600() noexcept { ++callback_count_481600; }
int callback_481000(std::uint32_t argument) noexcept {
  return callback_result_481000 != 0 &&
                 argument == callback_expected_481000
             ? 1
             : 0;
}
std::uint8_t fold_ascii_481750(std::uint8_t value) noexcept {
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

void seed_record_identity_search_477adc(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records_4b2c50(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configured) {
    auto* const record =
        caocao::native::differential_unit_record_4b2c50(index);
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

void seed_configured_unit_lookup_456079(std::uint32_t identity,
                                         std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records_4b2c50(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t value,
                             std::uint8_t configured) {
    auto* const record =
        caocao::native::differential_unit_record_4b2c50(index);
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

void seed_configured_unit_validation_45602b(std::uint32_t scenario) {
  caocao::native::seed_differential_unit_records_4b2c50(0);
  const auto set_record = [](std::uint32_t index, std::uint32_t identity,
                             std::uint8_t configuration,
                             std::uint32_t value) {
    auto* const record =
        caocao::native::differential_unit_record_4b2c50(index);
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

void seed_condition_action_407907(std::uint32_t scenario) {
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
    *fixed_owned_handle_4ae4bc() = 0x685b4e41U;
  }
  switch (address) {
    case 0x00427B5C:
      initialize_triangle_table_427b5c();
      return {address, kVoid, 0};
    case 0x00451C2A:
      initialize_primary_checkerboard_451c2a(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00451CEA:
      initialize_secondary_checkerboard_451cea(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x004179A5: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(
            copy_text_until_line_marker_4179a5(
                self, static_cast<std::uint8_t*>(argument_buffers[0]),
                static_cast<const std::uint8_t*>(argument_buffers[1]))),
            argument_buffers[0])};
    case 0x0042855F: return {address, kU16,
        classify_direction_42855f(
            static_cast<std::int16_t>(vector.argument0),
            static_cast<std::int16_t>(vector.argument1),
            static_cast<std::int16_t>(vector.argument2),
            static_cast<std::int16_t>(vector.argument3))};
    case 0x00453B6D: return {address, kU32,
        point_in_tile_rectangle_453b6d(
            self, static_cast<std::int32_t>(vector.argument0),
            static_cast<std::int32_t>(vector.argument1))};
    case 0x004072FC: return {address, kU8,
        field_tier_4072fc(self, vector.argument0)};
    case 0x004072BD:
    {
      auto& hooks = action_record_dependencies();
      const auto original_score = hooks.record_score;
      hooks.record_score = &differential_action_score_hook_4072bd;
      differential_action_score_4072bd = vector.argument0;
      const auto result = action_score_with_floor_4072bd(self, nullptr);
      hooks.record_score = original_score;
      return {address, kU8, result};
    }
    case 0x004834D0: return {address, kU32,
        initialize_code_page_4834d0(
            static_cast<std::int32_t>(vector.argument0))};
    case 0x004839B0:
      initialize_default_code_page_4839b0();
      return {address, kVoid, 0};
    case 0x004837D0:
      rebuild_text_conversion_tables_4837d0();
      return {address, kVoid, 0};
    case 0x004836E0: return {address, kU32,
        static_cast<std::uint32_t>(resolve_code_page_4836e0(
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
      expand_palette_bitmask_47d723(vector.argument0);
      return {address, kVoid, 0};
    }
    case 0x00480788:
      stretch_palette_bytes_480788(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<std::int32_t>(vector.argument1));
      return {address, kVoid, 0};
    case 0x004813C0: return {address, kU32,
        native_strlen_4813c0(static_cast<const char*>(argument_buffers[0]))};
    case 0x00481280: return {address, kU32,
        static_cast<std::uint32_t>(native_memcmp_481280(
            argument_buffers[0], argument_buffers[1], vector.argument2))};
    case 0x00484B60: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(native_strncpy_484b60(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]),
            vector.argument2)), argument_buffers[0])};
    case 0x00480B30: return {address, kArgumentPointerOffset,
        pointer_delta(reinterpret_cast<std::uintptr_t>(native_memset_480b30(
            argument_buffers[0], static_cast<std::int32_t>(vector.argument1),
            vector.argument2)), argument_buffers[0])};
    case 0x0040E240: empty_thiscall_40e240(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041799A: empty_thiscall_41799a(self); return {address, kVoid, 0};
    case 0x0042B510: empty_thiscall_42b510(self); return {address, kVoid, 0};
    case 0x00451A44: empty_thiscall_451a44(self); return {address, kVoid, 0};
    case 0x0046D42F: empty_thiscall_46d42f(self); return {address, kVoid, 0};
    case 0x0047C29F: empty_thiscall_47c29f(self); return {address, kVoid, 0};
    case 0x0047C5A9: empty_thiscall_47c5a9(self); return {address, kVoid, 0};
    case 0x00426F52: age_game_status_slots_426f52(vector.argument0); return {address, kVoid, 0};
    case 0x00426BD5: reset_game_status_objects_426bd5(); return {address, kVoid, 0};
    case 0x00426C32: reset_game_status_426c32(); return {address, kVoid, 0};
    case 0x00413652: return {address, kU32,
        reset_game_status_return_one_413652()};
    case 0x00462765: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_object_462765(self)), self)};
    case 0x0040E290: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_object_40e290(self)), self)};
    case 0x00472820: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_subobject_472820(self)), self)};
    case 0x00463BAD: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_layout_object_463bad(self)), self)};
    case 0x00463322: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_window_image_object_463322(self)), self)};
    case 0x0040E250: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_40e250(self)), self)};
    case 0x0040E210: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_base_object_40e210(self)), self)};
    case 0x0040E410: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_subobject_40e410(self)), self)};
    case 0x0040E3E0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_40e3e0(self)), self)};
    case 0x0040DF70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_window_base_40df70(self)), self)};
    case 0x0043E410: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_43e410(self)), self)};
    case 0x0043E340: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_43e340(self)), self)};
    case 0x00472940: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_472940(self)), self)};
    case 0x00472B40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_472b40(self)), self)};
    case 0x00472D40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_472d40(
            self, nullptr)), self)};
    case 0x00472D80: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_472d80(
            self, nullptr)), self)};
    case 0x0041C3F0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_layout_41c3f0(
            self, nullptr)), self)};
    case 0x0047B3C0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_native_object_47b3c0(
            self, nullptr)), self)};
    case 0x00472ED0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_composite_472ed0(self)), self)};
    case 0x00472E90: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_composite_472e90(
            self, nullptr)), self)};
    case 0x00473030: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_473030(self)), self)};
    case 0x00473060: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_object_473060(self)), self)};
    case 0x00475600: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_vtable_object_475600(self)), self)};
    case 0x00475810: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_475810(self)), self)};
    case 0x00475750: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_475750(self)), self)};
    case 0x00475770: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_object_475770(self)), self)};
    case 0x0040E0B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_window_object_40e0b0(self)), self)};
    case 0x00462650: {
      std::uintptr_t head = 0;
      std::memcpy(&head, self, sizeof(head));
      return {address, kU32, lookup_linked_list_value_462650(
          reinterpret_cast<const void*>(head), vector.argument0,
          static_cast<std::uint32_t*>(argument_buffers[1]))};
    }
    case 0x0047F96B: empty_cdecl_47f96b(); return {address, kVoid, 0};
    case 0x0040B913: return {address, kU8, empty_cdecl_40b913()};
    case 0x004195A0: empty_cdecl_4195a0(); return {address, kVoid, 0};
    case 0x00426806: empty_cdecl_426806(); return {address, kVoid, 0};
    case 0x0042B0A0: empty_cdecl_42b0a0(); return {address, kVoid, 0};
    case 0x0042B07F: empty_cdecl_42b07f(); return {address, kVoid, 0};
    case 0x0042B2C8: empty_cdecl_42b2c8(); return {address, kVoid, 0};
    case 0x0042B2E9: empty_cdecl_42b2e9(); return {address, kVoid, 0};
    case 0x004327E0: empty_cdecl_4327e0(); return {address, kVoid, 0};
    case 0x0042B4D0: empty_cdecl_42b4d0(); return {address, kVoid, 0};
    case 0x0042C45A: empty_cdecl_42c45a(); return {address, kVoid, 0};
    case 0x004327EA: empty_cdecl_4327ea(); return {address, kVoid, 0};
    case 0x004431A0: empty_cdecl_4431a0(); return {address, kVoid, 0};
    case 0x00435AA8: empty_cdecl_435aa8(); return {address, kVoid, 0};
    case 0x004431AA: empty_cdecl_4431aa(); return {address, kVoid, 0};
    case 0x00453FFE: empty_cdecl_453ffe(); return {address, kVoid, 0};
    case 0x0045418A: empty_cdecl_45418a(); return {address, kVoid, 0};
    case 0x004544CE: empty_cdecl_4544ce(); return {address, kVoid, 0};
    case 0x00449AC0: empty_cdecl_449ac0(); return {address, kVoid, 0};
    case 0x0044FA10: empty_cdecl_44fa10(); return {address, kVoid, 0};
    case 0x0043334A: empty_cdecl_43334a(); return {address, kVoid, 0};
    case 0x00449AD9: empty_cdecl_449ad9(); return {address, kVoid, 0};
    case 0x0043515A: empty_cdecl_43515a(); return {address, kVoid, 0};
    case 0x00435173: empty_cdecl_435173(); return {address, kVoid, 0};
    case 0x00455FD0: empty_cdecl_455fd0(); return {address, kVoid, 0};
    case 0x00455FDA: empty_cdecl_455fda(); return {address, kVoid, 0};
    case 0x0045F880: empty_cdecl_45f880(); return {address, kVoid, 0};
    case 0x0045F8BF: empty_cdecl_45f8bf(); return {address, kVoid, 0};
    case 0x0047C50E: empty_cdecl_47c50e(); return {address, kVoid, 0};
    case 0x0047C638: empty_cdecl_47c638(); return {address, kVoid, 0};
    case 0x0040E3D0: return {address, kU32, constant_40e3d0(self)};
    case 0x00410598: return {address, kU32, constant_410598(self)};
    case 0x004108E9: return {address, kU32, constant_4108e9(self, vector.argument0)};
    case 0x004108FB: return {address, kU32, constant_4108fb(self)};
    case 0x00413EF1: return {address, kU32, constant_413ef1()};
    case 0x004143A4: return {address, kU32, constant_4143a4()};
    case 0x004143AE: return {address, kU32,
        select_zero_action_and_return_seven_4143ae()};
    case 0x00416DFA: return {address, kU32,
        clear_flag_in_mode_three_and_return_one_416dfa()};
    case 0x0041947E: return {address, kU32, constant_41947e()};
    case 0x0041C3B0: return {address, kU8, constant_41c3b0()};
    case 0x004758A0: return {address, kU32, ignored_return_4758a0(
        self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x004805C9: return {address, kU32, constant_4805c9()};
    case 0x00480612: return {address, kU32, constant_480612()};
    case 0x0048061D: return {address, kU32, constant_48061d()};
    case 0x0047F96C: return {address, kU32, ignored_return_47f96c(
        vector.argument0, vector.argument1)};
    case 0x00426871: return {address, kU32, byte_table_426871(vector.argument0)};
    case 0x0042689A: return {address, kU32, record_index_42689a(vector.argument0)};
    case 0x004268AA: return {address, kU32, high_nibble_4268aa(vector.argument0)};
    case 0x004268BC: return {address, kU32, low_twelve_bits_4268bc(vector.argument0)};
    case 0x00426AA8: return {address, kU32, record_address_426aa8(vector.argument0)};
    case 0x00406906: return {address, kU32, classify_byte_406906(vector.argument0)};
    case 0x004284BC: return {address, kU16, constant_u16_4284bc()};
    case 0x004284C5: return {address, kU16, allocate_first_clear_bit_4284c5()};
    case 0x00427040: return {address, kU16, select_highest_status_slot_427040()};
    case 0x00427E77:
      select_status_objects_427e77();
      return {address, kVoid, 0};
    case 0x00427C37:
      sort_status_objects_427c37();
      return {address, kVoid, 0};
    case 0x0040F941:
      expand_bitmap_scanlines_40f941(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<std::int32_t>(vector.argument1));
      return {address, kVoid, 0};
    case 0x0040B8B0: return {address, kU8, first_byte_40b8b0(
        static_cast<const std::uint8_t*>(self))};
    case 0x0040B890:
      object.fill(0);
      destroy_surface_40b890(self, nullptr);
      return {address, kVoid, 0};
    case 0x0040E230: return {address, kU32, constant_pointer_40e230(self)};
    case 0x0040E2B0: return {address, kU32, constant_pointer_40e2b0(self)};
    case 0x0040E450: return {address, kU32, constant_pointer_40e450(self)};
    case 0x0042A4E7: return {address, kU16, constant_u16_42a4e7(self)};
    case 0x00410950: return {address, kU32, field_u32_410950(self)};
    case 0x00410970: return {address, kU32, field_u32_410970(self)};
    case 0x00410990: return {address, kU32, field_u32_410990(self)};
    case 0x0041A170: return {address, kU32, field_u32_41a170(self)};
    case 0x0041C2B0: return {address, kU8, field_u8_41c2b0(self)};
    case 0x0041C2D0: return {address, kU8, field_u8_41c2d0(self)};
    case 0x0041C310: return {address, kU8, field_u8_41c310(self)};
    case 0x0041C330: return {address, kU8, field_u8_41c330(self)};
    case 0x0041DD70: return {address, kU8, field_u8_41dd70(self)};
    case 0x0041DDB0: return {address, kU8, field_u8_41ddb0(self)};
    case 0x0041DDF0: return {address, kU8, field_u8_41ddf0(self)};
    case 0x0041DF90: return {address, kU8, field_u8_41df90(self)};
    case 0x0041DFB0: return {address, kU8, field_u8_41dfb0(self)};
    case 0x0041DFD0: return {address, kU8, field_u8_41dfd0(self)};
    case 0x0041DFF0: return {address, kU8, field_u8_41dff0(self)};
    case 0x0041E010: return {address, kU8, field_u8_41e010(self)};
    case 0x0041E030: return {address, kU8, field_u8_41e030(self)};
    case 0x00425AB0: return {address, kU8, field_u8_425ab0(self)};
    case 0x00425AD0: return {address, kU8, field_u8_425ad0(self)};
    case 0x00425B30: return {address, kU8, field_u8_425b30(self)};
    case 0x00425B50: return {address, kU8, field_u8_425b50(self)};
    case 0x00425C26: return {address, kU32, field_u32_425c26(self)};
    case 0x00425C37: return {address, kU32, field_u32_425c37(self)};
    case 0x004262D2: return {address, kU32, field_u32_4262d2(self)};
    case 0x0042A950: return {address, kU8, field_u8_42a950(self)};
    case 0x0042A990: return {address, kU16, field_u16_42a990(self)};
    case 0x004327A0: return {address, kU8, field_u8_4327a0(self)};
    case 0x004327C0: return {address, kU8, field_u8_4327c0(self)};
    case 0x0043E320: return {address, kU8, field_u8_43e320(self)};
    case 0x0043E480:
      initialize_unit_records_43e480();
      return {address, kVoid, 0};
    case 0x0043E48F:
      construct_unit_records_43e48f();
      return {address, kVoid, 0};
    case 0x0043E4BE:
      destroy_unit_records_43e4be();
      return {address, kVoid, 0};
    case 0x0043E515: return {address, kU32,
        unit_class_code_43e515(vector.argument0)};
    case 0x0044F7B0: return {address, kU32, field_u32_44f7b0(self)};
    case 0x0044F9A0: return {address, kU8, field_u8_44f9a0(self)};
    case 0x0044F9C0: return {address, kU8, field_u8_44f9c0(self)};
    case 0x00451A4F: return {address, kU32, field_u32_451a4f(self)};
    case 0x00451A60: return {address, kU32, field_u32_451a60(self)};
    case 0x0040DFD0: return {address, kU8, field_u8_40dfd0(self)};
    case 0x0040E1D0: return {address, kU32, read_available_action_value(self)};
    case 0x0040FE0E: return {address, kU32, field_u32_40fe0e(self)};
    case 0x00418E10: return {address, kU8, field_u8_418e10(self)};
    case 0x00419320: return {address, kU32, field_u32_419320(self)};
    case 0x00455D83: return {address, kU32, field_u32_455d83(self)};
    case 0x0045F670: return {address, kU32, field_u32_45f670(self)};
    case 0x0044F8F0: return {address, kU32, constant_pointer_44f8f0(self)};
    case 0x00472860: return {address, kU32, constant_pointer_472860(self)};
    case 0x00472870: return {address, kU32, constant_pointer_472870(self)};
    case 0x0047B340: return {address, kU32, constant_pointer_47b340(self)};
    case 0x0047B400: return {address, kU32, constant_pointer_47b400(self)};
    case 0x00403360: return {address, kPtrOffset, pointer_delta(
        pointer_offset_403360(self), self)};
    case 0x0041EF20: return {address, kPtrOffset, pointer_delta(
        pointer_offset_41ef20(self), self)};
    case 0x00451A71: return {address, kPtrOffset, pointer_delta(
        pointer_offset_451a71(self), self)};
    case 0x00451A82: return {address, kPtrOffset, pointer_delta(
        pointer_offset_451a82(self), self)};
    case 0x00455DA8: return {address, kU32, field_u32_455da8(self)};
    case 0x00455DCF: return {address, kU32, field_u32_455dcf(self)};
    case 0x00455DF6: return {address, kU32, field_u32_455df6(self)};
    case 0x00455E1D: return {address, kU32, field_u32_455e1d(self)};
    case 0x00455E44: return {address, kU32, field_u32_455e44(self)};
    case 0x00455E6B: return {address, kU32, field_u32_455e6b(self)};
    case 0x00455E92: return {address, kU32, field_u32_455e92(self)};
    case 0x00455EB9: return {address, kU32, field_u32_455eb9(self)};
    case 0x00455EE0: return {address, kU32, field_u32_455ee0(self)};
    case 0x00455F07: return {address, kU32, field_u32_455f07(self)};
    case 0x00455F2E: return {address, kU32, field_u32_455f2e(self)};
    case 0x00455F55: return {address, kU32, field_u32_455f55(self)};
    case 0x00455F7C: return {address, kU32, field_u32_455f7c(self)};
    case 0x00455FA3: return {address, kU32, field_u32_455fa3(self)};
    case 0x00455D93: store_u32_455d93(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455DB9: store_u32_455db9(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455DE0: store_u32_455de0(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E07: store_u32_455e07(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E2E: store_u32_455e2e(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E55: store_u32_455e55(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455E7C: store_u32_455e7c(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455EA3: store_u32_455ea3(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455ECA: store_u32_455eca(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455EF1: store_u32_455ef1(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F18: store_u32_455f18(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F3F: store_u32_455f3f(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F66: store_u32_455f66(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455F8D: store_u32_455f8d(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455FB4: store_u32_455fb4(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041C2F0: store_u8_41c2f0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DD90: store_u8_41dd90(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DDD0: store_u8_41ddd0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE10: store_u8_41de10(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE50: store_u8_41de50(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DE90: store_u8_41de90(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DED0: store_u8_41ded0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DF10: store_u8_41df10(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041DF50: store_u8_41df50(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF70: return {address, kU16, field_u16_42af70(self)};
    case 0x0042AFB0: return {address, kU16, field_u16_42afb0(self)};
    case 0x0042AFD0: return {address, kU16, field_u16_42afd0(self)};
    case 0x0042AFF0: return {address, kU16, field_u16_42aff0(self)};
    case 0x0042AF90: store_u16_42af90(self, vector.argument0); return {address, kVoid, 0};
    case 0x0041C370: return {address, kPtrOffset, pointer_delta(
        pointer_offset_41c370(self), self)};
    case 0x0042C430: store_u8_zero_42c430(self); return {address, kVoid, 0};
    case 0x00403320: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_first_u32_403320(self)), self)};
    case 0x0040B8C0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_first_u32_40b8c0(self)), self)};
    case 0x00409BF2: return {address, kU32,
        nested_word_value_409bf2(self)};
    case 0x0040A778: return {address, kU32,
        nested_word_is_positive_40a778(self)};
    case 0x00409C11: return {address, kU32,
        nested_signed_absolute_409c11(self)};
    case 0x0045C0EE: return {address, kU32,
        field_reaches_two_thirds_45c0ee(self)};
    case 0x0044A1D4: return {address, kU8,
        direction_table_entry_44a1d4(self)};
    case 0x0044A1F9: return {address, kU8,
        direction_choice_44a1f9(self, vector.argument0)};
    case 0x0040DC60: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_bytes_to_object_40dc60(
            self, static_cast<std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040DC97: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_object_bytes_40dc97(
            self, static_cast<std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040FAC0: return {address, kU32,
        ascii_digit_40fac0(vector.argument0)};
    case 0x0040FB00: return {address, kU8,
        uppercase_ascii_40fb00(vector.argument0)};
    case 0x0040FB50: return {address, kU32,
        nested_indexed_u32_40fb50(self)};
    case 0x0040FC87: return {address, kU32,
        nested_word_count_40fc87(self)};
    case 0x0040FCB1: return {address, kU8,
        increment_state_and_consume_byte_40fcb1(self)};
    case 0x0040FCE2: return {address, kU16,
        consume_packed_word_40fce2(self, nullptr)};
    case 0x004174A2: return {address, kU32,
        classify_packed_identity_4174a2(self)};
    case 0x0044A842:
      set_pane_borders_44a842(
          self, static_cast<const std::int32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x0040B0B8: return {address, kU32,
        first_u32_equals_one_40b0b8(self)};
    case 0x0040B0E8: return {address, kU32, selector_value_40b0e8(self)};
    case 0x0040D9C4: return {address, kU8,
        keyboard_byte_40d9c4(vector.argument0)};
    case 0x0040E1A0:
      store_clamped_u32_40e1a0(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DBED:
      add_to_clamped_value_40dbed(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DC23:
      subtract_from_clamped_value_40dc23(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040FC3B:
      add_to_u32_pair_40fc3b(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A028: return {address, kU32,
        object_bit_is_clear_41a028(self, vector.argument0)};
    case 0x0041A058:
      clear_object_bit_41a058(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A07F:
      set_object_bit_41a07f(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0041A0C0:
      set_low_four_bits_41a0c0(self, nullptr);
      return {address, kVoid, 0};
    case 0x0041A0F3:
      clear_low_four_bits_41a0f3(self, nullptr);
      return {address, kVoid, 0};
    case 0x00420B17: return {address, kU32,
        editable_key_420b17(vector.argument0)};
    case 0x00420B98: return {address, kU32,
        selection_key_420b98(vector.argument0)};
    case 0x00425AF0: return {address, kU32,
        byte_mask_is_set_425af0(self, vector.argument0)};
    case 0x00449C36: return {address, kU32,
        byte_equals_16_449c36(vector.argument0)};
    case 0x00449C55: return {address, kU32,
        byte_in_27_2b_449c55(vector.argument0)};
    case 0x00449C7A: return {address, kU32,
        byte_in_2c_2d_449c7a(vector.argument0)};
    case 0x0046A75C:
      decrement_positive_u32_46a75c(self);
      return {address, kVoid, 0};
    case 0x004735FE:
      decrement_nonzero_u8_4735fe(self);
      return {address, kVoid, 0};
    case 0x0042697E: return {address, kU32,
        round_up_multiple_42697e(vector.argument0, vector.argument1)};
    case 0x0043FC1A: return {address, kU8,
        byte_if_at_most_three_43fc1a(self)};
    case 0x0044171E: return {address, kU8,
        range_class_2_or_3_44171e(vector.argument0)};
    case 0x00461C40: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_three_fields_461c40(self)),
        self)};
    case 0x0040BE00: store_u8_40be00(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040BE20: store_u8_40be20(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040BE40: return {address, kU32, field_u32_40be40(self)};
    case 0x0040D261: return {address, kU16, field_u16_40d261(self)};
    case 0x0040D277: store_u16_40d277(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040DFB0: store_u8_40dfb0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040D955:
      decrement_record_key_binding_40d955(
          static_cast<std::uint8_t*>(self), vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DAFB:
      set_record_key_binding_40dafb(
          static_cast<std::uint8_t*>(self), vector.argument0,
          vector.argument1);
      return {address, kVoid, 0};
    case 0x0040DAD3: return {address, kU32,
        record_key_binding_is_below_63_40dad3(
            static_cast<const std::uint8_t*>(self), vector.argument0)};
    case 0x0040DB3E: return {address, kU8, record_key_binding_40db3e(
        static_cast<const std::uint8_t*>(self), vector.argument0)};
    case 0x0040DCCE: {
      auto* const end = decode_binary_record_header_40dcce(
          static_cast<std::uint8_t*>(self),
          static_cast<const std::uint8_t*>(argument_buffers[0]));
      return {address, kArgumentPointerOffset,
              pointer_delta(reinterpret_cast<std::uintptr_t>(end),
                            argument_buffers[0])};
    }
    case 0x0040DDAF: {
      auto* const end = decode_binary_record_body_40ddaf(
          static_cast<std::uint8_t*>(self),
          static_cast<const std::uint8_t*>(argument_buffers[0]));
      return {address, kArgumentPointerOffset,
              pointer_delta(reinterpret_cast<std::uintptr_t>(end),
                            argument_buffers[0])};
    }
    case 0x0040DFF0: store_u8_40dff0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040E010: store_u8_40e010(self, vector.argument0); return {address, kVoid, 0};
    case 0x0040E180: store_u16_40e180(self, vector.argument0); return {address, kVoid, 0};
    case 0x004184D1: store_indexed_u32_4184d1(
        self, vector.argument0, vector.argument1); return {address, kVoid, 0};
    case 0x004184EB: store_u32_4184eb(self, vector.argument0); return {address, kVoid, 0};
    case 0x00418504: return {address, kU32, field_u32_418504(self)};
    case 0x00418518: store_u32_418518(self, vector.argument0); return {address, kVoid, 0};
    case 0x00418531: return {address, kU32, field_u32_418531(self)};
    case 0x0041F980: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_u32_pair_41f980(self)), self)};
    case 0x0042A910: return {address, kU16, field_u16_42a910(self)};
    case 0x0042A930: return {address, kU32, high_nibble_42a930(self)};
    case 0x0042AA40: store_u16_42aa40(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC50: store_u16_42ac50(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD90: store_u16_42ad90(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ADB0: store_u16_42adb0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042C410: store_u8_42c410(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443140: store_u8_443140(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F960: store_u32_44f960(self, vector.argument0); return {address, kVoid, 0};
    case 0x00453E81: store_u32_453e81(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045BA9E: store_u8_45ba9e(self, vector.argument0); return {address, kVoid, 0};
    case 0x00461C70: return {address, kPtrOffset, pointer_delta(
        pointer_offset_461c70(self), self)};
    case 0x00461C90: return {address, kPtrOffset, pointer_delta(
        pointer_offset_461c90(self), self)};
    case 0x0046367B: store_u32_46367b(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472880: store_u32_472880(self, vector.argument0); return {address, kVoid, 0};
    case 0x004728A0: store_u32_4728a0(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472A30: store_u32_472a30(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472A10:
      store_nested_u32_472a10(self, nullptr, vector.argument0);
      return {address, kVoid, 0};
    case 0x00472DC0: return {address, kU32, nonnegative_472dc0(vector.argument0)};
    case 0x00472FD0: store_u32_472fd0(self, vector.argument0); return {address, kVoid, 0};
    case 0x00472FF0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            initialize_render_block_472ff0(self, nullptr)), self)};
    case 0x004730F0: store_u32_4730f0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043327A: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_eight_records_43327a(self)), self)};
    case 0x00474AC0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_474ac0(self)), self)};
    case 0x0047C567: store_u32_47c567(self, vector.argument0); return {address, kVoid, 0};
    case 0x0047C57D: store_u32_47c57d(self, vector.argument0); return {address, kVoid, 0};
    case 0x0047C593: store_u32_47c593(self, vector.argument0); return {address, kVoid, 0};
    case 0x004350F0: store_u32_4350f0(self, vector.argument0); return {address, kVoid, 0};
    case 0x00435110: store_u32_435110(self, vector.argument0); return {address, kVoid, 0};
    case 0x00435130: store_u32_435130(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043E440: store_u32_43e440(self, vector.argument0); return {address, kVoid, 0};
    case 0x0043E460: store_u32_43e460(self, vector.argument0); return {address, kVoid, 0};
    case 0x00451C03: store_u32_451c03(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455D6A: store_u32_455d6a(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443100: store_u8_443100(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443120: store_u8_443120(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443160: store_u8_443160(self, vector.argument0); return {address, kVoid, 0};
    case 0x00443180: store_u8_443180(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F980: store_u8_44f980(self, vector.argument0); return {address, kVoid, 0};
    case 0x00451EA0: store_u8_451ea0(self, vector.argument0); return {address, kVoid, 0};
    case 0x00455D54: store_u8_455d54(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B850: store_u8_45b850(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B870: store_u8_45b870(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B890: store_u8_45b890(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8B0: store_u8_45b8b0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8D0: store_u8_45b8d0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045B8F0: store_u8_45b8f0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AA60: store_u16_42aa60(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC10: store_u16_42ac10(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC30: store_u16_42ac30(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AC70: store_u16_42ac70(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ACB0: store_u16_42acb0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042ACD0: store_u16_42acd0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD30: store_u16_42ad30(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AD50: store_u16_42ad50(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AEF0: store_u16_42aef0(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF10: store_u16_42af10(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF30: store_u16_42af30(self, vector.argument0); return {address, kVoid, 0};
    case 0x0042AF50: store_u16_42af50(self, vector.argument0); return {address, kVoid, 0};
    case 0x0044F920: return {address, kU32, field_u32_44f920(self)};
    case 0x00451EB9: return {address, kU8, field_u8_451eb9(self)};
    case 0x004036C0: return {address, kU32, product_fields_4036c0(self)};
    case 0x0040BE7D: return {address, kU32, record_divisor_40be7d(vector.argument0)};
    case 0x0040E070: return {address, kU32, measure_action_cost(self)};
    case 0x00418E30: increment_byte_418e30(self); return {address, kVoid, 0};
    case 0x0042A970: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_word_42a970(self)), self)};
    case 0x0042AAB0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(set_word_ffff_42aab0(self)), self)};
    case 0x0042AA80: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            initialize_selector_word_42aa80(self)), self)};
    case 0x0042ABF0: clear_word_42abf0(self); return {address, kVoid, 0};
    case 0x0042B4F0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_byte_42b4f0(self)), self)};
    case 0x00443070: return {address, kU8, indexed_byte_443070(
        self, vector.argument0)};
    case 0x00443090: return {address, kU8, indexed_byte_443090(
        self, vector.argument0)};
    case 0x0044A421: clear_u32_44a421(self); return {address, kVoid, 0};
    case 0x0044F900: return {address, kU8, field_u8_44f900(self)};
    case 0x00451CD8: set_byte_ff_451cd8(self); return {address, kVoid, 0};
    case 0x00451DAB: set_byte_ff_451dab(self); return {address, kVoid, 0};
    case 0x00455FDF: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_ffff_455fdf(self)),
        self)};
    case 0x0045D415: return {address, kU32, record_stride_45d415(
        vector.argument0)};
    case 0x0045F650: store_u32_45f650(self, vector.argument0); return {address, kVoid, 0};
    case 0x0045F790: return {address, kU8, indexed_byte_45f790(
        self, vector.argument0)};
    case 0x0045F7F0: return {address, kU32, indexed_u32_45f7f0(
        self, vector.argument0)};
    case 0x0045F810: store_indexed_u32_45f810(
        self, vector.argument0, vector.argument1); return {address, kVoid, 0};
    case 0x00472BD0: return {address, kU8, indexed_byte_472bd0(
        self, vector.argument0)};
    case 0x00472BF0: return {address, kU8, indexed_byte_472bf0(
        self, vector.argument0)};
    case 0x00472C10: return {address, kU8, indexed_byte_472c10(
        self, vector.argument0)};
    case 0x00472C30: return {address, kU8, indexed_byte_472c30(
        self, vector.argument0)};
    case 0x00472C50: return {address, kU8, indexed_byte_472c50(
        self, vector.argument0)};
    case 0x00480619: return {address, kU32, all_bits_480619()};
    case 0x00451A93: return {address, kU32, field_u32_451a93(self)};
    case 0x00451AA4: return {address, kU32, field_u32_451aa4(self)};
    case 0x00451C19: return {address, kU32, field_u32_451c19(self)};
    case 0x00453E97: return {address, kU32, field_u32_453e97(self)};
    case 0x0045F7B0: return {address, kU8, field_u8_45f7b0(self)};
    case 0x00472840: return {address, kU32, field_u32_472840(self)};
    case 0x00472C70: return {address, kU8, field_u8_472c70(self)};
    case 0x00472C90: return {address, kU32, field_u32_472c90(self)};
    case 0x00472F30: return {address, kU32, read_object_controller_field(self)};
    case 0x00473140: return {address, kU32, field_u32_473140(self)};
    case 0x0047C534: return {address, kU32, field_u32_47c534(self)};
    case 0x0047C545: return {address, kU32, field_u32_47c545(self)};
    case 0x0047C556: return {address, kU32, field_u32_47c556(self)};
    case 0x00418E50: return {address, kU16, field_u16_418e50(self)};
    case 0x00418E70: return {address, kU16, field_u16_418e70(self)};
    case 0x0042AA00: return {address, kU16, field_u16_42aa00(self)};
    case 0x0042AA20: return {address, kU16, field_u16_42aa20(self)};
    case 0x0042AC90: return {address, kU16, field_u16_42ac90(self)};
    case 0x0042ACF0: return {address, kU16, field_u16_42acf0(self)};
    case 0x0042AD10: return {address, kU16, field_u16_42ad10(self)};
    case 0x0042AD70: return {address, kU16, field_u16_42ad70(self)};
    case 0x0042ADD0: return {address, kU16, field_u16_42add0(self)};
    case 0x0042ADF0: return {address, kU16, field_u16_42adf0(self)};
    case 0x0047FA78: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_47fa78(
            self, vector.argument0)), self)};
    case 0x0047F9E2: return {address, kU32,
        block_slice_offset_47f9e2(
            self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FA40: return {address, kU32,
        container_extent_pointer_47fa40(
            self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0040E090: return {address, kU32,
        container_initial_probe_40e090(self)};
    case 0x004112DF: return {address, kU32, constant_4112df()};
    case 0x0042AAD0: return {address, kPtrOffset, pointer_delta(
        pointer_offset_42aad0(self), self)};
    case 0x0045F710: return {address, kPtrOffset, pointer_delta(
        pointer_self_45f710(self), self)};
    case 0x0047EABA: return {address, kU32, write_global_4bc014(
        vector.argument0)};
    case 0x0047F961: return {address, kU32, clear_global_4bcb88()};
    case 0x0047FB05: return {address, kU32, write_global_48ecd4(
        vector.argument0)};
    case 0x00480FF0: return {address, kU32, exchange_global_4bcc48(
        vector.argument0)};
    case 0x00481000: {
      const auto previous = exchange_global_4bcc48(
          vector.argument2 == 3U ? 0U
                                 : static_cast<std::uint32_t>(
                                       reinterpret_cast<std::uintptr_t>(
                                           &callback_481000)));
      callback_expected_481000 = vector.argument0;
      callback_result_481000 = vector.argument2 == 1U ? 1U : 0U;
      const auto result = retry_heap_allocation_481000(vector.argument0);
      exchange_global_4bcc48(previous);
      return {address, kU32, result};
    }
    case 0x0047D1A5:
      read_selected_surface_dimensions_47d1a5(
          static_cast<std::uint32_t*>(argument_buffers[0]),
          static_cast<std::uint32_t*>(argument_buffers[1]));
      return {address, kVoid, 0};
    case 0x0047D1CA:
      set_selected_surface_mode_47d1ca(vector.argument0);
      return {address, kVoid, 0};
    case 0x0047D1F1:
      configure_selected_primary_surface_47d1f1(
          vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047D239:
      configure_selected_secondary_surface_47d239(
          vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047D281:
      calculate_selected_surface_clip_47d281(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3));
      return {address, kVoid, 0};
    case 0x0047D308:
      return {address, kU32, selected_surface_pixel_address_47d308(
          vector.argument0, vector.argument1)};
    case 0x0047D38D:
      expand_draw_palette_47d38d(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<const std::uint8_t*>(argument_buffers[2]));
      return {address, kVoid, 0};
    case 0x00483790:
      clear_text_conversion_state_483790();
      return {address, kVoid, 0};
    case 0x0040B73E: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_u32_pair_40b73e(
            self, vector.argument0, vector.argument1)), self)};
    case 0x0040D28F: return {address, kU32,
        unsigned_byte_half_40d28f(self)};
    case 0x0040DB83: return {address, kU32,
        word_mask_nonzero_40db83(self, nullptr, vector.argument0)};
    case 0x0041023C: return {address, kU32,
        initialize_fields_41023c(self)};
    case 0x00410910: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_fields_410910(self)),
        self)};
    case 0x00461448: return {address, kU32, initialize_three_461448(
        self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x004624A4: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_three_4624a4(
            self, vector.argument0, vector.argument1)), self)};
    case 0x0047C260: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(clear_u32_5_47c260(self)), self)};
    case 0x0047FAE7: return {address, kU32, next_random_47fae7()};
    case 0x0047FB13: return {address, kU32,
        random_modulo_47fb13(vector.argument0)};
    case 0x0047FB32: return {address, kU8,
        random_less_than_47fb32(vector.argument0)};
    case 0x0047F5F9:
      fill_image_47f5f9(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          argument_buffers[2], static_cast<std::int32_t>(vector.argument3));
      return {address, kVoid, 0};
    case 0x0047F61D:
      fill_rows_47f61d(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3), argument_buffers[4]);
      return {address, kVoid, 0};
    case 0x0047F649:
      copy_rows_47f649(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3), argument_buffers[4],
          argument_buffers[5]);
      return {address, kVoid, 0};
    case 0x0047F794:
      copy_rows_swapped_stride_47f794(
          vector.argument0, static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3), argument_buffers[4],
          argument_buffers[5]);
      return {address, kVoid, 0};
    case 0x0040B900:
      write_global_byte_4ac63c_40b900(
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040B922: return {address, kU8,
        global_byte_4ac63c_equals_3_40b922() ? 1U : 0U};
    case 0x0040FD82: return {address, kU8,
        byte_from_object_pointer_40fd82(self, vector.argument0)};
    case 0x0040FD9B: return {address, kU16,
        read_packed_adjacent_bytes_40fd9b(self, nullptr,
                                          vector.argument0)};
    case 0x0040FD1A: return {address, kU32,
        consume_two_packed_words_40fd1a(self, nullptr)};
    case 0x0040FDDA: return {address, kU32,
        read_two_packed_words_40fdda(self, nullptr)};
    case 0x004183F7: {
      std::uintptr_t object_pointer = 0;
      if (vector.argument0 == 5U) {
        std::memcpy(&object_pointer,
                    static_cast<const std::uint8_t*>(self) +
                        vector.object_pointer_offset,
                    sizeof(object_pointer));
      }
      const auto result = select_packed_value_4183f7(
          self, nullptr, vector.argument0);
      if (vector.argument0 == 5U) {
        return {address, 10, pointer_delta(result,
            reinterpret_cast<const void*>(object_pointer))};
      }
      return {address, 10, result};
    }
    case 0x00418C00:
      discard_packed_word_418c00(self, nullptr);
      return {address, kVoid, 0};
    case 0x0041A190: return {address, kU32,
        action_record_configuration_is_clear_41a190(
            vector.argument0) ? 1U : 0U};
    case 0x00477ADC: return {address, kU8,
        find_unit_by_record_identity_477adc(
            static_cast<const std::uint16_t*>(self), nullptr)};
    case 0x00456079:
      seed_configured_unit_lookup_456079(vector.argument0,
                                         vector.argument1);
    {
      auto* const result =
          find_configured_unit_by_identity_456079(vector.argument0);
      if (result == reinterpret_cast<std::uint8_t*>(
                        static_cast<std::uintptr_t>(~0U))) {
        return {address, kPtrModuleOffset, 0xFFFFFFFFU};
      }
      auto* const base = differential_unit_record_4b2c50(0);
      const auto index = static_cast<std::uintptr_t>(result - base) / 0x24U;
      return {address, kPtrModuleOffset,
              0x000B2C50U + static_cast<std::uint32_t>(index * 0x24U)};
    }
    case 0x0044FA7E: {
      std::size_t byte_count = 0;
      auto* const camera = differential_global_object_4b4250(byte_count);
      if (camera != nullptr && byte_count >= 0x0C) {
        std::memcpy(camera + 4, &vector.argument1,
                    sizeof(vector.argument1));
        std::memcpy(camera + 8, &vector.argument2,
                    sizeof(vector.argument2));
      }
      return {address, kU64,
          tile_origin_pixels_44fa7e(
              static_cast<std::uint16_t>(vector.argument0))};
    }
    case 0x00407907: return {address, kU32,
        evaluate_action_condition_value(
            self, static_cast<std::uint8_t>(vector.argument0))};
    case 0x0040BE60: {
      const auto entry = record_table_entry_40be60(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0040BE92: {
      const auto entry = small_record_table_entry_40be92(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0040E3A0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_vtable_40e3a0(self)),
        self)};
    case 0x00402544: return {address, kU32,
        increment_and_read_402544(self, vector.argument0)};
    case 0x004262A2:
      configure_4262a2(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042B010: return {address, kU32, nested_record_offset_42b010(self)};
    case 0x00474290: return {address, kU32, progress_position_474290(self)};
    case 0x00449B7B: return {address, kU8,
        pack_low_two_bits_449b7b(vector.argument0)};
    case 0x0045C052:
      saturate_field_45c052(self);
      return {address, kVoid, 0};
    case 0x00426A3C:
      fill_byte_426a3c(static_cast<std::uint8_t*>(argument_buffers[0]),
                       vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x00426A71:
      fill_word_426a71(static_cast<std::uint16_t*>(argument_buffers[0]),
                       vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0040C63A: return {address, kU8,
        nested_state_class_40c63a(self)};
    case 0x0040C6EA: return {address, kU8,
        nested_state_band_40c6ea(self)};
    case 0x0040C72A: return {address, kU32,
        nested_state_band_is_not_three_40c72a(self)};
    case 0x0040C74C: return {address, kU32,
        nested_state_band_is_below_two_40c74c(self)};
    case 0x0040C76E: return {address, kU32,
        nested_early_state_flag_40c76e(self)};
    case 0x0041A130: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_zero_state_41a130(self)),
        self)};
    case 0x0041C460: return {address, kU32,
        indexed_positive_or_tail_41c460(self, vector.argument0)};
    case 0x004269F6: return {address, kU16,
        round_word_down_to_multiple_4269f6(
            vector.argument0, vector.argument1)};
    case 0x00427837: return {address, kU16,
        ceil_unsigned_word_div_eight_427837(vector.argument0)};
    case 0x0042A9B0:
      set_word_bits_zero_42a9b0(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE10:
      set_word_bits_28_42ae10(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x00435182: return {address, kU32,
        byte_in_12_16_435182(vector.argument0)};
    case 0x00439576: return {address, kU8,
        byte_above_26_outside_40_43_439576(vector.argument0)};
    case 0x0043B420: return {address, kU32, equal_first_two_bytes_43b420(
        static_cast<const std::uint8_t*>(argument_buffers[0]),
        static_cast<const std::uint8_t*>(argument_buffers[1]))};
    case 0x0043D0B1: return {address, kU32,
        mapped_value_43d0b1(vector.argument0)};
    case 0x0043F54C: return {address, kU32,
        adjusted_value_43f54c(vector.argument0, vector.argument1)};
    case 0x00442718:
      set_byte_bits_442718(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00449AE8: return {address, kU8,
        priority_kind_449ae8(vector.argument0)};
    case 0x00449B27: return {address, kU32,
        kind_flag_449b27(vector.argument0)};
    case 0x0044F7F0: return {address, kU32,
        word_bit_and_value_44f7f0(self, vector.argument0)};
    case 0x00455C3A: return {address, kU32,
        command_is_five_or_six_455c3a(vector.argument0)};
    case 0x00427F04: return {address, kU8, lookup_input_byte_427f04(
        static_cast<const std::uint8_t*>(argument_buffers[0]),
        static_cast<std::uint16_t*>(argument_buffers[1]))};
    case 0x00427F2E: return {address, kArgumentPointerOffset, pointer_delta(
        advance_by_lookup_byte_427f2e(
            static_cast<const std::uint8_t*>(argument_buffers[0])),
        argument_buffers[0])};
    case 0x00427F54: return {address, kU16,
        quotient_or_remainder_word_427f54(
            vector.argument0, vector.argument1)};
    case 0x0042852F:
      clear_global_bit_498070_42852f(vector.argument0);
      return {address, kVoid, 0};
    case 0x00435CD1: return {address, kU32,
        coordinate_within_global_limits_435cd1(
            static_cast<const std::uint8_t*>(argument_buffers[0]))};
    case 0x0040D6E0: return {address, kU8,
        count_non_ff_entries_40d6e0(self)};
    case 0x0040D6BF: return {address, kU8,
        find_packed_triplet_40d6bf(self, vector.argument0)};
    case 0x0040D931: return {address, kU32,
        triplet_table_has_free_entry_40d931(self)};
    case 0x0040DBA3:
      enable_global_triplet_bits_40dba3(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040DBC6:
      disable_global_triplet_bits_40dbc6(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0040D73B: return {address, kU8,
        count_matching_entries_40d73b(self, vector.argument0)};
    case 0x00468C7D: return {address, kU32,
        threshold_from_remainder_468c7d(
            vector.argument0, vector.argument1)};
    case 0x0041EDF7:
      reverse_copy_u16_41edf7(
          static_cast<const std::uint8_t*>(argument_buffers[0]),
          static_cast<std::uint8_t*>(argument_buffers[1]),
          vector.argument2);
      return {address, kVoid, 0};
    case 0x004848C0: return {address, kU32,
        bounded_string_length_4848c0(
            static_cast<const char*>(argument_buffers[0]),
            vector.argument1)};
    case 0x0040EA71: {
      auto* const pointer_field =
          static_cast<std::uint8_t*>(argument_buffers[0]);
      const std::uint8_t* cursor = nullptr;
      std::memcpy(&cursor, pointer_field, sizeof(cursor));
      const auto result = parse_digits_advancing_40ea71(&cursor);
      std::memcpy(pointer_field, &cursor, sizeof(cursor));
      return {address, kU32, result};
    }
    case 0x0041F480: return {address, kU32,
        match_one_and_global_word_41f480(
            self, vector.argument0, vector.argument1)};
    case 0x00481190: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_c_string_481190(
            static_cast<std::uint8_t*>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x00483730: return {address, kU32,
        map_code_page_to_windows_codepage_483730(vector.argument0)};
    case 0x004826F0: return {address, kArgumentPointerOffset, pointer_delta(
        indexed_member_address_4826f0(
            reinterpret_cast<std::uintptr_t>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1])),
        argument_buffers[0])};
    case 0x0047FB4C: return {address, kU32,
        parse_integer_47fb4c(
            static_cast<const char*>(argument_buffers[0]))};
    case 0x0042F840:
      initialize_six_fields_42f840(
          self, vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4);
      return {address, kVoid, 0};
    case 0x0042F810: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_six_fields_42f810(
            self, vector.argument0, vector.argument1, vector.argument2,
            vector.argument3, vector.argument4)), self)};
    case 0x0047F905:
      unpack_nibbles_47f905(
          vector.argument0, vector.argument1,
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]));
      return {address, kVoid, 0};
    case 0x0047F677:
      and_pixels_47f677(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]));
      return {address, kVoid, 0};
    case 0x0047F6B7:
      or_pixels_47f6b7(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]));
      return {address, kVoid, 0};
    case 0x0047F6F7:
      xor_pixels_47f6f7(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]),
          static_cast<std::int32_t>(vector.argument6));
      return {address, kVoid, 0};
    case 0x0047F740:
      copy_nonzero_pixels_47f740(
          static_cast<std::int32_t>(vector.argument0),
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::int32_t>(vector.argument3),
          static_cast<const std::uint8_t*>(argument_buffers[4]),
          static_cast<std::uint8_t*>(argument_buffers[5]),
          static_cast<std::int32_t>(vector.argument6));
      return {address, kVoid, 0};
    case 0x0047F7C2:
      expand_bits_pair_47f7c2(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3),
          static_cast<std::uint8_t>(vector.argument4),
          static_cast<const std::uint8_t*>(argument_buffers[5]),
          static_cast<std::uint8_t*>(argument_buffers[6]));
      return {address, kVoid, 0};
    case 0x0047F83B:
      expand_bits_single_47f83b(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<std::int32_t>(vector.argument2),
          static_cast<std::uint8_t>(vector.argument3),
          vector.argument4,
          static_cast<const std::uint8_t*>(argument_buffers[5]),
          static_cast<std::uint8_t*>(argument_buffers[6]));
      return {address, kVoid, 0};
    case 0x0047F8AC:
      pack_nibbles_47f8ac(
          vector.argument0,
          static_cast<std::int32_t>(vector.argument1),
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]));
      return {address, kVoid, 0};
    case 0x0047E621:
      expand_bits_47e621(
          vector.argument0, vector.argument1,
          static_cast<const std::uint8_t*>(argument_buffers[2]),
          static_cast<std::uint8_t*>(argument_buffers[3]),
          vector.argument4, vector.argument5);
      return {address, kVoid, 0};
    case 0x0040948A: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_two_blocks_40948a(
            self, static_cast<const std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0040FD4A: {
      std::uintptr_t source = 0;
      std::memcpy(&source, object.data() + 0x0C, sizeof(source));
      return {address, kObjectPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(scan_zero_and_advance_40fd4a(self)),
          reinterpret_cast<const void*>(source))};
    }
    case 0x0047FD13:
      fill_u32_47fd13(static_cast<std::uint8_t*>(argument_buffers[0]),
                      vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0047FCC3: return {address, kU32, static_cast<std::uint32_t>(
        compare_zero_strings_47fcc3(
            static_cast<const std::uint8_t*>(argument_buffers[0]),
            static_cast<const std::uint8_t*>(argument_buffers[1])))};
    case 0x00420AB6: return {address, kU8,
        first_range_is_enabled_420ab6(vector.argument0)};
    case 0x00420B42: return {address, kU8,
        second_range_is_enabled_420b42(vector.argument0)};
    case 0x00449BAC: return {address, kU8,
        third_range_is_enabled_449bac(vector.argument0)};
    case 0x0043C548: {
      std::memset(object.data(), 0, sizeof(std::uint32_t));
      action_value_events_43c548.clear();
      action_value_attack_stat_43c548 = vector.argument6 % 401U;
      action_value_score_500_43c548 = vector.argument5;
      action_value_score_250_43c548 = vector.argument3;
      action_value_condition_43c548 = vector.argument5 & 0xFFU;
      action_value_random_200_43c548 = vector.argument3;
      action_value_random_6_43c548 = vector.argument4 % 6U;
      auto& hooks = caocao::native::action_value_dependencies();
      hooks = {
          &capture_action_value_attack_43c548,
          &capture_action_value_quality_43c548,
          &capture_action_value_score_500_43c548,
          &capture_action_value_score_250_43c548,
          &capture_action_value_condition_43c548,
          &capture_action_value_random_43c548,
      };
      const auto result = caocao::native::action_value_43c548(
          self, nullptr, static_cast<std::uint8_t>(vector.argument0),
          vector.argument1, static_cast<std::int32_t>(vector.argument2));
      caocao::native::reset_action_value_dependencies();
      return {address, kU32, result};
    }
    case 0x0043C738: {
      action_availability_events_43c738.clear();
      action_availability_marker_43c738 = vector.argument1;
      action_availability_selector_calls_43c738 = 0;
      action_availability_selector_first_43c738 =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_selector_second_43c738 =
          static_cast<std::uint8_t>(vector.argument3);
      auto& hooks = caocao::native::action_availability_dependencies();
      hooks = {
          &capture_action_availability_marker_43c738,
          &capture_action_availability_selector_43c738,
          &capture_action_availability_subtract_43c738,
      };
      const auto result = caocao::native::action_availability_value_43c738(
          self, nullptr, vector.argument0);
      caocao::native::reset_action_availability_dependencies();
      return {address, kU8, result};
    }
    case 0x0043C7D6: {
      auto* const bytes = static_cast<std::uint8_t*>(self);
      std::memcpy(bytes, &vector.argument0, sizeof(vector.argument0));
      bytes[0x0c] = static_cast<std::uint8_t>(vector.argument1);
      bytes[0x1e] = static_cast<std::uint8_t>(vector.argument1 >> 8);

      action_availability_events_43c7d6.clear();
      action_availability_special_43c7d6 = vector.argument1 >> 16;
      action_availability_value_43c7d6 =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_random_mask_43c7d6 =
          static_cast<std::uint8_t>(vector.argument2 >> 8);
      action_availability_random_calls_43c7d6 = 0;

      auto& hooks = caocao::native::action_availability_dispatch_dependencies();
      hooks.special_action = &capture_action_availability_special_43c7d6;
      hooks.availability = &capture_action_availability_value_43c7d6;
      hooks.random_below = &capture_action_availability_random_43c7d6;
      hooks.saturating_subtract =
          &capture_action_availability_subtract_43c7d6;
      hooks.update_action = &capture_action_availability_update_43c7d6;
      caocao::native::add_available_actions_43c7d6(self, nullptr);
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

      action_availability_events_43c975.clear();
      action_availability_low_43c975 =
          static_cast<std::uint8_t>(vector.argument2);
      action_availability_high_43c975 =
          static_cast<std::uint8_t>(vector.argument2 >> 8);
      action_availability_random_mask_43c975 =
          static_cast<std::uint8_t>(vector.argument2 >> 16);
      action_availability_random_calls_43c975 = 0;

      auto& hooks = caocao::native::action_availability_dispatch_dependencies();
      hooks.availability = &capture_action_availability_value_43c975;
      hooks.random_below = &capture_action_availability_random_43c975;
      hooks.update_action = &capture_action_availability_update_43c975;
      caocao::native::cycle_unit_action_slots_43c975(self, nullptr);
      caocao::native::reset_action_availability_dispatch_dependencies();
      return {address, kVoid, 0};
    }
    case 0x0045AA5C: {
      const auto unit_identity = vector.argument0 & 0xffffU;
      const auto configuration =
          static_cast<std::uint8_t>(vector.argument0 >> 16);
      const auto prepare_visual = vector.argument0 >> 31;

      caocao::native::seed_differential_unit_records_4b2c50(0);
      auto* const record =
          caocao::native::differential_unit_record_4b2c50(3);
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
          caocao::native::differential_action_record_4a1b68(5);
      if (action_record != nullptr) {
        std::memset(action_record, 0, 0x48);
      }

      action_command_events_45aa5c.clear();
      auto& hooks = caocao::native::action_command_dependencies();
      hooks.prepare = &capture_action_command_prepare_45aa5c;
      hooks.refresh = &capture_action_command_refresh_45aa5c;
      hooks.post_update = &capture_action_command_post_45aa5c;
      auto& record_hooks =
          caocao::native::action_record_operation_dependencies();
      record_hooks.score_limit_500 = &zero_action_command_score_limit_45aa5c;
      record_hooks.score_limit = &zero_action_command_score_limit_45aa5c;
      caocao::native::apply_action_command_45aa5c(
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
      seed_action_area_records_45ade5();
      action_area_scenario_45ade5 = vector.argument2;
      action_area_events_45ade5.clear();
      auto& hooks = caocao::native::action_command_area_dependencies();
      hooks.occupant = &capture_action_area_occupant_45ade5;
      hooks.apply = &capture_action_area_apply_45ade5;
      caocao::native::scan_action_command_area_45ade5(
          self, nullptr, x_begin, y_begin, x_end, y_end, action_group,
          command, value);
      caocao::native::reset_action_command_area_dependencies();
      return {address, kVoid, 0};
    }
    case 0x004150E7: {
      action_dispatch_validation_4150e7 = vector.argument0;
      action_dispatch_configuration_4150e7 =
          vector.argument1 & 0xffU;
      action_dispatch_identity_4150e7 = vector.argument2;
      action_dispatch_events_4150e7.clear();
      auto& hooks = caocao::native::action_command_dispatch_dependencies();
      hooks.validate_configured_identity =
          &capture_action_dispatch_validation_4150e7;
      hooks.unit_configuration =
          &capture_action_dispatch_configuration_4150e7;
      hooks.unit_identity = &capture_action_dispatch_identity_4150e7;
      hooks.apply_direct = &capture_action_dispatch_direct_4150e7;
      hooks.post_update = &capture_action_dispatch_post_4150e7;
      hooks.apply_area = &capture_action_dispatch_area_4150e7;
      const auto result =
          caocao::native::dispatch_action_command_4150e7(self);
      caocao::native::reset_action_command_dispatch_dependencies();
      return {address, kU32, result};
    }
    case 0x00414EC4:
      return {address, kU32,
          caocao::native::parse_condition_byte_04_414ec4(self)};
    case 0x00414F03:
      return {address, kU32,
          caocao::native::parse_condition_byte_11_414f03(self)};
    case 0x00455FFD:
      return {address, kU32,
          caocao::native::store_mode_gated_condition_byte_455ffd(
              static_cast<std::uint8_t>(vector.argument0))};
    case 0x00415795:
      return {address, kU32,
          caocao::native::store_condition_byte_two_415795()};
    case 0x00415890:
      return {address, kU32,
          caocao::native::store_condition_byte_three_415890()};
    case 0x00415AD7:
      return {address, kU32,
          caocao::native::clear_indexed_command_dwords_415ad7(self)};
    case 0x00415B0F: {
      action_handler_events_41.clear();
      action_handler_delay_415b0f = 0;
      auto& hooks =
          caocao::native::action_command_handler_dependencies();
      hooks.wait_delay = &capture_action_handler_delay_415b0f;
      const auto result =
          caocao::native::parse_delay_dword_415b0f(self);
      caocao::native::reset_action_command_handler_dependencies();
      return {address, kU32, result};
    }
    case 0x00415C67: {
      action_handler_events_41.clear();
      action_handler_reset_count_415c67 = 0;
      auto& hooks =
          caocao::native::action_command_handler_dependencies();
      hooks.reset_status_objects = &capture_action_handler_reset_415c67;
      const auto result =
          caocao::native::parse_status_reset_word_415c67(self);
      caocao::native::reset_action_command_handler_dependencies();
      return {address, kU32, result};
    }
    case 0x0043B490: {
      auto* output = static_cast<std::uint16_t*>(argument_buffers[0]);
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(copy_word_43b490(self, output)),
          output)};
    }
    case 0x0040E030: {
      auto* output = static_cast<std::uint8_t*>(argument_buffers[0]);
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(copy_three_40e030(
              self, output, vector.argument1)), output)};
    }
    case 0x0045F830: return {address, kU32,
        u32_from_object_pointer_45f830(self, vector.argument0)};
    case 0x0040FC1A:
      copy_u32_5_from_40fc1a(
          self, static_cast<const std::uint32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x0040FC66:
      copy_u32_5_to_40fc66(
          self, static_cast<std::uint32_t*>(argument_buffers[0]));
      return {address, kVoid, 0};
    case 0x00426759:
      store_word_pair_426759(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE60:
      store_word_pair_42ae60(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042AE90:
      copy_word_pair_42ae90(
          self, static_cast<std::uint16_t*>(argument_buffers[0]),
          static_cast<std::uint16_t*>(argument_buffers[1]));
      return {address, kVoid, 0};
    case 0x0042AEC0:
      store_word_pair_42aec0(self, vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x0042B040: copy_word_pair_42b040(self); return {address, kVoid, 0};
    case 0x004184B2: return {address, kU32,
        indexed_u32_nonzero_4184b2(self, vector.argument0)};
    case 0x0043FF54: return {address, kU32, byte_is_zero_43ff54(self)};
    case 0x00474330: return {address, kU32, byte_nonzero_474330(self)};
    case 0x0041C390: return {address, kU32, byte_nonzero_41c390(self)};
    case 0x0042787C: return {address, kU16,
        word_divide_by_8_42787c(vector.argument0)};
    case 0x0045D3F4: return {address, kU32,
        unsigned_remainder_45d3f4(vector.argument0)};
    case 0x0047FAB5: return {address, kU32, saturating_byte_sum_47fab5(
        vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FC3C: return {address, kU32,
        extended_ascii_range_47fc3c(vector.argument0)};
    case 0x004297A8:
      clear_initialization_globals_4297a8();
      return {address, kVoid, 0};
    case 0x00426886: return {address, kU32,
        argument_is_zero_426886(vector.argument0)};
    case 0x0047FA89: return {address, kU32, signed_saturating_sum_47fa89(
        vector.argument0, vector.argument1, vector.argument2)};
    case 0x0047FA9E: return {address, kU32,
        unsigned_saturating_subtract_47fa9e(
            vector.argument0, vector.argument1)};
    case 0x0047FAD0: return {address, kU8,
        byte_saturating_subtract_47fad0(
            vector.argument0, vector.argument1)};
    case 0x0041A0A4: return {address, kU32,
        first_u32_is_zero_41a0a4(self)};
    case 0x00426317: return {address, kU32,
        field_u32_equals_1_426317(self)};
    case 0x00426334: return {address, kU32,
        field_u32_equals_3_426334(self)};
    case 0x00426351: return {address, kU32,
        field_u32_equals_2_426351(self)};
    case 0x0042636E: return {address, kU32,
        field_u32_equals_4_42636e(self)};
    case 0x0042638B: return {address, kU32,
        field_u32_equals_5_42638b(self)};
    case 0x004263A8: return {address, kU32,
        field_u32_equals_6_4263a8(self)};
    case 0x00442669:
      store_byte_if_at_most_seven_442669(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00455719: copy_u32_pair_455719(self); return {address, kVoid, 0};
    case 0x00415C46: return {address, kU32, consume_global_4ae4c0()};
    case 0x0041F690: return {address, kU32, global_497ae0_is_not_ffff()};
    case 0x0047F210:
      enqueue_input_byte_47f210(static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047F220:
      enqueue_input_word_47f220(static_cast<std::uint16_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047F24B:
      translate_key_to_input_47f24b(static_cast<std::uint16_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0047FEB5: return {address, kU32, static_cast<std::uint32_t>(
        repeat_character_47feb5(enqueue_input_byte_47f210,
            static_cast<std::int32_t>(vector.argument1),
            static_cast<std::uint8_t>(vector.argument2)))};
    case 0x0047FE3C: return {address, kU32, static_cast<std::uint32_t>(
        write_padded_string_47fe3c(
            enqueue_input_byte_47f210,
            static_cast<const char*>(argument_buffers[1]),
            static_cast<std::int32_t>(vector.argument2)))};
    case 0x0047FE77: return {address, kU8,
        write_sign_prefix_47fe77(
            enqueue_input_byte_47f210,
            static_cast<std::uint8_t>(vector.argument1),
            static_cast<std::uint8_t>(vector.argument2),
            static_cast<std::int32_t>(vector.argument3))};
    case 0x0047FEE2: return {address, kU32, static_cast<std::uint32_t>(
        format_number_47fee2(
            enqueue_input_byte_47f210, vector.argument1, vector.argument2,
            static_cast<std::int32_t>(vector.argument3),
            static_cast<std::int32_t>(vector.argument4), vector.argument5,
            static_cast<std::int32_t>(vector.argument6)))};
    case 0x00480061: return {address, kU32, write_string_field_480061(
        enqueue_input_byte_47f210,
        static_cast<const char*>(argument_buffers[1]), vector.argument2,
        static_cast<std::int32_t>(vector.argument3), vector.argument4)};
    case 0x00480138: return {address, kU32, static_cast<std::uint32_t>(
        format_message_480138(
            enqueue_input_byte_47f210,
            static_cast<const char*>(argument_buffers[1]),
            static_cast<const std::uint32_t*>(argument_buffers[2])))};
    case 0x0047FBF4: return {address, kArgument1PointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(format_radix_47fbf4(
            vector.argument0,
            static_cast<std::uint8_t*>(argument_buffers[1]),
            vector.argument2)),
        argument_buffers[1])};
    case 0x0047FCA0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(append_zero_string_47fca0(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x0047FBC3: return {address, kArgument1PointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(format_signed_radix_47fbc3(
            vector.argument0,
            static_cast<std::uint8_t*>(argument_buffers[1]),
            vector.argument2)),
        argument_buffers[1])};
    case 0x004758D0:
      return {address, kArgument1PointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(format_signed_radix_4758d0(
              vector.argument0,
              static_cast<std::uint8_t*>(argument_buffers[1]),
              vector.argument2)),
          argument_buffers[1])};
    case 0x0047FD40: return {address, kU32,
        scan_option_flags_47fd40(
            static_cast<const char**>(argument_buffers[0]))};
    case 0x0047FDA3: return {address, kU32, static_cast<std::uint32_t>(
        scan_decimal_or_star_47fda3(
            static_cast<const char**>(argument_buffers[0])))};
    case 0x0047FDE2: return {address, kU32, static_cast<std::uint32_t>(
        scan_optional_dot_decimal_47fde2(
            static_cast<const char**>(argument_buffers[0])))};
    case 0x0047FDFF: return {address, kU32,
        scan_single_suffix_47fdff(
            static_cast<const char**>(argument_buffers[0]))};
    case 0x0047FCFD:
      copy_bytes_47fcfd(argument_buffers[0], argument_buffers[1],
                        vector.argument2);
      return {address, kVoid, 0};
    case 0x004819E0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(move_bytes_4819e0(
            argument_buffers[0], argument_buffers[1], vector.argument2)),
        argument_buffers[0])};
    case 0x004807F0: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(move_bytes_4807f0(
            argument_buffers[0], argument_buffers[1], vector.argument2)),
        argument_buffers[0])};
    case 0x0047FC5A: return {address, kU32,
        string_length_47fc5a(static_cast<const char*>(argument_buffers[0]))};
    case 0x0047FC7D: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(string_copy_47fc7d(
            static_cast<char*>(argument_buffers[0]),
            static_cast<const char*>(argument_buffers[1]))),
        argument_buffers[0])};
    case 0x0040B118:
      clear_global_492e20_40b118();
      return {address, kVoid, 0};
    case 0x0040B10E:
      clear_global_492e20_40b10e();
      return {address, kVoid, 0};
    case 0x0040B592:
      clear_global_492e08_40b592();
      return {address, kVoid, 0};
    case 0x0042B47F:
      clear_global_4ae4bc_42b47f();
      return {address, kVoid, 0};
    case 0x0042C88D: return {address, kU16,
        discard_word_4b0772_42c88d()};
    case 0x004036E0:
      fixed_identity_4927f0_4036e0();
      return {address, kVoid, 0};
    case 0x004036EA:
      fixed_identity_4927f0_4036ea();
      return {address, kVoid, 0};
    case 0x0041FEB0:
      fixed_identity_497af8_41feb0();
      return {address, kVoid, 0};
    case 0x0041FEBA:
      fixed_identity_497af8_41feba();
      return {address, kVoid, 0};
    case 0x00473160:
      clear_fixed_six_stride_473160();
      return {address, kVoid, 0};
    case 0x0042B401:
      clear_fixed_u32_4ac538_42b401();
      return {address, kVoid, 0};
    case 0x0042B440:
      clear_fixed_u32_4ac640_42b440();
      return {address, kVoid, 0};
    case 0x0042B422:
      destroy_fixed_handle_4ac538_42b422();
      return {address, kVoid, 0};
    case 0x0042B461:
      destroy_fixed_handle_4ac640_42b461();
      return {address, kVoid, 0};
    case 0x0042B4A0:
      destroy_fixed_handle_4ae4bc_42b4a0();
      return {address, kVoid, 0};
    case 0x0047435F:
      initialize_fixed_window_47435f();
      return {address, kVoid, 0};
    case 0x0045F89E:
      initialize_fixed_fields_45f89e();
      return {address, kVoid, 0};
    case 0x0041957F:
      initialize_fixed_zero_state_41957f();
      return {address, kVoid, 0};
    case 0x0041EF4F:
      initialize_fixed_string_state_41ef4f();
      return {address, kVoid, 0};
    case 0x0041EF8E:
      initialize_fixed_surface_497aa0_41ef8e();
      return {address, kVoid, 0};
    case 0x00425B7F:
      initialize_fixed_surface_497fb0_425b7f();
      return {address, kVoid, 0};
    case 0x0041F838:
      match_fixed_string_state_41f838(
          vector.argument0, vector.argument1);
      return {address, kVoid, 0};
    case 0x00449CD2:
      conditionally_store_seven_449cd2();
      return {address, kVoid, 0};
    case 0x0047316A:
      (void)clear_fixed_six_stride_47316a();
      return {address, kVoid, 0};
    case 0x0040E480:
      initialize_fixed_text_layout_40e480();
      return {address, kVoid, 0};
    case 0x0040E48A:
      initialize_fixed_text_layout_40e48a();
      return {address, kVoid, 0};
    case 0x004269A5: return {address, kU16,
        round_up_word_multiple_4269a5(vector.argument0, vector.argument1)};
    case 0x00426EFE: return {address, kU16,
        find_state_slot_426efe(vector.argument0)};
    case 0x0042702E: return {address, kU16,
        query_state_slot_sentinel_42702e()};
    case 0x00426FF1: return {address, kU16,
        assign_status_slot_426ff1(vector.argument0)};
    case 0x00479694: return {address, kU16,
        find_dword_table_index_479694(vector.argument0)};
    case 0x004796DC: {
      seed_differential_unit_records_4b2c50(0U);
      const auto set_identity = [](std::uint32_t index,
                                   std::uint32_t value) {
        auto* const record = differential_unit_record_4b2c50(index);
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
          find_unit_index_by_field_4796dc(vector.argument0)};
    }
    case 0x00482F90: return {address, kU32,
        font_attribute_test_482f90(
            vector.argument0, vector.argument1, vector.argument2) ? 1U : 0U};
    case 0x00482F70: return {address, kU32,
        test_low_font_attribute_482f70(vector.argument0) ? 1U : 0U};
    case 0x00482F20: {
      seed_registered_lookup(vector.argument2, vector.argument1);
      return {address, kPtrModuleOffset, registered_lookup_module_offset(
          find_registered_primary_482f20(vector.argument0))};
    }
    case 0x00484DE0: {
      seed_registered_lookup(vector.argument2, vector.argument1);
      return {address, kPtrModuleOffset, registered_lookup_module_offset(
          find_registered_secondary_484de0(vector.argument0))};
    }
    case 0x0040AF14: return {address, kPtrModuleOffset,
        initialization_block_pointer_offset_40af14(vector.argument0)};
    case 0x00433340:
      call_cleanup_43334a_433340();
      return {address, kVoid, 0};
    case 0x00435150:
      call_cleanup_43515a_435150();
      return {address, kVoid, 0};
    case 0x00435169:
      call_cleanup_435173_435169();
      return {address, kVoid, 0};
    case 0x00449ACF:
      call_cleanup_449ad9_449acf();
      return {address, kVoid, 0};
    case 0x0047439E:
      initialize_global_4b69b0_47439e();
      return {address, kVoid, 0};
    case 0x0041C4D0:
      identity_global_497750_41c4d0();
      return {address, kVoid, 0};
    case 0x0041C4DA:
      identity_global_497750_41c4da();
      return {address, kVoid, 0};
    case 0x0041DD50: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_41dd50(self)), self)};
    case 0x0042B520: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_byte_10_42b520(self)),
        self)};
    case 0x0042B302: initialize_global_4ae4a8_42b302(); return {address, kVoid, 0};
    case 0x0042B2F8: initialize_global_4ae4a8_42b2f8(); return {address, kVoid, 0};
    case 0x0042B31B: initialize_global_4aab80_42b31b(); return {address, kVoid, 0};
    case 0x0042B311: initialize_global_4aab80_42b311(); return {address, kVoid, 0};
    case 0x0042B334: initialize_global_4aeb38_42b334(); return {address, kVoid, 0};
    case 0x0042B32A: initialize_global_4aeb38_42b32a(); return {address, kVoid, 0};
    case 0x0042B34D: initialize_global_4aab68_42b34d(); return {address, kVoid, 0};
    case 0x0042B343: initialize_global_4aab68_42b343(); return {address, kVoid, 0};
    case 0x0042B366: initialize_global_4af4a8_42b366(); return {address, kVoid, 0};
    case 0x0042B35C: initialize_global_4af4a8_42b35c(); return {address, kVoid, 0};
    case 0x0042B37F: initialize_global_4ae4c8_42b37f(); return {address, kVoid, 0};
    case 0x0042B375: initialize_global_4ae4c8_42b375(); return {address, kVoid, 0};
    case 0x0042B398: initialize_global_4af490_42b398(); return {address, kVoid, 0};
    case 0x0042B38E: initialize_global_4af490_42b38e(); return {address, kVoid, 0};
    case 0x0042B3B1: initialize_global_4aeb50_42b3b1(); return {address, kVoid, 0};
    case 0x0042B3A7: initialize_global_4aeb50_42b3a7(); return {address, kVoid, 0};
    case 0x0042B3CA: initialize_global_4af478_42b3ca(); return {address, kVoid, 0};
    case 0x0042B3C0: initialize_global_4af478_42b3c0(); return {address, kVoid, 0};
    case 0x0042B3E3: initialize_global_4a1110_42b3e3(); return {address, kVoid, 0};
    case 0x0042B3D9: initialize_global_4a1110_42b3d9(); return {address, kVoid, 0};
    case 0x00403262: return {address, kU32,
        state_allows_action_403262(self)};
    case 0x00403420: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_render_state_403420(self)),
        self)};
    case 0x00403600: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_palette_state_403600(self)),
        self)};
    case 0x004077D0: return {address, kU32,
        class_from_state_4077d0(self)};
    case 0x00407D78:
      store_indexed_triplet_407d78(self, vector.argument0,
                                   vector.argument1, vector.argument2,
                                   vector.argument3);
      return {address, kVoid, 0};
    case 0x00407DC4:
      store_indexed_ffffff_407dc4(
          self, nullptr, static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040D4A7:
      store_indexed_triplet_40d4a7(self, vector.argument0,
                                   vector.argument1, vector.argument2,
                                   vector.argument3);
      return {address, kVoid, 0};
    case 0x0040D4F3:
      fill_indexed_triplet_ff_40d4f3(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x0045D2BD: return {address, kU8,
        find_indexed_byte_45d2bd(self, vector.argument0)};
    case 0x0045D305: return {address, kU8,
        find_indexed_byte_45d305(self, vector.argument0)};
    case 0x0045D350: return {address, kU32,
        session_item_column_45d350(self, vector.argument0)};
    case 0x0045D37A: return {address, kU32,
        session_item_row_45d37a(self, vector.argument0)};
    case 0x0045D3A2: return {address, kU32,
        session_drawable_column_45d3a2(self, vector.argument0)};
    case 0x0045D3CC: return {address, kU32,
        session_drawable_row_45d3cc(self, vector.argument0)};
    case 0x00474A70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_window_state_474a70(self)),
        self)};
    case 0x0042FA20:
      destroy_nested_records_42fa20(self, nullptr);
      return {address, kVoid, 0};
    case 0x0042FA40:
      initialize_zero_rectangle_42fa40(self, nullptr);
      return {address, kVoid, 0};
    case 0x00451A07: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_nested_objects_451a07(
            self, nullptr)), self)};
    case 0x0047B2B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_layout_47b2b0(
            self, nullptr)), self)};
    case 0x0044F9EF:
      initialize_nested_global_44f9ef();
      return {address, kVoid, 0};
    case 0x004785E5:
      initialize_layout_global_4785e5();
      return {address, kVoid, 0};
    case 0x0041004D: {
      std::uintptr_t table = 0;
      std::memcpy(&table, object.data() + 0x1cU, sizeof(table));
      const auto source = reinterpret_cast<std::uintptr_t>(
          argument_buffers[0]);
      std::memcpy(reinterpret_cast<void*>(
                      table + vector.argument0 * sizeof(std::uint32_t)),
                  &source, sizeof(source));
      copy_indexed_table_value_41004d(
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
      copy_to_indexed_table_value_410077(
          self, nullptr, vector.argument0, argument_buffers[1],
          vector.argument2);
      return {address, kVoid, 0};
    }
    case 0x0044FA1F: {
      std::size_t byte_count = 0;
      auto* const camera = differential_global_object_4b4250(byte_count);
      if (camera == nullptr || byte_count < 0x0C) return {address, kVoid, 0};
      std::memcpy(camera + 4U, &vector.argument2, sizeof(vector.argument2));
      std::memcpy(camera + 8U, &vector.argument3, sizeof(vector.argument3));
      return {address, kArgumentPointerOffset, pointer_delta(
          reinterpret_cast<std::uintptr_t>(camera_relative_tile_44fa1f(
              static_cast<std::uint16_t*>(argument_buffers[0]),
              vector.argument1)), argument_buffers[0])};
    }
    case 0x0045602B:
      seed_configured_unit_validation_45602b(vector.argument0);
      return {address, kU32,
              validate_configured_unit_identity_45602b(self, nullptr)};
    case 0x004560F0:
      seed_configured_unit_validation_45602b(vector.argument0);
      return {address, kU32,
              validate_configured_unit_holder_4560f0(self, nullptr)};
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
      mark_map_cell_453840(static_cast<std::uint8_t>(vector.argument0),
                          static_cast<std::uint8_t>(vector.argument1));
      reset_grid_cell_dependencies();
      grid_test_object = nullptr;
      return {address, kVoid, 0};
    }
    case 0x0042FAB0:
      initialize_rectangle_42fab0(
          self, vector.argument0, vector.argument1, vector.argument2,
          vector.argument3, vector.argument4, vector.argument5,
          vector.argument6);
      return {address, kVoid, 0};
    case 0x0042FA70: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_rectangle_42fa70(
            self, vector.argument0, vector.argument1, vector.argument2,
            vector.argument3, vector.argument4, vector.argument5,
            vector.argument6)), self)};
    case 0x0040B830: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_seven_dwords_40b830(self)),
        self)};
    case 0x004096F2: return {address, kU32,
        detach_and_destroy_surface_4096f2(self, nullptr)};
    case 0x0040AC82: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_stride_blocks_40ac82(
            self, nullptr, vector.argument0, vector.argument1)), self)};
    case 0x0040FB78:
      reset_nested_u32_cursor_40fb78(self, nullptr);
      return {address, kVoid, 0};
    case 0x0040FBA9:
      read_sequence_words_40fba9(
          self, nullptr, static_cast<std::int32_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x00418AE0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_control_window_418ae0(
            self)), self)};
    case 0x004430B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_identity_object_4430b0(
            self)), self)};
    case 0x00432AA1: return {address, kU8,
        find_stride_twelve_entry_432aa1(self, vector.argument0)};
    case 0x0040D9EE: return {address, kU32,
        any_nonzero_byte_40d9ee(self)};
    case 0x0045D7F4:
      clear_list_state_45d7f4(self);
      return {address, kVoid, 0};
    case 0x00473179:
      clear_six_stride_state_473179(self);
      return {address, kVoid, 0};
    case 0x00406D87: return {address, kU32,
        selector_byte_or_word_406d87(self, vector.argument0)};
    case 0x0040709A: return {address, kU8,
        doubled_selector_byte_40709a(self, vector.argument0,
                                     vector.argument1)};
    case 0x0041DE30: return {address, kU8,
        query_doubled_selector_0_41de30(self, vector.argument0)};
    case 0x0041DE70: return {address, kU8,
        query_doubled_selector_1_41de70(self, vector.argument0)};
    case 0x0041DEB0: return {address, kU8,
        query_doubled_selector_2_41deb0(self, vector.argument0)};
    case 0x0041DEF0: return {address, kU8,
        query_doubled_selector_4_41def0(self, vector.argument0)};
    case 0x0041DF30: return {address, kU8,
        query_doubled_selector_3_41df30(self, vector.argument0)};
    case 0x00407757: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_nondigits_407757(self)), self)};
    case 0x00430A07:
      masked_byte_copy_430a07(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          static_cast<const std::uint8_t*>(argument_buffers[1]),
          vector.argument2, vector.argument3, vector.argument4);
      return {address, kVoid, 0};
    case 0x004742C0: return {address, kU32,
        clamped_progress_4742c0(self, vector.argument0)};
    case 0x00409C47: return {address, kU32,
        nested_allocation_size_409c47(self)};
    case 0x0045C614: return {address, kU8,
        grid_byte_45c614(self, vector.argument0, vector.argument1)};
    case 0x0042F090:
      append_decimal_42f090(static_cast<char*>(argument_buffers[0]),
                            vector.argument1);
      return {address, kVoid, 0};
    case 0x0042E42B:
      transform_palette_bytes_42e42b(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          vector.argument1, vector.argument2, vector.argument3);
      return {address, kVoid, 0};
    case 0x00410506: return {address, kU32,
        import_short_fields_410506(
            self, static_cast<const std::int16_t*>(argument_buffers[0]))};
    case 0x00410470: return {address, kU32,
        export_short_fields_410470(
            self, static_cast<std::uint16_t*>(argument_buffers[0]))};
    case 0x0041ED5C:
      reverse_rows_41ed5c(
          static_cast<std::uint8_t*>(argument_buffers[0]),
          vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x0040D623: return {address, kU8,
        find_triplet_40d623(self, vector.argument0, vector.argument1,
                            vector.argument2)};
    case 0x0041F8E0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_surface_state_41f8e0(self)),
        self)};
    case 0x0040EAB7: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(initialize_text_layout_40eab7(self)),
        self)};
    case 0x0040EC84:
      set_text_surface_color_40ec84(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040ECBC:
      set_text_surface_tail_color_40ecbc(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0040ED36:
      set_text_surface_state_40ed36(
          *static_cast<TextSurfaceColorState*>(self),
          static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x004093EF: return {address, kArgumentPointerOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(copy_record_prefix_4093ef(
            self, static_cast<const std::uint8_t*>(argument_buffers[0]))),
        argument_buffers[0])};
    case 0x0045C57A: return {address, kU8,
        grid_byte_45c57a(self, vector.argument0, vector.argument1)};
    case 0x004731EC: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            clear_six_stride_and_return_4731ec(self)), self)};
    case 0x0044F940: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_and_return_44f940(self)), self)};
    case 0x004032B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            clear_first_u32_and_return_4032b0(self)), self)};
    case 0x00418AC0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_four_and_return_418ac0(self)), self)};
    case 0x00418AA0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(identity_object_418aa0(self)),
        self)};
    case 0x00425A90: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_2cb_and_return_425a90(self)), self)};
    case 0x00406580: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            identity_offset_425_and_return_406580(self)), self)};
    case 0x0042B4B0: return {address, kPtrOffset, pointer_delta(
        reinterpret_cast<std::uintptr_t>(
            set_word_ffff_and_clear_byte_42b4b0(self)), self)};
    case 0x0044F860: return {address, kU32,
        query_word_bit_44f860(self, vector.argument0)};
    case 0x0044F7D0: return {address, kU32,
        query_word_bit_44f7d0(self, vector.argument0)};
    case 0x004036A0:
      exchange_u32_4036a0(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00472B60:
      dispatch_vtable_38_472b60(self, vector.argument0);
      return {address, kVoid, 0};
    case 0x00462987:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_window_message_462987(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EA3D:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_46ea3d(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EB1A:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_46eb1a(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046EE94:
      forward_special_return = vector.argument1;
      forward_fallback_return = vector.argument2;
      return {address, kU32, forward_nested_message_46ee94(
          self, vector.argument0, vector.argument1, vector.argument2)};
    case 0x0046CFC3:
      forward_fallback_return = vector.argument5;
      return {address, kU32, static_cast<std::uint32_t>(
          compare_via_context_46cfc3(
              vector.argument0, vector.argument1,
              static_cast<const std::uint32_t*>(argument_buffers[2])))};
    case 0x004031E8:
      return {address, kU32,
              selection_state_allowed_4031e8(self, vector.argument0)};
    case 0x00403380:
      repeat_callback_403380(
          vector.argument0, vector.argument1,
          static_cast<std::int32_t>(vector.argument2), &callback_403380);
      return {address, kVoid, 0};
    case 0x00481720: {
      static constexpr std::array<StartupCallback481720, 4> callbacks = {
          &callback_481720, &callback_481720,
          &callback_481720, &callback_481720};
      std::memcpy(argument_buffers[0], callbacks.data(), sizeof(callbacks));
      const std::array<std::size_t, 3> range_ends = {16, 8, 0};
      const auto range_end = vector.argument2 < range_ends.size()
                                 ? range_ends[vector.argument2]
                                 : 0;
      callback_count_481720 = 0;
      invoke_startup_callback_range_481720(
          reinterpret_cast<const StartupCallback481720*>(
              argument_buffers[0]),
          reinterpret_cast<const StartupCallback481720*>(
              static_cast<std::uint8_t*>(argument_buffers[0]) + range_end));
      std::memset(argument_buffers[0], 0, 16);
      return {address, kVoid, 0};
    }
    case 0x00481600: {
      StartupCallbackTable481600 state;
      if (vector.argument0 == 0) state.optional_4bd894 = &callback_481600;
      for (const std::size_t offset : {0U, 2U, 5U, 10U}) {
        state.initializers_48b000[offset] = &callback_481600;
      }
      state.initializers_48b120[0] = &callback_481600;
      state.initializers_48b120[2] = &callback_481600;
      callback_count_481600 = 0;
      invoke_startup_initializers_481600(state);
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
      const auto fold = vector.argument2 >= 4 ? &fold_ascii_481750 : nullptr;
      return {address, kU32, static_cast<std::uint32_t>(
          compare_case_insensitive_481750(
              static_cast<const std::uint8_t*>(argument_buffers[0]),
              static_cast<const std::uint8_t*>(argument_buffers[0]) + 4,
              fold))};
    }
    case 0x0040E2C0:
      dispatch_vtable_04_args3_40e2c0(
          self, vector.argument0, vector.argument1, vector.argument2);
      return {address, kVoid, 0};
    case 0x00442613:
      initialize_unit_record_42613(
          self, static_cast<std::uint8_t>(vector.argument0));
      return {address, kVoid, 0};
    case 0x0046DBFC:
      dispatch_vtable_10_46dbfc(self);
      return {address, kVoid, 0};
    case 0x00480580:
      return {address, kU32, optional_callback_480580()};
    case 0x0040BEB8: {
      const auto entry = small_record_entry_40beb8(vector.argument0);
      return {address, kPtrModuleOffset,
              entry == 0 ? 0U : entry - 0x00400000U};
    }
    case 0x0047980D: return {address, kU32,
        rebuild_action_identity_table_47980d(vector.argument0)};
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
      auto* const storage = caocao::native::global_state_4b0770();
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
      callback_count_480580 = 0;
      caocao::native::set_callback_480580(&callback_480580);
    }
    if (vector.address == 0x00403380U) callback_count_403380 = 0;
    if (vector.address == 0x00416DFAU) {
      caocao::native::set_differential_global_value(
          0x004ac63cU, vector.argument0);
    }
    if (vector.address == 0x00477ADCU) {
      seed_record_identity_search_477adc(vector.argument0);
    }
    if (vector.address == 0x00407907U) {
      seed_condition_action_407907(vector.argument1);
    }
    if (vector.address == 0x0043E480U ||
        vector.address == 0x0043E48FU ||
        vector.address == 0x0043E4BEU) {
      caocao::native::seed_differential_unit_records_4b2c50(
          static_cast<std::uint8_t>(vector.argument0));
    }
    if (vector.address == 0x0043E480U) {
      caocao::native::fixed_exit_registration_entry() =
          &capture_exit_registration;
      exit_registration_value = 0;
    }
    if (vector.address == 0x0047980DU) {
      caocao::native::seed_differential_unit_records_4b2c50(0U);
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
              caocao::native::differential_unit_record_4b2c50(index);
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
             globals.value_4bc014, globals.value_4bcb88,
             globals.value_48ecd4, globals.value_4bcc48,
             globals.value_4abf98, globals.value_4abf9c,
             globals.value_4af4bc}) {
      std::cout << std::setw(8) << value;
    }
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_498074);
    std::cout << std::setw(8) << globals.value_4ae4c0;
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_497ae0);
    std::cout << std::setw(8) << globals.value_492e20;
    std::cout << std::setw(8) << globals.value_492e08;
    std::cout << std::setw(8) << globals.value_4ae4bc;
    std::cout << std::setw(8) << globals.value_4b69b0;
    std::cout << std::setw(8) << globals.value_4b69b4;
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_4b0770);
    std::cout << std::setw(4) << static_cast<unsigned>(
        globals.value_4b0772);
    for (const std::uint8_t value : {
             globals.value_4ae4b8, globals.value_4aab90,
             globals.value_4aeb48, globals.value_4aab78,
             globals.value_4af4b8, globals.value_4ae4d8,
             globals.value_4af4a0, globals.value_4aeb60,
             globals.value_4af488, globals.value_4a1120}) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    std::cout << std::setw(8) << globals.value_498070;
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_4b422c);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_4b422d);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_4ac63c);
    std::cout << std::setw(2) << static_cast<unsigned>(globals.value_4bcc3c);
    std::cout << std::setw(8) << globals.value_4bccd0;
    std::cout << std::setw(8) << globals.value_4bd004;
    for (const std::uint8_t value :
         globals.fixed_six_stride_state_4b6930) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    for (const std::uint8_t value :
         globals.fixed_text_layout_state_492f38) {
      std::cout << std::setw(2) << static_cast<unsigned>(value);
    }
    if (vector.address == 0x00416DFAU) {
      std::cout << std::setw(8)
                << caocao::native::flag_word_4b3d10();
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
      for (const std::uint8_t value : wrapper.state_4ac538) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.state_4ac640) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.window_state_4b69b8) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.field_state_4b6028) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.zero_state_496f38) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.string_state_497a78) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.surface_state_497aa0) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.surface_state_497fb0) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : wrapper.state_4b3d08) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
    }
    if (vector.address == 0x0043E480U ||
        vector.address == 0x0043E48FU ||
        vector.address == 0x0043E4BEU) {
      std::size_t unit_record_bytes = 0;
      const auto* const unit_records =
          caocao::native::differential_unit_records_4b2c50(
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
      std::cout << std::setw(8) << callback_count_480580;
    }
    if (vector.address == 0x00403380U) {
      std::cout << std::setw(8) << callback_count_403380;
    }
    if (vector.address == 0x00481720U) {
      std::cout << std::setw(8) << callback_count_481720;
    }
    if (vector.address == 0x00481600U) {
      std::cout << std::setw(8) << callback_count_481600;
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
    std::cout << std::setw(8) << renderer.surface_width_4b9220;
    std::cout << std::setw(8) << renderer.surface_height_4b9ae0;
    std::cout << std::setw(8) << renderer.surface_mode_4b88b8;
    std::cout << std::setw(8) << renderer.surface_mask_4b8278;
    std::cout << std::setw(8) << renderer.primary_surface_state_4ba3e0;
    std::cout << std::setw(8) << renderer.secondary_surface_state_4b75c0;
    std::cout << std::setw(8) << renderer.primary_color_4b9c70;
    std::cout << std::setw(8) << renderer.primary_tail_color_4b93b8;
    std::cout << std::setw(8) << renderer.secondary_color_4b80e8;
    std::cout << std::setw(8) << renderer.secondary_tail_color_4b8408;
    std::cout << std::setw(8) << renderer.clip_left_4bd120;
    std::cout << std::setw(8) << renderer.clip_top_4bd124;
    std::cout << std::setw(8) << renderer.clip_right_4bd128;
    std::cout << std::setw(8) << renderer.clip_bottom_4bd12c;
    std::cout << std::setw(8) << renderer.vertical_orientation_4b8a48;
    std::cout << std::setw(8) << renderer.draw_base_4ba21c;
    if (vector.address == 0x0047D38DU) {
      for (const std::uint8_t byte : renderer.draw_palette_block_4bd060) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      std::cout << std::setw(8) << renderer.draw_palette_count_4bd760;
    }
    if (vector.address == 0x0047D723U) {
      for (const std::uint8_t byte : renderer.palette_bitmask_4b78e8) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
    }
    if (vector.address == 0x00483790U ||
        vector.address == 0x004837D0U ||
        vector.address == 0x004834D0U ||
        vector.address == 0x004839B0U) {
      for (const std::uint8_t byte :
           renderer.text_conversion_block_4bcde8) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      for (const std::uint8_t byte :
           renderer.text_case_mapping_4bcef0) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte);
      }
      for (const std::uint32_t value : {
               renderer.text_codepage_4bcff0,
               renderer.text_wide_encoding_4bd884,
               renderer.text_default_char_4bcff4,
               renderer.text_lead_byte_1_4bcff8,
               renderer.text_lead_byte_2_4bcffc,
               renderer.text_lead_byte_3_4bd000,
               renderer.text_mapping_api_mode_4bd018,
               renderer.text_string_type_api_mode_4bd020}) {
        std::cout << std::setw(8) << value;
      }
    }
    if (vector.address == 0x00426EFEU) {
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint8_t value : lookup.state_slots_49efb0) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
    }
    if (vector.address == 0x00479694U ||
        vector.address == 0x0047980DU) {
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint32_t value : lookup.dword_table_4b6cf0) {
        std::cout << std::setw(8) << value;
      }
    }
    if (vector.address == 0x00482F90U) {
      for (const std::uint8_t value :
           renderer.text_conversion_block_4bcde8) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      const auto lookup = caocao::native::game_lookup_table_snapshot();
      for (const std::uint16_t value : lookup.font_mask_words_49159a) {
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
      for (const std::uint8_t value : status.state_bytes_49efb0) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : status.age_bytes_498060) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (const std::uint8_t value : status.objects_49cf68) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      std::cout << std::setw(4) << status.selected_word_49cee4;
      if (vector.address == 0x00427E77U ||
          vector.address == 0x00427C37U) {
        for (std::size_t index = 0; index < globals.value_498074; ++index) {
          std::cout << std::setw(8)
                    << status.selected_object_offsets_49efc0[index];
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
                << caocao::native::global_object_count_4b68c8();
    }
    if (vector.address == 0x004785E5U) {
      std::size_t byte_count = 0;
      const auto* const object_bytes =
          caocao::native::differential_global_object_4b6c78(byte_count);
      for (std::size_t index = 0; index < byte_count; ++index) {
        std::cout << std::setw(2)
                  << static_cast<unsigned>(object_bytes[index]);
      }
      std::cout << std::setw(8)
                << caocao::native::global_object_count_4b68c8();
    }
    if (vector.address == 0x0043C738U) {
      std::cout << action_availability_events_43c738;
    }
    if (vector.address == 0x0043C7D6U) {
      std::cout << action_availability_events_43c7d6;
    }
    if (vector.address == 0x0043C975U) {
      std::cout << action_availability_events_43c975;
    }
    if (vector.address == 0x0045AA5C) {
      std::cout << action_command_events_45aa5c;
    }
    if (vector.address == 0x0045ADE5) {
      std::cout << action_area_events_45ade5;
    }
    if (vector.address == 0x004150E7) {
      std::cout << action_dispatch_events_4150e7;
    }
    if (is_action_command_handler_vector_41(vector.address)) {
      for (const std::uint8_t value :
           caocao::native::wrapper_global_state_snapshot().state_4b3d08) {
        std::cout << std::setw(2) << static_cast<unsigned>(value);
      }
      for (std::size_t index = 0; index < 0x30U; ++index) {
        std::cout << std::setw(2) << static_cast<unsigned>(
            caocao::native::global_state_4b0770()[index]);
      }
      std::cout << action_handler_events_41;
    }
    std::cout << '\n';
  }
  return 0;
}
