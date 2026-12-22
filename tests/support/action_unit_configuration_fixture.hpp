#pragma once

#include <caocao/native/action_unit_configuration.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_configuration_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t identity{0};
  std::uint32_t second_identity{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
  std::uint32_t x{0};
  std::uint32_t y{0};
  std::uint32_t map_width{0};
  std::uint32_t map_height{0};
  std::uint32_t first_found{0};
  std::uint32_t second_found{0};
  std::uint32_t byte_value{0};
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
inline constexpr std::uint32_t kFirstRecord = 0x51001000U;
inline constexpr std::uint32_t kSecondRecord = 0x51002000U;
inline constexpr std::uint32_t kMask = 0x80U;

inline std::uint8_t* __cdecl find_unit(std::uint32_t identity) noexcept {
  auto& current = context();
  const auto* const vector = current.vector;
  std::uint32_t result = kFailure;
  if (identity == vector->identity && vector->first_found != 0U) {
    result = kFirstRecord;
  } else if (identity == vector->second_identity &&
             vector->second_found != 0U) {
    result = kSecondRecord;
  }
  current.events += "find=" + hex32(identity) + ':' + hex32(result) + ';';
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(result));
}

inline void __fastcall clear_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  context().events += "clear=" + hex32(pointer_value(record)) + ':' +
      hex32(bits) + ';';
}

inline void __fastcall set_bits(
    void* record, void*, std::uint32_t bits) noexcept {
  context().events += "set=" + hex32(pointer_value(record)) + ':' +
      hex32(bits) + ';';
}

inline std::uint32_t __fastcall configure_position(
    void* record, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "position=" + hex32(pointer_value(record)) + ':' +
      hex32(x) + ':' + hex32(y) + ';';
  return 0x12345678U;
}

inline std::uint8_t __fastcall read_byte(
    const void* record, void*) noexcept {
  context().events += "read=" + hex32(pointer_value(record)) + ';';
  return static_cast<std::uint8_t>(context().vector->byte_value);
}

inline void __fastcall store_byte(
    void* record, void*, std::uint32_t value) noexcept {
  context().events += "store=" + hex32(pointer_value(record)) + ':' +
      hex32(value) + ';';
}

inline void __fastcall reset_state(
    void* record, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().events += "reset=" + hex32(pointer_value(record)) + ':' +
      hex32(first) + ':' + hex32(second) + ';';
}

inline std::uint8_t __cdecl map_width() noexcept {
  return static_cast<std::uint8_t>(context().vector->map_width);
}

inline std::uint8_t __cdecl map_height() noexcept {
  return static_cast<std::uint8_t>(context().vector->map_height);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  using namespace caocao::native;
  action_unit_configuration_dependencies() = {
      &find_unit, &clear_bits, &configure_position, &read_byte,
      &store_byte, &set_bits, &reset_state, &map_width, &map_height,
  };

  std::uint32_t result = 0;
  if (vector.function == "configure") {
    result = configure_action_unit_position(
        nullptr, nullptr, vector.identity, vector.x, vector.y);
  } else if (vector.function == "copy") {
    result = copy_action_unit_configuration(
        nullptr, nullptr, vector.identity, vector.second_identity);
  } else {
    result = reset_action_unit_state(
        nullptr, nullptr, vector.identity, vector.first, vector.second);
  }
  reset_action_unit_configuration_dependencies();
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
    std::string identity;
    std::string second_identity;
    std::string first;
    std::string second;
    std::string x;
    std::string y;
    std::string map_width_text;
    std::string map_height_text;
    std::string first_found;
    std::string second_found;
    std::string byte_value;
    fields >> vector.name >> vector.function >> identity >> second_identity >>
        first >> second >> x >> y >> map_width_text >> map_height_text >>
        first_found >> second_found >> byte_value;
    vector.identity = parse_hex(identity);
    vector.second_identity = parse_hex(second_identity);
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    vector.x = parse_hex(x);
    vector.y = parse_hex(y);
    vector.map_width = parse_hex(map_width_text);
    vector.map_height = parse_hex(map_height_text);
    vector.first_found = parse_hex(first_found);
    vector.second_found = parse_hex(second_found);
    vector.byte_value = parse_hex(byte_value);
    result.push_back(vector);
  }
  return result;
}

}  // namespace action_unit_configuration_test_support
