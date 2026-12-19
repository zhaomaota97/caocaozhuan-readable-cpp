#pragma once

#include <caocao/native/combat_score.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace combat_score_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t target_action_index = 0;
  std::uint32_t target_unit_index = 0;
  std::uint32_t probability_enabled = 0;
  std::uint32_t reduce_score = 0;
  std::uint32_t probability_result = 0;
  std::uint32_t source_chance = 0;
  std::uint32_t target_chance = 0;
  std::uint32_t source_class = 0;
  std::uint32_t target_class = 0;
  std::uint32_t source_attack = 0;
  std::uint32_t target_defense = 0;
  std::uint32_t source_record_byte = 0;
  std::uint32_t target_unit_action_index = 0;
  std::uint32_t marker_3d = 0;
  std::uint32_t value_3d = 0;
  std::uint32_t marker_2d = 0;
  std::uint32_t value_2d = 0;
  std::uint32_t random_result = 0;
  std::uint32_t capacity = 0;
};

struct State {
  const Vector* vector = nullptr;
  const void* source_record = nullptr;
  const void* target_record = nullptr;
  const void* target_unit = nullptr;
  const void* target_action_record = nullptr;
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
  if (!stream) throw std::runtime_error("cannot open combat-score vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("combat-score vector file is empty");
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
      throw std::runtime_error("malformed combat-score row: " + line);
    }
    auto number = [&](const char* name) {
      return parse_number(fields.at(columns.at(name)));
    };
    Vector vector;
    vector.name = fields.at(columns.at("case"));
    vector.expected = number("expected");
    vector.target_action_index = number("target_action_index");
    vector.target_unit_index = number("target_unit_index");
    vector.probability_enabled = number("probability_enabled");
    vector.reduce_score = number("reduce_score");
    vector.probability_result = number("probability_result");
    vector.source_chance = number("source_chance");
    vector.target_chance = number("target_chance");
    vector.source_class = number("source_class");
    vector.target_class = number("target_class");
    vector.source_attack = number("source_attack");
    vector.target_defense = number("target_defense");
    vector.source_record_byte = number("source_record_byte");
    vector.target_unit_action_index = number("target_unit_action_index");
    vector.marker_3d = number("marker3d");
    vector.value_3d = number("value3d");
    vector.marker_2d = number("marker2d");
    vector.value_2d = number("value2d");
    vector.random_result = number("random_result");
    vector.capacity = number("capacity");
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

inline std::uint32_t pointer_low(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void event(const std::string& text) {
  active->events << text << '/';
}

inline std::uint32_t __cdecl hook_action_index(
    std::uint32_t record_address) noexcept {
  event("action-index:" + hex8(record_address == pointer_low(active->target_record)));
  return active->vector->target_action_index;
}

inline std::uint32_t __cdecl hook_unit_lookup(
    std::uint32_t action_index) noexcept {
  event("lookup:" + hex8(action_index));
  return active->vector->target_unit_index;
}

inline std::uint32_t __fastcall hook_chance(
    const void* record, void*) noexcept {
  const auto source = record == active->source_record;
  event(std::string("chance:") + (source ? "source" : "target"));
  return source ? active->vector->source_chance : active->vector->target_chance;
}

inline std::uint32_t __fastcall hook_class(
    const void* record, void*) noexcept {
  const auto source = record == active->source_record;
  event(std::string("class:") + (source ? "source" : "target"));
  return source ? active->vector->source_class : active->vector->target_class;
}

inline std::uint32_t __fastcall hook_attack(
    const void* record, void*) noexcept {
  event("attack:" + hex8(record == active->source_record));
  return active->vector->source_attack;
}

inline std::uint32_t __fastcall hook_defense(
    const void* record, void*) noexcept {
  event("defense:" + hex8(record == active->target_unit));
  return active->vector->target_defense;
}

inline std::uint32_t __fastcall hook_record_byte(
    const void* record, void*) noexcept {
  event("record-byte:" + hex8(record == active->source_record));
  return active->vector->source_record_byte;
}

inline std::uint32_t __fastcall hook_probability(
    const void* source, void*, const void* target,
    std::uint8_t mode, std::uint8_t action) noexcept {
  event("probability:" + hex8(source == active->source_record) + ':' +
        hex8(target == active->target_unit) + ':' + hex8(mode) + ':' +
        hex8(action));
  return active->vector->probability_result;
}

inline std::uint32_t __fastcall hook_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto side = marker == 0x2DU ? "source" : "target";
  event(std::string("present:") + side + ':' + hex8(marker));
  (void)record;
  return marker == 0x3DU ? active->vector->marker_3d
                         : active->vector->marker_2d;
}

inline std::uint8_t __fastcall hook_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto side = marker == 0x2DU ? "source" : "target";
  event(std::string("value:") + side + ':' + hex8(marker));
  (void)record;
  return static_cast<std::uint8_t>(
      marker == 0x3DU ? active->vector->value_3d : active->vector->value_2d);
}

inline std::uint32_t __fastcall hook_unit_action_index(
    const void* record, void*) noexcept {
  event("unit-action:" + hex8(record == active->target_unit));
  return active->vector->target_unit_action_index;
}

inline std::uint32_t __fastcall hook_capacity(
    const void* record, void*) noexcept {
  event("capacity:" + hex8(record == active->target_unit));
  return active->vector->capacity;
}

inline std::uint32_t __cdecl hook_random(std::uint32_t limit) noexcept {
  event("random:" + hex8(limit));
  return active->vector->random_result;
}

inline void install_dependencies() {
  using namespace caocao::native;
  reset_combat_score_dependencies();
  auto& hooks = combat_score_dependencies();
  hooks.action_index_from_record = &hook_action_index;
  hooks.unit_index_by_action = &hook_unit_lookup;
  hooks.unit_chance = &hook_chance;
  hooks.unit_class = &hook_class;
  hooks.unit_attack = &hook_attack;
  hooks.unit_defense = &hook_defense;
  hooks.source_record_byte = &hook_record_byte;
  hooks.probability = &hook_probability;
  hooks.record_has_marker = &hook_has_marker;
  hooks.record_marker_value = &hook_marker_value;
  hooks.unit_action_index = &hook_unit_action_index;
  hooks.unit_capacity = &hook_capacity;
  hooks.random_below = &hook_random;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;

  std::array<std::uint8_t, 0x48> source{};
  std::array<std::uint8_t, 0x48> target{};
  state.source_record = source.data();
  state.target_record = target.data();
  state.target_unit = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x004B2C50U +
          (vector.target_unit_index & 0xFFU) * 0x24U));
  state.target_action_record = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x004A1B68U +
          vector.target_unit_action_index * 0x48U));
  detail::install_dependencies();
  const auto result = combat_score_43bc4b(
      source.data(), nullptr, target.data(),
      static_cast<std::int32_t>(vector.probability_enabled),
      static_cast<std::int32_t>(vector.reduce_score));

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_combat_score_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace combat_score_test_support
