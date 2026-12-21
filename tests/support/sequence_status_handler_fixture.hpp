#pragma once

#include <caocao/native/sequence_status_handler.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace sequence_status_handler_test_support {

struct Vector {
  std::string name;
  std::uint32_t selector_result;
  std::uint32_t receiver;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string pointer32(const void* pointer) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline std::uint32_t parse_hex(const std::string& text) {
  std::uint32_t value = 0;
  for (const auto character : text) {
    std::uint32_t digit = 0;
    if (character >= '0' && character <= '9') {
      digit = static_cast<std::uint32_t>(character - '0');
    } else if (character >= 'a' && character <= 'f') {
      digit = static_cast<std::uint32_t>(character - 'a' + 10);
    } else if (character >= 'A' && character <= 'F') {
      digit = static_cast<std::uint32_t>(character - 'A' + 10);
    } else if (character == '\r' || character == ' ' || character == '\t') {
      continue;
    } else {
      return 0;
    }
    value = (value << 4U) | digit;
  }
  return value;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1U);
    if (first == std::string::npos || second == std::string::npos) continue;
    vectors.push_back({line.substr(0, first),
                       parse_hex(line.substr(first + 1U,
                                             second - first - 1U)),
                       parse_hex(line.substr(second + 1U))});
  }
  return vectors;
}

inline std::uint32_t __fastcall select_value(
    void*, void*, std::uint32_t selector) noexcept {
  context().events += "select:object=" +
      hex32(context().vector->receiver) + ":selector=" +
      hex32(selector) + ":result=" +
      hex32(context().vector->selector_result) + ";";
  return context().vector->selector_result;
}

inline void __cdecl set_status_byte(
    std::uint8_t* record, std::uint32_t value) noexcept {
  context().events += "status:object=" + pointer32(record) +
      ":value=" + hex32(value) + ";";
}

inline std::uint32_t __fastcall select_track(
    void* holder, void*, std::uint32_t track) noexcept {
  context().events += "track:object=" + pointer32(holder) +
      ":track=" + hex32(track) + ";";
  return 0;
}

inline std::uint32_t __fastcall destroy_track(
    void* holder, void*) noexcept {
  context().events += "destroy:object=" + pointer32(holder) + ";";
  return 0;
}

inline void install_dependencies() {
  caocao::native::sequence_status_dependencies() = {
      &select_value,
      &set_status_byte,
      &select_track,
      &destroy_track,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  install_dependencies();
  auto receiver = static_cast<std::uintptr_t>(vector.receiver);
  const auto result = caocao::native::select_sequence_status_41581c(
      reinterpret_cast<void*>(receiver));
  caocao::native::reset_sequence_status_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace sequence_status_handler_test_support
