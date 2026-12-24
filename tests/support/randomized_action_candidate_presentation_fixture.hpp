#pragma once

#include <caocao/native/randomized_action_candidate_presentation.hpp>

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

namespace randomized_action_candidate_presentation_test_support {

using namespace caocao::native;

constexpr std::size_t kStateSize = 0x4B4U;
constexpr std::size_t kRecordCount = 0x73U;
constexpr std::size_t kRecordStride = 0x24U;
constexpr std::size_t kDisplayedCandidates = 16U;

struct Coordinates {
  std::uint8_t x = 0U;
  std::uint8_t y = 0U;
};

struct Vector {
  std::string name;
  std::uint8_t action = 0U;
  std::uint8_t source = 0U;
  std::uint8_t selected = 0U;
  std::vector<std::uint8_t> configured;
  std::vector<std::uint8_t> eligible;
  std::vector<std::uint32_t> random_classes;
  std::vector<std::uint32_t> effects;
  std::vector<std::uint32_t> conditions;
  std::vector<std::uint32_t> weights;
  std::vector<std::uint32_t> action_values;
  std::vector<std::uint32_t> record_values;
  std::vector<Coordinates> coordinates;
  std::vector<std::uint64_t> tile_origins;
  std::uint32_t effect_stored = 0U;
  std::uint32_t condition_stored = 0U;
  std::uint8_t condition_byte = 0U;
};

inline std::uint64_t parse_hex(const std::string &text) {
  if (text.empty() || text == "-")
    return 0U;
  return std::stoull(text, nullptr, 16);
}

inline std::vector<std::string> split(const std::string &text, char delimiter) {
  std::vector<std::string> result;
  if (text.empty() || text == "-")
    return result;
  std::size_t start = 0U;
  while (true) {
    const auto end = text.find(delimiter, start);
    result.push_back(text.substr(start, end - start));
    if (end == std::string::npos)
      break;
    start = end + 1U;
  }
  return result;
}

inline std::vector<std::uint8_t> parse_bytes(const std::string &text) {
  std::vector<std::uint8_t> result;
  for (const auto &item : split(text, ',')) {
    result.push_back(static_cast<std::uint8_t>(parse_hex(item)));
  }
  return result;
}

inline std::vector<std::uint32_t> parse_words(const std::string &text) {
  std::vector<std::uint32_t> result;
  for (const auto &item : split(text, ',')) {
    result.push_back(static_cast<std::uint32_t>(parse_hex(item)));
  }
  return result;
}

inline std::vector<std::uint64_t> parse_long_words(const std::string &text) {
  std::vector<std::uint64_t> result;
  for (const auto &item : split(text, ','))
    result.push_back(parse_hex(item));
  return result;
}

inline std::vector<Coordinates> parse_coordinates(const std::string &text) {
  std::vector<Coordinates> result;
  for (const auto &item : split(text, ',')) {
    const auto pair = split(item, ':');
    if (pair.size() != 2U)
      continue;
    result.push_back({static_cast<std::uint8_t>(parse_hex(pair[0])),
                      static_cast<std::uint8_t>(parse_hex(pair[1]))});
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char *path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty())
      continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 17U)
      continue;
    Vector vector;
    vector.name = fields[0];
    vector.action = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.selected = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.configured = parse_bytes(fields[4]);
    vector.eligible = parse_bytes(fields[5]);
    vector.random_classes = parse_words(fields[6]);
    vector.effects = parse_words(fields[7]);
    vector.conditions = parse_words(fields[8]);
    vector.weights = parse_words(fields[9]);
    vector.action_values = parse_words(fields[10]);
    vector.record_values = parse_words(fields[11]);
    vector.coordinates = parse_coordinates(fields[12]);
    vector.tile_origins = parse_long_words(fields[13]);
    vector.effect_stored = static_cast<std::uint32_t>(parse_hex(fields[14]));
    vector.condition_stored = static_cast<std::uint32_t>(parse_hex(fields[15]));
    vector.condition_byte = static_cast<std::uint8_t>(parse_hex(fields[16]));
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

inline std::string hex64(std::uint64_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') << std::setw(16)
         << value;
  return output.str();
}

template <typename T, typename U>
T sequence_value(const std::vector<U> &values, std::size_t index,
                 const T &fallback) {
  return values.empty()
             ? fallback
             : static_cast<T>(values[std::min(index, values.size() - 1U)]);
}

template <typename T>
void store_value(void *object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t *>(object) + offset, &value,
              sizeof(value));
}

template <typename T> T load_value(const void *object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t *>(object) + offset,
              sizeof(value));
  return value;
}

inline bool contains(const std::vector<std::uint8_t> &values,
                     std::uint8_t value) {
  return std::find(values.begin(), values.end(), value) != values.end();
}

struct Context {
  const Vector *vector = nullptr;
  std::array<std::uint8_t, kStateSize> state{};
  std::array<std::uint8_t, kRecordCount * kRecordStride> records{};
  Coordinates coordinates{};
  std::uint8_t condition_object = 0U;
  std::uint8_t camera_object = 0U;
  std::uint8_t sound_object = 0U;
  std::uint8_t timing_object = 0U;
  std::uint8_t scan_index = 0U;
  std::uint8_t current_condition = 0U;
  std::size_t config_queries = 0U;
  std::size_t condition_matches = 0U;
  std::size_t random_index = 0U;
  std::size_t effect_index = 0U;
  std::size_t condition_index = 0U;
  std::size_t weight_index = 0U;
  std::size_t action_index = 0U;
  std::size_t record_index = 0U;
  std::size_t coordinate_index = 0U;
  std::size_t tile_index = 0U;
  std::string events;
};

inline Context &context() {
  static Context value;
  return value;
}

inline void event(const std::string &text) { context().events += text + ';'; }

inline std::uint8_t *record_at(std::uint8_t index) {
  return context().records.data() +
         static_cast<std::size_t>(index) * kRecordStride;
}

inline std::uint8_t record_index(const void *record) {
  const auto *bytes = static_cast<const std::uint8_t *>(record);
  return static_cast<std::uint8_t>((bytes - context().records.data()) /
                                   kRecordStride);
}

inline std::string tag(const void *object) {
  auto &current = context();
  if (object == current.state.data())
    return "state";
  if (object == &current.condition_object)
    return "condition";
  if (object == &current.camera_object)
    return "camera";
  if (object == &current.sound_object)
    return "sound";
  if (object == &current.timing_object)
    return "timing";
  if (object >= current.records.data() &&
      object < current.records.data() + current.records.size()) {
    return "record:" + hex8(record_index(object));
  }
  return hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object)));
}

inline std::uint8_t __cdecl configuration_byte(const void *record) {
  auto &current = context();
  ++current.config_queries;
  current.scan_index = record_index(record);
  return contains(current.vector->configured, current.scan_index) ? 2U : 0U;
}

inline std::uint32_t __cdecl condition_matches(std::uint32_t action,
                                               std::uint32_t source) {
  auto &current = context();
  const auto result =
      contains(current.vector->eligible, current.scan_index) ? 1U : 0U;
  ++current.condition_matches;
  event("condition-match:" + hex8(current.scan_index) + ':' + hex8(action) +
        ':' + hex8(source) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __cdecl random_modulo(std::uint32_t limit) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(
      current.vector->random_classes, current.random_index++, 0U);
  event("random:" + hex8(current.state[0x0CU]) + ':' + hex32(limit) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __cdecl action_value(void *, void *, std::uint8_t action,
                                          std::uint32_t unit,
                                          std::int32_t adjustment) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(
      current.vector->action_values, current.action_index++, 0U);
  event("action-value:" + hex8(current.state[0x0CU]) + ':' + hex8(action) +
        ':' + hex8(unit) + ':' + hex32(static_cast<std::uint32_t>(adjustment)) +
        ':' + hex32(value));
  return value;
}

inline std::uint32_t __cdecl effect_score(void *state, void *,
                                          std::uint32_t candidate) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(current.vector->effects,
                                                   current.effect_index++, 0U);
  event("effect:" + tag(state) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __cdecl condition_weight(void *state, void *) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(
      current.vector->conditions, current.condition_index++, 0U);
  event("condition:" + tag(state) + ':' + hex8(current.state[0x0CU]) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __cdecl selection_weight(const void *state, void *,
                                              std::uint32_t candidate) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(current.vector->weights,
                                                   current.weight_index++, 0U);
  event("weight:" + tag(state) + ':' + hex8(candidate) + ':' + hex32(value));
  return value;
}

inline void __cdecl prepare_visual(void *state, void *) {
  event("prepare-visual:" + tag(state));
}

inline void __cdecl sort_units(void *state, void *) {
  event("sort:" + tag(state));
}

inline std::uint8_t __cdecl condition_byte(void *state, void *) {
  event("byte:" + tag(state) + ':' + hex8(context().current_condition));
  return context().current_condition;
}

inline void __cdecl advance_condition(void *state, void *) {
  auto &current = context();
  event("advance:" + tag(state) + ':' + hex8(current.current_condition));
  current.current_condition =
      static_cast<std::uint8_t>((current.current_condition + 1U) & 7U);
}

inline void __cdecl refresh_map(void *state, void *) {
  event("refresh:" + tag(state));
}

inline void __cdecl apply_direction(std::uint32_t action,
                                    std::uint32_t candidate) {
  event("direction:" + hex8(action) + ':' + hex8(candidate));
}

inline void __cdecl apply_properties(std::uint32_t action,
                                     std::uint32_t candidate) {
  event("properties:" + hex8(action) + ':' + hex8(candidate));
}

inline std::uint32_t __cdecl record_value(const void *record, void *) {
  auto &current = context();
  const auto value = sequence_value<std::uint32_t>(
      current.vector->record_values, current.record_index++, 0U);
  event("record-value:" + tag(record) + ':' + hex32(value));
  return value;
}

inline void __cdecl apply_record_cap(void *record, void *hidden_edx,
                                     std::uint32_t value) {
  event(std::string{'c', 'a', 'p', '-', 'e', 'd', 'x', ':'} + tag(record) +
        ':' + hex8(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(hidden_edx))));
  event("cap:" + tag(record) + ':' + hex32(value));
}

inline void __cdecl wait_for_timing() { event("wait"); }

inline void __cdecl play_sound(void *state, std::int32_t sound,
                               std::int32_t restart) {
  event("sound:" + tag(state) + ':' + hex32(static_cast<std::uint32_t>(sound)) +
        ':' + hex32(static_cast<std::uint32_t>(restart)));
}

inline void __cdecl set_deadline(void *state, void *, std::uint32_t amount) {
  event("deadline:" + tag(state) + ':' + hex32(amount));
}

inline std::uint8_t *__cdecl coordinates(void *record, void *) {
  auto &current = context();
  if (!current.vector->coordinates.empty()) {
    const auto &value = current.vector->coordinates[std::min(
        current.coordinate_index, current.vector->coordinates.size() - 1U)];
    current.coordinates = value;
  }
  ++current.coordinate_index;
  event("coordinates:" + tag(record) + ':' + hex8(current.coordinates.x) + ':' +
        hex8(current.coordinates.y));
  return reinterpret_cast<std::uint8_t *>(&current.coordinates);
}

inline std::uint8_t *__cdecl copy_coordinates(std::uint8_t *destination,
                                              const std::uint8_t *source) {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy:" + hex8(source[0]) + ':' + hex8(source[1]));
  return destination;
}

inline void __cdecl set_map_origin(void *state, void *, std::uint32_t x,
                                   std::uint32_t y) {
  event("origin:" + tag(state) + ':' + hex8(x) + ':' + hex8(y));
}

inline void __cdecl resolve_map_cursor(void *state, void *,
                                       const std::uint8_t *position) {
  event("cursor:" + tag(state) + ':' + hex8(position[0]) + ':' +
        hex8(position[1]));
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t packed) {
  auto &current = context();
  const auto value = sequence_value<std::uint64_t>(current.vector->tile_origins,
                                                   current.tile_index++, 0U);
  event("tile:" + hex32(packed) + ':' + hex64(value));
  return value;
}

inline void __cdecl draw_unit(std::int32_t x, std::int32_t y,
                              std::uint32_t candidate) {
  event("draw:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex8(candidate));
}

inline std::string words(const void *object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty())
      output += ',';
    output += hex32(load_value<std::uint32_t>(object, offset + index * 4U));
  }
  return output;
}

inline std::string bytes(const void *object, std::size_t offset,
                         std::size_t count) {
  std::string output;
  const auto *data = static_cast<const std::uint8_t *>(object);
  for (std::size_t index = 0U; index < count; ++index) {
    if (!output.empty())
      output += ',';
    output += hex8(data[offset + index]);
  }
  return output;
}

inline std::string run(const Vector &vector) {
  auto &current = context();
  current.vector = &vector;
  current.state.fill(0xA5U);
  current.records.fill(0U);
  current.coordinates = {};
  current.scan_index = 0U;
  current.current_condition = vector.condition_byte;
  current.config_queries = 0U;
  current.condition_matches = 0U;
  current.random_index = 0U;
  current.effect_index = 0U;
  current.condition_index = 0U;
  current.weight_index = 0U;
  current.action_index = 0U;
  current.record_index = 0U;
  current.coordinate_index = 0U;
  current.tile_index = 0U;
  current.events.clear();

  current.state[0x00U] = vector.action;
  current.state[0x01U] = vector.source;
  current.state[0x0CU] = vector.selected;
  for (std::size_t index = 0U; index < kDisplayedCandidates + 1U; ++index) {
    current.state[0x0DU + index] = 0xFFU;
  }
  current.state[0x0DU + kDisplayedCandidates] = 0xFFU;
  for (std::size_t index = 0U; index < kDisplayedCandidates; ++index) {
    current.state[0x255U + index] = 0xEEU;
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

  randomized_action_presentation_dependencies() = {
      &configuration_byte,
      &condition_matches,
      &random_modulo,
      &action_value,
      &effect_score,
      &condition_weight,
      &selection_weight,
      &prepare_visual,
      &sort_units,
      &condition_byte,
      &advance_condition,
      &refresh_map,
      &apply_direction,
      &apply_properties,
      &record_value,
      &apply_record_cap,
      &wait_for_timing,
      &play_sound,
      &set_deadline,
      &coordinates,
      &copy_coordinates,
      &set_map_origin,
      &resolve_map_cursor,
      &tile_origin,
      &draw_unit,
      current.records.data(),
      &current.condition_object,
      &current.camera_object,
      &current.sound_object,
      &current.timing_object,
  };
  initialize_randomized_action_presentation(current.state.data(), nullptr);
  reset_randomized_action_presentation_dependencies();
  std::string result = "name:";
  result += vector.name;
  result += ' ';
  result += "events:";
  result += current.events;
  result += ' ';
  result += "configs:";
  result += std::to_string(current.config_queries);
  result += ' ';
  result += "matches:";
  result += std::to_string(current.condition_matches);
  result += ' ';
  result += "selected:";
  result += hex8(current.state[0x0CU]);
  result += ' ';
  result += "slots:";
  result += bytes(current.state.data(), 0x0DU, kDisplayedCandidates);
  result += ' ';
  result += "scores:";
  result += words(current.state.data(), 0x84U, kDisplayedCandidates);
  result += ' ';
  result += "classes:";
  result += bytes(current.state.data(), 0x255U, kDisplayedCandidates);
  result += ' ';
  result += "effect:";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x2D0U));
  result += ' ';
  result += "condition:";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x2D4U));
  result += ' ';
  result += "weights:";
  result += words(current.state.data(), 0x2D8U, kDisplayedCandidates);
  result += ' ';
  result += "copy:";
  result += bytes(current.state.data(), 0x2CBU, 2U);
  result += ' ';
  result += "condition-byte:";
  result += hex8(current.current_condition);
  result += ' ';
  result += "completion:";
  result += hex32(load_value<std::uint32_t>(current.state.data(), 0x4ACU));
  return result;
}

} // namespace randomized_action_candidate_presentation_test_support
