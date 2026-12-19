#pragma once

#include <caocao/native/action_record_variant.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_record_variant_test_support {
namespace detail {

struct Vector {
  std::string name;
  std::string function;
  std::uint8_t expected = 0;
  std::uint32_t record_index = 0;
  std::uint8_t record_byte = 0;
  std::uint32_t marker_present = 0;
  std::uint8_t marker_value = 0;
  std::uint8_t class_table_value = 0;
};

struct State {
  const Vector* vector = nullptr;
  std::ostringstream events;
};

inline State* active = nullptr;

inline std::uint32_t parse_number(const std::string& text) {
  std::size_t consumed = 0;
  const auto value = std::stoull(text, &consumed, 16);
  if (consumed != text.size()) throw std::runtime_error("invalid number");
  return static_cast<std::uint32_t>(value);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vector file");
  std::string line;
  if (!std::getline(stream, line)) throw std::runtime_error("empty vectors");
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto position = line.find('\t', start);
      fields[index] = line.substr(start, position - start);
      if (index + 1 != fields.size() && position == std::string::npos)
        throw std::runtime_error("malformed record-variant row");
      start = position == std::string::npos ? line.size() : position + 1;
    }
    Vector vector;
    vector.name = fields[0];
    vector.function = fields[1];
    vector.expected = static_cast<std::uint8_t>(parse_number(fields[2]));
    vector.record_index = parse_number(fields[3]);
    vector.record_byte = static_cast<std::uint8_t>(parse_number(fields[4]));
    vector.marker_present = parse_number(fields[5]);
    vector.marker_value = static_cast<std::uint8_t>(parse_number(fields[6]));
    vector.class_table_value =
        static_cast<std::uint8_t>(parse_number(fields[7]));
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

inline std::uint8_t __fastcall hook_record_byte(const void*, void*) noexcept {
  active->events << "record-byte:" << hex8(active->vector->record_index)
                 << ':' << hex8(active->vector->record_byte) << '/';
  return active->vector->record_byte;
}

inline std::uint32_t __fastcall hook_marker_present(
    void*, void*, std::int32_t marker) noexcept {
  active->events << "marker-present:" << hex8(active->vector->record_index)
                 << ':' << hex8(static_cast<std::uint32_t>(marker)) << ':'
                 << hex8(active->vector->marker_present) << '/';
  return active->vector->marker_present;
}

inline std::uint8_t __fastcall hook_marker_value(
    void*, void*, std::int32_t marker) noexcept {
  active->events << "marker-value:" << hex8(active->vector->record_index)
                 << ':' << hex8(static_cast<std::uint32_t>(marker)) << ':'
                 << hex8(active->vector->marker_value) << '/';
  return active->vector->marker_value;
}

inline std::uint8_t __fastcall hook_class_table(const void*, void*) noexcept {
  active->events << "class-table:" << hex8(active->vector->record_byte)
                 << ':' << hex8(active->vector->class_table_value) << '/';
  return active->vector->class_table_value;
}

inline void install_dependencies() {
  caocao::native::reset_action_record_variant_dependencies();
  auto& hooks = caocao::native::action_record_variant_dependencies();
  hooks.record_byte_2b = &hook_record_byte;
  hooks.marker_present = &hook_marker_present;
  hooks.marker_value = &hook_marker_value;
  hooks.class_table_byte = &hook_class_table;
}

}  // namespace detail

inline std::string run(const detail::Vector& vector) {
  using namespace caocao::native;
  detail::State state;
  state.vector = &vector;
  detail::active = &state;
  detail::install_dependencies();
  std::uint8_t result = 0;
  if (vector.function == "41df70") {
    const std::uint32_t unit_record = vector.record_index;
    result = action_record_class_41df70(&unit_record, nullptr);
  } else {
    const std::uint32_t unit_record = vector.record_index;
    result = action_record_variant_43f8be(&unit_record, nullptr);
  }
  detail::active = nullptr;
  reset_action_record_variant_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << state.events.str();
  return output.str();
}

inline std::vector<detail::Vector> load_vectors(const char* path) {
  return detail::load_vectors(path);
}

}  // namespace action_record_variant_test_support
