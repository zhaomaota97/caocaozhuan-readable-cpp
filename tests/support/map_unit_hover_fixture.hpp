#pragma once

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_unit_hover.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace map_unit_hover_test_support {

struct Vector {
  std::string name;
  std::uint8_t position_x{};
  std::uint8_t position_y{};
  std::uint32_t origin_x{};
  std::uint32_t origin_y{};
  std::uint32_t extent{};
  std::uint32_t base_x{};
  std::uint32_t base_y{};
  std::uint8_t unit{};
  std::int32_t scroll_interaction{};
};

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::string position_x;
    std::string position_y;
    std::string origin_x;
    std::string origin_y;
    std::string extent;
    std::string base_x;
    std::string base_y;
    std::string unit;
    std::string scroll;
    if (!(row >> vector.name >> position_x >> position_y >> origin_x >>
          origin_y >> extent >> base_x >> base_y >> unit >> scroll)) {
      continue;
    }
    vector.position_x = static_cast<std::uint8_t>(parse_hex(position_x));
    vector.position_y = static_cast<std::uint8_t>(parse_hex(position_y));
    vector.origin_x = parse_hex(origin_x);
    vector.origin_y = parse_hex(origin_y);
    vector.extent = parse_hex(extent);
    vector.base_x = parse_hex(base_x);
    vector.base_y = parse_hex(base_y);
    vector.unit = static_cast<std::uint8_t>(parse_hex(unit));
    vector.scroll_interaction = static_cast<std::int32_t>(parse_hex(scroll));
    result.push_back(vector);
  }
  return result;
}

inline std::string signed_text(std::int32_t value) {
  return std::to_string(value);
}

struct Context {
  const Vector* active{};
  std::string trace;
  std::array<std::uint8_t, 0x2000> object{};
  std::array<std::uint8_t, 2> position{};
  std::array<std::uint8_t, 1> image{0x6A};
  std::array<std::uint8_t, 1> texture{0x7B};
  std::array<std::uint8_t, 1> record_format{0x01};
  std::array<std::uint8_t, 1> player_format{0x02};
  std::array<std::uint8_t, 1> command_format{0x03};
  std::array<std::uint32_t, 256> unit_names{};
  caocao::native::TextLayoutCursor cursor{};
  std::array<std::uint8_t, 0x100> copy_buffer{};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t __cdecl action_code(const std::uint8_t*) noexcept {
  context().trace += "unit:" + std::to_string(context().active->unit) + ';';
  return context().active->unit;
}

inline void __fastcall prepare(void*, void*) noexcept {
  context().trace += "prepare;";
}

inline void __fastcall region(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept {
  context().trace += "region:" + std::to_string(x) + ':' + std::to_string(y) +
      ':' + std::to_string(width) + ':' + std::to_string(height) + ';';
}

inline void* __fastcall image(void*, void*) noexcept {
  context().trace += "image;";
  return context().image.data();
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width, std::int32_t height,
    std::uint8_t*) noexcept {
  context().trace += "capture:" + signed_text(x) + ':' + signed_text(y) + ':' +
      std::to_string(width) + ':' + std::to_string(height) + ';';
}

inline void __fastcall resolve(
    void*, void*, const std::uint8_t* position) noexcept {
  context().trace += "cursor:" + std::to_string(position[0]) + ':' +
      std::to_string(position[1]) + ';';
}

inline void __cdecl retain() noexcept { context().trace += "retain;"; }
inline void __cdecl release() noexcept { context().trace += "release;"; }
inline void __cdecl pump() noexcept { context().trace += "pump;"; }

inline void __fastcall configure(
    void*, void*, std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept {
  context().trace += "configure:" + std::to_string(x) + ':' +
      std::to_string(y) + ':' + std::to_string(width) + ':' +
      std::to_string(height) + ';';
}

inline void __cdecl bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width, std::int32_t height,
    const std::uint8_t*, std::uint32_t state) noexcept {
  context().trace += "bitmap:" + signed_text(x) + ':' + signed_text(y) + ':' +
      std::to_string(width) + ':' + std::to_string(height) + ':' +
      std::to_string(state) + ';';
}

inline void __fastcall set_text(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "text-set:" + std::to_string(value) + ';';
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "text-move:" + std::to_string(x) + ':' +
      std::to_string(y) + ';';
}

inline void __cdecl draw_text(
    const void*, const std::uint8_t* format, ...) noexcept {
  if (format == context().record_format.data()) context().trace += "text:record;";
  else if (format == context().player_format.data()) {
    context().trace += "text:player;";
  } else if (format == context().command_format.data()) {
    context().trace += "text:command;";
  } else context().trace += "text:other;";
}

inline std::uint32_t __cdecl type_range(std::uint32_t value) noexcept {
  const auto result = caocao::native::byte_in_12_16_435182(value);
  context().trace += "type:" + std::to_string(result) + ';';
  return result;
}

inline std::uint32_t __cdecl command_type(std::uint32_t value) noexcept {
  const auto result = caocao::native::command_is_five_or_six_455c3a(value);
  context().trace += "command:" + std::to_string(result) + ';';
  return result;
}

inline std::uint32_t __cdecl first_range(std::uint32_t value) noexcept {
  const auto result = caocao::native::first_range_is_enabled_420ab6(value);
  context().trace += "first:" + std::to_string(result) + ';';
  return result;
}

inline std::uint32_t __cdecl editable(std::uint32_t value) noexcept {
  const auto result = caocao::native::editable_key_420b17(value);
  context().trace += "editable:" + std::to_string(result) + ';';
  return result;
}

inline std::uint32_t __cdecl selection(std::uint32_t value) noexcept {
  const auto result = caocao::native::selection_key_420b98(value);
  context().trace += "selection:" + std::to_string(result) + ';';
  return result;
}

inline std::uint32_t __cdecl fourth_range(std::uint32_t value) noexcept {
  const auto result = caocao::native::second_range_is_enabled_420b42(value);
  context().trace += "fourth:" + std::to_string(result) + ';';
  return result;
}

inline std::uint8_t* __fastcall lookup(
    void*, void*, std::uint32_t offset, std::uint32_t, std::uint32_t) noexcept {
  context().trace += "lookup:" + std::to_string(offset) + ';';
  return context().texture.data();
}

inline void __cdecl copy(
    const void*, void* destination, std::uint32_t count) noexcept {
  context().trace += "copy:" + std::to_string(count) + ';';
  if (count != 0) std::memset(destination, 0x5A, count);
}

inline void __cdecl grayscale(
    std::uint8_t*, std::int32_t width, std::int32_t height) noexcept {
  context().trace += "gray:" + std::to_string(width) + ':' +
      std::to_string(height) + ';';
}

inline void __fastcall scroll(void*, void*) noexcept {
  context().trace += "scroll;";
}

inline void __fastcall store_state(
    void* object, void*, std::uint32_t value) noexcept {
  context().trace += "state:" + std::to_string(value) + ';';
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x1B78, &value, 4);
}

inline void __fastcall refresh_state(void*, void*) noexcept {
  context().trace += "refresh-state;";
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.active = &vector;
  current.trace.clear();
  current.object.fill(0);
  const auto store = [&current](std::size_t offset, std::uint32_t value) {
    std::memcpy(current.object.data() + offset, &value, sizeof(value));
  };
  store(0x04, vector.origin_x);
  store(0x08, vector.origin_y);
  store(0x14, vector.extent);
  store(0x3C, vector.base_x);
  store(0x40, vector.base_y);
  current.position = {vector.position_x, vector.position_y};
  for (std::uint32_t index = 0; index < current.unit_names.size(); ++index) {
    current.unit_names[index] = 0x10000000U + index * 0x10U;
  }

  reset_map_unit_hover_dependencies();
  auto& hooks = map_unit_hover_dependencies();
  hooks.action_code_435991 = &action_code;
  hooks.prepare_camera_45461c = &prepare;
  hooks.render_region_45218f = &region;
  hooks.probe_image_40e090 = &image;
  hooks.capture_47e251 = &capture;
  hooks.resolve_cursor_4544d3 = &resolve;
  hooks.retain_frame_41e5db = &retain;
  hooks.configure_region_453c17 = &configure;
  hooks.draw_bitmap_451913 = &bitmap;
  hooks.set_text_state_40ed36 = &set_text;
  hooks.set_text_color_40ec84 = &set_text;
  hooks.set_text_tail_40ecbc = &set_text;
  hooks.move_text_40ebd7 = &move_text;
  hooks.draw_text_40faa0 = &draw_text;
  hooks.type_range_435182 = &type_range;
  hooks.command_type_455c3a = &command_type;
  hooks.first_icon_range_420ab6 = &first_range;
  hooks.editable_key_420b17 = &editable;
  hooks.selection_key_420b98 = &selection;
  hooks.fourth_icon_range_420b42 = &fourth_range;
  hooks.lookup_container_47fa40 = &lookup;
  hooks.copy_47fcfd = &copy;
  hooks.grayscale_43087a = &grayscale;
  hooks.pump_interaction_42c600 = &pump;
  hooks.scroll_cursor_455cb2 = &scroll;
  hooks.store_camera_state_453e81 = &store_state;
  hooks.refresh_camera_state_453e32 = &refresh_state;
  hooks.release_frame_41e5f6 = &release;
  hooks.image_container_4ae4c8 = current.image.data();
  hooks.texture_container_4aeb50 = current.texture.data();
  hooks.text_cursor_492f38 = &current.cursor;
  hooks.unit_names_48bdb0 = current.unit_names.data();
  hooks.record_format_48e360 = current.record_format.data();
  hooks.player_type_format_48e364 = current.player_format.data();
  hooks.command_type_format_48e370 = current.command_format.data();

  render_map_unit_hover_45576d(
      current.object.data(), nullptr, current.position.data(),
      vector.scroll_interaction);
  reset_map_unit_hover_dependencies();
  current.active = nullptr;
  return "name=" + vector.name + " trace=" + current.trace;
}

}  // namespace map_unit_hover_test_support
