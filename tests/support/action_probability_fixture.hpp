#pragma once

#include <caocao/native/action_scores.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace action_probability_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t expected = 0;
  std::uint32_t mode = 0;
  std::uint32_t random_result = 0;
  std::uint32_t swapped = 0;
  std::uint32_t action = 0;
  std::uint32_t source_index = 0;
  std::uint32_t enemy_index = 0;
  std::uint32_t source_action_index = 0;
  std::uint32_t target_action_index = 0;
  std::uint32_t source_class = 0;
  std::uint32_t target_class = 0;
  std::uint32_t unit_mask = 0;
  std::uint32_t source_stat = 0;
  std::uint32_t target_stat = 0;
  std::uint32_t marker_38 = 0;
  std::uint32_t marker_27 = 0;
  std::uint32_t value_27 = 0;
  std::uint32_t marker_35 = 0;
  std::uint32_t value_35 = 0;
  std::uint32_t marker_37 = 0;
  std::uint32_t value_37 = 0;
  std::uint32_t score_result = 0;
};

struct State {
  const Vector* vector = nullptr;
  const void* unit_record = nullptr;
  const void* enemy_record = nullptr;
  std::uint8_t source_index = 0;
  std::uint8_t target_index = 0;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) {
    throw std::runtime_error("invalid hexadecimal value: " + text);
  }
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open action-probability vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("action-probability vector file is empty");
  }
  const auto headings = split(line, '\t');
  std::unordered_map<std::string, std::size_t> columns;
  for (std::size_t index = 0; index < headings.size(); ++index) {
    columns.emplace(headings[index], index);
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != headings.size()) {
      throw std::runtime_error("malformed action-probability row: " + line);
    }
    auto number = [&](const char* name) {
      return parse_number(fields.at(columns.at(name)));
    };
    Vector vector;
    vector.name = fields.at(columns.at("case"));
    vector.operation = fields.at(columns.at("operation"));
    vector.expected = number("expected");
    vector.mode = number("mode");
    vector.random_result = number("random_result");
    vector.swapped = number("swapped");
    vector.action = number("action");
    vector.source_index = number("source_index");
    vector.enemy_index = number("enemy_index");
    vector.source_action_index = number("source_action_index");
    vector.target_action_index = number("target_action_index");
    vector.source_class = number("source_class");
    vector.target_class = number("target_class");
    vector.unit_mask = number("unit_mask");
    vector.source_stat = number("source_stat");
    vector.target_stat = number("target_stat");
    vector.marker_38 = number("marker38");
    vector.marker_27 = number("marker27");
    vector.value_27 = number("value27");
    vector.marker_35 = number("marker35");
    vector.value_35 = number("value35");
    vector.marker_37 = number("marker37");
    vector.value_37 = number("value37");
    vector.score_result = number("score_result");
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

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline std::uint32_t pointer_low(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::uint32_t unit_index(const void* pointer) {
  return (pointer_low(pointer) - kUnitRecordBase) / kUnitRecordStride;
}

inline std::uint32_t action_index(const void* pointer) {
  return (pointer_low(pointer) - kActionRecordBase) / kActionRecordStride;
}

inline bool is_source(const void* unit_record) {
  return unit_index(unit_record) == active->source_index;
}

inline std::uint8_t __fastcall hook_friendly(
    const void* enemy_record, void*) noexcept {
  if (enemy_record != active->enemy_record) return 0xEEU;
  event("friendly:enemy");
  return static_cast<std::uint8_t>(active->vector->enemy_index);
}

inline std::uint32_t __fastcall hook_action_index(
    const void* unit_record, void*) noexcept {
  const auto index = unit_index(unit_record);
  event("action-index:" + hex8(index));
  return is_source(unit_record) ? active->vector->source_action_index
                                : active->vector->target_action_index;
}

inline std::uint8_t __fastcall hook_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  event("mask:" + hex8(unit_index(unit_record)) + ':' + hex8(mask));
  return static_cast<std::uint8_t>(active->vector->unit_mask);
}

inline std::uint32_t __fastcall hook_stat(
    const void* unit_record, void*) noexcept {
  const auto index = unit_index(unit_record);
  event("stat:" + hex8(index));
  return is_source(unit_record) ? active->vector->source_stat
                                : active->vector->target_stat;
}

inline std::uint32_t __fastcall hook_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto source = action_index(record) == active->vector->source_action_index;
  const auto side = source ? "source" : "target";
  event(std::string("present:") + side + ':' + hex8(marker));
  if (marker == 0x38U) return active->vector->marker_38 != 0U ? 1U : 0U;
  if (marker == 0x27U) return source ? active->vector->marker_27 : 0U;
  if (marker == 0x35U) return source ? 0U : active->vector->marker_35;
  return source ? 0U : active->vector->marker_37;
}

inline std::uint8_t __fastcall hook_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto source = action_index(record) == active->vector->source_action_index;
  const auto side = source ? "source" : "target";
  event(std::string("value:") + side + ':' + hex8(marker));
  if (marker == 0x27U) return static_cast<std::uint8_t>(active->vector->value_27);
  if (marker == 0x35U) return static_cast<std::uint8_t>(active->vector->value_35);
  return static_cast<std::uint8_t>(active->vector->value_37);
}

inline std::uint8_t __fastcall hook_action_class(
    const void* unit_record, void*) noexcept {
  if (unit_record == active->unit_record) {
    event("class:direct");
    return static_cast<std::uint8_t>(active->vector->source_class);
  }
  const auto index = unit_index(unit_record);
  event("class:" + hex8(index));
  return static_cast<std::uint8_t>(
      is_source(unit_record) ? active->vector->source_class
                             : active->vector->target_class);
}

inline std::uint32_t __fastcall hook_score_action(
    const void* acting_record, void*, std::int32_t swapped,
    const void* enemy_record, std::uint8_t action) noexcept {
  event("score:" + hex8(acting_record == active->unit_record) + ':' +
        hex8(enemy_record == active->enemy_record) + ':' +
        hex8(static_cast<std::uint32_t>(swapped)) + ':' + hex8(action));
  return active->vector->score_result;
}

inline std::uint8_t __cdecl hook_random(std::uint32_t threshold) noexcept {
  event("random:" + hex8(threshold));
  return static_cast<std::uint8_t>(active->vector->random_result);
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_action_score_dependencies();
  auto& hooks = action_score_dependencies();
  hooks.unit_is_friendly = &hook_friendly;
  hooks.unit_action_index = &hook_action_index;
  hooks.unit_mask = &hook_mask;
  hooks.unit_stat_3 = &hook_stat;
  hooks.record_has_marker = &hook_has_marker;
  hooks.record_marker_value = &hook_marker_value;
  hooks.action_class = &hook_action_class;
  hooks.score_action = &hook_score_action;
  hooks.random_less_than = &hook_random;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;

  std::array<std::uint8_t, 0x24> acting{};
  std::array<std::uint8_t, 0x24> enemy{};
  acting[4] = static_cast<std::uint8_t>(vector.source_index);
  enemy[4] = static_cast<std::uint8_t>(vector.enemy_index);
  state.unit_record = acting.data();
  state.enemy_record = enemy.data();
  const auto effective_swapped = vector.operation == "relation"
      ? vector.swapped : 0U;
  state.source_index = static_cast<std::uint8_t>(
      effective_swapped != 0U ? vector.enemy_index : vector.source_index);
  state.target_index = static_cast<std::uint8_t>(
      effective_swapped != 0U ? vector.source_index : vector.enemy_index);
  detail::install_dependencies();

  std::uint32_t result = 0;
  if (vector.operation == "gate") {
    result = source_class_gate_44005d(acting.data(), nullptr);
  } else if (vector.operation == "relation") {
    result = relation_probability_43b50d(
        acting.data(), nullptr, static_cast<std::int32_t>(vector.swapped),
        enemy.data(), static_cast<std::uint8_t>(vector.action));
  } else if (vector.operation == "wrapper") {
    result = action_probability_43b4b0(
        acting.data(), nullptr, enemy.data(),
        static_cast<std::uint8_t>(vector.mode),
        static_cast<std::uint8_t>(vector.action));
  } else {
    throw std::runtime_error("unknown action-probability operation: " +
                             vector.operation);
  }

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_score_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_probability_test_support
