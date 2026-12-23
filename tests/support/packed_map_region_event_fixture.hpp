#pragma once

#include <caocao/native/packed_map_region_event.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace packed_map_region_event_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 5> values{};
  std::uint32_t configuration = 0;
  std::string expected_trace;
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 8> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({text[0], {parse_hex(text[1]), parse_hex(text[2]),
                                parse_hex(text[3]), parse_hex(text[4]),
                                parse_hex(text[5])}, parse_hex(text[6]),
                       text[7]});
  }
  return vectors;
}

namespace detail {

inline const Vector* current = nullptr;
inline void* command = nullptr;
inline std::size_t value_index = 0;
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline void event(const std::string& text) { trace += text + ';'; }

inline std::uint32_t __fastcall select_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto value = current->values[value_index++];
  event("select=" + hex8(selector) + ":" + hex8(value));
  return value;
}

inline std::uint32_t __cdecl configuration_is_three() noexcept {
  event("configuration");
  return current->configuration;
}

inline void __fastcall center_region(
    void* receiver, void*, std::uint32_t force) noexcept {
  event(std::string("center=") +
        (reinterpret_cast<std::uintptr_t>(receiver) == 0x004B5DF0U ? "1" : "0") +
        ":" + hex8(force));
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::value_index = 0;
  detail::trace.clear();
  std::array<std::uint8_t, 4> coordinates{0xA5U, 0xA5U, 0xA5U, 0xA5U};
  std::uint32_t forced = 0xA5A5A5A5U;
  std::uint32_t storage = 0;
  detail::command = &storage;
  const caocao::native::PackedMapRegionEventDependencies hooks = {
      &detail::select_value, &detail::configuration_is_three,
      &detail::center_region, coordinates.data(), &forced};
  const auto result =
      caocao::native::dispatch_packed_map_region_event_with_hooks(
          &storage, hooks);
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " bytes=" << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<std::uint32_t>(coordinates[0]) << ','
         << std::setw(2) << static_cast<std::uint32_t>(coordinates[1]) << ','
         << std::setw(2) << static_cast<std::uint32_t>(coordinates[2]) << ','
         << std::setw(2) << static_cast<std::uint32_t>(coordinates[3])
         << std::dec << " forced=" << detail::hex8(forced)
         << " events=" << detail::trace;
  detail::current = nullptr;
  detail::command = nullptr;
  return output.str();
}

}  // namespace packed_map_region_event_test_support
