#pragma once

#include <caocao/native/game_window_procedure.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace game_window_procedure_test_support {

struct Vector {
  std::string name;
  std::uint32_t message{};
  std::uint32_t wparam{};
  std::uint32_t lparam{};
  std::uint32_t default_result{};
  std::uint32_t game_result{};
  std::uint32_t dispatch_result{};
  std::uint32_t window_style{};
  std::uint32_t configuration_three{};
  std::uint32_t configuration_height{};
  std::uint32_t hidden_visible{};
  std::uint32_t hidden_flag{};
  std::uint32_t notification_identifier{};
  std::uint32_t notification_code{};
  std::uint32_t notification_value{};
  std::string expected;
};

struct Context {
  const Vector* vector{};
  void* window{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() ? 0U
                      : static_cast<std::uint32_t>(
                            std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::array<std::string, 16> text{};
    for (auto& field : text) std::getline(fields, field, '\t');
    vectors.push_back({
        text[0], parse_hex(text[1]), parse_hex(text[2]), parse_hex(text[3]),
        parse_hex(text[4]), parse_hex(text[5]), parse_hex(text[6]),
        parse_hex(text[7]), parse_hex(text[8]), parse_hex(text[9]),
        parse_hex(text[10]), parse_hex(text[11]), parse_hex(text[12]),
        parse_hex(text[13]), parse_hex(text[14]), text[15]});
  }
  return vectors;
}

namespace detail {

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string pointer_hex(const void* value) {
  return hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(value)));
}

inline std::string window_match(const void* value) {
  return value == context().window ? "1" : "0";
}

inline std::string fixed_pointer(const void* value, std::uintptr_t expected) {
  return reinterpret_cast<std::uintptr_t>(value) == expected ? "1" : "0";
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uintptr_t __stdcall default_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("default=" + window_match(window) + ':' + hex8(message) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)) + ':' +
        hex8(static_cast<std::uint32_t>(lparam)));
  return context().vector->default_result;
}

inline void __cdecl handle_window_size(
    void* window, std::uintptr_t wparam, std::uint32_t lparam) noexcept {
  event("size=" + window_match(window) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)) + ':' + hex8(lparam));
}

inline std::int32_t __cdecl configuration_byte_is_three() noexcept {
  event("config");
  return static_cast<std::int32_t>(
      context().vector->configuration_three);
}

inline std::uint32_t __cdecl configuration_height(
    const void* record) noexcept {
  event("height=" + fixed_pointer(record, 0x00497FB0U));
  return context().vector->configuration_height;
}

inline void __cdecl center_fixed_video_overlay(void* window) noexcept {
  event("center=" + window_match(window));
}

inline void __cdecl choose_window_placement(
    void* window, void* placement) noexcept {
  event("placement=" + window_match(window) + ':' + pointer_hex(placement));
}

inline void __cdecl suspend_audio_and_preserve_layout(void* window) noexcept {
  event("suspend=" + window_match(window));
}

inline void __cdecl preserve_window_layout_extents(void* window) noexcept {
  event("preserve=" + window_match(window));
}

inline void __cdecl resume_audio_and_preserve_layout(void* window) noexcept {
  event("resume=" + window_match(window));
}

inline void __cdecl destroy_fixed_run_slot_two() noexcept {
  event("destroy");
}

inline void __cdecl repaint_window(
    void* window, std::uintptr_t wparam) noexcept {
  event("repaint=" + window_match(window) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)));
}

inline void __fastcall update_mouse_button_state(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t coordinates) noexcept {
  event("mouse=" + fixed_pointer(object, 0x00497FB0U) + ':' +
        window_match(window) + ':' + hex8(message) + ':' +
        hex8(static_cast<std::uint32_t>(coordinates)));
}

inline std::uint32_t __cdecl dispatch_application_event(
    void* window, std::uint32_t unused, std::uint32_t message) noexcept {
  event("dispatch=" + window_match(window) + ':' + hex8(unused) + ':' +
        hex8(message));
  return context().vector->dispatch_result;
}

inline void __cdecl match_fixed_string(
    std::uint32_t first, std::uint32_t second) noexcept {
  event("match=" + hex8(first) + ':' + hex8(second));
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  event("style=" + window_match(window) + ':' + hex8(index));
  return static_cast<std::int32_t>(context().vector->window_style);
}

inline std::int32_t __stdcall is_window_visible(void* window) noexcept {
  event("visible=" + fixed_pointer(window, 0x12345678U));
  return static_cast<std::int32_t>(context().vector->hidden_visible);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  event("show=" + fixed_pointer(window, 0x12345678U) + ':' +
        hex8(static_cast<std::uint32_t>(command)));
  return 1;
}

inline std::intptr_t __stdcall send_fixed_child_message(
    std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  event("send=1:" + hex8(message) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)) + ':' +
        hex8(static_cast<std::uint32_t>(lparam)));
  return 1;
}

inline std::uintptr_t __cdecl game_window_proc(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  const auto lparam_text = message == 0x4eU
      ? std::string("notif")
      : hex8(static_cast<std::uint32_t>(lparam));
  event("game=" + window_match(window) + ':' + hex8(message) + ':' +
        hex8(static_cast<std::uint32_t>(wparam)) + ':' + lparam_text);
  return context().vector->game_result;
}

inline caocao::native::GameWindowProcedureDependencies dependencies(
    void* child, std::uint32_t* hidden_flag) {
  return {
      &default_window_proc,
      &handle_window_size,
      &configuration_byte_is_three,
      &configuration_height,
      &center_fixed_video_overlay,
      &choose_window_placement,
      &suspend_audio_and_preserve_layout,
      &preserve_window_layout_extents,
      &resume_audio_and_preserve_layout,
      &destroy_fixed_run_slot_two,
      &repaint_window,
      &update_mouse_button_state,
      &dispatch_application_event,
      &match_fixed_string,
      &get_window_long,
      &is_window_visible,
      &show_window,
      &send_fixed_child_message,
      &game_window_proc,
      child,
      hidden_flag,
  };
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  std::uint32_t window = 0;
  std::uint32_t hidden_flag = vector.hidden_flag;
  auto* const child = reinterpret_cast<void*>(0x12345678U);
  std::array<std::uint32_t, 4> notification{};
  std::intptr_t lparam = static_cast<std::intptr_t>(vector.lparam);
  std::string notification_result = "none";
  if (vector.message == 0x4eU) {
    notification = {0xaaaabbbbU, vector.notification_identifier,
                    vector.notification_code, vector.notification_value};
    lparam = reinterpret_cast<std::intptr_t>(notification.data());
  }
  state.window = &window;
  const auto result =
      caocao::native::route_game_main_window_message_with_hooks(
          &window, vector.message, vector.wparam, lparam,
          detail::dependencies(child, &hidden_flag));
  if (vector.message == 0x4eU) {
    notification_result = detail::hex8(notification[3]);
  }
  state.window = nullptr;
  std::ostringstream output;
  output << "name=" << vector.name << " result="
         << detail::hex8(static_cast<std::uint32_t>(result))
         << " events=" << state.events
         << " hidden=" << detail::hex8(hidden_flag)
         << " notification=" << notification_result;
  return output.str();
}

}  // namespace game_window_procedure_test_support
