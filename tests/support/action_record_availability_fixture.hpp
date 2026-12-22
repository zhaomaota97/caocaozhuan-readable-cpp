#pragma once

#include <caocao/native/action_record_availability.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_availability_test_support {

struct Vector {
  std::string name;
  std::int32_t index{0};
  std::uint8_t action{0};
  std::uint32_t predicate{0};
  std::uint32_t measure{0};
  std::uint32_t current{0};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t offset = 0;
    while (true) {
      const auto tab = line.find('\t', offset);
      fields.push_back(line.substr(offset, tab - offset));
      if (tab == std::string::npos) break;
      offset = tab + 1;
    }
    if (fields.size() != 6U) return {};
    result.push_back({
        fields[0],
        static_cast<std::int32_t>(parse_hex(fields[1])),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        parse_hex(fields[3]),
        parse_hex(fields[4]),
        parse_hex(fields[5]),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;
inline std::uint8_t action_record = 0;

inline void append(const std::string& text) { events += text + ';'; }

inline const std::uint8_t* select(void*, std::int32_t index) noexcept {
  append("select:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
         hex8(action_record));
  return &action_record;
}

inline std::uint32_t predicate(void*, std::int32_t index) noexcept {
  append("predicate:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
         hex32(current->predicate));
  return current->predicate;
}

inline std::uint32_t measure(const void* entry) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  const auto action = static_cast<std::uint8_t>((value - 0x004A1140U) / 0x19U);
  append("measure:" + hex8(action) + ':' + hex32(current->measure));
  return current->measure;
}

inline std::uint32_t current_value(const void*) noexcept {
  append("current:" + hex32(current->current));
  return current->current;
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  action_record = vector.action;
  caocao::native::action_record_availability_dependencies() = {
      &select, &predicate, &measure, &current_value};
  const auto result = caocao::native::action_record_is_available_468c09(
      reinterpret_cast<void*>(0x12340000U), nullptr, vector.index);
  caocao::native::reset_action_record_availability_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace action_record_availability_test_support
