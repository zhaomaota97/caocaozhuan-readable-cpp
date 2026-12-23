#pragma once

#include <caocao/native/status_record_runtime_placement.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace status_record_runtime_placement_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::int16_t identifier = 0;
  std::uint16_t destination_x = 0U;
  std::uint16_t destination_y = 0U;
  std::uint16_t payload_selector = 0U;
  std::uint32_t find_result = 0U;
  std::uint32_t lookup_pointer = 0U;
  std::uint32_t record_state = 0U;
  std::uint32_t field_4 = 0U;
  std::uint32_t field_6 = 0U;
  std::uint32_t field_a = 0U;
  std::uint32_t field_c = 0U;
  std::uint32_t path_result = 0U;
  std::uint32_t payload_result = 0U;
};

inline const Vector* active_vector = nullptr;
inline std::string trace;

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string hex4(std::uint16_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(4) << std::hex
         << value;
  return output.str();
}

inline void append(const std::string& value) {
  if (!trace.empty()) trace.push_back(',');
  trace += value;
}

inline std::uint32_t __cdecl find_identifier(
    std::int16_t identifier) noexcept {
  append("i=" + hex4(static_cast<std::uint16_t>(identifier)) + '/' +
         hex8(active_vector->find_result));
  return active_vector->find_result;
}

inline void* __cdecl look_up_record(std::uint32_t index) noexcept {
  append("l=" + hex8(index));
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->lookup_pointer));
}

inline std::uint32_t read_word(const char* field, std::uint32_t value) {
  append(std::string(field) + '=' + hex8(active_vector->lookup_pointer) + '/' +
         hex8(value));
  return value;
}

inline std::uint32_t __fastcall read_state(void*) noexcept {
  return read_word("s", active_vector->record_state);
}

inline std::uint32_t __fastcall read_field_4(void*) noexcept {
  return read_word("4", active_vector->field_4);
}

inline std::uint32_t __fastcall read_field_6(void*) noexcept {
  return read_word("6", active_vector->field_6);
}

inline std::uint32_t __fastcall read_field_a(void*) noexcept {
  return read_word("A", active_vector->field_a);
}

inline std::uint32_t __fastcall read_field_c(void*) noexcept {
  return read_word("C", active_vector->field_c);
}

inline std::uint32_t __cdecl place_path(
    std::uint32_t field_4, std::uint32_t field_6, std::uint16_t field_a,
    std::uint16_t field_c, std::uint16_t destination_x,
    std::uint16_t destination_y, std::uint32_t flag, std::uint32_t index) noexcept {
  append("p=" + hex8(field_4) + '/' + hex8(field_6) + '/' +
         hex4(field_a) + '/' + hex4(field_c) + '/' +
         hex4(destination_x) + '/' + hex4(destination_y) + '/' +
         hex8(flag) + '/' + hex8(index) + '/' +
         hex8(active_vector->path_result));
  return active_vector->path_result;
}

inline std::uint32_t __cdecl initialize_payload(
    void* record, std::uint16_t selector, std::uint32_t value) noexcept {
  append("h=" + hex8(static_cast<std::uint32_t>(
                 reinterpret_cast<std::uintptr_t>(record))) + '/' +
         hex4(selector) + '/' + hex8(value) + '/' +
         hex8(active_vector->payload_result));
  return active_vector->payload_result;
}

inline void __fastcall write_state(void*, std::uint16_t value) noexcept {
  append("S=" + hex4(value));
}

inline void __fastcall write_field_2c(void*, std::uint16_t value) noexcept {
  append("U=" + hex4(value));
}

inline void __fastcall update_payload_marker(
    void*, std::uint16_t value) noexcept {
  append("M=" + hex4(value));
}

inline void __fastcall write_first_word(void*, std::uint16_t value) noexcept {
  append("F=" + hex4(value));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 14U) return {};
    vectors.push_back({
        fields[0],
        static_cast<std::int16_t>(parse_hex(fields[1])),
        static_cast<std::uint16_t>(parse_hex(fields[2])),
        static_cast<std::uint16_t>(parse_hex(fields[3])),
        static_cast<std::uint16_t>(parse_hex(fields[4])),
        parse_hex(fields[5]),
        parse_hex(fields[6]),
        parse_hex(fields[7]),
        parse_hex(fields[8]),
        parse_hex(fields[9]),
        parse_hex(fields[10]),
        parse_hex(fields[11]),
        parse_hex(fields[12]),
        parse_hex(fields[13]),
    });
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  active_vector = &vector;
  trace.clear();

  reset_status_record_runtime_placement_dependencies();
  auto& hooks = status_record_runtime_placement_dependencies();
  hooks.find_identifier = &find_identifier;
  hooks.look_up_record = &look_up_record;
  hooks.read_state = &read_state;
  hooks.read_field_4 = &read_field_4;
  hooks.read_field_6 = &read_field_6;
  hooks.read_field_a = &read_field_a;
  hooks.read_field_c = &read_field_c;
  hooks.place_path = &place_path;
  hooks.initialize_payload = &initialize_payload;
  hooks.write_state = &write_state;
  hooks.write_field_2c = &write_field_2c;
  hooks.update_payload_marker = &update_payload_marker;
  hooks.write_first_word = &write_first_word;

  const auto result = place_status_record_at_runtime_location(
      vector.identifier, vector.destination_x, vector.destination_y,
      vector.payload_selector);
  reset_status_record_runtime_placement_dependencies();
  const auto observed_trace = trace;
  active_vector = nullptr;

  std::ostringstream output;
  output << vector.name << " result=" << hex8(result)
         << " trace=" << observed_trace;
  return output.str();
}

}  // namespace status_record_runtime_placement_test_support
