#pragma once

#include <caocao/native/packed_transition_event.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace packed_transition_event_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 4> values{};
};

inline std::uint32_t parse_hex(const std::string& text) {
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
    std::array<std::string, 5> text;
    for (auto& field : text) std::getline(fields, field, '\t');
    result.push_back({text[0], {parse_hex(text[1]), parse_hex(text[2]),
                                parse_hex(text[3]), parse_hex(text[4])}});
  }
  return result;
}

namespace detail {

inline const Vector* current = nullptr;
inline const void* command = nullptr;
inline std::size_t value_index = 0;
inline std::string trace;

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string yes(bool value) { return value ? "1" : "0"; }
inline void event(const std::string& value) { trace += value + ';'; }

inline std::uint32_t __fastcall select_value(
    void* object, void*, std::uint32_t selector) noexcept {
  const auto value = current->values[value_index++];
  event("select=" + yes(object == command) + ':' + hex8(selector) + ':' +
        hex8(value));
  return value;
}

inline void play_event(
    void* receiver, std::uint32_t action, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept {
  event("event=" + yes(reinterpret_cast<std::uintptr_t>(receiver) ==
                        static_cast<std::uintptr_t>(0x004B5DF0U)) + ':' +
        hex8(action) + ':' + hex8(event_code) + ':' + hex8(start_delay) +
        ':' + hex8(finish_delay));
}

inline caocao::native::PackedTransitionEventDependencies dependencies() {
  return {&select_value, &play_event};
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::current = &vector;
  detail::value_index = 0;
  detail::trace.clear();
  std::uint32_t storage = 0xA5A5A5A5U;
  detail::command = &storage;
  const auto hooks = detail::dependencies();
  const auto result = caocao::native::dispatch_packed_transition_event_with_hooks(
      &storage, hooks);
  detail::current = nullptr;
  detail::command = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << detail::hex8(result)
         << " events=" << detail::trace;
  return output.str();
}

}  // namespace packed_transition_event_test_support
