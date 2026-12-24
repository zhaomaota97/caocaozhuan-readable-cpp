#pragma once

#include <caocao/native/opposing_action_candidate_values.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace opposing_action_candidate_values_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kRecordCount = 0x73U;
constexpr std::size_t kRecordStride = 0x24U;
constexpr std::size_t kDisplayedCandidates = 16U;

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t reference = 0U;
  std::vector<std::uint8_t> configured;
  std::vector<std::pair<std::uint8_t, std::uint8_t>> sides;
  std::vector<std::uint8_t> eligible;
  std::vector<std::uint32_t> action_indices;
  std::vector<std::uint32_t> priorities;
  std::vector<std::uint32_t> effects;
  std::vector<std::uint32_t> conditions;
  std::vector<std::uint32_t> weights;
  std::uint32_t effect_stored = 0U;
  std::uint32_t condition_stored = 0U;
};

inline std::uint64_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return std::stoull(text, nullptr, 16);
}

inline std::vector<std::string> split(const std::string& text,
                                      char delimiter) {
  std::vector<std::string> result;
  if (text.empty() || text == "-") return result;
  std::size_t start = 0U;
  while (true) {
    const auto end = text.find(delimiter, start);
    result.push_back(text.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return result;
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (const auto& item : split(text, ','))
    result.push_back(static_cast<std::uint8_t>(parse_hex(item)));
  return result;
}

inline std::vector<std::uint32_t> parse_words(const std::string& text) {
  std::vector<std::uint32_t> result;
  for (const auto& item : split(text, ','))
    result.push_back(static_cast<std::uint32_t>(parse_hex(item)));
  return result;
}

inline std::vector<std::pair<std::uint8_t, std::uint8_t>> parse_sides(
    const std::string& text) {
  std::vector<std::pair<std::uint8_t, std::uint8_t>> result;
  for (const auto& item : split(text, ',')) {
    const auto fields = split(item, ':');
    if (fields.size() != 2U) continue;
    result.emplace_back(static_cast<std::uint8_t>(parse_hex(fields[0])),
                        static_cast<std::uint8_t>(parse_hex(fields[1])));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 14U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.reference = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.configured = parse_bytes(fields[4]);
    vector.sides = parse_sides(fields[5]);
    vector.eligible = parse_bytes(fields[6]);
    vector.action_indices = parse_words(fields[7]);
    vector.priorities = parse_words(fields[8]);
    vector.effects = parse_words(fields[9]);
    vector.conditions = parse_words(fields[10]);
    vector.weights = parse_words(fields[11]);
    vector.effect_stored = static_cast<std::uint32_t>(parse_hex(fields[12]));
    vector.condition_stored = static_cast<std::uint32_t>(parse_hex(fields[13]));
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return output.str();
}

template <typename T>
inline T sequence_value(const std::vector<T>& values, std::size_t index,
                        T fallback) {
  return values.empty() ? fallback
                        : values[std::min(index, values.size() - 1U)];
}

inline bool contains(const std::vector<std::uint8_t>& values,
                     std::uint8_t value) {
  return std::find(values.begin(), values.end(), value) != values.end();
}

template <typename T>
inline T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
inline void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::array<std::uint8_t, kRecordCount * kRecordStride> unit_records{};
  std::array<std::uint8_t, 0x100 * 0x48> action_records{};
  std::uint8_t reference_marker = 0U;
  std::size_t configuration_queries = 0U;
  std::size_t side_queries = 0U;
  std::size_t condition_queries = 0U;
  std::size_t action_index = 0U;
  std::size_t priority_index = 0U;
  std::size_t effect_index = 0U;
  std::size_t condition_index = 0U;
  std::size_t weight_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) { context().events += text + ';'; }

inline std::uint8_t* unit_record(std::uint8_t index) {
  return context().unit_records.data() +
         static_cast<std::size_t>(index) * kRecordStride;
}

inline std::uint8_t unit_index(const void* pointer) {
  const auto* bytes = static_cast<const std::uint8_t*>(pointer);
  const auto& records = context().unit_records;
  if (bytes >= records.data() && bytes < records.data() + records.size()) {
    return static_cast<std::uint8_t>(
        static_cast<std::size_t>(bytes - records.data()) / kRecordStride);
  }
  return 0xFFU;
}

inline std::uint8_t action_index_from_pointer(const void* pointer) {
  const auto* bytes = static_cast<const std::uint8_t*>(pointer);
  const auto& records = context().action_records;
  if (bytes >= records.data() && bytes < records.data() + records.size()) {
    return static_cast<std::uint8_t>(
        static_cast<std::size_t>(bytes - records.data()) / 0x48U);
  }
  return 0xFFU;
}

inline std::uint8_t side_of(std::uint8_t index) {
  for (const auto& side : context().vector->sides) {
    if (side.first == index) return side.second;
  }
  return 0U;
}

inline std::uint8_t __fastcall configuration_class(
    const void* record, void*) {
  const auto index = unit_index(record);
  ++context().configuration_queries;
  const auto value = contains(context().vector->configured, index) ? 2U : 1U;
  if (value == 2U) event("config:" + hex8(index));
  return value;
}

inline std::uint8_t __fastcall unit_side(const void* record, void*) {
  const auto index = unit_index(record);
  ++context().side_queries;
  const auto value = side_of(index);
  event("side:" + hex8(index) + ':' + hex8(value));
  return value;
}

inline std::uint32_t __cdecl condition_matches(
    std::uint8_t action, std::uint8_t candidate) {
  ++context().condition_queries;
  const auto value = contains(context().vector->eligible, candidate) ? 1U : 0U;
  event("condition:" + hex8(action) + ':' + hex8(candidate) + ':' +
        hex8(value));
  return value;
}

inline std::uint32_t __fastcall action_record_index(const void*, void*) {
  auto& current = context();
  const auto value = sequence_value(
      current.vector->action_indices, current.action_index++, 0U);
  event("action-index:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall action_priority(
    const void* acting, void*, const void* target,
    const void* target_action, std::uint8_t action, std::int32_t deterministic) {
  auto& current = context();
  const auto value = sequence_value(
      current.vector->priorities, current.priority_index++, 0U);
  event("priority:" + hex8(unit_index(acting)) + ':' +
        hex8(unit_index(target)) + ':' +
        hex8(action_index_from_pointer(target_action)) + ':' + hex8(action) +
        ':' + hex32(static_cast<std::uint32_t>(deterministic)) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall effect_score(
    void*, void*, std::uint8_t candidate) {
  auto& current = context();
  const auto value = sequence_value(
      current.vector->effects, current.effect_index++, 0U);
  event("effect:" + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall condition_weight(void*, void*) {
  auto& current = context();
  const auto value = sequence_value(
      current.vector->conditions, current.condition_index++, 0U);
  event("condition-weight:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall selection_weight(
    void*, void*, std::uint8_t candidate) {
  auto& current = context();
  const auto value = sequence_value(
      current.vector->weights, current.weight_index++, 0U);
  event("weight:" + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline void __fastcall present_attack_effect(void*, void*) {
  event("attack-effect");
}

inline void __fastcall prepare_visual(void*, void*) {
  event("prepare-visual");
}

inline void __fastcall prepare_choice(void*, void*) {
  event("prepare-choice");
}

inline std::string bytes(const void* object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  const auto* data = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty()) output += ',';
    output += hex8(data[offset + index]);
  }
  return output;
}

inline std::string words(const void* object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty()) output += ',';
    output += hex32(load_value<std::uint32_t>(
        object, offset + index * sizeof(std::uint32_t)));
  }
  return output;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.state.fill(0xA5U);
  current.unit_records.fill(0U);
  current.action_records.fill(0U);
  current.configuration_queries = 0U;
  current.side_queries = 0U;
  current.condition_queries = 0U;
  current.action_index = 0U;
  current.priority_index = 0U;
  current.effect_index = 0U;
  current.condition_index = 0U;
  current.weight_index = 0U;
  current.events.clear();

  current.state[0x00U] = vector.action;
  current.state[0x01U] = vector.source;
  std::memset(current.state.data() + 0x0DU, 0xFFU, 0x247U);
  std::memset(current.state.data() + 0x255U, 0xEEU, 0x74U);
  store_value<const void*>(current.state.data(), 0x08U, unit_record(vector.reference));
  for (std::size_t index = 0U; index < kDisplayedCandidates; ++index) {
    store_value<std::uint32_t>(current.state.data(), 0x84U + index * 4U,
                               0xCCCCCCCCU);
    store_value<std::uint32_t>(current.state.data(), 0x2D8U + index * 4U,
                               0xDDDDDDDDU);
  }
  store_value<std::uint32_t>(current.state.data(), 0x2D0U,
                             vector.effect_stored);
  store_value<std::uint32_t>(current.state.data(), 0x2D4U,
                             vector.condition_stored);
  store_value<std::uint32_t>(current.state.data(), 0x4ACU, 0x99999999U);

  opposing_action_candidate_dependencies() = {
      &configuration_class,
      &unit_side,
      &condition_matches,
      &action_record_index,
      &action_priority,
      &effect_score,
      &condition_weight,
      &selection_weight,
      &present_attack_effect,
      &prepare_visual,
      &prepare_choice,
      current.unit_records.data(),
      current.action_records.data(),
  };
  initialize_opposing_action_candidates(current.state.data(), nullptr);
  reset_opposing_action_candidate_dependencies();

  std::string result = "name=";
  result += vector.name;
  result += " events=";
  result += current.events;
  result += " configs=";
  result += std::to_string(current.configuration_queries);
  result += " sides=";
  result += std::to_string(current.side_queries);
  result += " conditions=";
  result += std::to_string(current.condition_queries);
  result += " selected=";
  result += hex8(current.state[0x0CU]);
  result += " slots=";
  result += bytes(current.state.data(), 0x0DU, kDisplayedCandidates);
  result += " scores=";
  result += words(current.state.data(), 0x84U, kDisplayedCandidates);
  result += " classes=";
  result += bytes(current.state.data(), 0x255U, kDisplayedCandidates);
  result += " effect=";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x2D0U));
  result += " condition=";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x2D4U));
  result += " weights=";
  result += words(current.state.data(), 0x2D8U, kDisplayedCandidates);
  result += " c8=";
  result += hex8(current.state[0x2C8U]);
  result += " completion=";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x4ACU));
  return result;
}

} // namespace opposing_action_candidate_values_test_support
