#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_layout_test_support {

using namespace caocao::native;

constexpr std::array<const char*, 38> kFields = {
    "operation", "layout_0", "layout_1", "layout_2", "layout_3", "layout_4",
    "layout_5", "layout_6", "layout_7", "layout_8", "layout_9", "layout_10",
    "layout_11", "layout_12", "layout_13", "layout_14", "width_limit",
    "height_limit", "game_window", "size_window",
    "is_iconic", "is_zoomed", "style", "adjust_left", "adjust_top",
    "adjust_right", "adjust_bottom", "adjust_style", "send_result",
    "show_result", "set_style_result", "set_text_result",
    "repaint_result", "adjust_result", "surface_width", "surface_height",
    "x", "y"};

struct Vector {
  std::string name;
  std::array<std::uint32_t, kFields.size()> values{};

  std::uint32_t operator[](const char* field) const {
    for (std::size_t index = 0; index < kFields.size(); ++index) {
      if (std::string(kFields[index]) == field) return values[index];
    }
    throw std::runtime_error("unknown window-layout field");
  }
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window-layout vectors");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    row >> vector.name;
    for (auto& value : vector.values) {
      std::string text;
      row >> text;
      value = parse_hex(text);
    }
    if (!row) throw std::runtime_error("malformed window-layout vector");
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

namespace detail {

inline std::string events;
inline const Vector* current = nullptr;

inline std::uint32_t word(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __stdcall is_iconic(void* window) noexcept {
  events += "iconic:" + hex8(word(window)) + '/';
  return static_cast<std::int32_t>((*current)["is_iconic"]);
}

inline std::int32_t __stdcall is_zoomed(void* window) noexcept {
  events += "zoomed:" + hex8(word(window)) + '/';
  return static_cast<std::int32_t>((*current)["is_zoomed"]);
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  events += "show:" + hex8(word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(command)) + '/';
  return static_cast<std::int32_t>((*current)["show_result"]);
}

inline std::intptr_t __stdcall send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  events += "send:" + hex8(word(window)) + ':' + hex8(message) + ':' +
            hex8(wparam) + ':' + hex8(static_cast<std::uint32_t>(lparam)) + '/';
  return static_cast<std::int32_t>((*current)["send_result"]);
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  events += "getstyle:" + hex8(word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(index)) + '/';
  return static_cast<std::int32_t>((*current)["style"]);
}

inline std::int32_t __stdcall set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  events += "setstyle:" + hex8(word(window)) + ':' +
            hex8(static_cast<std::uint32_t>(index)) + ':' +
            hex8(static_cast<std::uint32_t>(value)) + '/';
  return static_cast<std::int32_t>((*current)["set_style_result"]);
}

inline std::int32_t __stdcall adjust_window_rect(
    void* rectangle, std::uint32_t style, std::int32_t menu) noexcept {
  auto* rect = static_cast<std::int32_t*>(rectangle);
  events += "adjust:" + hex8(style) + ':' +
            hex8(static_cast<std::uint32_t>(menu)) + '/' +
            hex8(static_cast<std::uint32_t>(rect[0])) + ':' +
            hex8(static_cast<std::uint32_t>(rect[1])) + ':' +
            hex8(static_cast<std::uint32_t>(rect[2])) + ':' +
            hex8(static_cast<std::uint32_t>(rect[3])) + '/';
  rect[0] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rect[0]) + (*current)["adjust_left"]);
  rect[1] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rect[1]) + (*current)["adjust_top"]);
  rect[2] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rect[2]) + (*current)["adjust_right"]);
  rect[3] = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(rect[3]) + (*current)["adjust_bottom"]);
  return static_cast<std::int32_t>((*current)["adjust_result"]);
}

inline std::int32_t __stdcall set_window_text(
    void* window, const char* text) noexcept {
  events += "text:" + hex8(word(window)) + ':';
  for (const unsigned char* cursor =
           reinterpret_cast<const unsigned char*>(text);
       *cursor != 0; ++cursor) {
    events += hex8(*cursor).substr(6);
  }
  events += "00";
  events += '/';
  return static_cast<std::int32_t>((*current)["set_text_result"]);
}

inline std::int32_t __stdcall repaint_window(void* window) noexcept {
  events += "repaint:" + hex8(word(window)) + '/';
  return static_cast<std::int32_t>((*current)["repaint_result"]);
}

inline void __cdecl select_draw_base(std::int32_t index) noexcept {
  events += "select:" + hex8(static_cast<std::uint32_t>(index)) + '/';
}

inline void __cdecl resize_window(std::int32_t width, std::int32_t height,
                                  std::uint32_t flags) noexcept {
  events += "resize:" + hex8(static_cast<std::uint32_t>(width)) + ':' +
            hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(flags) + '/';
}

struct CallbackState {
  IsIconicEntry iconic = get_is_iconic_entry();
  IsZoomedEntry zoomed = get_is_zoomed_entry();
  ShowWindowEntry show = get_show_window_entry();
  SendMessageEntry send = get_send_message_entry();
  GetWindowLongEntry get_style = get_get_window_long_entry();
  SetWindowLongEntry set_style = get_set_window_long_entry();
  AdjustWindowRectEntry adjust = get_adjust_window_rect_entry();
  SetWindowTextEntry text = get_set_window_text_entry();
  RepaintWindowEntry repaint = get_repaint_window_entry();
  SelectSurfaceDrawBaseEntry select = get_select_surface_draw_base_entry();
  ResizeGameWindowEntry resize = get_resize_game_window_entry();

  CallbackState() noexcept {
    set_is_iconic_entry(&is_iconic);
    set_is_zoomed_entry(&is_zoomed);
    set_show_window_entry(&show_window);
    set_send_message_entry(&send_message);
    set_get_window_long_entry(&get_window_long);
    set_set_window_long_entry(&set_window_long);
    set_adjust_window_rect_entry(&adjust_window_rect);
    set_set_window_text_entry(&set_window_text);
    set_repaint_window_entry(&repaint_window);
    set_select_surface_draw_base_entry(&select_draw_base);
    set_resize_game_window_entry(&resize_window);
  }

  ~CallbackState() noexcept {
    set_is_iconic_entry(iconic);
    set_is_zoomed_entry(zoomed);
    set_show_window_entry(show);
    set_send_message_entry(send);
    set_get_window_long_entry(get_style);
    set_set_window_long_entry(set_style);
    set_adjust_window_rect_entry(adjust);
    set_set_window_text_entry(text);
    set_repaint_window_entry(repaint);
    set_select_surface_draw_base_entry(select);
    set_resize_game_window_entry(resize);
  }
};

}  // namespace detail

inline std::string rect_text(const std::array<std::uint8_t, 0x3C>& bytes) {
  std::string output;
  for (std::size_t index = 0; index < bytes.size() / 4; ++index) {
    std::uint32_t value = 0;
    std::memcpy(&value, bytes.data() + index * 4, sizeof(value));
    if (!output.empty()) output += ':';
    output += hex8(value);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  detail::events.clear();
  detail::current = &vector;
  detail::CallbackState callbacks;

  WindowLayoutSnapshot state{};
  for (std::size_t index = 0; index < 15; ++index) {
    std::memcpy(state.rectangle_4b4250.data() + index * 4,
                &vector.values[index + 1], 4);
  }
  state.width_48e858 = vector["width_limit"];
  state.height_48e85c = vector["height_limit"];
  state.game_window_4b6a68 = vector["game_window"];
  state.size_window_4b6a8c = vector["size_window"];
  set_window_layout_state(state);

  set_differential_global_value(0x004bc028U, 1U);
  set_differential_global_value(0x004bd044U, 0U);
  set_differential_global_value(0x004b9220U, vector["surface_width"]);
  set_differential_global_value(0x004b9ae0U, vector["surface_height"]);

  if (vector["operation"] == 0U) {
    constrain_window_layout_47b410(
        static_cast<std::int32_t>(vector["x"]),
        static_cast<std::int32_t>(vector["y"]));
  } else {
    reset_window_layout_47b4f7();
  }

  const auto layout = window_layout_snapshot();
  const auto renderer = renderer_global_state_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " rect="
         << rect_text(layout.rectangle_4b4250) << " events="
         << detail::events << " limits=" << hex8(layout.width_48e858) << ':'
         << hex8(layout.height_48e85c) << " handles="
         << hex8(layout.game_window_4b6a68) << ':'
         << hex8(layout.size_window_4b6a8c) << " clip="
         << hex8(renderer.clip_left_4bd120) << ':'
         << hex8(renderer.clip_top_4bd124) << ':'
         << hex8(renderer.clip_right_4bd128) << ':'
         << hex8(renderer.clip_bottom_4bd12c);
  return output.str();
}

}  // namespace window_layout_test_support
