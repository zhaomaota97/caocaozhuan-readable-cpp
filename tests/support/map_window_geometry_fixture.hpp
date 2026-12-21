#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_window_geometry.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_window_geometry_test_support {

struct Vector {
  std::string name;
  std::uint32_t resource_index{0};
  std::uint32_t camera_x{0};
  std::uint32_t camera_width{0};
  std::uint32_t camera_height{0};
  std::int32_t work_width{0};
  std::int32_t work_height{0};
  std::uint32_t game_window{0};
  std::uint32_t popup_window{0};
  std::int32_t screen_x{0};
  std::int32_t screen_y{0};
  std::int32_t style{0};
  caocao::native::MapWindowRectangle adjusted{};
  caocao::native::MapWindowRectangle client{};
  std::int32_t text_height{0};
  std::int32_t text_leading{0};
  std::uint32_t lookup_result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t hash_bytes(const std::uint8_t* bytes,
                                std::size_t count) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < count; ++index) {
    hash ^= bytes[index];
    hash *= 16777619U;
  }
  return hash;
}

inline void store(std::uint8_t* object, std::size_t offset,
                  std::uint32_t value) {
  std::memcpy(object + offset, &value, sizeof(value));
}

inline std::int32_t __stdcall system_parameters_info(
    std::uint32_t action, std::uint32_t parameter, void* data,
    std::uint32_t win_ini) {
  (void)parameter;
  (void)win_ini;
  if (action != 0x30U || data == nullptr) return 0;
  auto* const rectangle = static_cast<caocao::native::MapWindowRectangle*>(data);
  *rectangle = {0, 0, context().vector->work_width,
                context().vector->work_height + 8};
  return 1;
}

inline std::int32_t __stdcall get_system_metrics(
    std::int32_t index) {
  if (index == 0x0f) return 3;
  if (index == 4) return 5;
  return 0;
}

inline std::int32_t __stdcall client_to_screen(
    void* window, void* point) noexcept {
  auto& vector = *context().vector;
  auto* const native_point = static_cast<caocao::native::MapWindowPoint*>(point);
  context().trace += "screen=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(native_point->x)) + ':' +
      hex32(static_cast<std::uint32_t>(native_point->y)) + ';';
  native_point->x = vector.screen_x;
  native_point->y = vector.screen_y;
  return 1;
}

inline std::int32_t __stdcall get_window_long(
    void* window, std::int32_t index) noexcept {
  context().trace += "style=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ';';
  return context().vector->style;
}

inline std::int32_t __stdcall adjust_window_rect(
    void* rectangle, std::uint32_t style, std::int32_t menu) noexcept {
  auto* const native_rectangle =
      static_cast<caocao::native::MapWindowRectangle*>(rectangle);
  context().trace += "adjust=" + hex32(style) + ':' +
      hex32(static_cast<std::uint32_t>(native_rectangle->right)) + ':' +
      hex32(static_cast<std::uint32_t>(native_rectangle->bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(menu)) + ';';
  *native_rectangle = context().vector->adjusted;
  return 1;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  context().trace += "move=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      hex32(static_cast<std::uint32_t>(repaint)) + ';';
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, void* rectangle) noexcept {
  context().trace += "client=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  *static_cast<caocao::native::MapWindowRectangle*>(rectangle) =
      context().vector->client;
  return 1;
}

inline void* __stdcall get_device_context(void* window) noexcept {
  context().trace += "dc=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x70000000U));
}

inline std::int32_t __stdcall get_text_metrics(
    void* device_context, void* metrics) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(metrics);
  std::fill(bytes, bytes + 0x38, 0U);
  store(bytes, 0x00, static_cast<std::uint32_t>(
      context().vector->text_height));
  store(bytes, 0x10, static_cast<std::uint32_t>(
      context().vector->text_leading));
  context().trace += "metrics=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(device_context))) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->text_height)) + ':' +
      hex32(static_cast<std::uint32_t>(context().vector->text_leading)) + ';';
  return 1;
}

inline std::int32_t __stdcall release_device_context(
    void* window, void* device_context) noexcept {
  context().trace += "release=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return 1;
}

inline void __fastcall construct_resource(void*, void*) noexcept {
  context().trace += "construct;";
}

inline void __fastcall destroy_resource(void*, void*) noexcept {
  context().trace += "destroy;";
}

inline bool __fastcall open_resource(
    void*, void*, const char* path) noexcept {
  context().trace += "open=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(path))) + ';';
  return true;
}

inline std::uint32_t __fastcall lookup_container(
    void*, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  context().trace += "lookup=" + hex32(offset) + ':' + hex32(first_index) +
      ':' + hex32(count) + ';';
  return context().vector->lookup_result;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, std::uint8_t* output) noexcept {
  context().trace += "decode=" + hex32(static_cast<std::uint32_t>(index)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output))) + ';';
  return 1;
}

inline std::uint32_t __fastcall close_resource(void*, void*) noexcept {
  context().trace += "close;";
  return 1;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open map geometry vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 23U) {
      throw std::runtime_error("malformed map window geometry vector");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(
          std::stoul(fields[index], nullptr, 16));
    };
    const auto signed_number = [&number](std::size_t index) {
      return static_cast<std::int32_t>(number(index));
    };
    result.push_back({
        fields[0], number(1), number(2), number(3), number(4),
        signed_number(5), signed_number(6), number(7), number(8),
        signed_number(9), signed_number(10), signed_number(11),
        {signed_number(12), signed_number(13), signed_number(14),
         signed_number(15)},
        {signed_number(16), signed_number(17), signed_number(18),
         signed_number(19)},
        signed_number(20), signed_number(21), number(22)});
  }
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  std::array<std::uint8_t, 0x520> state;
  state.fill(0xA5U);
  store(state.data(), 0, vector.resource_index);
  state[0x508] = 0x5aU;
  state[0x509] = 0x5bU;

  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_4b4250.fill(0U);
  store(layout.rectangle_4b4250.data(), 0x14, vector.camera_x);
  store(layout.rectangle_4b4250.data(), 0x34, vector.camera_width);
  store(layout.rectangle_4b4250.data(), 0x38, vector.camera_height);
  caocao::native::set_window_layout_state(layout);
  caocao::native::set_game_window_handle_4b6a68(vector.game_window);
  caocao::native::set_popup_window_handle_4b5fd8(vector.popup_window);

  const auto old_spi = caocao::native::get_system_parameters_info_entry();
  const auto old_metrics = caocao::native::get_get_system_metrics_entry();

  caocao::native::set_system_parameters_info_entry(&system_parameters_info);
  caocao::native::set_get_system_metrics_entry(&get_system_metrics);
  caocao::native::map_window_geometry_dependencies() = {
      &construct_resource, &destroy_resource, &open_resource,
      &lookup_container, &decode_resource, &close_resource, &client_to_screen,
      &get_window_long, &adjust_window_rect, &move_window,
      &get_client_rectangle, &get_device_context, &get_text_metrics,
      &release_device_context};

  caocao::native::initialize_map_window_44a971(state.data(), nullptr);

  caocao::native::reset_map_window_geometry_dependencies();
  caocao::native::set_system_parameters_info_entry(old_spi);
  caocao::native::set_get_system_metrics_entry(old_metrics);

  return "name=" + vector.name + " trace=" + current.trace +
      " state=" + hex32(hash_bytes(state.data(), state.size())) + ':' +
      hex32(state[0x000]) + ':' + hex32(state[0x508]) + ':' +
      hex32(state[0x509]);
}

}  // namespace map_window_geometry_test_support
