#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_drag_finish_test_support {

struct Vector {
  std::string name;
  std::uint32_t active = 0;
  std::uint32_t left = 0;
  std::uint32_t top = 0;
  std::uint32_t right = 0;
  std::uint32_t bottom = 0;
  std::uint8_t dimension_x = 0;
  std::uint8_t dimension_y = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (start <= line.size()) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 8U) return {};
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        static_cast<std::uint8_t>(parse_hex(fields[7])),
    });
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

struct Context {
  const Vector* vector = nullptr;
  void* object = nullptr;
  void* geometry = nullptr;
  void* condition = nullptr;
  std::array<std::uint8_t, 2> dimensions{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  if (!context().events.empty()) context().events.push_back(';');
  context().events += text;
}

inline void __fastcall prepare_motion(void* object, void*) noexcept {
  event(std::string("prepare:") +
        (object == context().geometry ? "geometry" : "bad"));
}

inline void __cdecl set_borders(
    void* object, const std::int32_t* rectangle) noexcept {
  event(std::string("borders:") +
        (object == context().condition ? "condition" : "bad") + ':' +
        (rectangle == static_cast<const std::int32_t*>(context().object) + 0x0eU
             ? "rectangle" : "bad") + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[3])));
}

inline std::uint8_t* __fastcall map_dimensions(
    const void* object, void*) noexcept {
  event(std::string("dimensions:") +
        (object == context().condition ? "condition" : "bad"));
  return context().dimensions.data();
}

inline void __cdecl store_origin_x(
    void* object, std::uint32_t value) noexcept {
  event(std::string("store-x:") +
        (object == context().geometry ? "geometry" : "bad") + ':' +
        hex32(value));
}

inline void __cdecl store_origin_y(
    void* object, std::uint32_t value) noexcept {
  event(std::string("store-y:") +
        (object == context().geometry ? "geometry" : "bad") + ':' +
        hex32(value));
}

inline void __fastcall reset_object(void* object, void*) noexcept {
  event(std::string("reset:") +
        (object == context().object ? "object" : "bad"));
}

inline std::int32_t __stdcall release_capture() noexcept {
  event("release-capture");
  return 1;
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  event("select-surface:" + hex32(static_cast<std::uint32_t>(surface)));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 0x48> object{};
  object.fill(0xa5);
  current.object = object.data();
  current.geometry = caocao::native::window_layout_object_4b4250();
  current.condition = caocao::native::fixed_condition_state_4b3d08();
  current.dimensions = {vector.dimension_x, vector.dimension_y};
  store_value(object.data(), 0x00U, vector.active);
  store_value(object.data(), 0x38U, vector.left);
  store_value(object.data(), 0x3CU, vector.top);
  store_value(object.data(), 0x40U, vector.right);
  store_value(object.data(), 0x44U, vector.bottom);

  caocao::native::map_camera_drag_finish_dependencies() = {
      &prepare_motion,
      &set_borders,
      &map_dimensions,
      &store_origin_x,
      &store_origin_y,
      &reset_object,
      &release_capture,
      &select_surface,
  };
  caocao::native::finish_map_drag_461157(object.data(), nullptr);
  caocao::native::reset_map_camera_drag_finish_dependencies();

  return "case=" + vector.name + "|result=00000000|events=" +
      current.events;
}

}  // namespace map_drag_finish_test_support
