#pragma once

#include <caocao/native/session_dialog_procedure.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace session_dialog_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t message{0};
  std::uint32_t wparam{0};
  std::uint32_t lparam{0};
  std::uint32_t session{0};
  std::uint32_t game{0};
  std::uint32_t timing{0};
  std::uint32_t sound{0};
};

struct State {
  const Vector* vector{nullptr};
  std::string events;
};

inline State* current = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::strtoul(text.c_str(), nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline std::string value(const void* pointer) {
  return hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline void event(const std::string& value_text) {
  if (!current->events.empty()) current->events.push_back('|');
  current->events += value_text;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      fields[index] = line.substr(
          start, separator == std::string::npos
                     ? std::string::npos : separator - start);
      start = separator == std::string::npos ? line.size() : separator + 1U;
    }
    result.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8])});
  }
  return result;
}

inline void* get_session() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->vector->session));
}

inline void* get_game() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->vector->game));
}

inline void* get_timing() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->vector->timing));
}

inline void* get_sound() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(current->vector->sound));
}

inline void initialize_layout(void* window) noexcept {
  event("I" + value(window));
}

inline void attach_window(void* session, void* window) noexcept {
  event("A" + value(session) + ',' + value(window));
}

inline void initialize_graphics(void* session) noexcept {
  event("G" + value(session));
}

inline void render_items(void* session) noexcept {
  event("R" + value(session));
}

inline void refresh_units(void* session) noexcept {
  event("U" + value(session));
}

inline void paint_status(void* session) noexcept {
  event("S" + value(session));
}

inline void refresh_details(void* session) noexcept {
  event("D" + value(session));
}

inline void center_window(void* window, void* game) noexcept {
  event("C" + value(window) + ',' + value(game));
}

inline void draw_list_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  event("L" + value(item) + ',' + std::to_string(mode) + ',' + value(point));
}

inline void draw_owner_item(
    void* device_context, void* window, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  event("O" + value(device_context) + ',' + value(window) + ',' +
        std::to_string(mode) + ',' + value(parameters) + ',' +
        value(rectangle));
}

inline void set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  event("B" + value(timing) + ',' + hex8(amount));
}

inline void wait_for_timing(void*) noexcept {
  event("T");
}

inline void play_sound(
    void* state, std::uint32_t sound, std::uint32_t restart) noexcept {
  event("P" + value(state) + ',' + hex8(sound) + ',' + hex8(restart));
}

inline void restore_surfaces(void*) noexcept {
  event("X");
}

inline int __stdcall end_dialog(void* dialog, std::intptr_t result) noexcept {
  event("E" + value(dialog) + ',' + hex8(static_cast<std::uint32_t>(result)));
  return 1;
}

inline void set_selection(void* session, std::uint32_t selection) noexcept {
  event("Z" + value(session) + ',' + hex8(selection));
}

inline void clear_list(void* session) noexcept {
  event("K" + value(session));
}

inline std::uint32_t rebuild_action_table() noexcept {
  event("H76543210");
  return 0x76543210U;
}

inline void reparent_child(void* window) noexcept {
  event("N" + value(window));
}

inline void draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  event("F" + value(device_context) + ',' + value(window) + ',' +
        std::to_string(mode) + ',' + value(rectangle));
}

inline void draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  event("Y" + value(device_context) + ',' + value(window) + ',' +
        std::to_string(mode) + ',' + value(rectangle));
}

inline void paint_detail_background(
    void* session, void* device_context, void* control) noexcept {
  event("J" + value(session) + ',' + value(device_context) + ',' +
        value(control));
}

inline void repaint_window(void* window) noexcept {
  event("Q" + value(window));
}

inline std::string run(const Vector& vector) {
  State state;
  current = &state;
  state.vector = &vector;

  caocao::native::reset_session_dialog_dispatch_dependencies();
  auto& hooks = caocao::native::session_dialog_dispatch_dependencies();
  hooks.get_session_object = &get_session;
  hooks.get_game_window = &get_game;
  hooks.get_timing_state = &get_timing;
  hooks.get_direct_sound_state = &get_sound;
  hooks.initialize_layout = &initialize_layout;
  hooks.attach_window = &attach_window;
  hooks.initialize_graphics = &initialize_graphics;
  hooks.render_items = &render_items;
  hooks.refresh_units = &refresh_units;
  hooks.paint_status = &paint_status;
  hooks.refresh_details = &refresh_details;
  hooks.center_window = &center_window;
  hooks.draw_list_item = &draw_list_item;
  hooks.draw_owner_item = &draw_owner_item;
  hooks.set_deadline = &set_deadline;
  hooks.wait_for_timing = &wait_for_timing;
  hooks.play_sound = &play_sound;
  hooks.restore_surfaces = &restore_surfaces;
  hooks.end_dialog = &end_dialog;
  hooks.set_selection = &set_selection;
  hooks.clear_list = &clear_list;
  hooks.rebuild_action_table = &rebuild_action_table;
  hooks.reparent_child = &reparent_child;
  hooks.draw_border = &draw_border;
  hooks.draw_styled_border = &draw_styled_border;
  hooks.paint_detail_background = &paint_detail_background;
  hooks.repaint_window = &repaint_window;

  (void)caocao::native::session_dialog_procedure(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.window)),
      vector.message,
      static_cast<std::uintptr_t>(vector.wparam),
      static_cast<std::intptr_t>(vector.lparam));
  caocao::native::reset_session_dialog_dispatch_dependencies();
  current = nullptr;
  return vector.name + '|' + state.events;
}

}  // namespace session_dialog_dispatch_test_support
