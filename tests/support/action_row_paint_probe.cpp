#include <caocao/native/action_row_paint.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace native = caocao::native;
namespace {

constexpr std::uint32_t kDialogWindow = 0x11110000U;
constexpr std::uint32_t kParentWindow = 0x22220000U;
constexpr std::uint32_t kRootWindow = 0x44440000U;
constexpr std::uint32_t kControlWindow = 0x33330000U;
constexpr std::uint32_t kDeviceContext = 0x00070000U;
constexpr std::uint32_t kBrush = 0x00ABCDEFU;
constexpr std::uint32_t kWhitePen = 0x00400000U;
constexpr std::uint32_t kColumnPen = 0x00500000U;
constexpr std::uint32_t kPreviousPen = 0x00900000U;

struct Vector {
  std::string name;
  std::uint32_t dialog_style{};
  std::uint32_t parent_style{};
  std::uint8_t column_count{};
  std::uint32_t first_color{};
  std::uint32_t second_color{};
  std::int32_t row_index{};
  std::uint32_t row_color{};
  std::array<std::int32_t, 4> rectangle{};
  std::array<std::int32_t, 2> screen_point{};
  std::int32_t item_count{};
  std::uint32_t tiled_result{};
  std::int32_t column_width{};
};

struct Context {
  const Vector* vector{};
  const void* object{};
  std::string events;
  std::uint32_t select_calls{};
};

Context context;

std::uint32_t parse_hex(std::string_view value) {
  return static_cast<std::uint32_t>(std::stoul(std::string(value), nullptr, 16));
}

std::int32_t parse_i32(std::string_view value) {
  return static_cast<std::int32_t>(parse_hex(value));
}

std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto tab = line.find('\t', start);
    fields.push_back(line.substr(start, tab == std::string::npos
                                            ? std::string::npos
                                            : tab - start));
    if (tab == std::string::npos) return fields;
    start = tab + 1U;
  }
}

std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  if (!input) throw std::runtime_error("cannot open action-row-paint vectors");
  std::string line;
  if (!std::getline(input, line)) {
    throw std::runtime_error("action-row-paint vector file is empty");
  }
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 17U) {
      throw std::runtime_error("action-row-paint vector has " +
                               std::to_string(fields.size()) +
                               " columns, expected 17");
    }
    Vector vector;
    vector.name = fields[0];
    vector.dialog_style = parse_hex(fields[1]);
    vector.parent_style = parse_hex(fields[2]);
    vector.column_count = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.first_color = parse_hex(fields[4]);
    vector.second_color = parse_hex(fields[5]);
    vector.row_index = parse_i32(fields[6]);
    vector.row_color = parse_hex(fields[7]);
    for (std::size_t index = 0; index < vector.rectangle.size(); ++index) {
      vector.rectangle[index] = parse_i32(fields[8U + index]);
    }
    vector.screen_point[0] = parse_i32(fields[12]);
    vector.screen_point[1] = parse_i32(fields[13]);
    vector.item_count = parse_i32(fields[14]);
    vector.tiled_result = parse_hex(fields[15]);
    vector.column_width = parse_i32(fields[16]);
    result.push_back(std::move(vector));
  }
  if (result.empty()) throw std::runtime_error("action-row-paint vectors empty");
  return result;
}

std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

std::string resource_label(const void* pointer) {
  const auto* bytes = static_cast<const std::uint8_t*>(pointer);
  const auto* base = native::action_row_paint_state().resources.data();
  for (std::size_t index = 0; index < 4U; ++index) {
    if (bytes == base + index * 0x10cU) return "r" + std::to_string(index);
  }
  return "<unknown-resource>";
}

std::string window_label(const void* pointer) {
  if (pointer == context.object) return "object";
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (value == kDialogWindow) return "dialog";
  if (value == kParentWindow) return "parent";
  if (value == kRootWindow) return "root";
  if (value == kControlWindow) return "control";
  if (value == kDeviceContext) return "dc";
  if (value == kBrush) return "brush";
  if (value == kWhitePen) return "white";
  if (value == kColumnPen) return "column";
  if (value == kPreviousPen) return "previous";
  if (value == 0x00800000U) return "secondary";
  return pointer == nullptr ? "null" : hex32(value);
}

void add(const std::string& value) { context.events += value; }

void __fastcall initialize(void* resource, void*, std::uint32_t width,
                           std::uint32_t height) noexcept {
  add("init:" + resource_label(resource) + ':' + std::to_string(width) + ':' +
      std::to_string(height) + ';');
}

std::int32_t __cdecl cleanup(std::uint32_t callback) noexcept {
  add("cleanup:" + (callback == 0U ? hex32(callback) : "cleanup") + ';');
  return 0;
}

std::intptr_t __fastcall rectangle(void* object, void*,
                                   void* output) noexcept {
  auto* const values = static_cast<std::int32_t*>(output);
  std::copy(context.vector->rectangle.begin(),
            context.vector->rectangle.end(), values);
  add("rect:" + window_label(object));
  for (const auto value : context.vector->rectangle) {
    add(':' + hex32(static_cast<std::uint32_t>(value)));
  }
  add(";");
  return 1;
}

std::intptr_t __fastcall count(void* object, void*) noexcept {
  add("count:" + window_label(object) + ':' +
      hex32(static_cast<std::uint32_t>(context.vector->item_count)) + ';');
  return context.vector->item_count;
}

std::uint32_t __cdecl tiled(void* resource, void* dc, std::uint32_t color,
                            const std::int32_t* rect,
                            const std::int32_t* point,
                            std::int32_t mode) noexcept {
  add("tile:" + resource_label(resource) + ':' + window_label(dc) + ':' +
      hex32(color));
  for (std::size_t index = 0; index < 4U; ++index) {
    add(':' + hex32(static_cast<std::uint32_t>(rect[index])));
  }
  add(':' + hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])) + ':' +
      hex32(static_cast<std::uint32_t>(mode)) + ';');
  return context.vector->tiled_result;
}

std::int32_t __stdcall get_window_long(void* window, int index) noexcept {
  std::uint32_t style = 0;
  if (reinterpret_cast<std::uintptr_t>(window) == kDialogWindow) {
    style = context.vector->dialog_style;
  } else if (reinterpret_cast<std::uintptr_t>(window) == kParentWindow) {
    style = context.vector->parent_style;
  }
  add("getlong:" + window_label(window) + ':' +
      hex32(static_cast<std::uint32_t>(index)) + ':' + hex32(style) + ';');
  return static_cast<std::int32_t>(style);
}

void* __stdcall get_parent(void* window) noexcept {
  void* result = nullptr;
  if (reinterpret_cast<std::uintptr_t>(window) == kDialogWindow) {
    result = reinterpret_cast<void*>(static_cast<std::uintptr_t>(kParentWindow));
  } else if (reinterpret_cast<std::uintptr_t>(window) == kParentWindow) {
    result = reinterpret_cast<void*>(static_cast<std::uintptr_t>(kRootWindow));
  }
  add("parent:" + window_label(window) + ':' + window_label(result) + ';');
  return result;
}

std::int32_t __stdcall client_to_screen(void* window,
                                        std::int32_t* point) noexcept {
  add("c2s:" + window_label(window) + ':' +
      hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])));
  point[0] = context.vector->screen_point[0];
  point[1] = context.vector->screen_point[1];
  add(':' + hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])) + ';');
  return 1;
}

std::int32_t __stdcall screen_to_client(void* window,
                                        std::int32_t* point) noexcept {
  add("s2c:" + window_label(window) + ':' +
      hex32(static_cast<std::uint32_t>(point[0])) + ':' +
      hex32(static_cast<std::uint32_t>(point[1])));
  point[0] = 7;
  point[1] = 9;
  add(":00000007:00000009;");
  return 1;
}

void* __stdcall create_brush(std::uint32_t color) noexcept {
  add("brush:" + hex32(color) + ':' + window_label(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kBrush))) + ';');
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(kBrush));
}

std::int32_t __stdcall fill_rect(void* dc, const std::int32_t* rect,
                                 void* brush) noexcept {
  add("fill:" + window_label(dc));
  for (std::size_t index = 0; index < 4U; ++index) {
    add(':' + hex32(static_cast<std::uint32_t>(rect[index])));
  }
  add(':' + window_label(brush) + ';');
  return 1;
}

std::int32_t __stdcall delete_object(void* object) noexcept {
  add("delete:" + window_label(object) + ';');
  return 1;
}

void* __stdcall create_pen(std::int32_t style, std::int32_t width,
                           std::uint32_t color) noexcept {
  const auto pen = color == 0x00FFFFFFU ? kWhitePen : kColumnPen;
  add("pen:" + hex32(static_cast<std::uint32_t>(style)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' + hex32(color) + ':' +
      window_label(reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(pen))) + ';');
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(pen));
}

void* __stdcall select_object(void* dc, void* object) noexcept {
  ++context.select_calls;
  const auto result = context.select_calls == 1U ? kPreviousPen : 0x00800000U;
  add("select:" + window_label(dc) + ':' + window_label(object) + ':' +
      window_label(reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(result))) + ';');
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

std::int32_t __stdcall move_to(void* dc, std::int32_t x, std::int32_t y,
                               std::int32_t* previous) noexcept {
  add("move:" + window_label(dc) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' + window_label(previous) +
      ';');
  return 1;
}

std::int32_t __stdcall line_to(void* dc, std::int32_t x,
                               std::int32_t y) noexcept {
  add("line:" + window_label(dc) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ';');
  return 1;
}

std::intptr_t __stdcall send_message(void* window, std::uint32_t message,
                                     std::uintptr_t wparam,
                                     std::intptr_t lparam) noexcept {
  add("send:" + window_label(window) + ':' + hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ':' +
      hex32(static_cast<std::uint32_t>(context.vector->column_width)) + ';');
  return context.vector->column_width;
}

void install_hooks() {
  native::action_row_paint_dependencies() = {
      &native::action_row_paint_state(), &initialize, &cleanup, &rectangle,
      &count, &tiled, &get_window_long, &get_parent, &client_to_screen,
      &screen_to_client, &create_brush, &fill_rect, &delete_object,
      &create_pen, &select_object, &move_to, &line_to, &send_message};
}

std::string run(Vector vector) {
  context = {};
  context.vector = &vector;
  install_hooks();
  std::array<std::uint8_t, 0x40> object{};
  const auto dialog = std::uint32_t{kDialogWindow};
  const auto control = std::uint32_t{kControlWindow};
  std::memcpy(object.data() + 0x0c, &dialog, sizeof(dialog));
  std::memcpy(object.data() + 0x10, &control, sizeof(control));
  object[0x14] = vector.column_count;
  std::memcpy(object.data() + 0x28, &vector.first_color,
              sizeof(vector.first_color));
  std::memcpy(object.data() + 0x2c, &vector.second_color,
              sizeof(vector.second_color));
  context.object = object.data();
  native::paint_action_row_background(
      object.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kDeviceContext)),
      vector.row_index, vector.row_color);
  return "name=" + vector.name + " events=" + context.events;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc < 2 || argc > 3) return 2;
  try {
    const auto vectors = load_vectors(argv[1]);
    const std::string selected_case = argc == 3 ? argv[2] : "";
    for (const auto& vector : vectors) {
      if (argc == 3 && vector.name != selected_case) continue;
      std::cout << run(vector) << '\n';
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  native::reset_action_row_paint_dependencies();
  return 0;
}
