#pragma once

#include <caocao/native/action_record_commit.hpp>

#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_commit_test_support {

struct Vector {
  std::string name;
  std::uint8_t action{0};
  std::uint8_t second{0};
  std::uint8_t third{0};
  std::uint32_t validation{0};
  std::uint8_t band{0};
  std::uint32_t removal{0};
  std::uint32_t word{0};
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
    if (fields.size() != 8U) return {};
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(parse_hex(fields[1])),
        static_cast<std::uint8_t>(parse_hex(fields[2])),
        static_cast<std::uint8_t>(parse_hex(fields[3])),
        parse_hex(fields[4]),
        static_cast<std::uint8_t>(parse_hex(fields[5])),
        parse_hex(fields[6]),
        parse_hex(fields[7]),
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

inline void append(const std::string& text) { events += text + ';'; }

inline std::uint32_t validate(const void* source, std::uint8_t action) noexcept {
  append("validate:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex8(action) + ':' +
      hex32(current->validation));
  return current->validation;
}

inline std::uint8_t band(const void* entry) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(entry));
  const auto action = static_cast<std::uint8_t>((value - 0x004A1140U) / 0x19U);
  append("band:" + hex8(action) + ':' + hex8(current->band));
  return current->band;
}

inline std::uint32_t remove(void*, std::uint32_t value) noexcept {
  append("remove:" + hex8(value) + ':' + hex32(current->removal));
  return current->removal;
}

inline void store(
    void* source, std::uint32_t value, std::uint32_t action,
    std::uint32_t second, std::uint32_t third) noexcept {
  append("store:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex8(value) + ':' +
      hex8(action) + ':' + hex8(second) + ':' + hex8(third));
}

inline void notify(void*, std::uint32_t value) noexcept {
  append("notify:" + hex8(value));
}

inline std::uint32_t word(const void* source) noexcept {
  append("word:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(source))) + ':' + hex32(current->word));
  return current->word;
}

inline void toggle(std::uint32_t value) noexcept {
  append("toggle:" + hex32(value));
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  std::uint8_t receiver[0x24]{};
  const std::uint32_t source = 0x33333333U;
  std::memcpy(receiver + 0x20, &source, sizeof(source));
  const std::uint8_t record[4] = {
      vector.action, 0x7f, vector.second, vector.third};
  caocao::native::action_record_commit_dependencies() = {
      &validate, &band, &remove, &store, &notify, &word, &toggle};
  const auto result = caocao::native::commit_action_record_468d7e(
      receiver, nullptr, record);
  caocao::native::reset_action_record_commit_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + events;
}

}  // namespace action_record_commit_test_support
