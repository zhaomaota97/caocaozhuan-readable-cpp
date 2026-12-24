#pragma once

#include <caocao/native/initialize_randomized_action_candidate_values.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace initialize_randomized_action_candidate_values_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kCandidateCount = 5U;
constexpr std::size_t kMaximumQueries = kCandidateCount * 2U;

struct Vector {
  std::string name;
  std::uint8_t selection = 0U;
  std::uint32_t validation = 1U;
  std::uint8_t action_class = 0U;
  std::uint8_t source = 0U;
  std::uint32_t selector = 0U;
  std::uint32_t stored_effect = 0U;
  std::uint32_t stored_condition = 0U;
  std::array<std::uint8_t, kCandidateCount> slots{};
  std::array<std::uint32_t, kCandidateCount> random_values{};
  std::array<std::uint32_t, kCandidateCount> unit_actions{};
  std::array<std::uint32_t, kCandidateCount> scores{};
  std::array<std::uint32_t, kCandidateCount> values{};
  std::array<std::uint32_t, kMaximumQueries> effects{};
  std::array<std::uint32_t, kMaximumQueries> conditions{};
  std::array<std::uint32_t, kCandidateCount> weights{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (true) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 58U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.selection = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.validation = parse_hex(fields[2]);
    vector.action_class = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.selector = parse_hex(fields[5]);
    vector.stored_effect = parse_hex(fields[6]);
    vector.stored_condition = parse_hex(fields[7]);
    for (std::size_t index = 0U; index < kCandidateCount; ++index) {
      vector.slots[index] = static_cast<std::uint8_t>(
          parse_hex(fields[8U + index]));
      vector.random_values[index] = parse_hex(fields[13U + index]);
      vector.unit_actions[index] = parse_hex(fields[18U + index]);
      vector.scores[index] = parse_hex(fields[23U + index]);
      vector.values[index] = parse_hex(fields[28U + index]);
      vector.weights[index] = parse_hex(fields[53U + index]);
    }
    for (std::size_t index = 0U; index < kMaximumQueries; ++index) {
      vector.effects[index] = parse_hex(fields[33U + index]);
      vector.conditions[index] = parse_hex(fields[43U + index]);
    }
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

template <typename T, std::size_t N>
T sequence_value(const std::array<T, N>& values, std::size_t index) {
  return values[std::min(index, N - 1U)];
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

template <typename T>
T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::array<std::uint8_t, 0x20> receiver{};
  std::size_t random_index = 0U;
  std::size_t unit_action_index = 0U;
  std::size_t score_index = 0U;
  std::size_t value_index = 0U;
  std::size_t effect_index = 0U;
  std::size_t condition_index = 0U;
  std::size_t weight_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& value) {
  context().events += value + ';';
}

inline std::string tag(const void* pointer) {
  auto& current = context();
  if (pointer == current.state.data()) return "object";
  if (pointer == current.receiver.data()) return "receiver";
  return hex32(pointer_value(pointer));
}

inline std::string source_tag(std::uint32_t source) {
  const auto state = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().state.data()));
  if ((source & 0xFFFFFF00U) == (state & 0xFFFFFF00U)) return hex8(source);
  return "other:" + hex32(source);
}

inline std::uint8_t __fastcall select_action(
    void* map, void*, std::uint8_t unit, std::uint8_t range_mode,
    std::uint8_t interaction_mode, std::uint8_t action_class) noexcept {
  const auto value = context().vector->selection;
  event("select:" + hex32(pointer_value(map)) + ':' + hex8(unit) + ':' +
        hex8(range_mode) + ':' + hex8(interaction_mode) + ':' +
        hex8(action_class) + ':' + hex8(value));
  return value;
}

inline std::uint32_t __cdecl validate_action(
    std::uint8_t action_class, std::uint8_t source,
    std::uint8_t candidate, std::int32_t selector) noexcept {
  const auto value = context().vector->validation;
  event("validate:" + hex8(action_class) + ':' + hex8(source) + ':' +
        hex8(candidate) + ':' + hex32(static_cast<std::uint32_t>(selector)) +
        ':' + hex32(value));
  return value;
}

inline void __fastcall filter_candidates(
    void* object, void*, std::uint8_t mode) noexcept {
  event("filter:" + tag(object) + ':' + hex8(mode));
}

inline std::uint32_t __cdecl random_below(std::uint32_t limit) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->random_values,
                                    current.random_index++);
  event("random:" + hex32(limit) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall unit_action(
    const void* unit, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->unit_actions,
                                    current.unit_action_index++);
  event("unit-action:" + hex32(pointer_value(unit)) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall candidate_score(
    const void* receiver, void*, const void* unit,
    const void* action_record, std::uint8_t action_class,
    std::int32_t deterministic) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->scores,
                                    current.score_index++);
  event("score:" + tag(receiver) + ':' + hex32(pointer_value(unit)) + ':' +
        hex32(pointer_value(action_record)) + ':' + hex8(action_class) +
        ':' + hex32(static_cast<std::uint32_t>(deterministic)) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall candidate_value(
    void* unit, void*, std::uint8_t action_class, std::uint32_t source,
    std::int32_t final_adjustment) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->values,
                                    current.value_index++);
  event("value:" + hex32(pointer_value(unit)) + ':' + hex8(action_class) +
        ':' + source_tag(source) + ':' +
        hex32(static_cast<std::uint32_t>(final_adjustment)) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall effect_score(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->effects,
                                    current.effect_index++);
  event("effect:" + tag(object) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall condition_weight(
    const std::uint8_t* object, void*) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->conditions,
                                    current.condition_index++);
  event("condition:" + tag(object) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall selection_weight(
    const std::uint8_t* object, void*, std::uint32_t candidate) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->weights,
                                    current.weight_index++);
  event("weight:" + tag(object) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline void __fastcall prepare_visual(void* object, void*) noexcept {
  event("prepare-visual:" + tag(object));
}

inline void __fastcall prepare_presentation(void* object, void*) noexcept {
  event("prepare-presentation:" + tag(object));
}

inline std::string words(const void* object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty()) output += ',';
    output += hex32(load_value<std::uint32_t>(object, offset + index * 4U));
  }
  return output;
}

inline std::string bytes(const void* object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  const auto* const data = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty()) output += ',';
    output += hex8(data[offset + index]);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.random_index = 0U;
  current.unit_action_index = 0U;
  current.score_index = 0U;
  current.value_index = 0U;
  current.effect_index = 0U;
  current.condition_index = 0U;
  current.weight_index = 0U;
  current.events.clear();
  current.state.fill(0xA5U);
  current.receiver.fill(0x5AU);
  store_value(current.state.data(), 0x00U, vector.action_class);
  store_value(current.state.data(), 0x01U, vector.source);
  store_value(current.state.data(), 0x08U, current.receiver.data());
  for (std::size_t index = 0U; index < kCandidateCount; ++index) {
    store_value(current.state.data(), 0x0DU + index, vector.slots[index]);
    store_value(current.state.data(), 0x84U + index * 4U, 0xCCCCCCCCU);
    store_value(current.state.data(), 0x2D8U + index * 4U, 0xDDDDDDDDU);
    current.state[0x255U + index] = 0xEEU;
  }
  store_value(current.state.data(), 0x0DU + kCandidateCount,
              static_cast<std::uint8_t>(0xFFU));
  store_value(current.state.data(), 0x2D0U, vector.stored_effect);
  store_value(current.state.data(), 0x2D4U, vector.stored_condition);
  store_value(current.state.data(), 0x4A8U, vector.selector);
  store_value(current.state.data(), 0x4ACU, 0x99999999U);

  randomized_action_candidate_dependencies() = {
      &select_action,
      &validate_action,
      &filter_candidates,
      &random_below,
      &unit_action,
      &candidate_score,
      &candidate_value,
      &effect_score,
      &condition_weight,
      &selection_weight,
      &prepare_visual,
      &prepare_presentation,
  };
  initialize_randomized_action_candidate_values(
      current.state.data(), nullptr);
  reset_randomized_action_candidate_dependencies();
  return "name=" + vector.name + " events=" + current.events +
      "state:selected=" + hex8(current.state[0x0CU]) +
      " scores=" + words(current.state.data(), 0x84U, kCandidateCount) +
      " classes=" + bytes(current.state.data(), 0x255U, kCandidateCount) +
      " effect=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                    0x2D0U)) +
      " condition=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                       0x2D4U)) +
      " weights=" + words(current.state.data(), 0x2D8U, kCandidateCount) +
      " enabled=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                     0x4ACU));
}

}  // namespace initialize_randomized_action_candidate_values_test_support
