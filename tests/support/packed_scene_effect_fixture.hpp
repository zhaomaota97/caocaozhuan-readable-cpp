#pragma once

#include <caocao/native/packed_scene_effect.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace packed_scene_effect_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 4> selectors{};
  std::uint32_t map_width = 0;
  std::uint32_t map_height = 0;
  std::uint32_t origin_low = 0;
  std::uint32_t origin_high = 0;
  std::uint32_t append_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  void* command = nullptr;
  std::size_t selector_index = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex(std::uint32_t value, int width = 8) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0') <<
      std::setw(width) << value;
  return output.str();
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 10> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    Vector vector;
    vector.name = text[0];
    vector.selectors = {parse_hex(text[1]), parse_hex(text[2]),
                        parse_hex(text[3]), parse_hex(text[4])};
    vector.map_width = parse_hex(text[5]);
    vector.map_height = parse_hex(text[6]);
    vector.origin_low = parse_hex(text[7]);
    vector.origin_high = parse_hex(text[8]);
    vector.append_result = parse_hex(text[9]);
    std::string expected;
    std::getline(fields, expected);
    while (!expected.empty() &&
           (expected.front() == ' ' || expected.front() == '\t')) {
      expected.erase(expected.begin());
    }
    vector.expected = expected;
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint32_t __fastcall select_value(
    void* command, void*, std::uint32_t selector) noexcept {
  const auto value = context().vector->selectors[context().selector_index++];
  event(std::string("select=") + (command == context().command ? "1" : "0") +
        ':' + hex(selector) + ':' + hex(value));
  return value;
}

inline void __fastcall set_origin(
    void* camera, void*, std::uint32_t x, std::uint32_t y) noexcept {
  event(std::string("origin=") +
        (reinterpret_cast<std::uintptr_t>(camera) == 0x004B4250U ? "1" : "0") +
        ':' + hex(x, 2) + ':' + hex(y, 2));
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t packed) noexcept {
  const auto& vector = *context().vector;
  event("tile=" + hex(packed, 4));
  return (static_cast<std::uint64_t>(vector.origin_high) << 32U) |
      vector.origin_low;
}

inline std::uint32_t __fastcall map_width(const void* camera, void*) noexcept {
  event(std::string("width=") +
        (reinterpret_cast<std::uintptr_t>(camera) == 0x004B4250U ? "1" : "0") +
        ':' + hex(context().vector->map_width));
  return context().vector->map_width;
}

inline std::uint32_t __fastcall map_height(const void* camera, void*) noexcept {
  event(std::string("height=") +
        (reinterpret_cast<std::uintptr_t>(camera) == 0x004B4250U ? "1" : "0") +
        ':' + hex(context().vector->map_height));
  return context().vector->map_height;
}

inline void __cdecl present_event(std::int32_t x, std::int32_t y) noexcept {
  const void* scene = reinterpret_cast<const void*>(0x004917B0U);
  event(std::string("present=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + hex(static_cast<std::uint32_t>(x)) + ':' +
        hex(static_cast<std::uint32_t>(y)));
}

inline void __fastcall load_event(
    void* receiver, void*, std::uint32_t request) noexcept {
  event(std::string("event=") +
        (reinterpret_cast<std::uintptr_t>(receiver) == 0x00497AF8U ? "1" : "0") +
        ':' + hex(request));
}

inline std::uint32_t __cdecl lookup_output() noexcept {
  event("lookup");
  return 0x12345678U;
}

inline std::uint32_t __cdecl load_resource(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  event(std::string("load=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + (path && std::string(path) == "MEFF.E5" ? "MEFF" : "bad") +
        ':' + hex(index) + ':' + hex(output) + ':' + hex(limit));
  return 0x345U;
}

inline std::uint8_t __cdecl append_position(
    void* scene, std::int32_t x, std::int32_t y) noexcept {
  event(std::string("append=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0") +
        ':' + hex(static_cast<std::uint32_t>(x)) + ':' +
        hex(static_cast<std::uint32_t>(y)));
  return static_cast<std::uint8_t>(context().vector->append_result);
}

inline void __cdecl render_scene(void* scene) noexcept {
  event(std::string("render=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0"));
}

inline void __cdecl reset_scene(void* scene) noexcept {
  event(std::string("reset=") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x004917B0U ? "1" : "0"));
}

inline caocao::native::PackedSceneEffectDependencies dependencies() {
  return {&select_value, &set_origin, &tile_origin, &map_width, &map_height,
          &present_event, &load_event, &lookup_output, &load_resource,
          &append_position, &render_scene, &reset_scene};
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.selector_index = 0;
  state.events.clear();
  std::uint32_t storage = 0;
  state.command = &storage;
  const auto result = caocao::native::dispatch_packed_scene_effect_with_hooks(
      &storage, dependencies());
  state.command = nullptr;
  state.vector = nullptr;
  return "name=" + vector.name + " result=" + hex(result) + " events=" +
      state.events;
}

}  // namespace packed_scene_effect_test_support
