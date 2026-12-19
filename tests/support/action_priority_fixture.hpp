#pragma once

#include <caocao/native/action_priority.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_priority_test_support {
namespace detail {

constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::uint32_t expected = 0;
  std::uint32_t action = 0;
  std::uint32_t deterministic = 0;
  std::uint32_t basic = 0;
  std::uint32_t special = 0;
  std::uint32_t relation = 0;
  std::uint32_t validation = 0;
  std::uint32_t target_friendly = 0;
  std::uint32_t condition = 0;
  std::uint32_t source_stat_2 = 0;
  std::uint32_t target_stat_2 = 0;
  std::uint32_t target_action_type = 0;
  std::uint32_t class_value = 0;
  std::uint32_t state_first = 0;
  std::uint32_t state_second = 0;
  std::uint32_t source_marker_2f_present = 0;
  std::uint32_t source_marker_2f_value = 0;
  std::uint32_t source_marker_30_present = 0;
  std::uint32_t source_marker_30_value = 0;
  std::uint32_t target_marker_3b_present = 0;
  std::uint32_t target_marker_3b_value = 0;
  std::uint32_t random_7 = 0;
  std::uint32_t limit_10 = 0;
  std::uint32_t limit_14 = 0;
  std::uint32_t source_action_index = 0;
  std::uint32_t acting_index = 0;
  std::uint32_t target_index = 0;
};

struct State {
  const Vector* vector = nullptr;
  const void* acting_record = nullptr;
  const void* target_record = nullptr;
  const void* target_action_record = nullptr;
  std::uint32_t source_action_pointer = 0;
  std::uint32_t state_calls = 0;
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
  if (!stream) throw std::runtime_error("cannot open action-priority vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("action-priority vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 28U) {
      throw std::runtime_error("malformed action-priority row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    for (std::size_t index = 1; index < fields.size(); ++index) {
      const auto value = parse_number(fields[index]);
      switch (index) {
        case 1: vector.expected = value; break;
        case 2: vector.action = value; break;
        case 3: vector.deterministic = value; break;
        case 4: vector.basic = value; break;
        case 5: vector.special = value; break;
        case 6: vector.relation = value; break;
        case 7: vector.validation = value; break;
        case 8: vector.target_friendly = value; break;
        case 9: vector.condition = value; break;
        case 10: vector.source_stat_2 = value; break;
        case 11: vector.target_stat_2 = value; break;
        case 12: vector.target_action_type = value; break;
        case 13: vector.class_value = value; break;
        case 14: vector.state_first = value; break;
        case 15: vector.state_second = value; break;
        case 16: vector.source_marker_2f_present = value; break;
        case 17: vector.source_marker_2f_value = value; break;
        case 18: vector.source_marker_30_present = value; break;
        case 19: vector.source_marker_30_value = value; break;
        case 20: vector.target_marker_3b_present = value; break;
        case 21: vector.target_marker_3b_value = value; break;
        case 22: vector.random_7 = value; break;
        case 23: vector.limit_10 = value; break;
        case 24: vector.limit_14 = value; break;
        case 25: vector.source_action_index = value; break;
        case 26: vector.acting_index = value; break;
        case 27: vector.target_index = value; break;
      }
    }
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

inline std::uint8_t __cdecl hook_basic(std::uint8_t action) noexcept {
  event("basic:" + hex8(action));
  return static_cast<std::uint8_t>(active->vector->basic);
}

inline std::uint8_t __cdecl hook_special(std::uint8_t action) noexcept {
  event("special:" + hex8(action));
  return static_cast<std::uint8_t>(active->vector->special);
}

inline std::uint8_t __fastcall hook_relation(
    const void* acting_record, void*, const void* target_record,
    std::uint8_t mode, std::uint8_t action) noexcept {
  event("relation:" + hex8(acting_record == active->acting_record ? 1U : 0U) +
        ':' + hex8(target_record == active->target_record ? 1U : 0U) +
        ':' + hex8(mode) + ':' + hex8(action));
  return static_cast<std::uint8_t>(active->vector->relation);
}

inline std::uint32_t __cdecl hook_validation(
    std::uint8_t action, std::uint8_t unit, std::uint8_t target,
    std::int32_t show_message) noexcept {
  event("validate:" + hex8(action) + ':' + hex8(unit) + ':' +
        hex8(target) + ':' + hex8(static_cast<std::uint32_t>(show_message)));
  return active->vector->validation;
}

inline std::uint8_t __fastcall hook_friendly(
    const void* record, void*) noexcept {
  event("friendly:" + hex8(record == active->target_record ? 1U : 0U));
  return static_cast<std::uint8_t>(active->vector->target_friendly);
}

inline std::uint32_t __fastcall hook_stat_2(
    const void* record, void*) noexcept {
  const auto source = record == active->acting_record;
  event(std::string("stat2:") + (source ? "source" : "target"));
  return source ? active->vector->source_stat_2
                : active->vector->target_stat_2;
}

inline std::uint32_t __fastcall hook_condition(
    const void* record, void*) noexcept {
  event("condition:" + hex8(record == active->acting_record ? 1U : 0U));
  return active->vector->condition;
}

inline std::uint8_t __fastcall hook_target_type(
    const void* record, void*) noexcept {
  event("type:" + hex8(record == active->target_action_record ? 1U : 0U));
  return static_cast<std::uint8_t>(active->vector->target_action_type);
}

inline std::uint8_t __fastcall hook_class(
    const void* record, void*) noexcept {
  event("class:" + hex8(record == active->acting_record ? 1U : 0U));
  return static_cast<std::uint8_t>(active->vector->class_value);
}

inline std::uint8_t __cdecl hook_state(std::uint8_t action) noexcept {
  const auto result = active->state_calls++ == 0U
      ? active->vector->state_first : active->vector->state_second;
  event("state:" + hex8(action) + ':' + hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::string marker_side(const void* record) noexcept {
  if (record == active->target_action_record) return "target";
  return reinterpret_cast<std::uintptr_t>(record) ==
          active->source_action_pointer ? "source" : "unknown";
}

inline std::uint32_t __fastcall hook_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto side = marker_side(record);
  event("present:" + side + ':' + hex8(marker));
  if (marker == 0x2FU) return active->vector->source_marker_2f_present;
  if (marker == 0x30U) return active->vector->source_marker_30_present;
  return active->vector->target_marker_3b_present;
}

inline std::uint8_t __fastcall hook_marker_value(
    const void* record, void*, std::uint8_t marker) noexcept {
  const auto side = marker_side(record);
  event("value:" + side + ':' + hex8(marker));
  if (marker == 0x2FU) {
    return static_cast<std::uint8_t>(active->vector->source_marker_2f_value);
  }
  if (marker == 0x30U) {
    return static_cast<std::uint8_t>(active->vector->source_marker_30_value);
  }
  return static_cast<std::uint8_t>(active->vector->target_marker_3b_value);
}

inline std::uint32_t __cdecl hook_random(std::uint32_t limit) noexcept {
  event("random:" + hex8(limit));
  return active->vector->random_7;
}

inline std::uint32_t __fastcall hook_field_10(
    const void* record, void*) noexcept {
  event("field10:" + hex8(record == active->target_record ? 1U : 0U));
  return active->vector->limit_10;
}

inline std::uint32_t __fastcall hook_field_14(
    const void* record, void*) noexcept {
  event("field14:" + hex8(record == active->target_record ? 1U : 0U));
  return active->vector->limit_14;
}

inline void install_dependencies() {
  caocao::native::reset_action_priority_dependencies();
  auto& hooks = caocao::native::action_priority_dependencies();
  hooks.is_direct_action = &hook_basic;
  hooks.is_action_16 = &hook_special;
  hooks.relation_gate = &hook_relation;
  hooks.validate_target = &hook_validation;
  hooks.unit_is_friendly = &hook_friendly;
  hooks.unit_stat_2 = &hook_stat_2;
  hooks.unit_condition = &hook_condition;
  hooks.target_action_type = &hook_target_type;
  hooks.action_class = &hook_class;
  hooks.action_state = &hook_state;
  hooks.record_has_marker = &hook_has_marker;
  hooks.record_marker_value = &hook_marker_value;
  hooks.random_below = &hook_random;
  hooks.unit_field_10 = &hook_field_10;
  hooks.unit_field_14 = &hook_field_14;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();

  std::array<std::uint8_t, 0x24> acting{};
  std::array<std::uint8_t, 0x24> target{};
  std::array<std::uint8_t, 0x48> target_action{};
  for (std::uint32_t index = 0; index < 4U; ++index) {
    acting[index] = static_cast<std::uint8_t>(
        vector.source_action_index >> (index * 8U));
  }
  acting[4] = static_cast<std::uint8_t>(vector.acting_index);
  target[4] = static_cast<std::uint8_t>(vector.target_index);
  state.acting_record = acting.data();
  state.target_record = target.data();
  state.target_action_record = target_action.data();
  state.source_action_pointer =
      detail::kActionRecordBase +
      vector.source_action_index * detail::kActionRecordStride;

  const auto result = action_priority_43bfaa(
      acting.data(), nullptr, target.data(), target_action.data(),
      static_cast<std::uint8_t>(vector.action),
      static_cast<std::int32_t>(vector.deterministic));
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_priority_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_priority_test_support
