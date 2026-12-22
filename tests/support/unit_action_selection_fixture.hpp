#pragma once

#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/unit_action_selection.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace unit_action_selection_test_support {

struct Vector {
  std::string name;
  std::uint8_t status{};
  std::uint8_t global_flags{};
  std::uint8_t fallback{};
  std::uint8_t unit_index{};
  std::uint8_t range_mode{};
  std::uint8_t interaction_mode{};
  std::uint8_t class_index{};
  std::uint8_t range_x{};
  std::uint8_t range_y{};
  std::uint8_t expand_result{};
  std::uint8_t special_class{};
  std::uint8_t class_record{};
  std::uint8_t map_width{};
  std::vector<std::pair<std::uint8_t, std::uint8_t>> selections;
  std::vector<std::uint8_t> markers;
  std::vector<std::uint8_t> occupants;
  std::array<std::uint8_t, 0x73> target_groups{};
};

struct Result {
  std::string trace;
  std::uint8_t result{};
  std::uint8_t action{};
  std::uint32_t interaction{};
  std::uint8_t selected_unit{};
  std::vector<std::uint8_t> marker_values;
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

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (const auto& item : split(value, ',')) {
    result.push_back(static_cast<std::uint8_t>(parse_hex(item)));
  }
  return result;
}

inline std::vector<std::pair<std::uint8_t, std::uint8_t>> parse_pairs(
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

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector;
    std::array<std::string, 14> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.status = static_cast<std::uint8_t>(parse_hex(fields[0]));
    vector.global_flags = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.fallback = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.unit_index = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.range_mode = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.interaction_mode = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.class_index = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.range_x = static_cast<std::uint8_t>(parse_hex(fields[7]));
    vector.range_y = static_cast<std::uint8_t>(parse_hex(fields[8]));
    vector.expand_result = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.special_class = static_cast<std::uint8_t>(parse_hex(fields[10]));
    vector.class_record = static_cast<std::uint8_t>(parse_hex(fields[11]));
    vector.map_width = static_cast<std::uint8_t>(parse_hex(fields[12]));
    vector.selections = parse_pairs(fields[13]);
    std::array<std::string, 3> tail{};
    for (auto& field : tail) row >> field;
    vector.markers = parse_bytes(tail[0]);
    vector.occupants = parse_bytes(tail[1]);
    for (const auto& group : parse_pairs(tail[2])) {
      if (group.first < vector.target_groups.size()) {
        vector.target_groups[group.first] = group.second;
      }
    }
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex2(std::uint8_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(value);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

namespace detail {

struct Context {
  const Vector* vector{};
  std::string trace;
  std::size_t selection_index{};
  std::size_t occupant_index{};
  std::array<std::uint8_t, 0x4000> marker_storage{};
  std::array<std::uint8_t, 2> range_coordinate{};
  std::array<std::uint8_t, 2> selection_coordinate{0xFFU, 0xFFU};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t unit_index_from_pointer(const void* pointer) {
  const auto* const bytes = static_cast<const std::uint8_t*>(pointer);
  const auto* const base =
      caocao::native::differential_unit_record(0U);
  return static_cast<std::uint8_t>((bytes - base) / 0x24U);
}

inline std::uintptr_t __fastcall initialize(void* object) noexcept {
  context().trace += "init;";
  return reinterpret_cast<std::uintptr_t>(object);
}

inline std::uint8_t __fastcall unit_status(
    const void* record, void*) noexcept {
  const auto index = unit_index_from_pointer(record);
  const auto value = index == context().vector->unit_index
      ? context().vector->status : 0U;
  context().trace += "status:" + hex2(index) + ':' + hex2(value) + ';';
  return value;
}

inline std::uint8_t global_flags() noexcept {
  return context().vector->global_flags;
}

inline std::uint8_t fallback() noexcept {
  return context().vector->fallback;
}

inline const std::uint8_t* __fastcall coordinate(
    const void* record, void*) noexcept {
  context().trace += "coord:" + hex2(unit_index_from_pointer(record)) + ';';
  context().range_coordinate = {
      context().vector->range_x, context().vector->range_y};
  return context().range_coordinate.data();
}

inline std::uint8_t* __fastcall copy(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  context().trace += "copy:" + hex2(source[0]) + ':' + hex2(source[1]) + ';';
  return destination;
}

inline std::uint8_t* __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t,
    std::uint32_t) noexcept {
  context().trace += "lookup:" + hex32(offset) + ';';
  return context().marker_storage.data() + offset;
}

inline void __cdecl fill(
    std::uint8_t* output, std::uint32_t count,
    std::uint32_t value) noexcept {
  context().trace += "fill:" + hex32(count) + ':' + hex2(value) + ';';
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = static_cast<std::uint8_t>(value);
  }
  const auto& vector = *context().vector;
  for (std::size_t index = 0; index < vector.selections.size(); ++index) {
    const auto x = vector.selections[index].first;
    const auto y = vector.selections[index].second;
    const auto offset = 0x12C0U + x + y * vector.map_width;
    context().marker_storage[offset] =
        index < vector.markers.size() ? vector.markers[index] : 0U;
  }
}

inline std::uint8_t __fastcall expand(
    const void*, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  context().trace += "expand:" + hex2(coordinates[0]) + ':' +
      hex2(coordinates[1]) + ':' + hex2(mode) + ':' + hex2(flags) +
      ':' + hex2(blocked) + ';';
  return context().vector->expand_result;
}

inline void __fastcall outline(
    void*, void*, std::uint32_t packed, std::uint32_t pattern,
    std::uint32_t include_center) noexcept {
  context().trace += "outline:" + hex32(packed) + ':' + hex2(pattern) +
      ':' + hex2(include_center) + ';';
}

inline void __fastcall prepare(void*, void*) noexcept {
  context().trace += "prepare;";
}

inline void __fastcall refresh(void*, void*) noexcept {
  context().trace += "refresh;";
}

inline std::uint32_t run_title(
    std::uint32_t mode, const std::uint32_t* text) noexcept {
  context().trace += "title:" + hex32(mode) + ':' +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(text))) +
      ';';
  return 0U;
}

inline std::uint8_t __fastcall special_class(
    const void* record, void*) noexcept {
  context().trace += "special:" + hex2(unit_index_from_pointer(record)) +
      ':' + hex2(context().vector->special_class) + ';';
  return context().vector->special_class;
}

inline std::uint8_t __fastcall class_record_byte(
    const void* record, void*) noexcept {
  std::size_t bytes = 0;
  const auto* const table =
      caocao::native::differential_action_equipment_table(bytes);
  const auto offset = static_cast<const std::uint8_t*>(record) - table;
  context().trace += "class:" + hex32(static_cast<std::uint32_t>(offset)) +
      ':' + hex2(context().vector->class_record) + ';';
  return context().vector->class_record;
}

inline const std::uint8_t* __fastcall select(
    void*, void*, std::uint8_t mode, std::uint8_t selected) noexcept {
  const auto& vector = *context().vector;
  if (context().selection_index < vector.selections.size()) {
    context().selection_coordinate[0] =
        vector.selections[context().selection_index].first;
    context().selection_coordinate[1] =
        vector.selections[context().selection_index].second;
  } else {
    context().selection_coordinate = {0xFFU, 0xFFU};
  }
  context().trace += "select:" + hex2(mode) + ':' + hex2(selected) +
      ':' + hex2(context().selection_coordinate[0]) +
      ':' + hex2(context().selection_coordinate[1]) + ';';
  ++context().selection_index;
  return context().selection_coordinate.data();
}

inline void pump() noexcept {
  context().trace += "pump;";
}

inline std::uint8_t occupant(const std::uint8_t* coordinates) noexcept {
  const auto& vector = *context().vector;
  const auto value = context().occupant_index < vector.occupants.size()
      ? vector.occupants[context().occupant_index] : 0xFFU;
  context().trace += "occupant:" + hex2(coordinates[0]) + ':' +
      hex2(coordinates[1]) + ':' + hex2(value) + ';';
  ++context().occupant_index;
  return value;
}

inline void __fastcall sound(
    void*, std::int32_t value, std::int32_t restart) noexcept {
  context().trace += "sound:" + hex2(static_cast<std::uint8_t>(value)) +
      ':' + hex2(static_cast<std::uint8_t>(restart)) + ';';
}

inline std::uint8_t __fastcall identity_group(
    const void* record, void*) noexcept {
  const auto index = unit_index_from_pointer(record);
  const auto value = context().vector->target_groups[index];
  context().trace += "group:" + hex2(index) + ':' + hex2(value) + ';';
  return value;
}

inline void wait() noexcept {
  context().trace += "wait;";
}

inline void cursor(std::int32_t value) noexcept {
  context().trace += "cursor:" + hex32(static_cast<std::uint32_t>(value)) + ';';
}

}  // namespace detail

inline Result run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = detail::context();
  current.vector = &vector;
  current.trace.clear();
  current.selection_index = 0;
  current.occupant_index = 0;
  current.marker_storage.fill(0);
  current.range_coordinate = {0U, 0U};
  current.selection_coordinate = {0xFFU, 0xFFU};

  seed_differential_unit_records(0U);
  set_differential_global_value(0x004B422CU, vector.map_width);
  set_global_byte_run(vector.global_flags);
  set_global_byte_default_store_selected(vector.fallback);
  set_map_selection_unit_index(0xEEU);

  reset_unit_action_selection_dependencies();
  auto& hooks = unit_action_selection_dependencies();
  hooks.initialize_select_unit_action = &detail::initialize;
  hooks.unit_status = &detail::unit_status;
  hooks.global_flags = &detail::global_flags;
  hooks.default_result = &detail::fallback;
  hooks.coordinate_action_restore_unit_dependencies = &detail::coordinate;
  hooks.copy_coordinates = &detail::copy;
  hooks.lookup_container_render_map_region = &detail::lookup;
  hooks.fill_bytes_unit_action_selection_dependencies = &detail::fill;
  hooks.expand_range = &detail::expand;
  hooks.set_outline = &detail::outline;
  hooks.prepare_camera = &detail::prepare;
  hooks.refresh_map_select_unit_action = &detail::refresh;
  hooks.run_title_action = &detail::run_title;
  hooks.special_class_unit_action_selection_dependencies = &detail::special_class;
  hooks.class_record_byte = &detail::class_record_byte;
  hooks.select_interaction = &detail::select;
  hooks.pump_message = &detail::pump;
  hooks.occupant = &detail::occupant;
  hooks.play_sound = &detail::sound;
  hooks.identity_group = &detail::identity_group;
  hooks.wait_for_interaction_end = &detail::wait;
  hooks.update_cursor_write_state_stream = &detail::cursor;

  std::array<std::uint8_t, 0x1B88> object{};
  object[0x61] = 0x5AU;
  object[0x1B78] = 0xA5U;
  const auto result = select_unit_action(
      object.data(), nullptr, vector.unit_index, vector.range_mode,
      vector.interaction_mode, vector.class_index);

  Result output;
  output.trace = current.trace;
  output.result = result;
  output.action = object[0x61];
  output.interaction = static_cast<std::uint32_t>(object[0x1B78]) |
      (static_cast<std::uint32_t>(object[0x1B79]) << 8U) |
      (static_cast<std::uint32_t>(object[0x1B7A]) << 16U) |
      (static_cast<std::uint32_t>(object[0x1B7B]) << 24U);
  output.selected_unit = map_selection_unit_index();
  for (const auto& selection : vector.selections) {
    const auto offset = 0x12C0U + selection.first +
        selection.second * vector.map_width;
    output.marker_values.push_back(current.marker_storage[offset]);
  }

  reset_unit_action_selection_dependencies();
  set_global_byte_run(0U);
  set_global_byte_default_store_selected(0U);
  set_differential_global_value(0x004B422CU, 0U);
  set_map_selection_unit_index(0U);
  current.vector = nullptr;
  return output;
}

inline std::string format(const Vector& vector, const Result& result) {
  std::string markers;
  for (const auto value : result.marker_values) markers += hex2(value);
  return "name=" + vector.name + " trace=" + result.trace +
      " result=" + hex2(result.result) + " action=" + hex2(result.action) +
      " interaction=" + hex32(result.interaction) +
      " unit=" + hex2(result.selected_unit) + " markers=" + markers;
}

}  // namespace unit_action_selection_test_support
