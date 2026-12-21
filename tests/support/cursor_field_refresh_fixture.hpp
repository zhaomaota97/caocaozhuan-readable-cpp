#pragma once

#include <caocao/native/cursor_field_refresh.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace cursor_field_refresh_test_support {

struct Vector {
  std::string name;
  std::uint32_t x;
  std::uint32_t y;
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
    std::string x;
    std::string y;
    if (!(row >> vector.name >> x >> y)) continue;
    vector.x = parse_hex(x);
    vector.y = parse_hex(y);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(bytes[index]);
  }
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void __fastcall capture_poll(void* tracker, void*) noexcept {
  context().events += "poll:tracker=" + hex32(address_of(tracker)) + ";";
}

inline std::uint32_t __fastcall capture_x(const void* tracker, void*) noexcept {
  context().events += "x:tracker=" + hex32(address_of(tracker)) +
      ":value=" + hex32(context().vector->x) + ";";
  return context().vector->x;
}

inline std::uint32_t __fastcall capture_y(const void* tracker, void*) noexcept {
  context().events += "y:tracker=" + hex32(address_of(tracker)) +
      ":value=" + hex32(context().vector->y) + ";";
  return context().vector->y;
}

inline caocao::native::CursorFieldRefreshDependencies dependencies() {
  return {&capture_poll, &capture_x, &capture_y};
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.events.clear();

  std::array<std::uint8_t, 0x1B78> object{};
  for (std::size_t index = 0x1B60; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>(0xA0U + index);
  }

  using namespace caocao::native;
  reset_cursor_field_refresh_dependencies();
  cursor_field_refresh_dependencies() = dependencies();
  refresh_cursor_fields_453ea8(object.data(), nullptr);
  reset_cursor_field_refresh_dependencies();
  return "name=" + input.name + " events=" + current.events +
      "region=" + hex_bytes(object.data() + 0x1B60, 0x18);
}

}  // namespace cursor_field_refresh_test_support
