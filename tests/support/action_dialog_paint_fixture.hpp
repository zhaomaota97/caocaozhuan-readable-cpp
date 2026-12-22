#pragma once

#include <caocao/native/action_dialog_paint.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_dialog_paint_test_support {

struct Vector {
  std::string name;
  std::uint32_t flags{0};
  std::uint32_t global_mode{0};
  std::uint32_t inside{0};
  std::uint32_t hover_message{0};
  std::uint32_t enabled{0};
  std::uint32_t item_window_match{0};
  std::uint32_t tile_result{0};
  std::int32_t item_height{0};
  std::int32_t header_height{0};
  std::int32_t record_result{0};
  std::uint32_t class_index{0};
  std::uint32_t condition{0};
  std::uint32_t qualified{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::int32_t cursor_x{0};
  std::int32_t cursor_y{0};
  std::int32_t list_left{0};
  std::int32_t list_top{0};
};

struct Context {
  const Vector* vector{nullptr};
  void* receiver{nullptr};
  void* dialog{nullptr};
  void* normal_resource{nullptr};
  void* selected_resource{nullptr};
  void* list{nullptr};
  void* device_context{nullptr};
  void* record{nullptr};
  std::array<std::uint8_t, 0x2000> storage{};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t result{0};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_i32(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string rect_text(
    const caocao::native::NativeTextRectangle& rectangle) {
  return hex32(static_cast<std::uint32_t>(rectangle.left)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.top)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.right)) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle.bottom));
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::string resource_name(const void* pointer) {
  if (pointer == context().normal_resource) return "normal";
  if (pointer == context().selected_resource) return "selected";
  return "other";
}

inline std::string pointer_name(const void* pointer) {
  if (pointer == nullptr) return "null";
  if (pointer == context().receiver) return "receiver";
  if (pointer == context().dialog) return "dialog";
  if (pointer == context().normal_resource) return "normal-resource";
  if (pointer == context().selected_resource) return "selected-resource";
  if (pointer == context().list) return "list";
  if (pointer == context().device_context) return "dc";
  if (pointer == context().record) return "record";
  if (pointer == context().storage.data() + 0x1800U) return "region";
  if (pointer == context().storage.data() + 0x1880U) return "brush";
  if (pointer == context().storage.data() + 0x1900U) return "record-text";
  if (pointer == context().storage.data() + 0x1a00U) return "white-pen";
  if (pointer == context().storage.data() + 0x1a40U) return "silver-pen";
  return "other";
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string row;
  while (std::getline(stream, row)) {
    if (!row.empty() && row.back() == '\r') row.pop_back();
    std::istringstream fields(row);
    Vector vector;
    std::array<std::string, 22> values;
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.flags = parse_hex(values[0]);
    vector.global_mode = parse_hex(values[1]);
    vector.inside = parse_hex(values[2]);
    vector.hover_message = parse_hex(values[3]);
    vector.enabled = parse_hex(values[4]);
    vector.item_window_match = parse_hex(values[5]);
    vector.tile_result = parse_hex(values[6]);
    vector.item_height = parse_i32(values[7]);
    vector.header_height = parse_i32(values[8]);
    vector.record_result = parse_i32(values[9]);
    vector.class_index = parse_hex(values[10]);
    vector.condition = parse_hex(values[11]);
    vector.qualified = parse_hex(values[12]);
    vector.left = parse_i32(values[13]);
    vector.top = parse_i32(values[14]);
    vector.right = parse_i32(values[15]);
    vector.bottom = parse_i32(values[16]);
    vector.cursor_x = parse_i32(values[17]);
    vector.cursor_y = parse_i32(values[18]);
    vector.list_left = parse_i32(values[19]);
    vector.list_top = parse_i32(values[20]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline void* __fastcall initialize_resource(
    void* resource, void*, std::uint32_t width,
    std::uint32_t height) noexcept {
  event("init=" + resource_name(resource) + ':' + hex32(width) + ':' +
        hex32(height));
  return resource;
}

inline std::uint32_t __fastcall global_mode(
    const void* object, void*) noexcept {
  event("mode=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))));
  return context().vector->global_mode;
}

inline std::uint32_t __cdecl register_exit() noexcept {
  event("register-exit");
  return 0;
}

inline void* __stdcall get_item(
    void* dialog, std::int32_t control) noexcept {
  event("item=" + pointer_name(dialog) + ':' +
      hex32(static_cast<std::uint32_t>(control)));
  return context().list;
}

inline std::int32_t __stdcall send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  event("message=" + pointer_name(window) + ':' + hex32(message) +
      ':' + hex32(wparam) + ':' + (lparam == 0U ? "null" : "pointer"));
  if (message == 0x152U) {
    auto* const rectangle = reinterpret_cast<
        caocao::native::NativeTextRectangle*>(lparam);
    rectangle->left = context().vector->list_left;
    rectangle->top = context().vector->list_top;
    rectangle->right = context().vector->right;
    rectangle->bottom = context().vector->bottom;
    return 1;
  }
  if (message == 0x157U) return context().vector->hover_message;
  if (message == 0x15BU) return context().vector->item_height;
  if (message == 0x154U) return context().vector->header_height;
  if (message == 0x148U) {
    *reinterpret_cast<void**>(lparam) = context().record;
    return context().vector->record_result;
  }
  return 0;
}

inline std::int32_t __stdcall get_cursor(
    caocao::native::ActionDialogPaintPoint* point) noexcept {
  point->x = context().vector->cursor_x;
  point->y = context().vector->cursor_y;
  event("cursor=" + hex32(static_cast<std::uint32_t>(point->x)) + ':' +
        hex32(static_cast<std::uint32_t>(point->y)));
  return 1;
}

inline std::int32_t __stdcall point_in_rectangle(
    const caocao::native::NativeTextRectangle* rectangle,
    std::int32_t x, std::int32_t y) noexcept {
  event("point=" + rect_text(*rectangle) + ':' +
        hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
  return context().vector->inside;
}

inline std::int32_t __stdcall is_enabled(void* window) noexcept {
  (void)window;
  event("enabled=" + hex32(context().vector->enabled));
  return context().vector->enabled;
}

inline void __cdecl select_palette(
    void* palette, void* device_context, std::int32_t foreground) noexcept {
  event(std::string("palette=") +
      (reinterpret_cast<std::uintptr_t>(palette) == 0x00492E08U
           ? "palette"
           : "other") +
      ':' + pointer_name(device_context) + ':' +
      hex32(static_cast<std::uint32_t>(foreground)));
}

inline void* __stdcall create_region(
    const caocao::native::NativeTextRectangle* rectangle) noexcept {
  event("region=" + rect_text(*rectangle));
  return context().storage.data() + 0x1800U;
}

inline std::int32_t __stdcall select_clip(
    void* device_context, void* region) noexcept {
  event("clip=" + pointer_name(device_context) + ':' + pointer_name(region));
  return 1;
}

inline std::uint32_t __cdecl draw_tiled(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept {
  event("tile=" + resource_name(resource) + ':' + hex32(color) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
        hex32(static_cast<std::uint32_t>(rectangle[3])) + ':' +
        hex32(static_cast<std::uint32_t>(point[0])) + ':' +
        hex32(static_cast<std::uint32_t>(point[1])) + ':' +
        hex32(static_cast<std::uint32_t>(mode)) + ':' +
        pointer_name(device_context));
  return context().vector->tile_result;
}

inline void* __stdcall create_brush(std::uint32_t color) noexcept {
  event("brush=" + hex32(color));
  return context().storage.data() + 0x1880U;
}

inline std::int32_t __stdcall fill_rectangle(
    void* device_context,
    const caocao::native::NativeTextRectangle* rectangle,
    void* brush) noexcept {
  event("fill=" + pointer_name(device_context) + ':' +
      rect_text(*rectangle) + ':' + pointer_name(brush));
  return 1;
}

inline std::int32_t __stdcall delete_object(void* object) noexcept {
  event("delete=" + pointer_name(object));
  return 1;
}

inline std::int32_t __stdcall get_extent(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::ActionDialogPaintSize* size) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text));
  const std::string label = address == 0x00486BF0U
      ? "first" : address == 0x00486AB8U ? "second" : "other";
  size->width = label == "first" ? 25 : label == "second" ? 19 : count;
  size->height = 13;
  event("extent=" + label + ':' + hex32(static_cast<std::uint32_t>(count)) +
        ':' + hex32(static_cast<std::uint32_t>(size->width)) + ':' +
        hex32(static_cast<std::uint32_t>(size->height)) + ':' +
        pointer_name(device_context));
  return 1;
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text));
  const std::uint32_t result = address == 0x00486BF0U ? 2U :
      address == 0x00486AB8U ? 3U : 0U;
  event("length=" + hex32(address) + ':' + hex32(result));
  return result;
}

inline void* __fastcall extract_text(void* record, void*) noexcept {
  event("extract=" + pointer_name(record));
  return context().storage.data() + 0x1900U;
}

inline void __cdecl draw_text(
    void* device_context, const char* text, std::int32_t count,
    caocao::native::NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(text));
  const std::string label = address == 0x0048BEA8U + context().vector->class_index * 4U
      ? "class" : address == static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(context().storage.data() + 0x1900U))
      ? "record" : "other";
  event("text=" + label + ':' + hex32(static_cast<std::uint32_t>(count)) +
        ':' + rect_text(*rectangle) + ':' + hex32(flags) + ':' +
        hex32(text_color) + ':' + hex32(shadow_color) + ':' +
        pointer_name(parameters) + ':' + pointer_name(device_context));
}

inline std::uint8_t __fastcall record_class(const void* record, void*) noexcept {
  event("class=" + pointer_name(record));
  return static_cast<std::uint8_t>(context().vector->class_index);
}

inline std::uint8_t __fastcall record_condition(const void* record, void*) noexcept {
  event("condition=" + pointer_name(record));
  return static_cast<std::uint8_t>(context().vector->condition);
}

inline std::uint32_t __cdecl threshold(
    std::uint32_t class_index, std::uint32_t value) noexcept {
  event("threshold=" + hex32(class_index) + ':' + hex32(value));
  return context().vector->qualified;
}

inline const char* __cdecl class_text(std::uint32_t index) noexcept {
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(0x0048BEA8U + index * 4U));
}

inline void* __stdcall create_pen(
    std::int32_t style, std::int32_t width,
    std::uint32_t color) noexcept {
  event("pen=" + hex32(static_cast<std::uint32_t>(style)) + ':' +
        hex32(static_cast<std::uint32_t>(width)) + ':' + hex32(color));
  return context().storage.data() + (color == 0x00FFFFFFU ? 0x1A00U : 0x1A40U);
}

inline void* __stdcall select_object(
    void* device_context, void* object) noexcept {
  event("select=" + pointer_name(device_context) + ':' +
      pointer_name(object));
  static std::array<std::uint8_t, 0x40> original{};
  return original.data();
}

inline std::int32_t __stdcall move_to(
    void* device_context, std::int32_t x, std::int32_t y,
    caocao::native::ActionDialogPaintPoint* previous) noexcept {
  event("move=" + pointer_name(device_context) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)) + ':' +
      pointer_name(previous));
  return 1;
}

inline std::int32_t __stdcall line_to(
    void* device_context, std::int32_t x, std::int32_t y) noexcept {
  event("line=" + pointer_name(device_context) + ':' +
      hex32(static_cast<std::uint32_t>(x)) + ':' +
      hex32(static_cast<std::uint32_t>(y)));
  return 1;
}

inline caocao::native::ActionDialogPaintDependencies dependencies() {
  return {&initialize_resource, &global_mode, &register_exit, &get_item,
          &send_message, &get_cursor, &point_in_rectangle, &is_enabled,
          &select_palette, &create_region, &select_clip, &draw_tiled,
          &create_brush, &fill_rectangle, &delete_object, &get_extent,
          &string_length, &extract_text, &draw_text, &record_class,
          &record_condition, &threshold, &class_text, &create_pen,
          &select_object, &move_to, &line_to};
}

inline Output run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.receiver = state.storage.data();
  state.dialog = state.storage.data() + 0x600U;
  state.normal_resource = caocao::native::action_dialog_paint_normal_resource();
  state.selected_resource = caocao::native::action_dialog_paint_selected_resource();
  state.list = state.storage.data() + 0x300U;
  state.device_context = state.storage.data() + 0x400U;
  state.record = state.storage.data() + 0x500U;
  state.events.clear();
  std::memset(state.storage.data(), 0xa5, state.storage.size());
  *reinterpret_cast<void**>(state.storage.data() + 0x04U) = state.dialog;
  caocao::native::ActionDialogDrawItem item{};
  item.item_id = 0x12345678U;
  item.item_state = 1U;
  item.item_window = vector.item_window_match
      ? state.list : state.storage.data() + 0x700U;
  item.device_context = state.device_context;
  item.rectangle = {vector.left, vector.top, vector.right, vector.bottom};
  using namespace caocao::native;
  action_dialog_paint_dependencies() = dependencies();
  reset_action_dialog_paint_dependencies();
  action_dialog_paint_dependencies() = dependencies();
  set_action_dialog_paint_initialization_flags(
      static_cast<std::uint8_t>(vector.flags));
  const auto result = paint_action_dialog_item_default_paint(
      state.receiver, nullptr, &item);
  const auto output = Output{state.events, result};
  reset_action_dialog_paint_dependencies();
  return output;
}

}  // namespace action_dialog_paint_test_support
