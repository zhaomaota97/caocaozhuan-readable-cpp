#pragma once

#include <caocao/native/action_records.hpp>
#include <caocao/native/action_stats.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_stats_test_support {
namespace detail {

constexpr std::uint32_t kNoExpectedRecord = 0xFFFFFFFFU;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t expected = 0;
  std::uint32_t score = 0;
  std::uint32_t field_15 = 0;
  std::uint32_t field_16 = 0;
  std::uint32_t field_17 = 0;
  std::uint32_t field_18 = 0;
  std::uint32_t field_19 = 0;
  std::uint32_t action_index = 0;
  std::uint32_t quality = 0;
  std::uint32_t expected_record = kNoExpectedRecord;
};

struct State {
  const Vector* vector = nullptr;
  const void* record = nullptr;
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
  if (!stream) throw std::runtime_error("cannot open action-stat vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("action-stat vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 11U) {
      throw std::runtime_error("malformed action-stat row: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = fields[1];
    vector.expected = parse_number(fields[2]);
    vector.score = parse_number(fields[3]);
    vector.field_15 = parse_number(fields[4]);
    vector.field_16 = parse_number(fields[5]);
    vector.field_17 = parse_number(fields[6]);
    vector.field_18 = parse_number(fields[7]);
    vector.field_19 = parse_number(fields[8]);
    vector.action_index = parse_number(fields[9]);
    vector.quality = parse_number(fields[10]);
    vector.expected_record = vector.operation.rfind("unit_", 0) == 0
        ? vector.action_index : kNoExpectedRecord;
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

inline const void* __cdecl select_unit_action_record(
    std::uint32_t action_index) noexcept {
  if (action_index != active->vector->expected_record) {
    return nullptr;
  }
  return active->record;
}

inline void write_u32(std::array<std::uint8_t, 0x24>& record,
                      std::uint32_t offset, std::uint32_t value) {
  for (std::uint32_t index = 0; index < 4U; ++index) {
    record[offset + index] =
        static_cast<std::uint8_t>(value >> (index * 8U));
  }
}

inline std::uint32_t __fastcall hook_record_score(
    const void* record, void*, std::uint32_t class_code) noexcept {
  if (active->vector->expected_record != kNoExpectedRecord) {
    event("record:" + hex8(active->vector->expected_record));
    if (record != active->record) {
      return 0xDEADBEEFU;
    }
  }
  event("score:" + hex8(class_code));
  return active->vector->score;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  reset_action_record_dependencies();
  reset_action_stat_dependencies();
  action_record_dependencies().record_score = &detail::hook_record_score;

  std::array<std::uint8_t, 0x48> record{};
  record[0x15] = static_cast<std::uint8_t>(vector.field_15);
  record[0x16] = static_cast<std::uint8_t>(vector.field_16);
  record[0x17] = static_cast<std::uint8_t>(vector.field_17);
  record[0x18] = static_cast<std::uint8_t>(vector.field_18);
  record[0x19] = static_cast<std::uint8_t>(vector.field_19);
  state.record = record.data();
  action_stat_dependencies().unit_action_record =
      &detail::select_unit_action_record;

  std::array<std::uint8_t, 0x24> unit{};
  detail::write_u32(unit, 0U, vector.action_index);
  unit[0x18] = static_cast<std::uint8_t>(vector.quality);
  unit[0x19] = static_cast<std::uint8_t>(vector.quality);
  unit[0x1A] = static_cast<std::uint8_t>(vector.quality);
  unit[0x1B] = static_cast<std::uint8_t>(vector.quality);
  unit[0x1C] = static_cast<std::uint8_t>(vector.quality);

  std::uint32_t result = 0;
  if (vector.operation == "action_0") {
    result = action_stat_default_action_score_slot_1(record.data(), nullptr);
  } else if (vector.operation == "action_1") {
    result = action_stat_default_action_score_slot_2(record.data(), nullptr);
  } else if (vector.operation == "action_2") {
    result = action_stat_default_action_score_slot_3(record.data(), nullptr);
  } else if (vector.operation == "action_3") {
    result = action_stat_default_action_score_slot_4(record.data(), nullptr);
  } else if (vector.operation == "action_4") {
    result = action_stat_default_action_score_slot_5(record.data(), nullptr);
  } else if (vector.operation == "unit_0") {
    result = unit_stat_default_unit_stat_slot_1(unit.data(), nullptr);
  } else if (vector.operation == "unit_1") {
    result = unit_stat_default_unit_stat_slot_2(unit.data(), nullptr);
  } else if (vector.operation == "unit_2") {
    result = unit_stat_default_unit_stat_2(unit.data(), nullptr);
  } else if (vector.operation == "unit_3") {
    result = unit_stat_default_unit_stat_3(unit.data(), nullptr);
  } else if (vector.operation == "unit_4") {
    result = unit_stat_default_unit_stat_4(unit.data(), nullptr);
  } else {
    throw std::runtime_error("unknown action-stat operation");
  }

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  detail::active = nullptr;
  reset_action_record_dependencies();
  reset_action_stat_dependencies();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_stats_test_support
