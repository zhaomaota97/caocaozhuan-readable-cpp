#pragma once

#include <caocao/native/action_candidate_bonus.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace action_candidate_bonus_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::vector<std::uint8_t> candidates;
  std::int32_t base_score = 0;
  std::uint8_t mode = 0;
  std::uint8_t source_index = 0;
  std::uint8_t action = 0;
  std::vector<std::uint8_t> eligible_candidates;
  std::vector<std::uint32_t> candidate_action_indices;
  std::vector<std::uint32_t> candidate_capacities;
  std::uint8_t source_target_index = 0;
  std::uint32_t combat_score = 0;
  std::uint32_t action_limit = 0;
  std::vector<std::uint8_t> field18;
  std::vector<std::uint8_t> field19;
  std::vector<std::uint8_t> field1e;
};

struct State {
  const Vector* vector = nullptr;
  const void* source_record = nullptr;
  std::ostringstream events;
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

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("bad hex value");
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

inline std::vector<Vector> load_vectors(const char* path) {
  constexpr char kTab = 9;
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open candidate-bonus vectors");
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
      throw std::runtime_error("invalid candidate-bonus row");
    }
    const auto value = [&](const char* name) -> const std::string& {
      return fields.at(columns.at(name));
    };
    Vector vector;
    vector.name = value("case");
    vector.expected = parse_number(value("expected"));
    vector.candidates = parse_bytes(value("candidates"));
    vector.base_score = std::bit_cast<std::int32_t>(
        parse_number(value("base_score")));
    vector.mode = static_cast<std::uint8_t>(parse_number(value("mode")));
    vector.source_index = static_cast<std::uint8_t>(
        parse_number(value("source_index")));
    vector.action = static_cast<std::uint8_t>(
        parse_number(value("action")));
    vector.eligible_candidates = parse_bytes(value("eligible_candidates"));
    vector.candidate_action_indices = parse_words(
        value("candidate_action_indices"));
    vector.candidate_capacities = parse_words(
        value("candidate_capacities"));
    vector.source_target_index = static_cast<std::uint8_t>(
        parse_number(value("source_target_index")));
    vector.combat_score = parse_number(value("combat_score"));
    vector.action_limit = parse_number(value("action_limit"));
    vector.field18 = parse_bytes(value("field18"));
    vector.field19 = parse_bytes(value("field19"));
    vector.field1e = parse_bytes(value("field1e"));
    const auto count = static_cast<std::size_t>(std::count_if(
        vector.candidates.begin(), vector.candidates.end(),
        [](std::uint8_t value) { return value != 0xFFU; }));
    if (vector.candidate_action_indices.size() != count ||
        vector.candidate_capacities.size() != count ||
        vector.field18.size() != count || vector.field19.size() != count ||
        vector.field1e.size() != count) {
      throw std::runtime_error("per-candidate columns differ in length");
    }
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("empty vectors");
  return vectors;
}

inline std::size_t candidate_slot(std::uint8_t candidate) {
  const auto& candidates = active->vector->candidates;
  const auto iterator = std::find(
      candidates.begin(), candidates.end(), candidate);
  if (iterator == candidates.end()) {
    throw std::runtime_error("unexpected candidate unit");
  }
  return static_cast<std::size_t>(iterator - candidates.begin());
}

inline std::uint8_t candidate_from_record(const void* record) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  return static_cast<std::uint8_t>((value - 0x004B2C50U) / 0x24U);
}

inline std::uint32_t action_index_from_record(const void* record) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record));
  return (value - 0x004A1B68U) / 0x48U;
}

inline std::uint32_t __cdecl hook_eligibility(
    std::uint8_t source, std::uint8_t candidate,
    std::uint8_t action) noexcept {
  const auto& eligible = active->vector->eligible_candidates;
  const auto result = std::find(
      eligible.begin(), eligible.end(), candidate) != eligible.end();
  event("eligible:" + hex8(source) + ':' + hex8(candidate) + ':' +
        hex8(action) + ':' + hex8(result ? 1U : 0U));
  return result ? 1U : 0U;
}

inline std::uint32_t __fastcall hook_unit_action(
    const void* record, void*) noexcept {
  const auto candidate = candidate_from_record(record);
  event("unit-action:" + hex8(candidate));
  return active->vector->candidate_action_indices.at(
      candidate_slot(candidate));
}

inline std::uint32_t __fastcall hook_score(
    const void* source, void*, const void* action_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept {
  event("score:" + hex8(source == active->source_record) + ':' +
        hex8(action_index_from_record(action_record)) + ':' +
        hex8(static_cast<std::uint32_t>(probability_enabled)) + ':' +
        hex8(static_cast<std::uint32_t>(reduce_score)));
  return active->vector->combat_score;
}

inline std::uint32_t __fastcall hook_capacity(
    const void* record, void*) noexcept {
  const auto candidate = candidate_from_record(record);
  event("capacity:" + hex8(candidate));
  return active->vector->candidate_capacities.at(
      candidate_slot(candidate));
}

inline std::uint32_t __fastcall hook_limit(
    const void* record, void*) noexcept {
  const auto action_index = action_index_from_record(record);
  event("limit:" + hex8(action_index));
  return active->vector->action_limit;
}

inline std::uint8_t __fastcall hook_source_target(
    const void* record, void*) noexcept {
  event("source-target:" + hex8(record == active->source_record));
  return active->vector->source_target_index;
}

inline std::uint8_t __fastcall hook_field18(
    const void* record, void*) noexcept {
  const auto candidate = candidate_from_record(record);
  event("field18:" + hex8(candidate));
  return active->vector->field18.at(candidate_slot(candidate));
}

inline std::uint8_t __fastcall hook_field19(
    const void* record, void*) noexcept {
  const auto candidate = candidate_from_record(record);
  event("field19:" + hex8(candidate));
  return active->vector->field19.at(candidate_slot(candidate));
}

inline std::uint8_t __fastcall hook_field1e(
    const void* record, void*) noexcept {
  const auto candidate = candidate_from_record(record);
  event("field1e:" + hex8(candidate));
  return active->vector->field1e.at(candidate_slot(candidate));
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_action_candidate_bonus_dependencies();
  auto& hooks = action_candidate_bonus_dependencies();
  hooks.is_eligible = &hook_eligibility;
  hooks.unit_action_index = &hook_unit_action;
  hooks.combat_score = &hook_score;
  hooks.unit_capacity = &hook_capacity;
  hooks.action_limit = &hook_limit;
  hooks.source_target_index = &hook_source_target;
  hooks.candidate_field_18 = &hook_field18;
  hooks.candidate_field_19 = &hook_field19;
  hooks.candidate_field_1e = &hook_field1e;
}

}  // namespace detail

inline std::string run(
    const action_candidate_bonus_test_support::detail::Vector& vector) {
  namespace detail = action_candidate_bonus_test_support::detail;
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  state.source_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(
          0x004B2C50U +
          static_cast<std::uint32_t>(vector.source_index) * 0x24U));
  detail::active = &state;
  std::array<std::uint8_t, 64> candidates{};
  candidates.fill(0xFFU);
  std::copy(vector.candidates.begin(), vector.candidates.end(),
            candidates.begin());
  detail::install_dependencies();
  const auto result = action_candidate_bonus_438d96(
      candidates.data(), vector.base_score, vector.mode,
      vector.source_index, vector.action);
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << detail::hex8(static_cast<std::uint32_t>(result))
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_candidate_bonus_dependencies();
  return output.str();
}

inline std::vector<action_candidate_bonus_test_support::detail::Vector>
load_vectors(const char* path) {
  return action_candidate_bonus_test_support::detail::load_vectors(path);
}

}  // namespace action_candidate_bonus_test_support
