#pragma once

#include <caocao/native/map_selection_clamp.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_selection_clamp_test_support {

struct Vector {
  std::string name;
  std::uint32_t packed;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t selected;
  std::uint32_t camera_x;
  std::uint32_t camera_y;
  std::uint32_t extent_x;
  std::uint32_t extent_y;
  std::uint32_t record_x;
  std::uint32_t record_y;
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
    std::array<std::string, 10> values;
    if (!(row >> vector.name >> values[0] >> values[1] >> values[2] >>
          values[3] >> values[4] >> values[5] >> values[6] >> values[7] >>
          values[8] >> values[9])) continue;
    vector.packed = parse_hex(values[0]);
    vector.width = parse_hex(values[1]);
    vector.height = parse_hex(values[2]);
    vector.selected = parse_hex(values[3]);
    vector.camera_x = parse_hex(values[4]);
    vector.camera_y = parse_hex(values[5]);
    vector.extent_x = parse_hex(values[6]);
    vector.extent_y = parse_hex(values[7]);
    vector.record_x = parse_hex(values[8]);
    vector.record_y = parse_hex(values[9]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 2> record{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t __fastcall capture_camera_x(
    const void*, void*) noexcept {
  context().events += "camera-x;";
  return context().vector->camera_x;
}

inline std::uint32_t __fastcall capture_camera_y(
    const void*, void*) noexcept {
  context().events += "camera-y;";
  return context().vector->camera_y;
}

inline std::uint32_t __fastcall capture_extent_x(
    const void*, void*) noexcept {
  context().events += "extent-x;";
  return context().vector->extent_x;
}

inline std::uint32_t __fastcall capture_extent_y(
    const void*, void*) noexcept {
  context().events += "extent-y;";
  return context().vector->extent_y;
}

inline std::uint8_t* __fastcall capture_record(
    void*, void*) noexcept {
  context().events += "record;";
  return context().record.data();
}

inline caocao::native::MapSelectionClampDependencies dependencies() {
  return {
      &capture_camera_x,
      &capture_camera_y,
      &capture_extent_x,
      &capture_extent_y,
      &capture_record,
  };
}

inline std::uint32_t address_of(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string run(const Vector& input) {
  auto& current = context();
  current.vector = &input;
  current.record[0] = static_cast<std::uint8_t>(input.record_x);
  current.record[1] = static_cast<std::uint8_t>(input.record_y);
  current.events.clear();

  using namespace caocao::native;
  reset_map_selection_clamp_dependencies();
  map_selection_clamp_dependencies() = dependencies();
  std::uint16_t output = 0xCCCC;
  const auto* const result = clamp_map_selection_44fc4b(
      &output, input.packed, input.width,
      static_cast<std::uint8_t>(input.height),
      static_cast<std::uint8_t>(input.selected));
  reset_map_selection_clamp_dependencies();
  return "name=" + input.name + " events=" + current.events + "result=" +
      hex32(address_of(result) - address_of(&output)) + " value=" +
      hex32(output);
}

}  // namespace map_selection_clamp_test_support
