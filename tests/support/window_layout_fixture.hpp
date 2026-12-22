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

constexpr std::array<const char*, 53> kFields = {
    "operation", "layout_0", "layout_1", "layout_2", "layout_3", "layout_4",
    "layout_5", "layout_6", "layout_7", "layout_8", "layout_9", "layout_10",
    "layout_11", "layout_12", "layout_13", "layout_14", "width_limit",
    "height_limit", "game_window", "size_window",
    "is_iconic", "is_zoomed", "style", "adjust_left", "adjust_top",
    "adjust_right", "adjust_bottom", "adjust_style", "send_result",
    "show_result", "set_style_result", "set_text_result",
    "repaint_result", "adjust_result", "surface_width", "surface_height",
    "x", "y", "layout_15", "layout_16", "workarea_result", "workarea_left", "workarea_top",
    "workarea_right", "workarea_bottom", "metric_55", "metric_4",
    "metric_screen_height", "window_rect_left", "window_rect_top",
    "window_rect_right", "window_rect_bottom", "position_result"};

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
    std::getline(row, vector.name, '\t');
    for (std::size_t index = 0; index < vector.values.size(); ++index) {
      std::string text;
      if (!std::getline(row, text, '\t')) break;
      vector.values[index] = parse_hex(text);
    }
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
inline std::array<std::int32_t, 4> query_rectangle{};
inline std::array<std::int32_t, 10> placement{};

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

inline std::int32_t __stdcall get_system_metrics(
    std::int32_t index) noexcept {
  events += "metric:" + hex8(static_cast<std::uint32_t>(index)) + '/';
  switch (index) {
    case 1:
      return static_cast<std::int32_t>((*current)["metric_screen_height"]);
    case 4:
      return static_cast<std::int32_t>((*current)["metric_4"]);
    case 0x37:
      return static_cast<std::int32_t>((*current)["metric_55"]);
    default:
      return 0;
  }
}

inline std::int32_t __stdcall system_parameters_info(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t win_ini) noexcept {
  events += "spi:" + hex8(action) + ':' + hex8(parameter) + ':' +
            hex8(win_ini) + '/';
  if (action == 0x30U && data != nullptr) {
    auto* rectangle = static_cast<std::int32_t*>(data);
    rectangle[0] = static_cast<std::int32_t>((*current)["workarea_left"]);
    rectangle[1] = static_cast<std::int32_t>((*current)["workarea_top"]);
    rectangle[2] = static_cast<std::int32_t>((*current)["workarea_right"]);
    rectangle[3] = static_cast<std::int32_t>((*current)["workarea_bottom"]);
  }
  return static_cast<std::int32_t>((*current)["workarea_result"]);
}

inline std::int32_t __stdcall window_rectangle(
    void* window, void* rectangle) noexcept {
  events += "windowrect:" + hex8(word(window)) + '/';
  if (rectangle != nullptr) {
    auto* rect = static_cast<std::int32_t*>(rectangle);
    rect[0] = static_cast<std::int32_t>((*current)["window_rect_left"]);
    rect[1] = static_cast<std::int32_t>((*current)["window_rect_top"]);
    rect[2] = static_cast<std::int32_t>((*current)["window_rect_right"]);
    rect[3] = static_cast<std::int32_t>((*current)["window_rect_bottom"]);
  }
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  events += "setpos:" + hex8(word(window)) + ':' + hex8(word(insert_after)) +
            ':' + hex8(static_cast<std::uint32_t>(x)) + ':' +
            hex8(static_cast<std::uint32_t>(y)) + ':' +
            hex8(static_cast<std::uint32_t>(width)) + ':' +
            hex8(static_cast<std::uint32_t>(height)) + ':' + hex8(flags) + '/';
  return static_cast<std::int32_t>((*current)["position_result"]);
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
  SystemParametersInfoEntry parameters = get_system_parameters_info_entry();
  GetSystemMetricsEntry metrics = get_get_system_metrics_entry();
  SetWindowPositionEntry position = get_set_window_position_entry();
  GetWindowRectangleEntry window_rect = get_window_geometry_rectangle_entry();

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
    set_system_parameters_info_entry(&system_parameters_info);
    set_get_system_metrics_entry(&get_system_metrics);
    set_set_window_position_entry(&set_window_position);
    set_window_geometry_rectangle_entry(&window_rectangle);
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
    set_system_parameters_info_entry(parameters);
    set_get_system_metrics_entry(metrics);
    set_set_window_position_entry(position);
    set_window_geometry_rectangle_entry(window_rect);
  }
};

}  // namespace detail

inline std::string rect_text(const std::array<std::uint8_t, 0x54>& bytes) {
  std::string output;
  for (std::size_t index = 0; index < 15; ++index) {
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
  detail::query_rectangle = {};
  detail::placement.fill(0x11223344);
  detail::CallbackState callbacks;

  WindowLayoutSnapshot state{};
  for (std::size_t index = 0; index < 15; ++index) {
    std::memcpy(state.rectangle_run.data() + index * 4,
                &vector.values[index + 1], 4);
  }
  const auto layout_15 = vector["layout_15"];
  const auto layout_16 = vector["layout_16"];
  std::memcpy(state.rectangle_run.data() + 15 * 4, &layout_15, 4);
  std::memcpy(state.rectangle_run.data() + 16 * 4, &layout_16, 4);
  state.width_window_layout_snapshot = vector["width_limit"];
  state.height_window_layout_snapshot = vector["height_limit"];
  state.game_window = vector["game_window"];
  state.size_window_window_layout_snapshot = vector["size_window"];
  state.rectangle_set_window_layout_state = {
      static_cast<std::int32_t>(vector["window_rect_left"]),
      static_cast<std::int32_t>(vector["window_rect_top"]),
      static_cast<std::int32_t>(vector["window_rect_right"]),
      static_cast<std::int32_t>(vector["window_rect_bottom"])};
  set_window_layout_state(state);

  set_differential_global_value(0x004bc028U, 1U);
  set_differential_global_value(0x004bd044U, 0U);
  set_differential_global_value(0x004b9220U, vector["surface_width"]);
  set_differential_global_value(0x004b9ae0U, vector["surface_height"]);

  const auto operation = vector["operation"];
  if (operation == 0U) {
    constrain_window_layout(
        static_cast<std::int32_t>(vector["x"]),
        static_cast<std::int32_t>(vector["y"]));
  } else if (operation == 1U) {
    reset_window_layout();
  } else if (operation == 2U) {
    set_window_layout_origin(
        static_cast<std::int32_t>(vector["x"]),
        static_cast<std::int32_t>(vector["y"]));
  } else if (operation == 3U || operation == 4U) {
    NativeWindowRectangle rectangle{};
    if (operation == 3U) {
      window_frame_bounds(&rectangle);
    } else if (operation == 4U) {
      auxiliary_frame_bounds(&rectangle);
    } else {
      throw std::runtime_error("unsupported window-layout operation");
    }
    detail::query_rectangle = {
        rectangle.left, rectangle.top, rectangle.right, rectangle.bottom};
  } else if (operation == 5U) {
    restore_window_frame();
  } else if (operation == 6U) {
    maximize_game_window();
  } else if (operation == 7U) {
    set_game_window_border(static_cast<std::int32_t>(vector["x"]));
  } else if (operation == 8U) {
    preserve_window_layout_extents();
  } else if (operation == 9U) {
    choose_window_placement(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector["game_window"])),
        detail::placement.data());
  } else {
    throw std::runtime_error("unsupported window-layout operation");
  }

  const auto layout = window_layout_snapshot();
  const auto renderer = renderer_global_state_snapshot();
  std::ostringstream output;
  output << "name=" << vector.name << " rect="
         << rect_text(layout.rectangle_run) << " events="
         << detail::events << " limits=" << hex8(layout.width_window_layout_snapshot) << ':'
         << hex8(layout.height_window_layout_snapshot) << " handles="
         << hex8(layout.game_window) << ':'
         << hex8(layout.size_window_window_layout_snapshot) << " clip="
         << hex8(renderer.clip_left) << ':'
         << hex8(renderer.clip_top) << ':'
         << hex8(renderer.clip_right) << ':'
         << hex8(renderer.clip_bottom) << " bounds=";
  for (std::size_t index = 0; index < detail::query_rectangle.size(); ++index) {
    if (index != 0) output << ':';
    output << hex8(static_cast<std::uint32_t>(detail::query_rectangle[index]));
  }
  output << " windowrect="
         << hex8(static_cast<std::uint32_t>(layout.rectangle_set_window_layout_state.left)) << ':'
         << hex8(static_cast<std::uint32_t>(layout.rectangle_set_window_layout_state.top)) << ':'
         << hex8(static_cast<std::uint32_t>(layout.rectangle_set_window_layout_state.right)) << ':'
         << hex8(static_cast<std::uint32_t>(layout.rectangle_set_window_layout_state.bottom))
         << " placement=";
  for (std::size_t index = 0; index < detail::placement.size(); ++index) {
    if (index != 0) output << ':';
    output << hex8(static_cast<std::uint32_t>(detail::placement[index]));
  }
  return output.str();
}

}  // namespace window_layout_test_support
