#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace map_selection_interaction_test_support {

struct Vector {
  std::string name;
  std::uint8_t initialization_flags{};
  std::uint8_t coordinate_x{};
  std::uint8_t coordinate_y{};
  std::uint8_t mode{};
  std::uint8_t selected_index{};
  std::uint8_t edge_state{};
  std::uint8_t unit_index{};
  std::vector<std::uint32_t> interactions;
  std::vector<std::uint32_t> timing;
  std::vector<std::pair<std::uint8_t, std::uint8_t>> coordinates;
  std::vector<std::uint8_t> occupants;
  std::array<std::uint8_t, 0x73> configurations{};
  std::vector<std::uint8_t> cells;
  std::array<std::uint8_t, 0x73> unit_groups{};
  std::array<std::uint32_t, 0x73> identities{};
  std::vector<std::uint32_t> map_states;
  std::uint8_t visible{};
};

struct Result {
  std::string trace;
  std::array<std::uint8_t, 2> coordinate{};
  std::uint8_t initialization_flags{};
  std::uint8_t edge_state{};
  std::uint8_t unit_index{};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& value, char separator) {
  std::vector<std::string> result;
  std::stringstream stream(value);
  std::string item;
  while (std::getline(stream, item, separator)) {
    if (!item.empty()) result.push_back(item);
  }
  return result;
}

inline std::vector<std::uint32_t> parse_values(const std::string& value) {
  std::vector<std::uint32_t> result;
  for (const auto& item : split(value, ',')) result.push_back(parse_hex(item));
  return result;
}

inline std::vector<std::pair<std::uint8_t, std::uint8_t>> parse_pairs8(
    const std::string& value) {
  std::vector<std::pair<std::uint8_t, std::uint8_t>> result;
  for (const auto& item : split(value, ',')) {
    const auto delimiter = item.find(':');
    result.emplace_back(
        static_cast<std::uint8_t>(parse_hex(item.substr(0, delimiter))),
        static_cast<std::uint8_t>(parse_hex(item.substr(delimiter + 1))));
  }
  return result;
}

inline void parse_indexed(
    const std::string& value, std::uint8_t* output, std::size_t count) {
  for (const auto& pair : parse_pairs8(value)) {
    if (pair.first < count) output[pair.first] = pair.second;
  }
}

inline void parse_identities(const std::string& value,
                             std::array<std::uint32_t, 0x73>& output) {
  for (const auto& item : split(value, ',')) {
    const auto delimiter = item.find(':');
    const auto index = static_cast<std::uint8_t>(
        parse_hex(item.substr(0, delimiter)));
    if (index < output.size())
      output[index] = parse_hex(item.substr(delimiter + 1));
  }
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (const auto item : parse_values(value))
    result.push_back(static_cast<std::uint8_t>(item));
  return result;
}

inline std::uint8_t parse_optional_byte(std::istringstream& row) {
  std::string value;
  if (!(row >> value)) return 0U;
  return static_cast<std::uint8_t>(parse_hex(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 16> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.initialization_flags =
        static_cast<std::uint8_t>(parse_hex(fields[0]));
    vector.coordinate_x = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.mode = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.selected_index = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.edge_state = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.unit_index = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.interactions = parse_values(fields[7]);
    vector.timing = parse_values(fields[8]);
    vector.coordinates = parse_pairs8(fields[9]);
    vector.occupants = parse_bytes(fields[10]);
    parse_indexed(fields[11], vector.configurations.data(),
                  vector.configurations.size());
    vector.cells = parse_bytes(fields[12]);
    parse_indexed(fields[13], vector.unit_groups.data(),
                  vector.unit_groups.size());
    parse_identities(fields[14], vector.identities);
    vector.map_states = parse_values(fields[15]);
    vector.visible = parse_optional_byte(row);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::uint32_t next_or_last(
    const std::vector<std::uint32_t>& values, std::size_t& index) {
  if (values.empty()) return 0U;
  const auto value = values[index < values.size() ? index : values.size() - 1U];
  if (index + 1U < values.size()) ++index;
  return value;
}

inline std::uint8_t next_or_last_byte(
    const std::vector<std::uint8_t>& values, std::size_t& index) {
  if (values.empty()) return 0U;
  const auto value = values[index < values.size() ? index : values.size() - 1U];
  if (index + 1U < values.size()) ++index;
  return value;
}

struct Context {
  const Vector* active{};
  std::string trace;
  std::size_t interaction_index{};
  std::size_t timing_index{};
  std::size_t coordinate_index{};
  std::size_t occupant_index{};
  std::size_t cell_index{};
  std::size_t map_state_index{};
  std::array<std::uint8_t, 2> cursor{};
  std::array<std::uint8_t, 4> cell{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t unit_index_from_pointer(const void* pointer) {
  const auto base = reinterpret_cast<std::uintptr_t>(
      caocao::native::differential_unit_record_4b2c50(0U));
  return static_cast<std::uint8_t>(
      (reinterpret_cast<std::uintptr_t>(pointer) - base) / 0x24U);
}

inline bool static_cursor(const void* object) {
  return object == caocao::native::map_selection_coordinate_4b4244();
}

inline std::uintptr_t __fastcall initialize(void* object) noexcept {
  context().trace += static_cursor(object) ? "init:static;" : "init:scratch;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline std::int32_t __cdecl register_exit(std::uint32_t callback) noexcept {
  context().trace += callback == 0x004544CEU ? "exit:4544ce;" : "exit:other;";
  return 0;
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  context().trace += "send:" + std::to_string(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      std::to_string(message) + ':' + std::to_string(wparam) + ':' +
      std::to_string(lparam) + ';';
  return 0;
}

inline void __fastcall refresh_state(void*, void*) noexcept {
  context().trace += "refresh-state;";
}

inline void __fastcall refresh_cursor_function(void*, void*) noexcept {
  context().trace += "refresh-cursor;";
}

inline const std::uint8_t* __fastcall update_cursor(void*) noexcept {
  const auto& values = context().active->coordinates;
  if (!values.empty()) {
    const auto& value = values[context().coordinate_index < values.size()
        ? context().coordinate_index : values.size() - 1U];
    context().cursor = {value.first, value.second};
    if (context().coordinate_index + 1U < values.size())
      ++context().coordinate_index;
  } else {
    context().cursor = {0xFFU, 0xFFU};
  }
  context().trace += "update:" + hex2(context().cursor[0]) + ':' +
      hex2(context().cursor[1]) + ';';
  return context().cursor.data();
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().trace += "copy:" + hex2(source[0]) + ':' +
      hex2(source[1]) + ';';
  return destination;
}

inline std::uint8_t __cdecl occupant(const std::uint8_t* coordinate) noexcept {
  const auto value = next_or_last_byte(
      context().active->occupants, context().occupant_index);
  context().trace += "occupant:" + hex2(coordinate[0]) + ':' +
      hex2(coordinate[1]) + ':' + hex2(value) + ';';
  return value;
}

inline std::uint32_t __cdecl interaction_code() noexcept {
  const auto value = next_or_last(
      context().active->interactions, context().interaction_index);
  context().trace += "query:" + std::to_string(value) + ';';
  return value;
}

inline void __cdecl pump_message() noexcept {
  context().trace += "pump;";
}

inline std::uint32_t __fastcall map_state(void*, void*) noexcept {
  const auto value = next_or_last(
      context().active->map_states, context().map_state_index);
  context().trace += "map-state:" + std::to_string(value) + ';';
  return value;
}

inline std::uint32_t __fastcall timing_ready(const void*, void*) noexcept {
  const auto value = next_or_last(
      context().active->timing, context().timing_index);
  context().trace += "timing:" + std::to_string(value) + ';';
  return value;
}

inline void __fastcall increment_record(std::uint8_t*) noexcept {
  context().trace += "increment;";
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().trace += "refresh-map;";
}

inline void __cdecl start_delay(std::int32_t amount) noexcept {
  context().trace += "delay:" + std::to_string(amount) + ';';
}

inline std::uint8_t __fastcall unit_configuration(
    const void* record, void*) noexcept {
  const auto index = unit_index_from_pointer(record);
  context().trace += "config:" + hex2(index) + ';';
  return context().active->configurations[index];
}

inline std::uint32_t __fastcall lookup_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  context().trace += "lookup:" + std::to_string(offset) + ':' +
      std::to_string(first_index) + ':' + std::to_string(count) + ';';
  context().cell[0] = next_or_last_byte(
      context().active->cells, context().cell_index);
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().cell.data()));
}

inline void __fastcall reset_panel(void* record, void*) noexcept {
  context().trace += "reset:" + hex2(unit_index_from_pointer(record)) + ';';
}

inline void __fastcall render_panel(
    void* record, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  context().trace += "render:" + hex2(unit_index_from_pointer(record)) + ':' +
      hex2(mode) + ':' + hex2(unit_index) + ':' + hex2(selected_index) + ';';
}

inline std::uint32_t __fastcall unit_flag(
    const void* record, void*) noexcept {
  const auto index = unit_index_from_pointer(record);
  const auto value = context().active->unit_groups[index];
  context().trace += "flag:" + hex2(index) + ':' + hex2(value) + ';';
  return value;
}

inline std::int32_t __stdcall is_visible(void* window) noexcept {
  context().trace += "visible:" + std::to_string(
      reinterpret_cast<std::uintptr_t>(window)) + ';';
  return context().active->visible;
}

inline std::uint32_t __fastcall action_identity(const void* record) noexcept {
  const auto index = unit_index_from_pointer(record);
  const auto value = context().active->identities[index];
  context().trace += "identity:" + hex2(index) + ':' +
      std::to_string(value) + ';';
  return value;
}

inline void __cdecl select_identity(std::uint32_t identity) noexcept {
  context().trace += "select:" + std::to_string(identity) + ';';
}

inline Result run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.trace.clear();
  current.interaction_index = 0;
  current.timing_index = 0;
  current.coordinate_index = 0;
  current.occupant_index = 0;
  current.cell_index = 0;
  current.map_state_index = 0;
  current.cursor = {0xFFU, 0xFFU};
  current.cell = {0U, 0U, 0U, 0U};

  seed_differential_unit_records_4b2c50(0U);
  set_differential_global_value(0x004B422CU, 0x140AU);
  set_game_window_handle_4b6a68(0x12345678U);
  set_secondary_window_handle_4b7508(0x87654321U);
  set_map_selection_state_4541a9(
      vector.initialization_flags, vector.coordinate_x,
      vector.coordinate_y, vector.edge_state, vector.unit_index);

  reset_map_selection_interaction_dependencies();
  auto& hooks = map_selection_interaction_dependencies();
  hooks.initialize_pair_45f710 = &initialize;
  hooks.register_exit_481100 = &register_exit;
  hooks.send_message = &send_message;
  hooks.refresh_map_state_453e32 = &refresh_state;
  hooks.refresh_cursor_453ea8 = &refresh_cursor_function;
  hooks.update_cursor_454003 = &update_cursor;
  hooks.copy_coordinates_4065a0 = &copy_coordinates;
  hooks.occupant_435884 = &occupant;
  hooks.interaction_code_42c56b = &interaction_code;
  hooks.pump_message_47eac4 = &pump_message;
  hooks.map_interaction_state_454709 = &map_state;
  hooks.timing_ready_42f7f0 = &timing_ready;
  hooks.increment_record_05_406730 = &increment_record;
  hooks.refresh_map_region_453b13 = &refresh_map;
  hooks.start_delay_42c4cb = &start_delay;
  hooks.unit_configuration_418c90 = &unit_configuration;
  hooks.lookup_container_47fa40 = &lookup_container;
  hooks.reset_panel_44049e = &reset_panel;
  hooks.render_panel_4404bd = &render_panel;
  hooks.unit_flag_406710 = &unit_flag;
  hooks.is_window_visible = &is_visible;
  hooks.action_identity_45f670 = &action_identity;
  hooks.select_action_identity_479795 = &select_identity;

  std::array<std::uint8_t, 0x1B88> object{};
  const auto* const returned = select_map_interaction_4541a9(
      object.data(), nullptr, vector.mode, vector.selected_index);
  Result result;
  result.trace = current.trace;
  result.coordinate = {
      map_selection_coordinate_4b4244()[0],
      map_selection_coordinate_4b4244()[1]};
  result.initialization_flags = map_selection_initialization_flags_4b4240();
  result.edge_state = map_selection_edge_state_4b4234();
  result.unit_index = map_selection_unit_index_4b5dd8();
  if (returned[0] != result.coordinate[0] ||
      returned[1] != result.coordinate[1]) {
    result.trace += "return-mismatch;";
  }

  reset_map_selection_interaction_dependencies();
  set_map_selection_state_4541a9(0U, 0U, 0U, 0U, 0U);
  set_game_window_handle_4b6a68(0U);
  set_secondary_window_handle_4b7508(0U);
  set_differential_global_value(0x004B422CU, 0U);
  current.active = nullptr;
  return result;
}

inline std::string format(const Vector& vector, const Result& result) {
  return "name=" + vector.name + " trace=" + result.trace +
      " state=" + hex2(result.coordinate[0]) + ':' +
      hex2(result.coordinate[1]) + " flags=" +
      hex2(result.initialization_flags) + " edge=" +
      hex2(result.edge_state) + " unit=" + hex2(result.unit_index);
}

}  // namespace map_selection_interaction_test_support
