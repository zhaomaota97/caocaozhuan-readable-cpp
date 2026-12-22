#pragma once

#include <caocao/native/action_validation.hpp>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_validation_test_support {
namespace detail {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uintptr_t kUnitRecordStride = 0x24U;
constexpr std::uintptr_t kActionRecordBase = 0x004A1B68U;
constexpr std::uintptr_t kActionRecordStride = 0x48U;

struct Vector {
  std::string name;
  std::uint32_t action = 0;
  std::uint32_t unit = 0;
  std::uint32_t target = 0;
  std::uint32_t show = 0;
  std::uint32_t state = 0;
  std::uint32_t action_index = 0;
  std::uint32_t action_code = 0;
  std::uint32_t group_0 = 0;
  std::uint32_t group_1 = 0;
  std::uint32_t group_2 = 0;
  std::uint32_t group_3 = 0;
  std::uint32_t unit_vector_slot_1 = 0;
  std::uint32_t record_5 = 0;
  std::uint32_t unit_vector_slot_2 = 0;
  std::uint32_t record_6 = 0;
  std::uint32_t target_vector_slot_1 = 0;
  std::uint32_t target_vector_slot_2 = 0;
  std::uint32_t target_range = 0;
  std::uint32_t target_record_bits = 0;
  std::uint32_t target_byte_1e = 0;
  std::uint32_t target_state_bits = 0;
  std::uint32_t target_byte_05_is_zero = 0;
  std::uint32_t expected = 0;
};

struct State {
  const Vector* vector = nullptr;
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
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 24) {
      throw std::runtime_error("malformed action vector row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.action = parse_number(fields[1]);
    vector.unit = parse_number(fields[2]);
    vector.target = parse_number(fields[3]);
    vector.show = parse_number(fields[4]);
    vector.state = parse_number(fields[5]);
    vector.action_index = parse_number(fields[6]);
    vector.action_code = parse_number(fields[7]);
    vector.group_0 = parse_number(fields[8]);
    vector.group_1 = parse_number(fields[9]);
    vector.group_2 = parse_number(fields[10]);
    vector.group_3 = parse_number(fields[11]);
    vector.unit_vector_slot_1 = parse_number(fields[12]);
    vector.record_5 = parse_number(fields[13]);
    vector.unit_vector_slot_2 = parse_number(fields[14]);
    vector.record_6 = parse_number(fields[15]);
    vector.target_vector_slot_1 = parse_number(fields[16]);
    vector.target_vector_slot_2 = parse_number(fields[17]);
    vector.target_range = parse_number(fields[18]);
    vector.target_record_bits = parse_number(fields[19]);
    vector.target_byte_1e = parse_number(fields[20]);
    vector.target_state_bits = parse_number(fields[21]);
    vector.target_byte_05_is_zero = parse_number(fields[22]);
    vector.expected = parse_number(fields[23]);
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

inline std::uint32_t unit_index(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  if (value >= kUnitRecordBase &&
      value < kUnitRecordBase + kUnitRecordStride * 0x100U) {
    return static_cast<std::uint32_t>(
        (value - kUnitRecordBase) / kUnitRecordStride);
  }
  return 0xFFFFFFFFU;
}

inline std::uint32_t record_index(const void* pointer) {
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  if (value >= kActionRecordBase) {
    return static_cast<std::uint32_t>(
        (value - kActionRecordBase) / kActionRecordStride);
  }
  return 0xFFFFFFFFU;
}

inline std::uint32_t is_target(std::uint32_t index) {
  return index == active->vector->target ? 1U : 0U;
}

inline std::uint8_t __fastcall hook_unit_state(const void*, void*) noexcept {
  event("state:" + hex8(active->vector->state));
  return static_cast<std::uint8_t>(active->vector->state);
}

inline std::uint32_t __fastcall hook_action_index(
    const void* pointer, void*) noexcept {
  const auto index = unit_index(pointer);
  event("index:" + hex8(index) + ':' + hex8(active->vector->action_index));
  return active->vector->action_index;
}

inline std::uintptr_t __fastcall hook_target_record(
    const void* pointer, void*) noexcept {
  const auto index = unit_index(pointer);
  event("small:" + hex8(index));
  return reinterpret_cast<std::uintptr_t>(pointer);
}

inline std::uint8_t hook_action_code(const void*) noexcept {
  event("code:" + hex8(active->vector->action_code));
  return static_cast<std::uint8_t>(active->vector->action_code);
}

inline std::uint32_t hook_group_0(std::uint32_t value) noexcept {
  const auto result = active->vector->group_0;
  event("group0:" + hex8(value) + ':' + hex8(result));
  return result;
}

inline std::uint32_t hook_group_1(std::uint32_t value) noexcept {
  const auto result = active->vector->group_1;
  event("group1:" + hex8(value) + ':' + hex8(result));
  return result;
}

inline std::uint32_t hook_group_2(std::uint32_t value) noexcept {
  const auto result = active->vector->group_2;
  event("group2:" + hex8(value) + ':' + hex8(result));
  return result;
}

inline std::uint32_t hook_group_3(std::uint32_t value) noexcept {
  const auto result = active->vector->group_3;
  event("group3:" + hex8(value) + ':' + hex8(result));
  return result;
}

inline std::uint32_t hook_message(
    std::int32_t level, const char* text) noexcept {
  constexpr char kState[] =
      "\xB2\xBB\xC4\xDC\xD4\xDA\xD5\xE2\xC0\xEF\xCA\xB9\xD3\xC3\xA1\xA3";
  constexpr char kFriendly[] =
      "\xB2\xBB\xC4\xDC\xB6\xD4\xCE\xD2\xB7\xBD\xB2\xBF\xB6\xD3\xCA\xB9"
      "\xD3\xC3\xA1\xA3";
  const char* name = "unknown";
  if (std::strcmp(text, kState) == 0) name = "state";
  if (std::strcmp(text, kFriendly) == 0) name = "friendly";
  event("message:" + std::string(name) + ':' + hex8(
      static_cast<std::uint32_t>(level)));
  return 1;
}

inline std::uint32_t hook_target_range(
    std::uint8_t action, std::uint32_t target) noexcept {
  const auto result = active->vector->target_range;
  event("range:" + hex8(action) + ':' + hex8(target) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_unit_install_dependencies_slot_1(
    const void* pointer, void*) noexcept {
  const auto index = unit_index(pointer);
  const auto result = is_target(index) != 0U
                          ? active->vector->target_vector_slot_1
                          : active->vector->unit_vector_slot_1;
  event("field072c90:" + hex8(index) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_unit_install_dependencies_slot_2(
    const void* pointer, void*) noexcept {
  const auto index = unit_index(pointer);
  const auto result = is_target(index) != 0U
                          ? active->vector->target_vector_slot_2
                          : active->vector->unit_vector_slot_2;
  event("field072840:" + hex8(index) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_projected_5(
    const void* pointer, void*) noexcept {
  event("projected5:" + hex8(record_index(pointer)));
  return active->vector->record_5;
}

inline std::uint32_t __fastcall hook_projected_6(
    const void* pointer, void*) noexcept {
  event("projected6:" + hex8(record_index(pointer)));
  return active->vector->record_6;
}

inline std::uint32_t __fastcall hook_record_mask(
    const void*, void*, std::uint32_t mask) noexcept {
  const auto result =
      (active->vector->target_record_bits & mask) == mask ? 1U : 0U;
  event("recordmask:" + hex8(mask) + ':' + hex8(result));
  return result;
}

inline std::uint32_t __fastcall hook_state_mask(
    const void*, void*, std::uint32_t mask) noexcept {
  const auto result =
      (active->vector->target_state_bits & mask) == mask ? 1U : 0U;
  event("statemask:" + hex8(mask) + ':' + hex8(result));
  return result;
}

inline std::uint8_t __fastcall hook_target_byte_1e(
    const void*, void*) noexcept {
  const auto result = active->vector->target_byte_1e;
  event("byte1e:" + hex8(result));
  return static_cast<std::uint8_t>(result);
}

inline std::uint32_t __fastcall hook_target_byte_05(
    const void*, void*) noexcept {
  const auto result = active->vector->target_byte_05_is_zero;
  event("byte05zero:" + hex8(result));
  return result;
}

inline void install_dependencies() {
  caocao::native::reset_action_validation_dependencies();
  auto& hooks = caocao::native::action_validation_dependencies();
  hooks.unit_state = &hook_unit_state;
  hooks.unit_action_index = &hook_action_index;
  hooks.target_small_record = &hook_target_record;
  hooks.target_action_code = &hook_action_code;
  hooks.first_action_group = &hook_group_0;
  hooks.editable_key_group = &hook_group_1;
  hooks.second_action_group = &hook_group_2;
  hooks.selection_key_group = &hook_group_3;
  hooks.message = &hook_message;
  hooks.target_range = &hook_target_range;
  hooks.unit_field_action_validation_dependencies_slot_1 = &hook_unit_install_dependencies_slot_1;
  hooks.unit_field_action_validation_dependencies_slot_2 = &hook_unit_install_dependencies_slot_2;
  hooks.projected_field_5 = &hook_projected_5;
  hooks.projected_field_6 = &hook_projected_6;
  hooks.target_record_mask = &hook_record_mask;
  hooks.target_mask_is_set = &hook_state_mask;
  hooks.target_byte_1e = &hook_target_byte_1e;
  hooks.target_byte_05_is_zero = &hook_target_byte_05;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  const auto result = validate_action_target(
      static_cast<std::uint8_t>(vector.action),
      static_cast<std::uint8_t>(vector.unit),
      static_cast<std::uint8_t>(vector.target),
      static_cast<std::int32_t>(vector.show));
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_validation_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_validation_test_support
