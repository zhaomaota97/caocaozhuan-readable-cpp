#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_coordinate_placement.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_coordinate_placement_test_support {

struct Vector {
  std::string name;
  std::uint8_t x{0};
  std::uint8_t y{0};
  std::uint32_t availability{0};
  std::uint8_t width{0};
  std::uint8_t height{0};
  std::uint8_t seed{0};
};

struct Context {
  const Vector* vector{nullptr};
  void* receiver{nullptr};
  std::string trace;
  std::array<std::uint8_t, 16> receiver_bytes{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint8_t parse_byte(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string x;
    std::string y;
    std::string availability;
    std::string width;
    std::string height;
    std::string seed;
    row >> vector.name >> x >> y >> availability >> width >> height >> seed;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.x = parse_byte(x);
    vector.y = parse_byte(y);
    vector.availability = parse_u32(availability);
    vector.width = parse_byte(width);
    vector.height = parse_byte(height);
    vector.seed = parse_byte(seed);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall target_availability(
    const void* receiver, void*, const std::uint8_t* coordinates) noexcept {
  context().trace += "availability=";
  context().trace += receiver == context().receiver ? "unit" : "other";
  context().trace += ':' + hex32(coordinates[0]).substr(6) + ':' +
      hex32(coordinates[1]).substr(6) + ':' +
      hex32(context().vector->availability) + ';';
  return context().vector->availability;
}

inline std::string bytes_hex() {
  std::string output;
  for (const auto value : context().receiver_bytes) {
    output += hex32(value).substr(6);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  context().receiver_bytes.fill(vector.seed);
  context().receiver = context().receiver_bytes.data();
  caocao::native::unit_coordinate_placement_dependencies() = {
      &target_availability,
  };
  caocao::native::set_differential_global_value(0x004B422CU, vector.width);
  caocao::native::set_differential_global_value(0x004B422DU, vector.height);

  caocao::native::place_unit_coordinate_if_available(
      context().receiver, nullptr, vector.x, vector.y);

  caocao::native::set_differential_global_value(0x004B422CU, 0U);
  caocao::native::set_differential_global_value(0x004B422DU, 0U);
  caocao::native::reset_unit_coordinate_placement_dependencies();
  return "name=" + vector.name + " trace=" + context().trace +
      " bytes=" + bytes_hex();
}

}  // namespace unit_coordinate_placement_test_support
