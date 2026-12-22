#pragma once

#include <caocao/native/unit_range_check.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_range_check_test_support {

struct Vector {
  std::string name;
  std::uint8_t status, global_flags, fallback;
  std::uint32_t unit_index;
  std::uint8_t mode, flags;
  std::uint16_t packed;
  std::uint8_t expand_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 2> coordinates{};
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::size_t start = 0;
    for (auto& field : fields) {
      const auto end = line.find('\t', start);
      field = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(parse32(fields[1])),
        static_cast<std::uint8_t>(parse32(fields[2])),
        static_cast<std::uint8_t>(parse32(fields[3])),
        parse32(fields[4]),
        static_cast<std::uint8_t>(parse32(fields[5])),
        static_cast<std::uint8_t>(parse32(fields[6])),
        static_cast<std::uint16_t>(parse32(fields[7])),
        static_cast<std::uint8_t>(parse32(fields[8])),
    });
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline Context& context() { static Context value; return value; }
inline void event(const std::string& text) { context().events += text + ';'; }
inline std::uint32_t record_index(const void* record) {
  return (reinterpret_cast<std::uintptr_t>(record) - 0x004B2C50U) / 0x24U;
}

inline std::uint8_t __fastcall status(const void* record, void*) noexcept {
  event("status:" + hex8(record_index(record)) + ":" +
        hex8(context().vector->status));
  return context().vector->status;
}

inline std::uint8_t __cdecl global_flags() noexcept {
  return context().vector->global_flags;
}

inline std::uint8_t __cdecl fallback() noexcept {
  return context().vector->fallback;
}

inline const std::uint8_t* __fastcall coordinates(
    const void* record, void*) noexcept {
  const auto packed = context().vector->packed;
  context().coordinates[0] = packed;
  context().coordinates[1] = static_cast<std::uint8_t>(packed >> 8U);
  event("coordinates:" + hex8(record_index(record)) + ":" +
        hex8(packed));
  return context().coordinates.data();
}

inline std::uint8_t __fastcall expand(
    const void* record, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  event("expand:" + hex8(record_index(record)) + ":" +
        hex8(coordinates[0]) + ":" + hex8(coordinates[1]) + ":" +
        hex8(mode) + ":" + hex8(flags) + ":" + hex8(blocked));
  return context().vector->expand_result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  auto& hooks = caocao::native::unit_range_check_dependencies();
  hooks.status_unit_range_check_dependencies = &status;
  hooks.global_flags = &global_flags;
  hooks.default_result = &fallback;
  hooks.coordinates_render_campaign_transition_second_page = &coordinates;
  hooks.expand_range = &expand;
  const auto result = caocao::native::validate_unit_range_destination(
      vector.unit_index, vector.mode, vector.flags);
  caocao::native::reset_unit_range_check_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + current.events;
}

}  // namespace unit_range_check_test_support
