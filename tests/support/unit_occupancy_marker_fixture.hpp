#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_occupancy_marker.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace unit_occupancy_marker_test_support {

struct Vector {
  std::string name;
  std::uint8_t x{0};
  std::uint8_t y{0};
  std::uint8_t unit{0};
  std::uint8_t state{0};
  std::uint8_t width{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::array<std::uint8_t, 0x2000> layer{};
  std::string trace;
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

inline std::uint8_t __fastcall record_state(
    const void*, void*) noexcept {
  context().trace += "state=" +
      hex32(context().vector->unit) + ';';
  return context().vector->state;
}

inline std::uintptr_t __fastcall lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  context().trace += "lookup=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(container))) + ':' +
      hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return reinterpret_cast<std::uintptr_t>(context().layer.data());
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
    std::string unit;
    std::string state;
    std::string width;
    row >> vector.name >> x >> y >> unit >> state >> width;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.x = static_cast<std::uint8_t>(std::stoul(x, nullptr, 16));
    vector.y = static_cast<std::uint8_t>(std::stoul(y, nullptr, 16));
    vector.unit = static_cast<std::uint8_t>(std::stoul(unit, nullptr, 16));
    vector.state = static_cast<std::uint8_t>(std::stoul(state, nullptr, 16));
    vector.width = static_cast<std::uint8_t>(std::stoul(width, nullptr, 16));
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  auto dependencies = caocao::native::unit_occupancy_marker_dependencies();
  dependencies.record_state = &record_state;
  dependencies.lookup_container = &lookup_container;
  caocao::native::unit_occupancy_marker_dependencies() = dependencies;
  caocao::native::set_differential_global_value(0x004B422CU, vector.width);
  const std::uint8_t coordinate[2] = {vector.x, vector.y};
  caocao::native::write_unit_occupancy_marker(coordinate, vector.unit);
  caocao::native::reset_unit_occupancy_marker_dependencies();

  const auto index = 0xC80U + static_cast<std::uint32_t>(vector.x) +
      static_cast<std::uint32_t>(vector.y) *
          static_cast<std::uint32_t>(vector.width);
  return "case=" + vector.name + " trace=" + context().trace +
      " index=" + hex32(index) + " value=" +
      hex32(context().layer[index]);
}

}  // namespace unit_occupancy_marker_test_support
