#pragma once

#include <caocao/native/action_restore_sequence.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_restore_sequence_test_support {

struct Vector {
  std::string name;
  std::uint32_t action_index;
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string action_index;
    if (!(row >> vector.name >> action_index)) continue;
    vector.action_index = parse_hex(action_index);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  std::uint8_t* buffer = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t record_byte(std::uint32_t index, std::uint32_t offset) {
  return static_cast<std::uint8_t>(index * 17U + offset * 29U);
}

inline void __cdecl capture_load(
    void* destination, std::uint32_t record_index) noexcept {
  auto& current = context();
  current.buffer = static_cast<std::uint8_t*>(destination);
  for (std::uint32_t offset = 0; offset < 0xCCU; ++offset) {
    current.buffer[offset] = record_byte(record_index, offset);
  }
  current.events += "load:index=" + hex32(record_index) + ":first=" +
      hex8(record_byte(record_index, 0U)) + ":last=" +
      hex8(record_byte(record_index, 0xCBU)) + ";";
}

inline std::uint32_t __fastcall capture_restore(
    void* receiver, void*, std::uint32_t argument,
    std::uint32_t mode) noexcept {
  auto& current = context();
  const auto receiver_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver));
  const auto buffer_matches = current.buffer != nullptr &&
      argument == static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(current.buffer));
  current.events += "restore:receiver=" + hex32(receiver_value) +
      ":buffer=" + (buffer_matches ? "match" : "mismatch") +
      ":mode=" + hex32(mode) + ";";
  return 0U;
}

inline caocao::native::ActionRestoreSequenceDependencies dependencies() {
  return {&capture_load, &capture_restore};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.buffer = nullptr;
  current.events.clear();

  using namespace caocao::native;
  reset_action_restore_sequence_dependencies();
  action_restore_sequence_dependencies() = dependencies();
  restore_disabled_action_44197b(vector.action_index);
  reset_action_restore_sequence_dependencies();

  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_restore_sequence_test_support
