#pragma once

#include <caocao/native/complete_action_unit_update.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace complete_action_unit_update_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint8_t unit_flags = 0U;
  std::uint8_t byte4 = 0U;
  std::uint8_t index8 = 0xFFU;
  std::uint8_t unit_configuration = 2U;
  std::uint8_t unit_status = 0U;
  std::uint8_t status_mask = 0U;
  std::uint8_t score = 0U;
  std::uint8_t action_flag = 0U;
  std::uint8_t selected_status = 0U;
  std::uint8_t selected_configuration = 2U;
  std::uint8_t unit_x = 6U;
  std::uint8_t unit_y = 7U;
  std::uint8_t saved_x = 9U;
  std::uint8_t saved_y = 10U;
  std::uint32_t identity = 0U;
  std::uint8_t alternate_configuration = 2U;
  std::vector<std::uint8_t> range_returns;
  std::uint8_t chosen = 0xFFU;
  std::uint8_t matched = 0xFFU;
  std::uint8_t boundary_x = 0x44U;
  std::uint8_t boundary_y = 0x55U;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x50> unit{};
  std::array<std::uint8_t, 8U * 0x24U> records{};
  ActionRangeSelectionState state{};
  std::uint32_t route_marker = 0xFFFFFFFFU;
  std::uint32_t special_flag = 0U;
  std::size_t range_index = 0U;
  std::array<std::uint8_t, 4> path_buffer{0x11U, 0U, 0U, 0U};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t parse_byte(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}

inline std::uint32_t parse_dword(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex_byte(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << (value & 0xFFU);
  return output.str();
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::array<std::string, 21> fields{};
    for (auto& field : fields) std::getline(row, field, '\t');
    Vector vector;
    vector.name = fields[0];
    vector.unit_flags = parse_byte(fields[1]);
    vector.byte4 = parse_byte(fields[2]);
    vector.index8 = parse_byte(fields[3]);
    vector.unit_configuration = parse_byte(fields[4]);
    vector.unit_status = parse_byte(fields[5]);
    vector.status_mask = parse_byte(fields[6]);
    vector.score = parse_byte(fields[7]);
    vector.action_flag = parse_byte(fields[8]);
    vector.selected_status = parse_byte(fields[9]);
    vector.selected_configuration = parse_byte(fields[10]);
    vector.unit_x = parse_byte(fields[11]);
    vector.unit_y = parse_byte(fields[12]);
    vector.saved_x = parse_byte(fields[13]);
    vector.saved_y = parse_byte(fields[14]);
    vector.identity = parse_dword(fields[15]);
    vector.alternate_configuration = parse_byte(fields[16]);
    if (!fields[17].empty()) {
      std::istringstream values(fields[17]);
      std::string value;
      while (std::getline(values, value, ':')) {
        vector.range_returns.push_back(parse_byte(value));
      }
    }
    vector.chosen = parse_byte(fields[18]);
    vector.matched = parse_byte(fields[19]);
    vector.boundary_x = parse_byte(fields[20]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::uint8_t* record(std::uint32_t index) {
  return context().records.data() + index * 0x24U;
}

inline const std::uint8_t* object_record(const void* object) {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto* const begin = context().records.data();
  const auto* const end = begin + context().records.size();
  if (bytes < begin || bytes >= end) return nullptr;
  return bytes;
}

inline std::string record_name(const void* object) {
  const auto* const bytes = object_record(object);
  if (bytes == nullptr) return "u";
  return "r" + std::to_string(
                   (bytes - context().records.data()) / 0x24U);
}

inline const std::uint8_t* __cdecl unit_record(std::uint32_t index) noexcept {
  return record(index);
}

inline const std::uint8_t* __cdecl alternate_record() noexcept {
  return record(7U);
}

inline void* __fastcall pointer_self(void* object, void*) noexcept {
  event("self");
  return object;
}

inline std::uint32_t __fastcall mask_is_set(
    const void* object, void*, std::uint32_t mask) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto result = (bytes[0x0D] & mask) == mask ? 1U : 0U;
  event("mask=" + record_name(object) + ":" + hex_byte(mask) + ":" +
        std::to_string(result));
  return result;
}

inline std::uint8_t __fastcall adjusted_score(
    const std::uint32_t*) noexcept {
  event("score=" + hex_byte(context().vector->score));
  return context().vector->score;
}

inline void __cdecl store_identity(std::uint32_t identity) noexcept {
  event("identity=" + hex_byte(identity));
}

inline std::uint8_t __fastcall configuration(
    const void* object, void*) noexcept {
  const auto value = static_cast<const std::uint8_t*>(object)[0x0C];
  event("config=" + record_name(object) + ":" + hex_byte(value));
  return value;
}

inline std::uint8_t __fastcall read_status(
    const void* object, void*) noexcept {
  const auto value = static_cast<const std::uint8_t*>(object)[0x0E];
  event("status=" + record_name(object) + ":" + hex_byte(value));
  return value;
}

inline void __fastcall store_status(
    void* object, void*, std::uint32_t value) noexcept {
  event("store-status=" + hex_byte(value));
  if ((value & 0xFFU) <= 7U) {
    static_cast<std::uint8_t*>(object)[0x0E] =
        static_cast<std::uint8_t>(value);
  }
}

inline std::uint32_t __fastcall test_status_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  const auto value = static_cast<const std::uint8_t*>(object)[0x1E];
  const auto result = (value & mask) != 0U ? 1U : 0U;
  event("status-mask=" + hex_byte(mask) + ":" + std::to_string(result));
  return result;
}

inline std::uint32_t __fastcall is_friendly(
    const void* object, void*) noexcept {
  const auto result =
      static_cast<const std::uint8_t*>(object)[4] < 0x23U ? 1U : 0U;
  event("friendly=" + std::to_string(result));
  return result;
}

inline const std::uint8_t* __fastcall coordinates(
    const void* object, void*) noexcept {
  const auto* const value = static_cast<const std::uint8_t*>(object) + 6U;
  event("coordinate=" + record_name(object) + ":" + hex_byte(value[0]) + "," +
        hex_byte(value[1]));
  return value;
}

inline std::uint8_t* __cdecl copy_pair(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy=" + hex_byte(source[0]) + "," + hex_byte(source[1]) + "=" +
        hex_byte(destination[0]) + "," + hex_byte(destination[1]));
  return destination;
}

inline std::uint16_t* __cdecl copy_word(
    const void* object, std::uint16_t* output) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  output[0] = static_cast<std::uint16_t>(
      bytes[9] | (static_cast<std::uint16_t>(bytes[10]) << 8U));
  event("word=" + hex_byte(bytes[9]) + "," + hex_byte(bytes[10]));
  return output;
}

inline void __fastcall rebuild_scope(
    void*, void*, std::uint32_t ignored) noexcept {
  event("rebuild=" + hex_byte(ignored));
}

inline void __cdecl fill_area(
    const std::uint8_t* coordinate, std::int32_t amount,
    std::uint8_t unit_index) noexcept {
  event("fill=" + hex_byte(coordinate[0]) + "," + hex_byte(coordinate[1]) +
        ":" + std::to_string(amount) + ":" + hex_byte(unit_index));
}

inline std::uint8_t __fastcall propagate_range(
    void*, void*, const std::uint8_t* coordinate, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t reference_x,
    std::uint8_t reference_y, std::int32_t adjacency_mode) noexcept {
  auto& current = context();
  const auto result = current.range_index < current.vector->range_returns.size()
                          ? current.vector->range_returns[current.range_index++]
                          : std::uint8_t{0xFFU};
  event("range=" + hex_byte(coordinate[0]) + "," + hex_byte(coordinate[1]) +
        ":" + hex_byte(budget) + ":" + hex_byte(flags) + ":" +
        hex_byte(reference_x) + "," + hex_byte(reference_y) + ":" +
        std::to_string(adjacency_mode) + "=" + hex_byte(result));
  return result;
}

inline std::uint8_t* __fastcall search_path(
    const void*, void*, const std::uint8_t* target,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize_mode) noexcept {
  event("path=" + hex_byte(target[0]) + "," + hex_byte(target[1]) + ":" +
        hex_byte(start[0]) + "," + hex_byte(start[1]) + ":" +
        hex_byte(budget) + ":" + hex_byte(finalize_mode));
  return context().path_buffer.data();
}

inline void __fastcall restore_route(
    void*, void*, std::uint8_t budget) noexcept {
  event("restore=" + hex_byte(budget));
}

inline void __fastcall commit_move(void*, void*) noexcept {
  event("commit");
}

inline std::uint32_t __fastcall neighbor_decision(void*, void*) noexcept {
  event("neighbor");
  return 1U;
}

inline void __fastcall select_neighbor(void*, void*) noexcept {
  event("select-neighbor");
}

inline void __fastcall update_panel(
    void*, void*, std::uint8_t mode, std::uint8_t unit_index,
    std::uint8_t selected_index) noexcept {
  event("panel=" + hex_byte(mode) + ":" + hex_byte(unit_index) + ":" +
        hex_byte(selected_index));
}

inline void __fastcall start_field(
    FieldActionState*, void*, std::uint8_t action) noexcept {
  event("field=" + hex_byte(action));
}

inline void __fastcall set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  bytes[0x0D] = static_cast<std::uint8_t>(bytes[0x0D] | (bits & 0xFFU));
  event("bits=" + hex_byte(bits));
}

inline void __cdecl clear_route_marker() noexcept {
  context().route_marker = 0U;
  event("clear-route");
}

inline void __cdecl mark_special_action() noexcept {
  context().special_flag = 1U;
  event("special");
}

inline ActionRangeSelectionState& selection_state() noexcept {
  return context().state;
}

inline void install() {
  complete_action_unit_dependencies() = {
      &pointer_self,
      &mask_is_set,
      &adjusted_score,
      &store_identity,
      &unit_record,
      &alternate_record,
      &configuration,
      &read_status,
      &store_status,
      &test_status_mask,
      &is_friendly,
      &coordinates,
      &copy_pair,
      &copy_word,
      &rebuild_scope,
      &fill_area,
      &propagate_range,
      &search_path,
      &restore_route,
      &commit_move,
      &neighbor_decision,
      &select_neighbor,
      &update_panel,
      &start_field,
      &set_bits,
      &clear_route_marker,
      &mark_special_action,
      &selection_state,
  };
}

inline void prepare(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  current.unit[4] = vector.byte4;
  current.unit[6] = vector.unit_x;
  current.unit[7] = vector.unit_y;
  current.unit[8] = vector.index8;
  current.unit[9] = vector.saved_x;
  current.unit[10] = vector.saved_y;
  current.unit[0x0C] = vector.unit_configuration;
  current.unit[0x0D] = vector.unit_flags;
  current.unit[0x0E] = vector.unit_status;
  current.unit[0x1E] = vector.status_mask;
  current.unit[0x00] = static_cast<std::uint8_t>(vector.identity);
  current.unit[0x01] = static_cast<std::uint8_t>(vector.identity >> 8U);
  current.unit[0x02] = static_cast<std::uint8_t>(vector.identity >> 16U);
  current.unit[0x03] = static_cast<std::uint8_t>(vector.identity >> 24U);

  record(0U)[6] = 1U;
  record(0U)[7] = 2U;
  if (vector.index8 < 8U) {
    auto* const selected = record(vector.index8);
    selected[6] = 3U;
    selected[7] = 4U;
    selected[9] = 0x21U;
    selected[10] = 0x22U;
    selected[0x0C] = vector.selected_configuration;
    selected[0x0E] = vector.selected_status;
  }
  record(7U)[6] = 5U;
  record(7U)[7] = 6U;
  record(7U)[0x0C] = vector.alternate_configuration;
  record(7U)[0x0E] = 2U;

  current.state.action_scope_flag = vector.action_flag;
  current.state.selected_coordinate = {0x70U, 0x71U};
  current.state.boundary_coordinate = {vector.boundary_x, vector.boundary_y};
  current.state.matched_candidate = vector.matched;
  current.state.chosen_action = vector.chosen;
  current.state.max_score = 0x33U;
  current.route_marker = 0xFFFFFFFFU;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  prepare(vector);
  install();
  complete_action_unit_update(current.unit.data(), nullptr);
  reset_complete_action_unit_dependencies();
  const auto& unit = current.unit;
  const auto& state = current.state;
  return "name=" + vector.name + " events=" + current.events + "unit=" +
         hex_byte(unit[0x0D]) + "," + hex_byte(unit[4]) + "," +
         hex_byte(unit[8]) + "," + hex_byte(unit[0x0C]) + "," +
         hex_byte(unit[0x0E]) + "," + hex_byte(unit[0x1E]) + " state=" +
         hex_byte(state.selected_coordinate[0]) + "," +
         hex_byte(state.selected_coordinate[1]) + "," +
         hex_byte(state.boundary_coordinate[0]) + "," +
         hex_byte(state.boundary_coordinate[1]) + "," +
         hex_byte(state.chosen_action) + "," +
         hex_byte(state.action_scope_flag) + " route=" +
         std::to_string(current.route_marker) + " special=" +
         std::to_string(current.special_flag);
}

}  // namespace complete_action_unit_update_test_support
