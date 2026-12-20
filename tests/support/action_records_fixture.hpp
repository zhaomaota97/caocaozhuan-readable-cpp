#pragma once

#include <caocao/native/action_records.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_records_test_support {
namespace detail {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kConditionEntryBase = 0x004A1140U;
constexpr std::uint32_t kConditionEntryStride = 0x19U;
constexpr std::uint32_t kFillerMask = 0x5A5A0000U;
constexpr std::uint32_t kNoMatch = 0xFFFFFFFFU;

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t selection = 0;
  std::uint32_t action_byte = 0;
  std::uint32_t value = 0;
  std::uint32_t match_index = kNoMatch;
  std::uint32_t expected = 0;
  std::uint32_t entry_index = 0;
  std::uint32_t entry_byte_11 = 0;
  std::uint32_t entry_byte_14 = 0;
  std::uint32_t class_code = 0;
  std::uint32_t record_0 = 0;
  std::uint32_t record_1 = 0;
  std::uint32_t record_2 = 0;
  std::uint32_t effect_count = 0;
  std::uint32_t scaled_value = 0;
  std::uint32_t early_flag = 0;
  std::uint32_t branch_value = 0;
  std::uint32_t final_value = 0;
  std::uint32_t record_base = 0;
  std::uint32_t object_byte_20 = 0;
  std::uint32_t score = 0;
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
    if (fields.size() != 22U) {
      throw std::runtime_error("malformed action-record row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.selection = static_cast<std::int32_t>(parse_number(fields[2]));
    vector.action_byte = parse_number(fields[3]);
    vector.value = parse_number(fields[4]);
    vector.match_index = parse_number(fields[5]);
    vector.expected = parse_number(fields[6]);
    vector.entry_index = parse_number(fields[7]);
    vector.entry_byte_11 = parse_number(fields[8]);
    vector.entry_byte_14 = parse_number(fields[9]);
    vector.class_code = parse_number(fields[10]);
    vector.record_0 = parse_number(fields[11]);
    vector.record_1 = parse_number(fields[12]);
    vector.record_2 = parse_number(fields[13]);
    vector.effect_count = parse_number(fields[14]);
    vector.scaled_value = parse_number(fields[15]);
    vector.early_flag = parse_number(fields[16]);
    vector.branch_value = parse_number(fields[17]);
    vector.final_value = parse_number(fields[18]);
    vector.record_base = parse_number(fields[19]);
    vector.object_byte_20 = parse_number(fields[20]);
    vector.score = parse_number(fields[21]);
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

inline std::uint32_t entry_index(const void* pointer) {
  return (pointer_low(pointer) - kConditionEntryBase) /
      kConditionEntryStride;
}

inline void write_u32(std::array<std::uint8_t, 0x24>& record,
                      std::uint32_t offset, std::uint32_t value) {
  for (std::uint32_t index = 0; index < 4U; ++index) {
    record[offset + index] =
        static_cast<std::uint8_t>(value >> (index * 8U));
  }
}

inline std::uint8_t __fastcall hook_record_byte(
    const void* record, void*) noexcept {
  const auto address = pointer_low(record);
  const auto index = (address - kActionRecordBase) / kActionRecordStride;
  event("record:" + hex8(index));
  return static_cast<std::uint8_t>(active->vector->action_byte);
}

inline std::uint32_t __fastcall hook_unit_field(
    const void* record, void*) noexcept {
  const auto address = pointer_low(record);
  const auto base = pointer_low(
      caocao::native::differential_unit_record_4b2c50(0U));
  const auto index = (address - base) / kUnitRecordStride;
  event("unit:" + hex8(index));
  if (index == active->vector->match_index) {
    return active->vector->value;
  }
  return kFillerMask | (index & 0xFFU);
}

inline std::uint32_t selected_record_value(const Vector& vector,
                                           std::uint32_t index) {
  if (index == 0U) return vector.record_0;
  if (index == 1U) return vector.record_1;
  return vector.record_2;
}

inline std::uint8_t __fastcall hook_entry_byte_11(
    const void* entry, void*) noexcept {
  event("byte11:" + hex8(entry_index(entry)));
  return static_cast<std::uint8_t>(active->vector->entry_byte_11);
}

inline std::uint8_t __fastcall hook_entry_byte_14(
    const void* entry, void*) noexcept {
  event("byte14:" + hex8(entry_index(entry)));
  return static_cast<std::uint8_t>(active->vector->entry_byte_14);
}

inline std::uint8_t __fastcall hook_record_triple(
    const void*, void*, std::uint32_t index) noexcept {
  const auto value = selected_record_value(*active->vector, index) & 0xFFU;
  event("triple:" + hex8(index) + ":" + hex8(value));
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall hook_effect_count(
    const void*, void*, std::uint32_t index) noexcept {
  event("effect:" + hex8(index));
  return static_cast<std::uint8_t>(active->vector->effect_count);
}

inline std::uint8_t __fastcall hook_scaled_value(
    void* entry, void*, std::uint32_t count) noexcept {
  event("scaled:" + hex8(entry_index(entry)) + ":" + hex8(count));
  return static_cast<std::uint8_t>(active->vector->scaled_value);
}

inline std::uint32_t __fastcall hook_early_flag(
    const void* entry, void*) noexcept {
  event("early:" + hex8(entry_index(entry)));
  return active->vector->early_flag & 0xFFU;
}

inline std::uint8_t __fastcall hook_entry_field_15(
    const void* entry, void*) noexcept {
  event("field15:" + hex8(entry_index(entry)));
  return static_cast<std::uint8_t>(active->vector->final_value);
}

inline std::uint8_t __fastcall hook_entry_field_16(
    const void* entry, void*) noexcept {
  event("field16:" + hex8(entry_index(entry)));
  return static_cast<std::uint8_t>(active->vector->branch_value);
}

inline std::uint32_t __fastcall hook_record_score(
    const void*, void*, std::uint32_t class_code) noexcept {
  event("score:" + hex8(class_code));
  return active->vector->score;
}

inline void install_dependencies() {
  caocao::native::reset_action_record_dependencies();
  auto& hooks = caocao::native::action_record_dependencies();
  hooks.record_byte_2c = &hook_record_byte;
  hooks.unit_field_00 = &hook_unit_field;
  hooks.entry_byte_11 = &hook_entry_byte_11;
  hooks.entry_byte_14 = &hook_entry_byte_14;
  hooks.record_triple_2e = &hook_record_triple;
  hooks.record_triple_2f = &hook_effect_count;
  hooks.scaled_state_value = &hook_scaled_value;
  hooks.early_state_flag = &hook_early_flag;
  hooks.entry_field_15 = &hook_entry_field_15;
  hooks.entry_field_16 = &hook_entry_field_16;
  hooks.record_score = &hook_record_score;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  std::uint32_t result = 0;
  std::array<std::uint8_t, 0x24> record{};
  record[0x2E] = static_cast<std::uint8_t>(vector.record_0);
  record[0x2F] = static_cast<std::uint8_t>(vector.record_1);
  record[0x30] = static_cast<std::uint8_t>(vector.record_2);
  detail::write_u32(record, 0x1C, vector.record_base);
  record[0x20] = static_cast<std::uint8_t>(vector.object_byte_20);
  if (vector.operation == "record_byte") {
    const std::int32_t selection = vector.selection;
    result = selected_action_record_byte_43e3f0(&selection) & 0xFFU;
  } else if (vector.operation == "unit_lookup") {
    result = unit_index_by_field_43e4d6(vector.value);
  } else if (vector.operation == "condition_class") {
    result = action_condition_class_40681a(vector.entry_index);
  } else if (vector.operation == "branch_class") {
    result = action_branch_class_40678e(vector.entry_index);
  } else if (vector.operation == "score") {
    result = action_record_score_407c0e(
        record.data(), nullptr, vector.class_code);
  } else if (vector.operation == "score_500") {
    result = action_score_limit_500_40721b(record.data(), nullptr);
  } else if (vector.operation == "score_250") {
    result = action_score_limit_250_40724a(record.data(), nullptr);
  } else {
    throw std::runtime_error("unknown action-record operation");
  }
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_record_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_records_test_support
