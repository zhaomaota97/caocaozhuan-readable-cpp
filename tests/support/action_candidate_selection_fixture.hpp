#pragma once

#include <caocao/native/action_candidate_selection.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace action_candidate_selection_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint8_t source_index = 0;
  std::uint8_t target_index = 0;
  std::uint8_t action = 0;
  std::uint32_t source_action_index = 0;
  std::uint32_t target_action_index = 0;
  std::uint8_t coordinate_x = 0;
  std::uint8_t coordinate_y = 0;
  std::uint8_t tile_value = 0;
  std::uint8_t state_0c = 0;
  std::uint8_t state_0d = 0;
  std::uint8_t initial_branch = 0;
  std::vector<std::uint32_t> can_execute_results;
  std::vector<std::uint8_t> seed_candidates;
  std::uint32_t target_capacity = 1;
  std::uint32_t target_limit_500 = 1;
  std::uint32_t source_capacity = 0;
  std::uint32_t source_limit_500 = 1;
  std::uint32_t source_value_14 = 0;
  std::uint32_t target_value_14 = 0;
  std::uint32_t target_limit_250 = 0;
  std::uint32_t priority = 0;
  std::uint32_t action_search_result = 1;
  std::uint32_t bonus_mode_0 = 0;
  std::uint32_t bonus_mode_1 = 0;
  std::uint32_t bonus_mode_5 = 0;
  std::uint8_t class_from_state = 0;
  std::uint8_t source_affordable = 0;
  std::uint8_t target_affordable = 0;
  std::uint32_t action_score = 0;
  std::vector<std::uint8_t> action_class_results;
  std::uint32_t range_branch = 0;
  std::uint32_t marker_result = 0;
  std::vector<std::uint8_t> state_0e_results;
  std::uint8_t unit_field_1e = 0;
  std::vector<std::uint32_t> random_results;
};

struct State {
  const Vector* vector = nullptr;
  const std::uint32_t* source_record = nullptr;
  std::ostringstream events;
  std::size_t can_execute_index = 0;
  std::size_t action_class_index = 0;
  std::size_t state_0e_index = 0;
  std::size_t random_index = 0;
  bool missing_result = false;
  std::array<std::uint8_t, 0x74> coordinates{};
  std::array<std::uint8_t, 0x74> seed_storage{};
};

inline State* active = nullptr;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline void missing_result(const char* name) {
  active->missing_result = true;
  event(std::string("missing:") + name);
}

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("bad hex value");
  return static_cast<std::uint32_t>(value);
}

inline std::uint32_t parse_optional_number(const std::string& text) {
  return text.empty() ? 0U : parse_number(text);
}

inline std::vector<std::string> split(
    const std::string& text, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    result.push_back(text.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1;
  }
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  if (text.empty()) return result;
  for (const auto& item : split(text, ',')) {
    result.push_back(static_cast<std::uint8_t>(parse_number(item)));
  }
  return result;
}

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> result;
  if (text.empty()) return result;
  for (const auto& item : split(text, ',')) {
    result.push_back(parse_number(item));
  }
  return result;
}

inline std::string join_bytes(const std::uint8_t* bytes) {
  std::ostringstream output;
  bool first = true;
  for (; *bytes != 0xFFU; ++bytes) {
    if (!first) output << ',';
    first = false;
    output << std::hex << static_cast<std::uint32_t>(*bytes);
  }
  return output.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  constexpr char kTab = 9;
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open candidate-selection vectors");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("empty vectors");
  const auto headings = split(line, kTab);
  std::unordered_map<std::string, std::size_t> columns;
  for (std::size_t index = 0; index < headings.size(); ++index) {
    columns.emplace(headings[index], index);
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, kTab);
    if (fields.size() != headings.size()) {
      throw std::runtime_error("invalid candidate-selection row");
    }
    const auto value = [&](const char* name) -> const std::string& {
      return fields.at(columns.at(name));
    };
    Vector vector;
    vector.name = value("case");
    vector.expected = parse_number(value("expected"));
    vector.source_index = static_cast<std::uint8_t>(parse_number(value("source_index")));
    vector.target_index = static_cast<std::uint8_t>(parse_number(value("target_index")));
    vector.action = static_cast<std::uint8_t>(parse_number(value("action")));
    vector.source_action_index = parse_number(value("source_action_index"));
    vector.target_action_index = parse_number(value("target_action_index"));
    vector.coordinate_x = static_cast<std::uint8_t>(parse_number(value("coordinate_x")));
    vector.coordinate_y = static_cast<std::uint8_t>(parse_number(value("coordinate_y")));
    vector.tile_value = static_cast<std::uint8_t>(parse_number(value("tile_value")));
    vector.state_0c = static_cast<std::uint8_t>(parse_number(value("state_0c")));
    vector.state_0d = static_cast<std::uint8_t>(parse_number(value("state_0d")));
    vector.initial_branch = static_cast<std::uint8_t>(parse_number(value("initial_branch")));
    vector.can_execute_results = parse_words(value("can_execute_results"));
    vector.seed_candidates = parse_bytes(value("seed_candidates"));
    vector.target_capacity = parse_number(value("target_capacity"));
    vector.target_limit_500 = parse_number(value("target_limit_500"));
    vector.source_capacity = parse_number(value("source_capacity"));
    vector.source_limit_500 = parse_number(value("source_limit_500"));
    vector.source_value_14 = parse_number(value("source_value_14"));
    vector.target_value_14 = parse_number(value("target_value_14"));
    vector.target_limit_250 = parse_number(value("target_limit_250"));
    vector.priority = parse_number(value("priority"));
    vector.action_search_result = parse_number(value("action_search_result"));
    vector.bonus_mode_0 = parse_number(value("bonus_mode_0"));
    vector.bonus_mode_1 = parse_number(value("bonus_mode_1"));
    vector.bonus_mode_5 = parse_number(value("bonus_mode_5"));
    vector.class_from_state = static_cast<std::uint8_t>(parse_number(value("class_from_state")));
    vector.source_affordable = static_cast<std::uint8_t>(parse_number(value("source_affordable")));
    vector.target_affordable = static_cast<std::uint8_t>(parse_number(value("target_affordable")));
    vector.action_score = parse_number(value("action_score"));
    vector.action_class_results = parse_bytes(value("action_class_results"));
    vector.range_branch = parse_optional_number(value("range_branch"));
    vector.marker_result = parse_optional_number(value("marker_result"));
    vector.state_0e_results = parse_bytes(value("state_0e_results"));
    vector.unit_field_1e = static_cast<std::uint8_t>(parse_number(value("unit_field_1e")));
    vector.random_results = parse_words(value("random_results"));
    if (vector.target_limit_500 == 0 || vector.source_limit_500 == 0) {
      throw std::runtime_error("division limit must not be zero");
    }
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("empty vectors");
  return vectors;
}

inline std::uint8_t unit_from_record(const void* record) noexcept {
  const auto value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record));
  return static_cast<std::uint8_t>((value - 0x004B2C50U) / 0x24U);
}

inline std::uint32_t action_from_record(const void* record) noexcept {
  const auto value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record));
  return (value - 0x004A1B68U) / 0x48U;
}

inline std::uint8_t action_from_state(const void* record) noexcept {
  const auto value = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record));
  return static_cast<std::uint8_t>((value - 0x004AF4C0U) / 0x46U);
}

inline bool is_source_record(const void* record) noexcept {
  if (record == active->source_record) return true;
  return unit_from_record(record) == active->vector->source_index;
}

inline std::uint8_t unit_identity(const void* record) noexcept {
  return is_source_record(record) ? active->vector->source_index : unit_from_record(record);
}

inline std::uint32_t __fastcall hook_unit_action(const void* record, void*) noexcept {
  const auto unit = unit_identity(record);
  const auto& vector = *active->vector;
  const auto result = is_source_record(record) ? vector.source_action_index : vector.target_action_index;
  event("unit-action:" + hex8(unit) + ':' + hex8(result));
  return result;
}

inline std::uintptr_t __fastcall hook_coordinates(const void* record, void*) noexcept {
  active->coordinates[0] = active->vector->coordinate_x;
  active->coordinates[1] = active->vector->coordinate_y;
  event("coordinates:" + hex8(unit_identity(record)));
  return reinterpret_cast<std::uintptr_t>(active->coordinates.data());
}

inline std::uint8_t __cdecl hook_tile(const std::uint8_t* coordinates) noexcept {
  event("tile:" + hex8(coordinates[0]) + ':' + hex8(coordinates[1]));
  return active->vector->tile_value;
}

inline std::uint8_t __fastcall hook_state_0c(const void* state, void*) noexcept {
  event("field0c:" + hex8(action_from_state(state)));
  return active->vector->state_0c;
}

inline std::uint8_t __fastcall hook_state_0d(const void* state, void*) noexcept {
  event("field0d:" + hex8(action_from_state(state)));
  return active->vector->state_0d;
}

inline std::uint8_t __cdecl hook_initial_branch(std::uint8_t action) noexcept {
  event("initial-branch:" + hex8(action));
  return active->vector->initial_branch;
}

inline std::uint32_t __fastcall hook_capacity(const void* record, void*) noexcept {
  const auto unit = unit_identity(record);
  const auto& vector = *active->vector;
  const auto result = is_source_record(record) ? vector.source_capacity : vector.target_capacity;
  event("capacity:" + hex8(unit) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_limit_500(const void* record, void*) noexcept {
  const auto action = action_from_record(record);
  const auto& vector = *active->vector;
  const auto result = action == vector.source_action_index ? vector.source_limit_500 : vector.target_limit_500;
  event("limit500:" + hex8(action) + ':' + hex8(result));
  return result;
}

inline std::uint8_t* __fastcall hook_seed(
    const void* object, void*, std::uint8_t unit, std::uint8_t branch,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t first_limit,
    std::uint8_t second_limit) noexcept {
  (void)object;
  (void)output;
  std::fill(active->seed_storage.begin(), active->seed_storage.end(), 0xFFU);
  std::copy(active->vector->seed_candidates.begin(), active->vector->seed_candidates.end(), active->seed_storage.begin());
  event("seed:" + hex8(unit) + ':' + hex8(branch) + ':' + hex8(flag) + ':' +
        hex8(first_limit) + ':' + hex8(second_limit) + ':' + join_bytes(active->seed_storage.data()));
  return active->seed_storage.data();
}

inline std::uint32_t __cdecl hook_can_execute(std::uint8_t source, std::uint8_t target, std::uint8_t action) noexcept {
  const auto& results = active->vector->can_execute_results;
  if (active->can_execute_index >= results.size()) {
    missing_result("can-execute");
    return 0U;
  }
  const auto result = results[active->can_execute_index++];
  event("can-execute:" + hex8(source) + ':' + hex8(target) + ':' + hex8(action) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_priority(
    const void* source, void*, const void* target, const void* target_action,
    std::uint8_t action, std::int32_t deterministic) noexcept {
  const auto result = active->vector->priority;
  event("priority:" + hex8(is_source_record(source)) + ':' + hex8(unit_identity(target)) + ':' +
        hex8(action_from_record(target_action)) + ':' + hex8(action) + ':' +
        hex8(static_cast<std::uint32_t>(deterministic)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_value_14(const void* record, void*) noexcept {
  const auto unit = unit_identity(record);
  const auto& vector = *active->vector;
  const auto result = is_source_record(record) ? vector.source_value_14 : vector.target_value_14;
  event("value14:" + hex8(unit) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_limit_250(const void* record, void*) noexcept {
  const auto result = active->vector->target_limit_250;
  event("limit250:" + hex8(action_from_record(record)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl hook_search(std::uint32_t first, std::uint32_t second, std::int32_t direct) noexcept {
  const auto result = active->vector->action_search_result;
  event("search:" + hex8(first) + ':' + hex8(second) + ':' + hex8(static_cast<std::uint32_t>(direct)) + ':' + hex8(result));
  return result;
}

inline std::int32_t __cdecl hook_bonus(
    const std::uint8_t* candidates, std::int32_t base, std::uint8_t mode,
    std::uint8_t source, std::uint8_t action) noexcept {
  const auto& vector = *active->vector;
  const auto result = mode == 0U ? vector.bonus_mode_0 : mode == 1U ? vector.bonus_mode_1 : vector.bonus_mode_5;
  event("bonus:" + hex8(static_cast<std::uint32_t>(base)) + ':' + hex8(mode) + ':' + hex8(source) + ':' +
        hex8(action) + ':' + join_bytes(candidates) + ':' + hex8(result));
  return static_cast<std::int32_t>(result);
}

inline std::uint32_t __fastcall hook_action_class(const void* record, void*) noexcept {
  const auto& results = active->vector->action_class_results;
  if (active->action_class_index >= results.size()) {
    missing_result("action-class");
    return 0U;
  }
  const auto result = results[active->action_class_index++];
  event("action-class:" + hex8(unit_identity(record)) + ':' + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_affordable(const std::uint32_t* record, void*) noexcept {
  const auto result = is_source_record(record) ? active->vector->source_affordable : active->vector->target_affordable;
  event("affordable:" + hex8(is_source_record(record)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_class_from_state(const void* record, void*) noexcept {
  const auto result = active->vector->class_from_state;
  event("class-from-state:" + hex8(action_from_record(record)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_action_score(
    const void* source, void*, std::int32_t swapped, const void* target,
    std::uint8_t action) noexcept {
  const auto result = active->vector->action_score;
  event("action-score:" + hex8(is_source_record(source)) + ':' + hex8(unit_identity(target)) + ':' +
        hex8(static_cast<std::uint32_t>(swapped)) + ':' + hex8(action) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_range(const void* record, void*) noexcept {
  const auto result = active->vector->range_branch;
  event("range:" + hex8(unit_identity(record)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_marker(const void* record, void*, std::uint8_t marker) noexcept {
  const auto result = active->vector->marker_result;
  event("marker:" + hex8(action_from_record(record)) + ':' + hex8(marker) + ':' + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_state_0e(const void* state, void*) noexcept {
  const auto& results = active->vector->state_0e_results;
  if (active->state_0e_index >= results.size()) {
    missing_result("state-0e");
    return 0U;
  }
  const auto result = results[active->state_0e_index++];
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(state));
  const auto identity = value >= 0x004AF4C0U && value < 0x004B2C50U
      ? action_from_state(state) : unit_identity(state);
  event("field0e:" + hex8(identity) + ':' + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_unit_field_1e(const void* record, void*) noexcept {
  const auto result = active->vector->unit_field_1e;
  event("unit-field1e:" + hex8(unit_identity(record)) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl hook_random(std::uint32_t limit) noexcept {
  const auto& results = active->vector->random_results;
  if (active->random_index >= results.size()) {
    missing_result("random");
    return 0U;
  }
  const auto result = results[active->random_index++];
  event("random:" + hex8(limit) + ':' + hex8(result));
  return result;
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_action_candidate_selection_dependencies();
  auto& hooks = action_candidate_selection_dependencies();
  hooks.unit_action_index = &hook_unit_action;
  hooks.unit_coordinates = &hook_coordinates;
  hooks.tile_at_coordinates = &hook_tile;
  hooks.action_field_0c = &hook_state_0c;
  hooks.action_field_0d = &hook_state_0d;
  hooks.initial_branch = &hook_initial_branch;
  hooks.unit_capacity = &hook_capacity;
  hooks.action_limit_500 = &hook_limit_500;
  hooks.seed_candidates = &hook_seed;
  hooks.can_execute = &hook_can_execute;
  hooks.action_priority = &hook_priority;
  hooks.unit_value_14 = &hook_value_14;
  hooks.action_limit_250 = &hook_limit_250;
  hooks.action_search = &hook_search;
  hooks.candidate_bonus = &hook_bonus;
  hooks.action_class = &hook_action_class;
  hooks.is_affordable = &hook_affordable;
  hooks.class_from_state = &hook_class_from_state;
  hooks.action_score = &hook_action_score;
  hooks.range_branch = &hook_range;
  hooks.record_has_marker = &hook_marker;
  hooks.action_field_0e = &hook_state_0e;
  hooks.unit_field_1e = &hook_unit_field_1e;
  hooks.random_below = &hook_random;
}

}  // namespace detail

inline std::string run(const action_candidate_selection_test_support::detail::Vector& vector) {
  namespace detail = action_candidate_selection_test_support::detail;
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  std::array<std::uint8_t, 0x24> source_storage{};
  source_storage[0] = static_cast<std::uint8_t>(vector.source_action_index);
  source_storage[1] = static_cast<std::uint8_t>(vector.source_action_index >> 8U);
  source_storage[2] = static_cast<std::uint8_t>(vector.source_action_index >> 16U);
  source_storage[3] = static_cast<std::uint8_t>(vector.source_action_index >> 24U);
  source_storage[4] = vector.source_index;
  state.source_record = reinterpret_cast<const std::uint32_t*>(source_storage.data());
  detail::active = &state;
  detail::install_dependencies();

  const auto result = action_candidate_selection_4395ae(
      state.source_record, nullptr, vector.target_index, vector.action, 0, 0);
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_selection_dependencies();
  return output.str();
}

inline std::vector<action_candidate_selection_test_support::detail::Vector> load_vectors(const char* path) {
  return action_candidate_selection_test_support::detail::load_vectors(path);
}

}  // namespace action_candidate_selection_test_support
