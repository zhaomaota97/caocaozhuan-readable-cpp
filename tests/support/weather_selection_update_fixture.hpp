#pragma once

#include <caocao/native/weather_selection_update.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace weather_selection_update_test_support {

struct Vector {
  std::string name;
  std::uint32_t requested{0};
  std::uint32_t initial_selection{0};
  std::uint32_t random{0};
  std::uint32_t weather_bias{0};
  std::uint32_t width{0};
  std::uint32_t height{0};
};

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    start = line.find('\t', start);
    if (start == std::string::npos) return {};
    ++start;
  }
  const auto end = line.find('\t', start);
  return line.substr(start, end == std::string::npos ? std::string::npos
                                                     : end - start);
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    result.push_back({
        field(line, 0), parse_hex(field(line, 1)), parse_hex(field(line, 2)),
        parse_hex(field(line, 3)), parse_hex(field(line, 4)),
        parse_hex(field(line, 5)), parse_hex(field(line, 6))});
  }
  return result;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline const Vector* current = nullptr;
inline std::string events;

inline void __fastcall initialize_temporary(void*, void*) noexcept {
  events += "temp:init;";
}

inline void __fastcall destroy_temporary(void*, void*) noexcept {
  events += "temp:destroy;";
}

inline std::uint32_t __cdecl random_modulo(std::uint32_t limit) noexcept {
  events += "random:" + hex32(limit) + ':' + hex32(current->random) + ';';
  return current->random;
}

inline std::uint32_t __fastcall weather_index(
    const void* receiver, void*) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(receiver);
  const auto value = static_cast<std::uint8_t>(
      bytes[4] + static_cast<std::uint8_t>(current->weather_bias));
  events += "weather:00450000:" + hex32(bytes[4]) + ':' +
            hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl read_width() noexcept {
  return current->width;
}

inline std::uint32_t __cdecl read_height() noexcept {
  return current->height;
}

inline std::uintptr_t __cdecl game_window() noexcept {
  return 0x00654321U;
}

inline void __stdcall kill_timer(
    std::uintptr_t window, std::uint32_t timer_id) noexcept {
  events += "killtimer:" + hex32(static_cast<std::uint32_t>(window)) + ':' +
            hex32(timer_id) + ';';
}

inline std::uintptr_t __stdcall set_timer(
    std::uintptr_t window, std::uint32_t timer_id,
    std::uint32_t elapsed, std::uintptr_t) noexcept {
  events += "settimer:" + hex32(static_cast<std::uint32_t>(window)) + ':' +
            hex32(timer_id) + ':' + hex32(elapsed) + ';';
  return 0x00001234U;
}

inline std::uint32_t __cdecl lookup_palette(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  events += "lookup:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' + hex32(offset) +
      ':' + hex32(first_index) + ':' + hex32(count) + ';';
  return 0xC0001234U;
}

inline void __fastcall load_scene(
    void* scene, void*, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) noexcept {
  events += "loadscene:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(path))) + ':' + hex32(index) +
      ':' + hex32(output) + ':' + hex32(limit) + ';';
}

inline void __fastcall add_records(
    void* scene, void*, std::uint32_t requested,
    const std::int32_t* positions) noexcept {
  events += "add:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' + hex32(requested) +
      ':' + hex32(static_cast<std::uint32_t>(positions[0])) + ':' +
      hex32(static_cast<std::uint32_t>(positions[1])) + ';';
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  events += "surface:" + hex32(static_cast<std::uint32_t>(surface)) + ';';
}

inline void __fastcall present_scene(
    void* scene, void*, void* context,
    std::uint32_t finalize_presentation) noexcept {
  events += "present:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(context))) + ':' +
      hex32(finalize_presentation) + ';';
}

inline void __fastcall destroy_scene(void* scene, void*) noexcept {
  events += "destroyscene:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(scene))) + ';';
}

inline void __fastcall load_weather(void* receiver, void*) noexcept {
  (void)receiver;
  events += "loadweather:00450000;";
}

inline void install_dependencies() {
  caocao::native::weather_selection_update_dependencies() = {
      &initialize_temporary,
      &random_modulo,
      &weather_index,
      &read_width,
      &read_height,
      &game_window,
      &kill_timer,
      &set_timer,
      &lookup_palette,
      &load_scene,
      &add_records,
      &select_surface,
      &present_scene,
      &destroy_scene,
      &load_weather,
      &destroy_temporary,
  };
}

inline std::string run(const Vector& vector) {
  current = &vector;
  events.clear();
  install_dependencies();
  std::array<std::uint8_t, 0x20> receiver{};
  receiver[4] = static_cast<std::uint8_t>(vector.initial_selection);
  receiver[0x11] = 0;
  caocao::native::update_weather_selection_449f91(
      receiver.data(), nullptr, vector.requested);
  caocao::native::reset_weather_selection_update_dependencies();
  return "name=" + vector.name + " events=" + events + "selection=" +
         hex32(receiver[4]);
}

}  // namespace weather_selection_update_test_support
