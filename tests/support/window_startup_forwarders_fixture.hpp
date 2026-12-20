#pragma once

#include <caocao/native/fixed_exit_registrations.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_object_state.hpp>
#include <caocao/native/window_startup_forwarders.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace window_startup_forwarders_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t object_byte;
  std::uint32_t value;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t width;
  std::uint32_t height;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x40> unit{};
  std::array<std::uint8_t, 0x40> object{};
  std::array<std::uint8_t, 0x20> window_object{};
  std::array<std::uint8_t, 0x40> bitmap{};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 8> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7])});
  }
  return vectors;
}

inline void __fastcall play_sound_reset(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  auto& current = context();
  current.trace += state == caocao::native::fixed_global_sound_state_4b69b0()
      ? "state=fixed" : "state=other";
  current.trace += ":sound=" + hex32(static_cast<std::uint32_t>(sound));
  current.trace += ":restart=" + hex32(static_cast<std::uint32_t>(restart));
  current.trace += ";";
}

inline void __fastcall copy_indexed(
    void* object, void*, std::uint32_t index, const void* source,
    std::uint32_t count) noexcept {
  auto& current = context();
  std::uint32_t value = 0;
  if (source != nullptr && count == sizeof(value)) {
    std::memcpy(&value, source, sizeof(value));
  }
  current.trace += object == current.object.data()
      ? "copy=object=self" : "copy=object=other";
  current.trace += ":index=" + hex32(index);
  current.trace += ":value=" + hex32(value);
  current.trace += ":count=" + hex32(count);
  current.trace += ";";
}

inline void __cdecl capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  auto& current = context();
  current.trace += "capture=x=" + hex32(static_cast<std::uint32_t>(x));
  current.trace += ":y=" + hex32(static_cast<std::uint32_t>(y));
  current.trace += ":width=" + hex32(width);
  current.trace += ":height=" + hex32(static_cast<std::uint32_t>(height));
  current.trace += bitmap == current.bitmap.data()
      ? ":bitmap=self" : ":bitmap=other";
  current.trace += ";";
}

inline void __fastcall reset_distance(void* object, void*) noexcept {
  auto& current = context();
  current.trace += object == current.window_object.data()
      ? "reset=fixed" : "reset=other";
  current.trace += ";";
}

inline std::int32_t __stdcall show_window(void*, std::int32_t) noexcept {
  return 0;
}

inline std::uint8_t* __fastcall global_object(std::uint32_t address) noexcept {
  auto& current = context();
  return address == 0x004b5f80U ? current.window_object.data() : nullptr;
}

inline std::int32_t __cdecl register_exit(std::uint32_t callback) noexcept {
  context().trace += "register=" + hex32(callback) + ";";
  return 0;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  for (std::size_t index = 0; index < current.unit.size(); ++index) {
    current.unit[index] = static_cast<std::uint8_t>(index * 3U + 1U);
  }
  current.object.fill(0x5a);
  current.window_object.fill(0xa5);
  current.bitmap.fill(0x3c);
  current.unit[0x2c] = static_cast<std::uint8_t>(vector.object_byte);

  window_startup_forwarder_dependencies() = {
      &play_sound_reset, &copy_indexed, &capture_surface, &reset_distance};
  window_object_state_dependencies() = {&show_window, &global_object, 0U};
  auto& registration = fixed_exit_registration_entry();
  registration = &register_exit;

  switch (vector.operation) {
    case 0x00403147U:
      restart_unit_sound_403147(current.unit.data());
      break;
    case 0x0044F840U:
      copy_indexed_mode5_44f840(
          current.object.data(), nullptr, vector.value);
      break;
    case 0x0044F880U:
      copy_indexed_mode6_44f880(
          current.object.data(), nullptr, vector.value);
      break;
    case 0x004519E6U:
      capture_surface_forward_4519e6(
          static_cast<std::int32_t>(vector.x),
          static_cast<std::int32_t>(vector.y), vector.width,
          static_cast<std::int32_t>(vector.height), current.bitmap.data());
      break;
    case 0x0045F85FU:
      reset_fixed_window_object_45f85f();
      break;
    case 0x0045F850U:
      reset_window_object_and_register_exit_45f850();
      break;
    default:
      return {};
  }

  reset_window_startup_forwarder_dependencies();
  reset_window_object_state_dependencies();
  reset_fixed_exit_registration_entry();
  std::string result = std::string("name=") + vector.name;
  result += std::string(" trace=");
  result += current.trace;
  return result;
}

}  // namespace window_startup_forwarders_test_support
