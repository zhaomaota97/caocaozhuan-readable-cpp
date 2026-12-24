#pragma once

#include <caocao/native/initialize_same_side_action_candidates.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace initialize_same_side_action_candidates_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kCandidateCapacity = 8U;
constexpr std::size_t kVectorCandidateCount = 5U;
constexpr std::size_t kVectorQueryCount = 10U;
constexpr std::size_t kUnitCount = 0x73U;
constexpr std::size_t kMaximumQueries = kCandidateCapacity * 2U;
constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;

struct SparseRecord {
  std::uint8_t configuration_class = 0U;
  std::uint8_t side = 0U;
};

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t selected = 0U;
  std::uint8_t availability = 0U;
  std::uint8_t reference_side = 0U;
  std::uint32_t stored_effect = 0U;
  std::uint32_t stored_condition = 0U;
  std::array<SparseRecord, kUnitCount> records{};
  std::array<std::uint32_t, kCandidateCapacity> values{};
  std::array<std::uint32_t, kCandidateCapacity> probabilities{};
  std::array<std::uint32_t, kCandidateCapacity> fields{};
  std::array<std::uint32_t, kMaximumQueries> effects{};
  std::array<std::uint32_t, kMaximumQueries> conditions{};
  std::array<std::uint32_t, kCandidateCapacity> weights{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line, char delimiter) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (true) {
    const auto end = line.find(delimiter, start);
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
    const auto fields = split(line, '\t');
    if (fields.size() != 49U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.selected = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.availability = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.reference_side = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.stored_effect = parse_hex(fields[6]);
    vector.stored_condition = parse_hex(fields[7]);
    if (!fields[8].empty() && fields[8] != "-") {
      for (const auto& entry : split(fields[8], ',')) {
        const auto parts = split(entry, ':');
        if (parts.size() != 3U) continue;
        const auto index = parse_hex(parts[0]);
        if (index >= vector.records.size()) continue;
        vector.records[index].configuration_class =
            static_cast<std::uint8_t>(parse_hex(parts[1]));
        vector.records[index].side =
            static_cast<std::uint8_t>(parse_hex(parts[2]));
      }
    }
    for (std::size_t index = 0U; index < kVectorCandidateCount; ++index) {
      vector.values[index] = parse_hex(fields[9U + index]);
      vector.probabilities[index] = parse_hex(fields[14U + index]);
      vector.fields[index] = parse_hex(fields[19U + index]);
      vector.weights[index] = parse_hex(fields[44U + index]);
    }
    for (std::size_t index = 0U; index < kVectorQueryCount; ++index) {
      vector.effects[index] = parse_hex(fields[24U + index]);
      vector.conditions[index] = parse_hex(fields[34U + index]);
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
  std::array<std::uint8_t, 0x20> reference{};
  std::size_t value_index = 0U;
  std::size_t probability_index = 0U;
  std::size_t field_index = 0U;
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
  if (pointer == current.reference.data()) return "reference";
  return hex32(pointer_value(pointer));
}

inline std::string unit_tag(const void* pointer) {
  if (pointer == context().reference.data()) return "reference";
  const auto value = pointer_value(pointer);
  if (value >= kUnitRecordBase) {
    const auto offset = value - kUnitRecordBase;
    if (offset % kUnitRecordStride == 0U) return hex8(offset / kUnitRecordStride);
  }
  return hex32(value);
}

inline std::string source_tag(std::uint32_t source) {
  const auto state = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().state.data()));
  if ((source & 0xFFFFFF00U) == (state & 0xFFFFFF00U)) return hex8(source);
  return "other:" + hex32(source);
}

inline std::uint8_t __cdecl configuration_class(const void* record) noexcept {
  const auto value = pointer_value(record);
  const auto index = (value - kUnitRecordBase) / kUnitRecordStride;
  const auto result = context().vector->records[index].configuration_class;
  event("class:" + hex8(index) + ':' + hex8(result));
  return result;
}

inline std::uint8_t __cdecl unit_side(const void* record) noexcept {
  auto& current = context();
  if (record == current.reference.data()) {
    event("side:reference:" + hex8(current.vector->reference_side));
    return current.vector->reference_side;
  }
  const auto value = pointer_value(record);
  const auto index = (value - kUnitRecordBase) / kUnitRecordStride;
  const auto result = current.vector->records[index].side;
  event("side:" + hex8(index) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl condition_matches(
    std::uint32_t action, std::uint32_t selector) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->conditions,
                                    current.condition_index++);
  event("condition-match:" + source_tag(action) + ':' + hex32(selector) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall candidate_value(
    void* unit, void*, std::uint8_t action, std::uint32_t source,
    std::int32_t final_adjustment) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->values,
                                    current.value_index++);
  event("value:" + unit_tag(unit) + ':' + hex8(action) + ':' +
        source_tag(source) + ':' + hex32(final_adjustment) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall candidate_probability(
    const void* receiver, void*, const void* unit, std::uint8_t mode,
    std::uint8_t action) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->probabilities,
                                    current.probability_index++);
  event("probability:" + tag(receiver) + ':' + unit_tag(unit) + ':' +
        hex8(mode) + ':' + hex8(action) + ':' + hex32(value));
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

inline std::uint32_t __cdecl unit_field_10(const void* unit) noexcept {
  auto& current = context();
  const auto value = sequence_value(current.vector->fields,
                                    current.field_index++);
  event("field10:" + unit_tag(unit) + ':' + hex32(value));
  return value;
}

inline void __fastcall apply_score_cap_500(
    std::uint32_t* unit, std::uint32_t candidate,
    std::uint32_t limit) noexcept {
  event("cap500:" + unit_tag(unit) + ':' + hex8(candidate) + ':' +
        hex32(limit));
}

inline void __cdecl apply_action_properties(
    std::uint32_t action, std::uint32_t unit) noexcept {
  event("properties:" + source_tag(action) + ':' + hex8(unit));
}

inline void __fastcall prepare_visual(void* object, void*) noexcept {
  event("prepare-visual:" + tag(object));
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
  current.value_index = 0U;
  current.probability_index = 0U;
  current.field_index = 0U;
  current.effect_index = 0U;
  current.condition_index = 0U;
  current.weight_index = 0U;
  current.events.clear();
  current.state.fill(0xA5U);
  current.receiver.fill(0x5AU);
  current.reference.fill(0x3CU);
  store_value(current.state.data(), 0x00U, vector.action);
  store_value(current.state.data(), 0x01U, vector.source);
  store_value(current.state.data(), 0x08U, current.reference.data());
  store_value(current.state.data(), 0x0CU, vector.selected);
  store_value(current.state.data(), 0x254U, vector.availability);
  for (std::size_t index = 0U; index < kCandidateCapacity; ++index) {
    store_value(current.state.data(), 0x0DU + index,
                static_cast<std::uint8_t>(0xFFU));
    store_value(current.state.data(), 0x84U + index * 4U, 0xCCCCCCCCU);
    store_value(current.state.data(), 0x2D8U + index * 4U, 0xDDDDDDDDU);
    current.state[0x255U + index] = 0xEEU;
  }
  store_value(current.state.data(), 0x2D0U, vector.stored_effect);
  store_value(current.state.data(), 0x2D4U, vector.stored_condition);
  store_value(current.state.data(), 0x4ACU, 0x99999999U);

  same_side_action_candidate_dependencies() = {
      &configuration_class,
      &unit_side,
      &condition_matches,
      &candidate_value,
      &candidate_probability,
      &effect_score,
      &condition_weight,
      &selection_weight,
      &unit_field_10,
      &apply_score_cap_500,
      &apply_action_properties,
      &prepare_visual,
  };
  initialize_same_side_action_candidates(current.state.data(), nullptr);
  reset_same_side_action_candidate_dependencies();
  return "name=" + vector.name + " events=" + current.events +
      "state:selected=" + hex8(current.state[0x0CU]) +
      " list=" + bytes(current.state.data(), 0x0DU, kCandidateCapacity) +
      " scores=" + words(current.state.data(), 0x84U, kCandidateCapacity) +
      " classes=" + bytes(current.state.data(), 0x255U,
                          kCandidateCapacity) +
      " effect=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                    0x2D0U)) +
      " condition=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                       0x2D4U)) +
      " weights=" + words(current.state.data(), 0x2D8U,
                          kCandidateCapacity) +
      " enabled=" + hex32(load_value<std::uint32_t>(current.state.data(),
                                                     0x4ACU));
}

}  // namespace initialize_same_side_action_candidates_test_support
