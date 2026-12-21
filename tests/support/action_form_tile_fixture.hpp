#pragma once

#include <caocao/native/action_form_tile.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_form_tile_test_support {

struct Vector {
  std::string name;
  std::uint32_t camera_x;
  std::uint32_t camera_y;
  std::uint8_t map_width;
  std::int32_t x;
  std::int32_t y;
  std::uint32_t lookup_result;
};

inline std::uint32_t parse_hex_u32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector{};
    std::string camera_x;
    std::string camera_y;
    std::string map_width;
    std::string x;
    std::string y;
    std::string lookup_result;
    std::getline(fields, vector.name, '\t');
    std::getline(fields, camera_x, '\t');
    std::getline(fields, camera_y, '\t');
    std::getline(fields, map_width, '\t');
    std::getline(fields, x, '\t');
    std::getline(fields, y, '\t');
    std::getline(fields, lookup_result, '\t');
    vector.camera_x = parse_hex_u32(camera_x);
    vector.camera_y = parse_hex_u32(camera_y);
    vector.map_width = static_cast<std::uint8_t>(
        parse_hex_u32(map_width));
    vector.x = static_cast<std::int32_t>(parse_hex_u32(x));
    vector.y = static_cast<std::int32_t>(parse_hex_u32(y));
    vector.lookup_result = parse_hex_u32(lookup_result);
    result.push_back(vector);
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline std::ostringstream trace;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  trace << "camera-x:result=" << hex32(current->camera_x) << ';';
  return current->camera_x;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  trace << "camera-y:result=" << hex32(current->camera_y) << ';';
  return current->camera_y;
}

inline std::uintptr_t __fastcall lookup(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  trace << "lookup:object=" << hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object)))
        << ":offset=" << hex32(offset)
        << ":first=" << hex32(first)
        << ":count=" << hex32(count)
        << ":result=" << hex32(current->lookup_result) << ';';
  return current->lookup_result;
}

inline void __cdecl retain() noexcept { trace << "retain;"; }

inline void __cdecl draw(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, const std::uint8_t* pixels,
    std::uint32_t state) noexcept {
  trace << "draw:x=" << hex32(static_cast<std::uint32_t>(x))
        << ":y=" << hex32(static_cast<std::uint32_t>(y))
        << ":width=" << hex32(width)
        << ":height=" << hex32(height)
        << ":pixels=" << hex32(static_cast<std::uint32_t>(
               reinterpret_cast<std::uintptr_t>(pixels)))
        << ":state=" << hex32(state) << ';';
}

inline void __cdecl release() noexcept { trace << "release;"; }

inline caocao::native::ActionFormTileDependencies dependencies() {
  return {&camera_x, &camera_y, &lookup, &retain, &draw, &release};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::trace.str({});
  detail::trace.clear();
  auto hooks = detail::dependencies();
  caocao::native::draw_action_form_tile_with_dependencies(
      vector.x, vector.y, vector.map_width, hooks);
  detail::current = nullptr;
  return "name=" + vector.name + " events=" + detail::trace.str();
}

}  // namespace action_form_tile_test_support
