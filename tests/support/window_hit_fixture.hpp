#pragma once

#include <caocao/native/window_state.hpp>

#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_hit_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t game_window = 0;
  std::uint32_t popup_window = 0;
  std::uint32_t secondary_window = 0;
  NativeWindowPoint point{};
  NativeWindowRectangle game_rectangle{};
  NativeWindowRectangle popup_rectangle{};
  NativeWindowRectangle secondary_rectangle{};
  std::int32_t popup_visible = 0;
  std::int32_t secondary_visible = 0;
};

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(
      std::stoul(text, nullptr, 16)));
}

inline NativeWindowRectangle parse_rectangle(const std::string& text) {
  const auto first = text.find(':');
  const auto second = text.find(':', first + 1);
  const auto third = text.find(':', second + 1);
  if (first == std::string::npos || second == std::string::npos ||
      third == std::string::npos) {
    throw std::runtime_error("malformed rectangle: " + text);
  }
  return {parse_signed(text.substr(0, first)),
          parse_signed(text.substr(first + 1, second - first - 1)),
          parse_signed(text.substr(second + 1, third - second - 1)),
          parse_signed(text.substr(third + 1))};
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::istringstream row(line);
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11) {
      throw std::runtime_error("malformed vector: " + line);
    }
    Vector vector;
    vector.name = fields[0];
    vector.game_window = static_cast<std::uint32_t>(
        std::stoul(fields[1], nullptr, 16));
    vector.popup_window = static_cast<std::uint32_t>(
        std::stoul(fields[2], nullptr, 16));
    vector.secondary_window = static_cast<std::uint32_t>(
        std::stoul(fields[3], nullptr, 16));
    vector.point = {parse_signed(fields[4]), parse_signed(fields[5])};
    vector.game_rectangle = parse_rectangle(fields[6]);
    vector.popup_rectangle = parse_rectangle(fields[7]);
    vector.secondary_rectangle = parse_rectangle(fields[8]);
    vector.popup_visible = parse_signed(fields[9]);
    vector.secondary_visible = parse_signed(fields[10]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

const Vector* active_vector = nullptr;
std::string events;

inline std::uint32_t word(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
}

inline std::uint32_t pointer_word(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void* __stdcall get_active_window() noexcept {
  events += "active:" + hex8(active_vector->game_window) + '/';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active_vector->game_window));
}

inline std::int32_t __stdcall get_cursor_position(void* point) noexcept {
  auto* output = static_cast<NativeWindowPoint*>(point);
  *output = active_vector->point;
  events += "cursor:" + hex8(word(output->x)) + ':' + hex8(word(output->y)) +
            '/';
  return 1;
}

inline std::int32_t __stdcall screen_to_client(
    void* window, void* point) noexcept {
  auto* output = static_cast<NativeWindowPoint*>(point);
  events += "screen:" + hex8(pointer_word(window)) + ':' +
            hex8(word(output->x)) + ':' + hex8(word(output->y)) + '/';
  return 1;
}

inline std::int32_t __stdcall client_to_screen(
    void* window, void* rectangle) noexcept {
  auto* point = static_cast<NativeWindowPoint*>(rectangle);
  events += "client:" + hex8(pointer_word(window)) + ':' +
            hex8(word(point->x)) + ':' + hex8(word(point->y)) + '/';
  return 1;
}

inline std::int32_t __stdcall get_window_rect(
    void* window, void* rectangle) noexcept {
  const auto handle = pointer_word(window);
  const NativeWindowRectangle* source = nullptr;
  if (handle == active_vector->game_window) {
    source = &active_vector->game_rectangle;
  } else if (handle == active_vector->popup_window) {
    source = &active_vector->popup_rectangle;
  } else {
    source = &active_vector->secondary_rectangle;
  }
  *static_cast<NativeWindowRectangle*>(rectangle) = *source;
  events += "rect:" + hex8(handle) + ':' + hex8(word(source->left)) + ':' +
            hex8(word(source->top)) + ':' + hex8(word(source->right)) + ':' +
            hex8(word(source->bottom)) + '/';
  return 1;
}

inline std::int32_t __stdcall is_visible(void* window) noexcept {
  const auto handle = pointer_word(window);
  const auto result = handle == active_vector->popup_window
                          ? active_vector->popup_visible
                          : active_vector->secondary_visible;
  events += "visible:" + hex8(handle) + ':' +
            hex8(static_cast<std::uint32_t>(result)) + '/';
  return result;
}

inline void install_callbacks() noexcept {
  set_cursor_position_entry_4261dd(&cursor_position_4261dd);
  set_get_active_window_entry(&get_active_window);
  set_get_cursor_position_entry(&get_cursor_position);
  set_screen_to_client_entry(&screen_to_client);
  set_client_to_screen_entry(&client_to_screen);
  set_get_window_rectangle_entry(&get_window_rect);
  set_is_window_visible_entry(&is_visible);
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active_vector = &vector;
  detail::events.clear();
  detail::install_callbacks();
  set_game_window_handle_4b6a68(vector.game_window);
  set_popup_window_handle_4b5fd8(vector.popup_window);
  set_secondary_window_handle_4b7508(vector.secondary_window);
  const auto result = cursor_inside_game_windows_47c156();
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << hex8(
      static_cast<std::uint32_t>(result)) << " events=" << detail::events;
  return output.str();
}

}  // namespace window_hit_test_support
