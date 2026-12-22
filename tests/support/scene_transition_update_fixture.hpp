#pragma once

#include <caocao/native/scene_transition_update.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_transition_update_test_support {

struct Vector {
  std::string name;
  std::uint16_t mode = 0;
  std::uint16_t value = 0;
  std::uint16_t sentinel = 0;
  std::uint32_t state = 0;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0U;
    while (start <= line.size()) {
      const auto end = line.find('\t', start);
      fields.push_back(line.substr(
          start, end == std::string::npos ? std::string::npos : end - start));
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    if (fields.size() != 5U) return {};
    result.push_back({
        fields[0],
        static_cast<std::uint16_t>(parse_hex(fields[1])),
        static_cast<std::uint16_t>(parse_hex(fields[2])),
        static_cast<std::uint16_t>(parse_hex(fields[3])),
        parse_hex(fields[4]),
    });
  }
  return result;
}

inline std::string hex16(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(4)
         << (value & 0xffffU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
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

inline void event(const std::string& text) {
  if (!context().events.empty()) context().events.push_back(';');
  context().events += text;
}

inline std::uint16_t __cdecl read_sentinel() noexcept {
  event("sentinel:" + hex16(context().vector->sentinel));
  return context().vector->sentinel;
}

inline std::uint32_t __cdecl read_state() noexcept {
  event("state:" + hex32(context().vector->state));
  return context().vector->state;
}

inline std::uint32_t __fastcall process_status(
    void* scene, void*, std::uint16_t value) noexcept {
  event(std::string("process:") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x00492F90U
             ? "scene" : "bad-scene") +
        ':' + hex16(value));
  return 0U;
}

inline std::uint32_t __fastcall set_status_and_process(
    void* scene, void*, std::uint16_t value) noexcept {
  event(std::string("set:") +
        (reinterpret_cast<std::uintptr_t>(scene) == 0x00492F90U
             ? "scene" : "bad-scene") +
        ':' + hex16(value));
  return 0U;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::scene_transition_update_dependencies() = {
      &read_sentinel,
      &read_state,
      &process_status,
      &set_status_and_process,
  };
  const auto result = caocao::native::dispatch_scene_transition_update(
      vector.mode, vector.value);
  caocao::native::reset_scene_transition_update_dependencies();
  std::ostringstream stream;
  stream << "case=" << vector.name << "|result=" << result
         << "|events=" << current.events;
  return stream.str();
}

}  // namespace scene_transition_update_test_support
