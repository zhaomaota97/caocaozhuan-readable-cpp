#pragma once

#include <caocao/native/action_scores.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_scores_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t swapped = 0;
  std::uint32_t action = 0;
  std::uint32_t source_index = 0;
  std::uint32_t enemy_index = 0;
  std::uint32_t source_action_index = 0;
  std::uint32_t target_action_index = 0;
  std::uint32_t validation = 0;
  std::uint32_t unit_mask = 0;
  std::uint32_t source_stat_2 = 0;
  std::uint32_t source_stat_4 = 0;
  std::uint32_t target_stat_2 = 0;
  std::uint32_t target_stat_4 = 0;
  std::uint32_t marker_4 = 0;
  std::uint32_t marker_6 = 0;
  std::uint32_t marker_7 = 0;
  std::uint32_t target_friendly = 1;
  std::uint32_t global_word = 0;
  std::uint32_t action_class = 0;
  std::uint32_t special_flag = 0;
};

struct State {
  const Vector* vector = nullptr;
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
  if (!stream) throw std::runtime_error("cannot open action-score vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("action-score vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 21U) {
      throw std::runtime_error("malformed action-score row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.expected = parse_number(fields[1]);
    vector.swapped = parse_number(fields[2]);
    vector.action = parse_number(fields[3]);
    vector.source_index = parse_number(fields[4]);
    vector.enemy_index = parse_number(fields[5]);
    vector.source_action_index = parse_number(fields[6]);
    vector.target_action_index = parse_number(fields[7]);
    vector.validation = parse_number(fields[8]);
    vector.unit_mask = parse_number(fields[9]);
    vector.source_stat_2 = parse_number(fields[10]);
    vector.source_stat_4 = parse_number(fields[11]);
    vector.target_stat_2 = parse_number(fields[12]);
    vector.target_stat_4 = parse_number(fields[13]);
    vector.marker_4 = parse_number(fields[14]);
    vector.marker_6 = parse_number(fields[15]);
    vector.marker_7 = parse_number(fields[16]);
    vector.target_friendly = parse_number(fields[17]);
    vector.global_word = parse_number(fields[18]);
    vector.action_class = parse_number(fields[19]);
    vector.special_flag = parse_number(fields[20]);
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

inline std::uint8_t __fastcall hook_friendly(
    const void* unit_record, void*) noexcept {
  if (unit_record == active->enemy_record) {
    event("friendly:enemy");
    return static_cast<std::uint8_t>(active->vector->enemy_index);
  }
  const auto index = unit_index(unit_record);
  event("friendly:unit:" + hex8(index));
  return static_cast<std::uint8_t>(active->vector->target_friendly);
}

inline std::uint32_t __fastcall hook_action_index(
    const void* unit_record, void*) noexcept {
  const auto index = unit_index(unit_record);
  event("action-index:" + hex8(index));
  return index == active->source_index
      ? active->vector->source_action_index
      : active->vector->target_action_index;
}

inline std::uint8_t __fastcall hook_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  event("mask:" + hex8(unit_index(unit_record)) + ':' + hex8(mask));
  return static_cast<std::uint8_t>(active->vector->unit_mask);
}

inline std::uint32_t __fastcall hook_stat_2(
    const void* unit_record, void*) noexcept {
  const auto index = unit_index(unit_record);
  event("stat2:" + hex8(index));
  return index == active->source_index
      ? active->vector->source_stat_2 : active->vector->target_stat_2;
}

inline std::uint32_t __fastcall hook_stat_4(
    const void* unit_record, void*) noexcept {
  const auto index = unit_index(unit_record);
  event("stat4:" + hex8(index));
  return index == active->source_index
      ? active->vector->source_stat_4 : active->vector->target_stat_4;
}

inline std::uint32_t __cdecl hook_validation(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  event("validate:" + hex8(action) + ':' + hex8(unit) + ':' +
        hex8(target) + ':' + hex8(static_cast<std::uint32_t>(show_message)));
  return active->vector->validation;
}

inline std::uint8_t __cdecl hook_state(std::uint8_t action) noexcept {
  event("state:" + hex8(action));
  return 0x7FU;
}

inline std::uint32_t __fastcall hook_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto index = action_index(record);
  const auto side = index == active->vector->source_action_index
      ? "source" : "target";
  event(std::string("present:") + side + ':' + hex8(marker));
  if (marker == 0x34U) return active->vector->marker_4 != 0 ? 1U : 0U;
  if (marker == 0x36U) return active->vector->marker_6 != 0 ? 1U : 0U;
  return active->vector->marker_7 != 0 ? 1U : 0U;
}

inline std::uint8_t __fastcall hook_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto index = action_index(record);
  const auto side = index == active->vector->source_action_index
      ? "source" : "target";
  event(std::string("value:") + side + ':' + hex8(marker));
  if (marker == 0x34U) return static_cast<std::uint8_t>(active->vector->marker_4);
  if (marker == 0x36U) return static_cast<std::uint8_t>(active->vector->marker_6);
  return static_cast<std::uint8_t>(active->vector->marker_7);
}

inline std::uint8_t __fastcall hook_action_class(
    const void* unit_record, void*) noexcept {
  event("class:" + hex8(unit_index(unit_record)));
  return static_cast<std::uint8_t>(active->vector->action_class);
}

inline std::uint8_t __fastcall hook_special_flag(
    const void* unit_record, void*) noexcept {
  event("special:" + hex8(unit_index(unit_record)));
  return static_cast<std::uint8_t>(active->vector->special_flag);
}

inline std::uint16_t __cdecl hook_global_word() noexcept {
  event("global-word");
  return static_cast<std::uint16_t>(active->vector->global_word);
}

inline void install_dependencies() {
  caocao::native::reset_action_score_dependencies();
  auto& hooks = caocao::native::action_score_dependencies();
  hooks.unit_is_friendly = &hook_friendly;
  hooks.unit_action_index = &hook_action_index;
  hooks.unit_mask = &hook_mask;
  hooks.unit_stat_2 = &hook_stat_2;
  hooks.unit_stat_4 = &hook_stat_4;
  hooks.validate_target = &hook_validation;
  hooks.action_state = &hook_state;
  hooks.record_has_marker = &hook_has_marker;
  hooks.record_marker_value = &hook_marker_value;
  hooks.action_class = &hook_action_class;
  hooks.special_unit_flag = &hook_special_flag;
  hooks.global_word = &hook_global_word;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();

  std::array<std::uint8_t, 0x24> acting{};
  std::array<std::uint8_t, 0x24> enemy{};
  acting[4] = static_cast<std::uint8_t>(vector.source_index);
  enemy[4] = static_cast<std::uint8_t>(vector.enemy_index);
  state.enemy_record = enemy.data();
  if (vector.swapped != 0U) {
    state.source_index = static_cast<std::uint8_t>(vector.enemy_index);
    state.target_index = static_cast<std::uint8_t>(vector.source_index);
  } else {
    state.source_index = static_cast<std::uint8_t>(vector.source_index);
    state.target_index = static_cast<std::uint8_t>(vector.enemy_index);
  }

  const auto result = action_score_default_action_score(
      acting.data(), nullptr, static_cast<std::int32_t>(vector.swapped),
      enemy.data(), static_cast<std::uint8_t>(vector.action));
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

}  // namespace action_scores_test_support
