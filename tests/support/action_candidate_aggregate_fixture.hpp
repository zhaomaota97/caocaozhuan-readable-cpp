#pragma once

#include <caocao/native/action_candidate_aggregate.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_candidate_aggregate_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t expected_candidate = 0;
  std::uint32_t expected_action = 0;
  std::uint32_t coordinate_x = 0;
  std::uint32_t coordinate_y = 0;
  std::uint32_t preferred_candidate = 0;
  std::vector<std::uint8_t> primary_actions;
  std::vector<std::uint8_t> secondary_candidates;
  std::vector<std::uint8_t> field_0c_results;
  std::vector<std::uint8_t> branch_results;
  std::vector<std::uint8_t> group_results;
  std::vector<std::uint8_t> initial_results;
  std::vector<std::uint8_t> built_candidates;
  std::vector<std::uint8_t> tile_results;
  std::vector<std::uint32_t> selection_results;
  std::uint32_t expand_result = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x80> built{};
  std::vector<std::uint8_t> primary;
  std::vector<std::uint8_t> secondary;
  std::size_t field_index = 0;
  std::size_t branch_index = 0;
  std::size_t group_index = 0;
  std::size_t initial_index = 0;
  std::size_t tile_index = 0;
  std::size_t selection_index = 0;
  std::uint8_t selected_candidate = 0xFFU;
  std::uint8_t selected_action = 0xFFU;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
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
  std::vector<std::uint8_t> values;
  if (text.empty()) return values;
  for (const auto& field : split(text, ',')) {
    values.push_back(static_cast<std::uint8_t>(parse_number(field)));
  }
  return values;
}

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text.empty()) return values;
  for (const auto& field : split(text, ',')) values.push_back(parse_number(field));
  return values;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("empty vectors");
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 17U) throw std::runtime_error("malformed aggregate row");
    Vector vector;
    vector.name = fields[0];
    vector.expected = parse_number(fields[1]);
    vector.expected_candidate = parse_number(fields[2]);
    vector.expected_action = parse_number(fields[3]);
    vector.coordinate_x = parse_number(fields[4]);
    vector.coordinate_y = parse_number(fields[5]);
    vector.preferred_candidate = parse_number(fields[6]);
    vector.primary_actions = parse_bytes(fields[7]);
    vector.secondary_candidates = parse_bytes(fields[8]);
    vector.field_0c_results = parse_bytes(fields[9]);
    vector.branch_results = parse_bytes(fields[10]);
    vector.group_results = parse_bytes(fields[11]);
    vector.initial_results = parse_bytes(fields[12]);
    vector.built_candidates = parse_bytes(fields[13]);
    vector.tile_results = parse_bytes(fields[14]);
    vector.selection_results = parse_words(fields[15]);
    vector.expand_result = parse_number(fields[16]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) { active->events << text << '/'; }
inline std::uint8_t next(
    const std::vector<std::uint8_t>& values, std::size_t& index) {
  if (index >= values.size()) { event("missing"); return 0; }
  return values[index++];
}

inline std::uint8_t __fastcall hook_field(const void* object, void*) noexcept {
  const auto index = (reinterpret_cast<std::uintptr_t>(object) - 0x004AF4C0U) / 0x46U;
  const auto result = next(active->vector->field_0c_results, active->field_index);
  event("field0c:" + hex8(static_cast<std::uint32_t>(index)) + ":" + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_branch(const void* object, void*) noexcept {
  const auto index = (reinterpret_cast<std::uintptr_t>(object) - 0x004AF4C0U) / 0x46U;
  const auto result = next(active->vector->branch_results, active->branch_index);
  event("branch:" + hex8(static_cast<std::uint32_t>(index)) + ":" + hex8(result));
  return result;
}

inline std::uint8_t __cdecl hook_group(std::uint8_t action) noexcept {
  const auto result = next(active->vector->group_results, active->group_index);
  event("group:" + hex8(action) + ":" + hex8(result));
  return result;
}

inline std::uint8_t __cdecl hook_initial(std::uint8_t action) noexcept {
  const auto result = next(active->vector->initial_results, active->initial_index);
  event("initial:" + hex8(action) + ":" + hex8(result));
  return result;
}

inline const std::uint8_t* __cdecl hook_primary() noexcept {
  return active->primary.data();
}

inline const std::uint8_t* __cdecl hook_secondary() noexcept {
  return active->secondary.data();
}

inline std::uint8_t* __fastcall hook_build(
    const void*, void*, std::uint16_t position, std::uint32_t mode,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t first,
    std::uint8_t second) noexcept {
  active->built.fill(0xFFU);
  for (std::size_t index = 0; index < active->vector->built_candidates.size(); ++index) {
    active->built[index] = active->vector->built_candidates[index];
  }
  event("build:" + hex8(position) + ":" + hex8(mode) + ":" + hex8(flag) + ":" +
        hex8(first) + ":" + hex8(second));
  (void)output;
  return active->built.data();
}

inline std::uint8_t __cdecl hook_tile(const std::uint8_t* coordinates) noexcept {
  const auto result = next(active->vector->tile_results, active->tile_index);
  event("tile:" + hex8(coordinates[0]) + ":" + hex8(coordinates[1]) + ":" + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_select(
    const std::uint32_t*, void*, std::uint8_t candidate, std::uint8_t action,
    std::uint32_t coordinates, std::uint32_t tile_code) noexcept {
  if (active->selection_index >= active->vector->selection_results.size()) {
    event("missing-select"); return 0;
  }
  const auto result = active->vector->selection_results[active->selection_index++];
  event("select:" + hex8(candidate) + ":" + hex8(action) + ":" +
        hex8(coordinates) + ":" + hex8(tile_code) + ":" + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_expand(
    void*, void*, const std::uint8_t* coordinates, std::uint32_t first,
    std::uint8_t second, std::uint32_t third) noexcept {
  const auto result = static_cast<std::uint8_t>(active->vector->expand_result);
  event("expand:" + hex8(coordinates[0]) + ":" + hex8(coordinates[1]) + ":" +
        hex8(first) + ":" + hex8(second) + ":" + hex8(third) + ":" + hex8(result));
  return result;
}

inline void __cdecl store_candidate(std::uint8_t value) noexcept {
  active->selected_candidate = value;
}
inline void __cdecl store_action(std::uint8_t value) noexcept {
  active->selected_action = value;
}

inline void install_dependencies() {
  caocao::native::reset_action_candidate_aggregate_dependencies();
  auto& hooks = caocao::native::action_candidate_aggregate_dependencies();
  hooks.field_0c = &hook_field;
  hooks.branch = &hook_branch;
  hooks.candidate_group = &hook_group;
  hooks.initial_branch = &hook_initial;
  hooks.primary_actions = &hook_primary;
  hooks.secondary_candidates = &hook_secondary;
  hooks.build_candidates = &hook_build;
  hooks.tile_code = &hook_tile;
  hooks.select_candidate = &hook_select;
  hooks.expand_ranges = &hook_expand;
  hooks.store_candidate = &store_candidate;
  hooks.store_action = &store_action;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.primary = vector.primary_actions;
  state.primary.push_back(0xFFU);
  state.secondary = vector.secondary_candidates;
  state.secondary.push_back(0xFFU);
  std::array<std::uint8_t, 16> context{};
  context[8] = static_cast<std::uint8_t>(vector.preferred_candidate);
  std::array<std::uint8_t, 2> coordinates{
      static_cast<std::uint8_t>(vector.coordinate_x),
      static_cast<std::uint8_t>(vector.coordinate_y)};
  detail::active = &state;
  detail::install_dependencies();
  const auto result = action_candidate_aggregate_4391dc(
      context.data(), nullptr, coordinates.data());
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " candidate=" << detail::hex8(state.selected_candidate)
         << " action=" << detail::hex8(state.selected_action)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_aggregate_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_candidate_aggregate_test_support
