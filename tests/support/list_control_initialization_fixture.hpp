#pragma once

#include <caocao/native/list_control_initialization.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace list_control_initialization_test_support {

constexpr std::uint32_t kReceiver = 0x51000000U;

struct Vector {
  std::string name;
  std::uint32_t window{0};
  std::uint32_t record_index{0};
  std::uint32_t list_window{0};
  std::uint32_t main_window{0};
  std::uint32_t image_output{0};
  std::uint32_t probe_image{0};
  std::uint32_t bitmap_left{0};
  std::uint32_t bitmap_middle{0};
  std::uint32_t bitmap_right{0};
  std::int32_t record_width{0};
  std::uint32_t decoded_size{0};
  std::uint32_t text_pointer{0};
  std::int32_t point_x{0};
  std::int32_t point_y{0};
  std::int32_t final_result{0};
  std::int32_t width{0x1B4};
  std::int32_t height{0x64};
};

struct Context {
  const Vector* vector{nullptr};
  void* object{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::int32_t result{0};
  std::array<std::uint8_t, 0x80> buffer{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_s32(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto separator = line.find('\t', start);
    fields.push_back(line.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start));
    if (separator == std::string::npos) return fields;
    start = separator + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 18U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.window = parse_hex(fields[1]);
    vector.record_index = parse_hex(fields[2]);
    vector.list_window = parse_hex(fields[3]);
    vector.main_window = parse_hex(fields[4]);
    vector.image_output = parse_hex(fields[5]);
    vector.probe_image = parse_hex(fields[6]);
    vector.bitmap_left = parse_hex(fields[7]);
    vector.bitmap_middle = parse_hex(fields[8]);
    vector.bitmap_right = parse_hex(fields[9]);
    vector.record_width = parse_s32(fields[10]);
    vector.decoded_size = parse_hex(fields[11]);
    vector.text_pointer = parse_hex(fields[12]);
    vector.point_x = parse_s32(fields[13]);
    vector.point_y = parse_s32(fields[14]);
    vector.final_result = parse_s32(fields[15]);
    vector.width = parse_s32(fields[16]);
    vector.height = parse_s32(fields[17]);
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint32_t normalized(const void* object) {
  const auto raw = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object));
  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().object));
  return raw >= base ? kReceiver + raw - base : raw;
}

inline void __fastcall store_object(
    void* object, void*, std::uint32_t value) noexcept {
  auto& ctx = context();
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x08U, &value,
              sizeof(value));
  ctx.events += "store:object=" + fixed(normalized(object)) +
      ":value=" + fixed(value) + ";";
}

inline void __fastcall draw_dialog(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  context().events += "dialog:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":x=" + fixed(x) +
      ":y=" + fixed(y) + ":w=" + fixed(width) + ":h=" + fixed(height) +
      ":style=" + fixed(style) + ":mode=" + fixed(mode) + ";";
}

inline void __cdecl select_surface(std::int32_t surface) noexcept {
  context().events += "surface=" +
      fixed(static_cast<std::uint32_t>(surface)) + ";";
}

inline void __cdecl retain_frame() noexcept {
  context().events += "frame+;";
}

inline void __cdecl release_frame() noexcept {
  context().events += "frame-;";
}

inline std::uint32_t __fastcall container_extent(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  auto& ctx = context();
  std::uint32_t output = 0;
  if (offset == 0x198C0U) output = ctx.vector->bitmap_left;
  else if (offset == 0x19AC0U) output = ctx.vector->bitmap_middle;
  else if (offset == 0x19EC0U) output = ctx.vector->bitmap_right;
  else output = ctx.vector->image_output;
  ctx.events += "container:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":offset=" + fixed(offset) +
      ":first=" + fixed(first) + ":count=" + fixed(count) + ":out=" +
      fixed(output) + ";";
  return output;
}

inline std::int32_t __fastcall record_width(const void* record, void*) noexcept {
  auto& ctx = context();
  ctx.events += "record:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":width=" +
      fixed(static_cast<std::uint32_t>(ctx.vector->record_width)) + ";";
  return ctx.vector->record_width;
}

inline std::uint32_t __fastcall decode_resource(
    void* resource, std::int32_t index, std::uint8_t* output) noexcept {
  auto& ctx = context();
  ctx.events += "decode:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(resource))) + ":index=" +
      fixed(static_cast<std::uint32_t>(index)) + ":output=" + fixed(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output))) +
      ":size=" + fixed(ctx.vector->decoded_size) + ";";
  return ctx.vector->decoded_size;
}

inline std::uint32_t __fastcall probe_container(void* object) noexcept {
  auto& ctx = context();
  ctx.events += "probe:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":out=" +
      fixed(ctx.vector->probe_image) + ";";
  return ctx.vector->probe_image;
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().events += "bitmap:x=" + fixed(static_cast<std::uint32_t>(x)) +
      ":y=" + fixed(static_cast<std::uint32_t>(y)) + ":w=" + fixed(width) +
      ":h=" + fixed(static_cast<std::uint32_t>(height)) + ":data=" + fixed(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bitmap))) +
      ";";
}

inline void __fastcall set_color(
    void* object, void*, std::uint32_t color) noexcept {
  context().events += "color:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":value=" +
      fixed(color) + ";";
}

inline void __fastcall set_tail_color(
    void* object, void*, std::uint32_t color) noexcept {
  context().events += "tail:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":value=" +
      fixed(color) + ";";
}

inline void __fastcall move_text(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().events += "move:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":x=" + fixed(x) +
      ":y=" + fixed(y) + ";";
}

inline std::uint8_t* __fastcall copy_nondigits(void* record, void*) noexcept {
  auto& ctx = context();
  ctx.events += "nondigits:object=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(record))) + ":out=" +
      fixed(ctx.vector->text_pointer) + ";";
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      ctx.vector->text_pointer));
}

inline void __cdecl format_text(
    const void* ignored, const std::uint8_t* format,
    std::uint32_t value) noexcept {
  context().events += "format:ignored=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(ignored))) + ":format=" + fixed(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format))) +
      ":value=" + fixed(value) + ";";
}

inline void __cdecl configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  context().events += "primary:state=" + fixed(state) + ":color=" +
      fixed(color) + ":tail=" + fixed(tail_color) + ";";
}

inline void __cdecl fill_rectangle(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept {
  context().events += "fill:x=" + fixed(static_cast<std::uint32_t>(x)) +
      ":y=" + fixed(static_cast<std::uint32_t>(y)) + ":w=" +
      fixed(static_cast<std::uint32_t>(width)) + ":h=" +
      fixed(static_cast<std::uint32_t>(height)) + ":mode=" +
      fixed(static_cast<std::uint32_t>(mode)) + ":color=" + fixed(color) + ";";
}

inline void* __cdecl list_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->list_window));
}

inline void* __cdecl main_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->main_window));
}

inline void* __stdcall set_parent(void* window, void* parent) noexcept {
  context().events += "parent:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":parent=" + fixed(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(parent))) +
      ";";
  return nullptr;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  context().events += "movewindow:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":x=" + fixed(
          static_cast<std::uint32_t>(x)) + ":y=" +
      fixed(static_cast<std::uint32_t>(y)) + ":w=" +
      fixed(static_cast<std::uint32_t>(width)) + ":h=" +
      fixed(static_cast<std::uint32_t>(height)) + ":repaint=" +
      fixed(static_cast<std::uint32_t>(repaint)) + ";";
  return 1;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  context().events += "show:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":command=" +
      fixed(static_cast<std::uint32_t>(command)) + ";";
  return 1;
}

inline std::int32_t __stdcall client_to_screen(
    void* window, caocao::native::ListControlInitializePoint* point) noexcept {
  auto& ctx = context();
  ctx.events += "client:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":x=" +
      fixed(static_cast<std::uint32_t>(point->x)) + ":y=" +
      fixed(static_cast<std::uint32_t>(point->y)) + ";";
  point->x = ctx.vector->point_x;
  point->y = ctx.vector->point_y;
  return 1;
}

inline std::int32_t __stdcall set_window_pos(
    void* window, void* after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  auto& ctx = context();
  ctx.events += "windowpos:window=" + fixed(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":after=" + fixed(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(after))) +
      ":x=" + fixed(static_cast<std::uint32_t>(x)) + ":y=" +
      fixed(static_cast<std::uint32_t>(y)) + ":w=" +
      fixed(static_cast<std::uint32_t>(width)) + ":h=" +
      fixed(static_cast<std::uint32_t>(height)) + ":flags=" +
      fixed(flags) + ";";
  return ctx.vector->final_result;
}

inline std::int32_t __cdecl list_width() noexcept {
  return context().vector->width;
}

inline std::int32_t __cdecl list_height() noexcept {
  return context().vector->height;
}

inline Output run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();
  Output output;
  output.buffer.fill(0xA5U);
  std::memcpy(output.buffer.data() + 0x04U, &vector.window,
              sizeof(vector.window));
  std::memcpy(output.buffer.data() + 0x24U, &vector.record_index,
              sizeof(vector.record_index));
  ctx.object = output.buffer.data();
  using namespace caocao::native;
  list_control_initialization_dependencies() = {
      &store_object, &draw_dialog, &select_surface, &retain_frame,
      &container_extent, &record_width, &decode_resource, &probe_container,
      &draw_bitmap, &set_color, &set_tail_color, &move_text, &copy_nondigits,
      &format_text, &configure_primary, &fill_rectangle, &release_frame,
      &list_window, &main_window, &set_parent, &move_window, &show_window,
      &client_to_screen, &set_window_pos, &list_width, &list_height,
  };
  output.result = initialize_list_control_46d749(output.buffer.data());
  reset_list_control_initialization_dependencies();
  ctx.object = nullptr;
  output.events = ctx.events;
  return output;
}

inline std::uint32_t load_u32(const Output& output, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, output.buffer.data() + offset, sizeof(value));
  return value;
}

}  // namespace list_control_initialization_test_support
