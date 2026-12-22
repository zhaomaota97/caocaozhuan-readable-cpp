#pragma once

#include <caocao/native/action_unit_selection_commit.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_selection_commit_test_support {

struct Vector {
  std::string name;
  std::uint32_t identity{0};
  std::uint32_t selector{0};
  std::uint32_t configuration_identity{0};
  std::uint32_t x{0};
  std::uint32_t y{0};
  std::uint32_t found{0};
  std::uint32_t record_clear{0};
  std::uint32_t mode_value{0};
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline constexpr std::uint32_t kFailure = 0xFFFFFFFFU;
inline constexpr std::uint32_t kRecord = 0x51001000U;
inline constexpr std::uint32_t kReceiver = 0x12345678U;

inline std::uint8_t* __cdecl find_unit(std::uint32_t identity) noexcept {
  const auto value = context().vector->found != 0U ? kRecord : kFailure;
  context().events += "find=" + hex32(identity) + ':' + hex32(value) + ';';
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(value));
}

inline bool __cdecl record_clear(std::uint32_t identity) noexcept {
  context().events += "record-clear=" + hex32(identity) + ';';
  return context().vector->record_clear != 0U;
}

inline void __fastcall clear_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  context().events += "clear=" + hex32(pointer_value(record)) + ':' +
      hex32(bits) + ';';
}

inline std::uint8_t __cdecl mode_value(std::uint32_t selector) noexcept {
  (void)selector;
  return static_cast<std::uint8_t>(context().vector->mode_value);
}

inline void __fastcall store_mode(
    void* record, void*, std::uint32_t value) noexcept {
  context().events += "store=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
}

inline std::uint32_t __fastcall copy_configuration(
    void* receiver, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "copy=" + hex32(pointer_value(receiver)) + ':' +
      hex32(first) + ':' + hex32(second) + ';';
  return 0x11111111U;
}

inline std::uint32_t __fastcall configure_position(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "position=" + hex32(pointer_value(receiver)) + ':' +
      hex32(identity) + ':' + hex32(x & 0xFFU) + ':' + hex32(y & 0xFFU) +
      ';';
  return 0x22222222U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_unit_selection_commit_dependencies() = {
      &find_unit, &record_clear, &clear_bits, &mode_value, &store_mode,
      &copy_configuration, &configure_position,
  };
  const auto result = commit_action_unit_selection(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kReceiver)),
      nullptr, vector.identity, vector.selector,
      vector.configuration_identity, vector.x, vector.y);
  reset_action_unit_selection_commit_dependencies();
  current.events += "result=" + hex32(result) + ';';
  return current.events;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::string values[8];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.identity = parse_hex(values[0]);
    vector.selector = parse_hex(values[1]);
    vector.configuration_identity = parse_hex(values[2]);
    vector.x = parse_hex(values[3]);
    vector.y = parse_hex(values[4]);
    vector.found = parse_hex(values[5]);
    vector.record_clear = parse_hex(values[6]);
    vector.mode_value = parse_hex(values[7]);
    result.push_back(vector);
  }
  return result;
}

}  // namespace action_unit_selection_commit_test_support
