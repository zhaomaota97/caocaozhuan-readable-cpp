#pragma once

#include <caocao/native/packed_effect_event.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace packed_effect_event_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 6> values{};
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
                                parse_hex(text[5]), parse_hex(text[6])},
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

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& text) { trace += text + ';'; }

inline std::uint32_t __fastcall select_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto value = current->values[value_index++];
  event("select=" + yes(object == command) + ':' + hex8(selector) + ':' +
        hex8(value));
  return value;
}

inline void __fastcall update_facing(
    void* receiver, void*, std::uint32_t action, std::uint32_t target,
    std::uint32_t direction, std::uint32_t rotate_relative,
    std::uint32_t center_map, std::uint32_t wait_after) noexcept {
  event("facing=" + yes(reinterpret_cast<std::uintptr_t>(receiver) ==
                         static_cast<std::uintptr_t>(0x004B5DF0U)) +
        ':' + hex8(action) + ':' + hex8(target) + ':' + hex8(direction) +
        ':' + hex8(rotate_relative) + ':' + hex8(center_map) + ':' +
        hex8(wait_after));
}

inline caocao::native::PackedEffectEventDependencies dependencies() {
  return {&select_value, &update_facing};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::value_index = 0;
  detail::trace.clear();
  std::uint32_t storage = 0;
  detail::command = &storage;
  const auto result =
      caocao::native::dispatch_packed_effect_event_with_hooks(
          &storage, detail::dependencies());
  detail::current = nullptr;
  detail::command = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << detail::trace;
  return output.str();
}

}  // namespace packed_effect_event_test_support
