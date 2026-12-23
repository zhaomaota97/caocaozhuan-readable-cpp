#pragma once

#include <caocao/native/session_dialog_procedure.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace session_detail_invalidation_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
};

struct State {
  std::string events;
};

inline State* current_state = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = {48, 49, 50, 51, 52, 53, 54, 55,
                             56, 57, 97, 98, 99, 100, 101, 102};
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline std::string prefixed(char prefix, const std::string& value) {
  std::string result(1, prefix);
  result += value;
  return result;
}

inline void record_event(const std::string& text) {
  if (!current_state->events.empty()) current_state->events.push_back('|');
  current_state->events += text;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) throw std::runtime_error(line);
    result.push_back({line.substr(0, separator),
                      parse_hex(line.substr(separator + 1U))});
  }
  return result;
}

inline void* control_pointer(std::uint32_t control) {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x20000000U + (control & 0xFFFFU)));
}

inline void* __stdcall get_dialog_item(void*, int control) {
  const auto value = static_cast<std::uint32_t>(control);
  record_event(prefixed(103, hex8(value)));
  return control_pointer(value);
}

inline int __stdcall get_client_rectangle(void* control, void* output) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(control) - 0x20000000U);
  record_event(prefixed(114, hex8(value)));
  auto* rectangle = static_cast<std::int32_t*>(output);
  rectangle[0] = static_cast<std::int32_t>(value * 0x10U);
  rectangle[1] = static_cast<std::int32_t>(value * 0x20U);
  rectangle[2] = static_cast<std::int32_t>(value * 0x10U + 0x11U);
  rectangle[3] = static_cast<std::int32_t>(value * 0x20U + 0x12U);
  return 1;
}

inline int __stdcall invalidate_rectangle(
    void* window, const void* rectangle, int erase) {
  const auto* values = static_cast<const std::int32_t*>(rectangle);
  auto text = prefixed(105, hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))));
  for (std::size_t index = 0; index < 4; ++index) {
    text.push_back(',');
    text += hex8(static_cast<std::uint32_t>(values[index]));
  }
  text.push_back(',');
  text += std::to_string(erase);
  record_event(text);
  return 1;
}

inline int __stdcall update_dialog_window(void* window) {
  record_event(prefixed(117, hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window)))));
  return 1;
}

inline std::string run(Vector vector) {
  State state;
  current_state = &state;
  caocao::native::reset_session_detail_invalidation_dependencies();
  auto& hooks =
      caocao::native::session_detail_invalidation_dependencies();
  hooks.get_dialog_item = &get_dialog_item;
  hooks.get_client_rectangle = &get_client_rectangle;
  hooks.invalidate_rectangle = &invalidate_rectangle;
  hooks.update_dialog_window = &update_dialog_window;

  std::array<std::uint8_t, 0x90> object{};
  object.fill(0x5AU);
  std::memcpy(object.data() + 0x88, &vector.window, sizeof(vector.window));
  caocao::native::invalidate_session_detail_controls(object.data(), nullptr);
  caocao::native::reset_session_detail_invalidation_dependencies();
  current_state = nullptr;
  return vector.name + '|' + state.events;
}

}  // namespace session_detail_invalidation_test_support
