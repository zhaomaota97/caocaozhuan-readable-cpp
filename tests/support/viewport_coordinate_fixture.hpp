#pragma once

#include <caocao/native/viewport_coordinate.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace viewport_coordinate_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t x = 0U;
  std::uint32_t y = 0U;
  std::uint32_t left = 0U;
  std::uint32_t top = 0U;
  std::uint32_t width = 0U;
  std::uint32_t height = 0U;
  std::uint32_t flag = 0U;
  std::uint32_t guard = 0U;
  std::uint32_t cache_x = 0U;
  std::uint32_t cache_y = 0U;
  std::uint32_t compare_result = 0U;
};

struct Context {
  const Vector* vector = nullptr;
  void* local = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex2(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(2) << std::hex
         << (value & 0xffU);
  return output.str();
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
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
    if (fields.size() != 12U) return {};
    vectors.push_back({
        fields[0], parse_word(fields[1]), parse_word(fields[2]),
        parse_word(fields[3]), parse_word(fields[4]), parse_word(fields[5]),
        parse_word(fields[6]), parse_word(fields[7]), parse_word(fields[8]),
        parse_word(fields[9]), parse_word(fields[10]), parse_word(fields[11])});
  }
  return vectors;
}

inline std::string pointer_name(const void* pointer) {
  if (pointer == viewport_coordinate_state().coordinate.data()) return "CACHE";
  if (pointer == context().local) return "LOCAL";
  return pointer == nullptr ? "NULL" : "MISMATCH";
}

inline std::uint32_t __fastcall identity(void* pointer) noexcept {
  auto& current = context();
  if (pointer != viewport_coordinate_state().coordinate.data() &&
      current.local == nullptr) {
    current.local = pointer;
  }
  current.trace += "identity:" + pointer_name(pointer) + "/";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __cdecl register_exit(std::uint32_t target) noexcept {
  context().trace += "register:" + hex8(target) + "/";
  return 0;
}

inline std::uint32_t __cdecl equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  context().trace += "equal:" + pointer_name(left) + ":" +
      pointer_name(right) + "/";
  return context().vector->compare_result;
}

inline std::uint8_t* __cdecl copy(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  context().trace += "copy:" + pointer_name(destination) + ":" +
      pointer_name(source) + ":" + hex2(source[0]) + hex2(source[1]) + "/";
  destination[0] = source[0];
  destination[1] = source[1];
  return destination;
}

inline void store_word(
    std::array<std::uint8_t, 0x1b78>& object, std::size_t offset,
    std::uint32_t value) noexcept {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.local = nullptr;
  current.trace.clear();

  std::array<std::uint8_t, 0x1b78> object{};
  store_word(object, 0x1b70U, vector.x);
  store_word(object, 0x1b74U, vector.y);
  store_word(object, 0x3cU, vector.left);
  store_word(object, 0x40U, vector.top);
  store_word(object, 0x14U, vector.width);
  store_word(object, 0x18U, vector.height);
  object[0x54U] = static_cast<std::uint8_t>(vector.flag);

  reset_viewport_coordinate_state();
  auto& state = viewport_coordinate_state();
  state.registration_flags = static_cast<std::uint8_t>(vector.guard);
  state.coordinate[0] = static_cast<std::uint8_t>(vector.cache_x);
  state.coordinate[1] = static_cast<std::uint8_t>(vector.cache_y);

  reset_viewport_coordinate_dependencies();
  viewport_coordinate_dependencies() = {
      &identity,
      &register_exit,
      &equal,
      &copy,
  };
  auto* const result = camera_relative_viewport_coordinate(
      object.data(), nullptr);
  current.trace += "return:" + pointer_name(result) + ":";
  current.trace += hex2(state.coordinate[0]) + ":" +
      hex2(state.coordinate[1]) + ":";
  current.trace += hex2(state.registration_flags) + "/";
  reset_viewport_coordinate_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  return output;
}

}  // namespace viewport_coordinate_test_support
