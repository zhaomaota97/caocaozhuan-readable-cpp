#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_placement.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_geometry_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::int32_t desired_width = 0;
  std::int32_t desired_height = 0;
  std::uint32_t flags = 0;
  std::uint32_t block_copy = 0;
  std::uint32_t selected = 0;
  std::int32_t surface_width = 0;
  std::int32_t surface_height = 0;
  std::uint32_t window = 0;
  std::int32_t workarea_result = 0;
  std::int32_t workarea_right = 0;
  std::int32_t workarea_bottom = 0;
  std::int32_t screen_width = 0;
  std::int32_t screen_height = 0;
  std::int32_t caption = 0;
  std::int32_t frame = 0;
  Rect32 window_rectangle{};
  std::uint32_t client_count = 0;
  std::array<Point32, 4> client_sizes{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open vectors: " + path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 30> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    Vector vector;
    vector.name = fields[0];
    vector.function = parse_hex(fields[1]);
    vector.desired_width = static_cast<std::int32_t>(parse_hex(fields[2]));
    vector.desired_height = static_cast<std::int32_t>(parse_hex(fields[3]));
    vector.flags = parse_hex(fields[4]);
    vector.block_copy = parse_hex(fields[5]);
    vector.selected = parse_hex(fields[6]);
    vector.surface_width = static_cast<std::int32_t>(parse_hex(fields[7]));
    vector.surface_height = static_cast<std::int32_t>(parse_hex(fields[8]));
    vector.window = parse_hex(fields[9]);
    vector.workarea_result =
        static_cast<std::int32_t>(parse_hex(fields[10]));
    vector.workarea_right =
        static_cast<std::int32_t>(parse_hex(fields[11]));
    vector.workarea_bottom =
        static_cast<std::int32_t>(parse_hex(fields[12]));
    vector.screen_width = static_cast<std::int32_t>(parse_hex(fields[13]));
    vector.screen_height = static_cast<std::int32_t>(parse_hex(fields[14]));
    vector.caption = static_cast<std::int32_t>(parse_hex(fields[15]));
    vector.frame = static_cast<std::int32_t>(parse_hex(fields[16]));
    vector.window_rectangle.left =
        static_cast<std::int32_t>(parse_hex(fields[17]));
    vector.window_rectangle.top =
        static_cast<std::int32_t>(parse_hex(fields[18]));
    vector.window_rectangle.right =
        static_cast<std::int32_t>(parse_hex(fields[19]));
    vector.window_rectangle.bottom =
        static_cast<std::int32_t>(parse_hex(fields[20]));
    vector.client_count = parse_hex(fields[21]);
    for (std::size_t index = 0; index < vector.client_sizes.size(); ++index) {
      vector.client_sizes[index].x = static_cast<std::int32_t>(
          parse_hex(fields[22 + index * 2]));
      vector.client_sizes[index].y = static_cast<std::int32_t>(
          parse_hex(fields[23 + index * 2]));
    }
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("vector file is empty");
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string point_text(std::int32_t x, std::int32_t y) {
  return hex8(static_cast<std::uint32_t>(x)) + ':' +
         hex8(static_cast<std::uint32_t>(y));
}

namespace detail {

const Vector* active_vector = nullptr;
std::uint32_t client_index = 0;
std::string events;
std::int32_t query_width = 0;
std::int32_t query_height = 0;

inline std::int32_t __stdcall parameters_info(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t win_ini) noexcept {
  events += "spi:" + hex8(action) + ':' + hex8(parameter) + ':' +
            hex8(win_ini) + '/';
  if (data != nullptr) {
    auto* rectangle = static_cast<Rect32*>(data);
    rectangle->left = 0;
    rectangle->top = 0;
    rectangle->right = active_vector->workarea_right;
    rectangle->bottom = active_vector->workarea_bottom;
  }
  return active_vector->workarea_result;
}

inline std::int32_t __stdcall system_metric(std::int32_t index) noexcept {
  events += "metric:" + hex8(static_cast<std::uint32_t>(index)) + '/';
  switch (index) {
    case 0: return active_vector->screen_width;
    case 1: return active_vector->screen_height;
    case 4: return active_vector->frame;
    case 0x0f: return active_vector->caption;
    default: return static_cast<std::int32_t>(0x70000000U + index);
  }
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  events += "set:" + hex8(static_cast<std::uint32_t>(
                          reinterpret_cast<std::uintptr_t>(window))) +
            ':' + hex8(static_cast<std::uint32_t>(
                           reinterpret_cast<std::uintptr_t>(insert_after))) +
            ':' + point_text(x, y) + ':' + point_text(width, height) + ':' +
            hex8(flags) + '/';
  return 1;
}

inline std::int32_t __stdcall client_rectangle(
    void*, void* data) noexcept {
  if (data == nullptr) return 0;
  const auto selected = active_vector->client_count == 0
                            ? 0U
                            : (client_index < active_vector->client_count
                                   ? client_index
                                   : active_vector->client_count - 1U);
  const auto bounded = selected < active_vector->client_sizes.size()
                           ? selected
                           : active_vector->client_sizes.size() - 1U;
  const auto size = active_vector->client_sizes[bounded];
  ++client_index;
  auto* rectangle = static_cast<Rect32*>(data);
  rectangle->left = 0;
  rectangle->top = 0;
  rectangle->right = size.x;
  rectangle->bottom = size.y;
  events += "client:" + point_text(size.x, size.y) + '/';
  return 1;
}

inline std::int32_t __stdcall window_rectangle(
    void*, void* data) noexcept {
  if (data == nullptr) return 0;
  *static_cast<Rect32*>(data) = active_vector->window_rectangle;
  const auto& rectangle = active_vector->window_rectangle;
  events += "windowrect:" + point_text(rectangle.left, rectangle.top) + ':' +
            point_text(rectangle.right, rectangle.bottom) + '/';
  return 1;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  events += "move:" + hex8(static_cast<std::uint32_t>(
                          reinterpret_cast<std::uintptr_t>(window))) +
            ':' + point_text(x, y) + ':' + point_text(width, height) + ':' +
            hex8(static_cast<std::uint32_t>(repaint)) + '/';
  return 1;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  set_differential_global_value(0x004bc02cU, vector.block_copy);
  set_differential_global_value(0x004bd044U, vector.selected);
  set_differential_global_value(0x004b9220U + vector.selected * 4U,
                                static_cast<std::uint32_t>(
                                    vector.surface_width));
  set_differential_global_value(0x004b9ae0U + vector.selected * 4U,
                                static_cast<std::uint32_t>(
                                    vector.surface_height));
  set_differential_global_value(0x004bbe80U + vector.selected * 4U,
                                vector.window);

  detail::active_vector = &vector;
  detail::client_index = 0;
  detail::events.clear();
  detail::query_width = 0;
  detail::query_height = 0;
  set_system_parameters_info_entry(&detail::parameters_info);
  set_get_system_metrics_entry(&detail::system_metric);
  set_set_window_position_entry(&detail::set_window_position);
  set_get_client_rectangle_entry(&detail::client_rectangle);
  set_window_geometry_rectangle_entry(&detail::window_rectangle);
  set_move_window_entry(&detail::move_window);

  if (vector.function == 0x0047ec2bU) {
    query_work_area_47ec2b(detail::query_width, detail::query_height);
  } else if (vector.function == 0x0047ec82U) {
    resize_game_window_47ec82(
        vector.desired_width, vector.desired_height, vector.flags);
  } else {
    throw std::runtime_error("unsupported function: " + hex8(vector.function));
  }

  const auto geometry = window_geometry_snapshot();
  std::ostringstream text;
  text << "name=" << vector.name
       << " width=" << hex8(static_cast<std::uint32_t>(detail::query_width))
       << " height=" << hex8(static_cast<std::uint32_t>(detail::query_height))
       << " requested_width=" << hex8(geometry.requested_width_4b75b8)
       << " requested_height=" << hex8(geometry.requested_height_4ba220)
       << " flags=" << hex8(geometry.resize_flags_4b9e08)
       << " events=" << detail::events;
  return text.str();
}

}  // namespace window_geometry_test_support
