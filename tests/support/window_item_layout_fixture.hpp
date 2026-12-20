#pragma once

#include <caocao/native/window_item_layout.hpp>
#include <caocao/native/item_label.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_item_layout_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window = 0;
  std::uint32_t cell_window = 0;
  std::int32_t auxiliary = 0;
  std::int32_t x = 0;
  std::int32_t y = 0;
  NativeLayoutRectangle window_rectangle{};
  NativeLayoutRectangle client_rectangle{};
  std::int32_t cell_width = 0;
  std::int32_t cell_height = 0;
  std::int32_t mode = 0;
  NativeLayoutRectangle target{};
  std::uint32_t resource_result = 0;
  std::int32_t is_window_result = 0;
  std::int32_t set_position_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open item layout vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("item layout vector file is empty");
  }
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab == std::string::npos
                                              ? std::string::npos
                                              : tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 25U) {
      throw std::runtime_error("item layout vector has " +
                               std::to_string(fields.size()) +
                               " columns, expected 25");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.window = parse_word(fields[2]);
    vector.cell_window = parse_word(fields[3]);
    vector.auxiliary = parse_signed(fields[4]);
    vector.x = parse_signed(fields[5]);
    vector.y = parse_signed(fields[6]);
    vector.window_rectangle = {
        parse_signed(fields[7]), parse_signed(fields[8]),
        parse_signed(fields[9]), parse_signed(fields[10])};
    vector.client_rectangle = {
        parse_signed(fields[11]), parse_signed(fields[12]),
        parse_signed(fields[13]), parse_signed(fields[14])};
    vector.cell_width = parse_signed(fields[15]);
    vector.cell_height = parse_signed(fields[16]);
    vector.mode = parse_signed(fields[17]);
    vector.target = {
        parse_signed(fields[18]), parse_signed(fields[19]),
        parse_signed(fields[20]), parse_signed(fields[21])};
    vector.resource_result = parse_word(fields[22]);
    vector.is_window_result = parse_signed(fields[23]);
    vector.set_position_result = parse_signed(fields[24]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("item layout vectors empty");
  return vectors;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::string hex_signed(std::int32_t value) {
  return hex32(std::bit_cast<std::uint32_t>(value));
}

inline std::string rectangle_text(const NativeLayoutRectangle& rectangle) {
  return hex_signed(rectangle.left) + ':' + hex_signed(rectangle.top) + ':' +
         hex_signed(rectangle.right) + ':' + hex_signed(rectangle.bottom);
}

inline std::string bytes_text(const std::uint8_t* bytes, std::size_t count) {
  std::string result;
  for (std::size_t index = 0; index < count; ++index) {
    result += hex32(bytes[index]);
  }
  return result;
}

namespace detail {

inline const Vector* active = nullptr;
inline std::string events;

inline std::uint32_t pointer_word(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::int32_t __stdcall is_window(void* window) noexcept {
  events += "is_window=" + hex32(pointer_word(window)) + ':' +
            hex_signed(active->is_window_result) + ';';
  return active->is_window_result;
}

inline std::int32_t __stdcall get_window_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  if (active->operation == 0x47072dU &&
      pointer_word(window) == static_cast<std::uint32_t>(active->auxiliary)) {
    *rectangle = active->target;
  } else if (pointer_word(window) == active->cell_window) {
    *rectangle = {0, 0, active->cell_width, active->cell_height};
  } else {
    *rectangle = active->window_rectangle;
  }
  events += "get_window_rect=" + hex32(pointer_word(window)) + ':' +
            rectangle_text(*rectangle) + ';';
  return 1;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  *rectangle = active->client_rectangle;
  events += "get_client_rect=" + hex32(pointer_word(window)) + ':' +
            rectangle_text(*rectangle) + ';';
  return 1;
}

inline std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept {
  events += "set_window_pos=" + hex32(pointer_word(window)) + ':' +
            hex32(pointer_word(insert_after)) + ':' + hex_signed(x) + ':' +
            hex_signed(y) + ':' + hex_signed(width) + ':' +
            hex_signed(height) + ':' + hex32(flags) + ':' +
            hex_signed(active->set_position_result) + ';';
  return active->set_position_result;
}

inline std::uint32_t rebuild_visible_result(std::uint32_t identifier) noexcept {
  const auto item_index = static_cast<std::int32_t>(identifier) - 3;
  switch (static_cast<std::uint32_t>(active->x) & 0x0fU) {
    case 0U: return 0;
    case 1U: return 1;
    case 2U: return static_cast<std::uint32_t>(item_index) & 1U;
    case 3U: return item_index == 0 ? 1U : 0U;
    case 4U: return item_index == 0x67 ? 1U : 0U;
    case 5U: return item_index % 10 == 0 ? 1U : 0U;
    case 6U: return item_index % 3 == 0 ? 1U : 0U;
    case 7U: return item_index < 3 || item_index >= 0x65 ? 1U : 0U;
    case 8U: return item_index == 0x43 ? 1U : 0U;
    default: return 0;
  }
}

inline std::uint32_t __cdecl query_resource(
    std::uint32_t identifier) noexcept {
  events += "resource=" + hex32(identifier) + ';';
  return active->operation == 0x47072dU
             ? rebuild_visible_result(identifier)
             : active->resource_result;
}

inline bool record_selected(std::uint32_t index) noexcept {
  switch (static_cast<std::uint32_t>(active->mode) & 0x0fU) {
    case 0U: return false;
    case 1U: return index == 0;
    case 2U: return true;
    case 3U: return (index & 1U) != 0U;
    case 4U: return index == 0x67U;
    case 5U: return index != 0x43U;
    case 6U: return index % 3U == 0U;
    case 7U: return index == 0x42U || index == 0x43U;
    case 8U: return index < 2U || index >= 0x66U;
    case 9U: return index == 0U || index == 0x43U || index == 0x67U;
    default: return false;
  }
}

inline std::uint32_t __fastcall record_visible(void* record, void*) noexcept {
  const auto address = pointer_word(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004a1140U) / 0x19U);
  const auto result = record_selected(index) ? 1U : 0U;
  events += "record_visible=" + hex32(address) + ':' + hex32(result) + ';';
  return result;
}

inline std::intptr_t __fastcall open_item(
    void* slot, void*, std::uint32_t ordinal, std::uint32_t item_index,
    void* parent) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(slot) + 0x04U,
              &active->cell_window, sizeof(active->cell_window));
  std::memcpy(static_cast<std::uint8_t*>(slot) + 0x0cU,
              &ordinal, sizeof(ordinal));
  std::memcpy(static_cast<std::uint8_t*>(slot) + 0x10U,
              &item_index, sizeof(item_index));
  events += "open_row=" + hex32(ordinal) + ':' + hex32(item_index) + ':' +
            hex32(pointer_word(parent)) + ';';
  return static_cast<std::intptr_t>(active->cell_window);
}

inline std::int32_t __stdcall set_scroll_position(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept {
  events += "set_scroll_pos=" + hex32(pointer_word(window)) + ':' +
            hex_signed(bar) + ':' + hex_signed(position) + ':' +
            hex_signed(redraw) + ':' + hex_signed(active->set_position_result) +
            ';';
  return active->set_position_result;
}

inline std::int32_t __cdecl get_client_in_parent(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  *rectangle = active->client_rectangle;
  events += "get_client_in_parent=" + hex32(pointer_word(window)) + ':' +
            rectangle_text(*rectangle) + ':' +
            hex_signed(active->set_position_result) + ';';
  return active->set_position_result;
}

inline void* __stdcall get_parent(void* window) noexcept {
  const auto parent = static_cast<std::uint32_t>(active->auxiliary);
  events += "get_parent=" + hex32(pointer_word(window)) + ':' +
            hex32(parent) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(parent));
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept {
  events += "move_window=" + hex32(pointer_word(window)) + ':' + hex_signed(x) +
            ':' + hex_signed(y) + ':' + hex_signed(width) + ':' +
            hex_signed(height) + ':' + hex_signed(repaint) + ':' +
            hex_signed(active->set_position_result) + ';';
  return active->set_position_result;
}

inline NativeLayoutSize* __fastcall measure_item(
    void* receiver, void*, NativeLayoutSize* size) noexcept {
  events += "measure;";
  return measure_item_470431(receiver, nullptr, size);
}

inline void* __stdcall get_dialog_item(
    void* parent, std::int32_t identifier) noexcept {
  events += "dlg_item=" + hex_signed(identifier) + ':' +
            hex32(pointer_word(parent)) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active->cell_window));
}

inline void __fastcall install_window_tracker(
    void*, void*, void* window) noexcept {
  events += "install_tracker=" + hex32(pointer_word(window)) + ';';
}

inline std::uint32_t __fastcall read_record_byte(void* record, void*) noexcept {
  const auto value = static_cast<std::uint32_t>(active->is_window_result);
  events += "record_byte=" + hex32(pointer_word(record)) + ':' +
            hex32(value & 0xffU) + ';';
  return value;
}

inline std::uint32_t __fastcall read_global_u32(void* object, void*) noexcept {
  const auto value = std::bit_cast<std::uint32_t>(active->set_position_result);
  events += "global_u32=" + hex32(pointer_word(object)) + ':' +
            hex32(value) + ';';
  return value;
}

inline void __fastcall move_window_image(
    void*, void*, std::uint32_t image_list, std::uint32_t image) noexcept {
  events += "move_image=" + hex32(image_list) + ':' + hex32(image) + ';';
}

inline void __fastcall populate_panel(
    void* record, void*, void* parent, std::uint32_t index,
    std::uint32_t offset_28, std::uint32_t offset_29) noexcept {
  events += "populate=" + hex32(pointer_word(record)) + ':' +
            hex32(pointer_word(parent)) + ':' + hex32(index) + ':' +
            hex32(offset_28) + ':' + hex32(offset_29) + ';';
}

inline void __fastcall draw_item_state(
    void*, void*, void* device_context, void* window) noexcept {
  events += "draw_state=" + hex32(pointer_word(device_context)) + ':' +
            hex32(pointer_word(window)) + ';';
}

inline void* __fastcall initialize_render_block(
    void* block, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t count) noexcept {
  events += "init_block=" + hex32(first) + ':' + hex32(second) + ':' +
            hex32(third) + ':' + hex32(count) + ';';
  auto* const bytes = static_cast<std::uint8_t*>(block);
  for (std::size_t index = 0; index < 0x20U; ++index) {
    bytes[index] = static_cast<std::uint8_t>(0x40U + index);
  }
  return block;
}

inline void __fastcall render_styled_text(
    void* block, void*, void* device_context, NativeLayoutRectangle* rectangle,
    void* text, std::uint32_t mode) noexcept {
  events += "render_styled=" +
            bytes_text(static_cast<const std::uint8_t*>(block), 0x20U) + ':' +
            hex32(pointer_word(device_context)) + ':' +
            rectangle_text(*rectangle) + ':' + hex32(pointer_word(text)) + ':' +
            hex32(mode) + ';';
}

inline void __fastcall set_activation(
    void* receiver, std::int32_t value) noexcept {
  events += "activate=" + hex_signed(value) + ';';
  set_item_activation_47024b(receiver, value);
}

inline std::uint32_t __fastcall read_state(void*, void*) noexcept {
  const auto value = static_cast<std::uint32_t>(active->auxiliary);
  events += "read_state=" + hex32(value) + ';';
  return value;
}

inline void __cdecl notify_40bef7(
    void* window, std::uint32_t field, std::uint8_t first,
    std::uint8_t second) noexcept {
  events += "notify=" + hex32(pointer_word(window)) + ':' + hex32(field) +
            ':' + hex32(first) + ':' + hex32(second) + ';';
}

inline std::uint32_t __fastcall dispatch_base(
    void*, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept {
  events += "base_dispatch=1:" + hex32(message) + ':' + hex32(wparam) + ':' +
            hex32(lparam) + ';';
  return std::bit_cast<std::uint32_t>(active->is_window_result);
}

inline void* __stdcall get_capture() noexcept {
  const auto value = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(active->cell_window));
  events += "get_capture=" + hex32(active->cell_window) + ';';
  return value;
}

inline void* __stdcall set_capture(void* window) noexcept {
  events += "set_capture=" + hex32(pointer_word(window)) + ';';
  return window;
}

inline std::int32_t __stdcall release_capture() noexcept {
  events += "release_capture;";
  return 1;
}

inline std::int32_t __stdcall client_to_screen(
    void* window, NativeLayoutPoint* point) noexcept {
  events += "client_to_screen=" + hex32(pointer_word(window)) + ':' +
            hex_signed(point->x) + ':' + hex_signed(point->y) + ';';
  point->x += active->client_rectangle.left;
  point->y += active->client_rectangle.top;
  return 1;
}

inline std::int32_t __stdcall point_in_rectangle(
    const NativeLayoutRectangle* rectangle,
    const NativeLayoutPoint* point) noexcept {
  events += "point_in_rect=" + rectangle_text(*rectangle) + ':' +
            hex_signed(point->x) + ':' + hex_signed(point->y) + ';';
  return active->set_position_result;
}

inline std::int32_t __stdcall set_dialog_item_text(
    void* dialog, std::int32_t identifier, const char* text) noexcept {
  events += "dlg_text=" + hex_signed(identifier) + ':' +
            hex32(pointer_word(dialog)) + ':' +
            (text == nullptr ? std::string{} : std::string(text)) + ';';
  return 1;
}

inline std::int32_t __stdcall enable_window(
    void* window, std::int32_t enabled) noexcept {
  events += "enable=" + hex32(pointer_word(window)) + ':' +
            hex_signed(enabled) + ';';
  return 1;
}

inline std::int32_t __cdecl format_text(
    char* output, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept {
  const auto format_word = pointer_word(format);
  events += "format=" + hex32(format_word) + ':' + hex32(first) + ':' +
            hex32(second) + ';';
  return std::snprintf(output, 32, "F%08x:%08x:%08x", format_word,
                       first, second);
}

inline void __cdecl format_item_name(
    char* text, std::int32_t item_index) noexcept {
  events += "item_name=" + hex_signed(item_index) + ';';
  std::snprintf(text, 32, "N:%08x",
                static_cast<std::uint32_t>(item_index));
}

inline char* __cdecl item_label_copy(
    char* output, const char* source) noexcept {
  const auto word = hex32(pointer_word(source));
  events += "copy=" + word + ';';
  std::snprintf(output, 32, "MISSING:%s", word.c_str());
  return output;
}

inline std::uint32_t __fastcall item_label_early(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint32_t>(active->y);
  events += "early=" + hex32(pointer_word(record)) + ':' + hex32(value) + ';';
  return value;
}

inline std::uint8_t __fastcall item_label_byte(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(active->mode);
  events += "byte=" + hex32(pointer_word(record)) + ':' + hex32(value) + ';';
  return value;
}

inline std::uint32_t __cdecl item_label_quantity(
    std::int32_t item_index, char* output) noexcept {
  const auto value = active->auxiliary;
  events += "quantity=" + hex_signed(item_index) + ':' + hex32(value) + ';';
  std::snprintf(output, 8, "Q%06x", value & 0xffffffU);
  return value;
}

inline std::int32_t __fastcall item_label_state(
    const void* record, void*) noexcept {
  const auto value = active->target.left;
  events += "state=" + hex32(pointer_word(record)) + ':' +
            hex_signed(value) + ';';
  return value;
}

inline const char* __stdcall item_label_category(
    std::uint32_t selector) noexcept {
  static char text[16]{};
  events += "category=" + hex32(selector) + ';';
  std::snprintf(text, sizeof(text), "CAT%02x", selector & 0xffU);
  return text;
}

inline std::int32_t __cdecl item_label_format_one(
    char* output, const char* category) noexcept {
  events += std::string("format1=TABLE:") + category + ';';
  std::snprintf(output, 32, "F1:TABLE:%s", category);
  return 1;
}

inline std::int32_t __cdecl item_label_format_two(
    char* output, const char* format, const char* category,
    const char* quantity) noexcept {
  events += "format2=" + hex32(pointer_word(format)) + ':' + category + ':' +
            quantity + ';';
  std::snprintf(output, 32, "F2:%08x:%s:%s", pointer_word(format), category,
                quantity);
  return 1;
}

inline char* __cdecl item_quantity_copy(
    char* output, const char* source) noexcept {
  const auto word = hex32(pointer_word(source));
  events += "copy=" + word + ';';
  std::snprintf(output, 8, "%06x", pointer_word(source) & 0xffffffU);
  return output;
}

inline std::uint8_t __fastcall item_quantity_field_15(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(active->auxiliary);
  events += "field15=" + hex32(pointer_word(record)) + ':' +
            hex32(value) + ';';
  return value;
}

inline std::uint8_t __fastcall item_quantity_field_16(
    const void* record, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(active->auxiliary);
  events += "field16=" + hex32(pointer_word(record)) + ':' +
            hex32(value) + ';';
  return value;
}

inline std::int32_t __cdecl item_quantity_format_number(
    char* output, const char* format, std::uint32_t value) noexcept {
  const auto word = hex32(pointer_word(format));
  events += "number=" + word + ':' + hex32(value) + ';';
  std::snprintf(output, 8, "%06x", value & 0xffffffU);
  return 1;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();
  auto& hooks = window_item_layout_dependencies();
  hooks.is_window = &detail::is_window;
  hooks.get_window_rectangle = &detail::get_window_rectangle;
  hooks.get_client_rectangle = &detail::get_client_rectangle;
  hooks.set_window_position = &detail::set_window_position;
  hooks.query_resource = &detail::query_resource;
  hooks.measure_item = &detail::measure_item;
  hooks.get_dialog_item = &detail::get_dialog_item;
  hooks.install_window_tracker = &detail::install_window_tracker;
  hooks.read_record_byte = &detail::read_record_byte;
  hooks.read_global_u32 = &detail::read_global_u32;
  hooks.move_window_image = &detail::move_window_image;
  hooks.populate_panel = &detail::populate_panel;
  hooks.draw_item_state = &detail::draw_item_state;
  hooks.initialize_render_block = &detail::initialize_render_block;
  hooks.render_styled_text = &detail::render_styled_text;
  hooks.set_activation = &detail::set_activation;
  hooks.read_state = &detail::read_state;
  hooks.notify_40bef7 = &detail::notify_40bef7;
  hooks.dispatch_base = &detail::dispatch_base;
  hooks.get_capture = &detail::get_capture;
  hooks.set_capture = &detail::set_capture;
  hooks.release_capture = &detail::release_capture;
  hooks.client_to_screen = &detail::client_to_screen;
  hooks.point_in_rectangle = &detail::point_in_rectangle;
  hooks.set_dialog_item_text = &detail::set_dialog_item_text;
  hooks.enable_window = &detail::enable_window;
  hooks.format_text = &detail::format_text;
  hooks.format_item_name = &format_item_label_461ef3;
  hooks.record_visible = &detail::record_visible;
  hooks.open_item = &detail::open_item;
  hooks.set_scroll_position = &detail::set_scroll_position;
  hooks.get_client_in_parent = &detail::get_client_in_parent;
  hooks.get_parent = &detail::get_parent;
  hooks.move_window = &detail::move_window;

  auto& label_hooks = item_label_dependencies();
  label_hooks.copy_text = &detail::item_label_copy;
  label_hooks.early_state = &detail::item_label_early;
  label_hooks.record_byte = &detail::item_label_byte;
  label_hooks.format_quantity = &format_item_quantity_4621bb;
  label_hooks.select_state = &detail::item_label_state;
  label_hooks.category_text = &detail::item_label_category;
  label_hooks.format_one = &detail::item_label_format_one;
  label_hooks.format_two = &detail::item_label_format_two;

  auto& quantity_hooks = item_quantity_dependencies();
  quantity_hooks.copy_text = &detail::item_quantity_copy;
  quantity_hooks.early_state = &detail::item_label_early;
  quantity_hooks.field_15 = &detail::item_quantity_field_15;
  quantity_hooks.field_16 = &detail::item_quantity_field_16;
  quantity_hooks.select_state = &detail::item_label_state;
  quantity_hooks.format_number = &detail::item_quantity_format_number;

  std::vector<std::uint8_t> receiver(
      vector.operation == 0x47072dU ? 0x1600U : 0x100U, 0xa5U);
  const auto window = vector.window;
  const auto cell_window = vector.cell_window;
  const auto auxiliary = vector.auxiliary;
  const auto x = vector.x;
  const auto y = vector.y;
  std::memcpy(receiver.data() + 0x04, &window, sizeof(window));
  std::memcpy(receiver.data() + 0x20, &cell_window, sizeof(cell_window));
  std::memcpy(receiver.data() + 0x10, &auxiliary, sizeof(auxiliary));
  std::memcpy(receiver.data() + 0x18, &x, sizeof(x));
  std::memcpy(receiver.data() + 0x1c, &y, sizeof(y));
  std::memcpy(receiver.data() + 0x24, &auxiliary, sizeof(auxiliary));
  if (vector.operation == 0x470493U) {
    std::memcpy(receiver.data() + 0x0c, &x, sizeof(x));
  }
  receiver[0x28] = static_cast<std::uint8_t>(x);
  receiver[0x29] = static_cast<std::uint8_t>(
      vector.operation == 0x47018CU ? auxiliary : y);
  if (vector.operation == 0x47026DU) {
    const auto field_10 = static_cast<std::uint32_t>(vector.target.right);
    const auto field_14 = static_cast<std::uint32_t>(auxiliary);
    std::memcpy(receiver.data() + 0x10, &field_10, sizeof(field_10));
    std::memcpy(receiver.data() + 0x14, &field_14, sizeof(field_14));
  }

  auto target = vector.target;
  std::int32_t result = 0;
  std::string state;
  if (vector.operation == 0x4703f5U) {
    move_item_4703f5(receiver.data(), nullptr, vector.x, vector.y);
    std::int32_t stored_x = 0;
    std::int32_t stored_y = 0;
    std::memcpy(&stored_x, receiver.data() + 0x18, sizeof(stored_x));
    std::memcpy(&stored_y, receiver.data() + 0x1c, sizeof(stored_y));
    state = " state=" + hex_signed(stored_x) + ':' + hex_signed(stored_y);
  } else if (vector.operation == 0x470431U) {
    NativeLayoutSize size{};
    const auto* const returned =
        measure_item_470431(receiver.data(), nullptr, &size);
    result = returned == &size ? 1 : 0;
    state = " size=" + hex_signed(size.width) + ':' +
            hex_signed(size.height);
  } else if (vector.operation == 0x470664U) {
    result = item_visible_470664(receiver.data(), nullptr);
    state = " state=0";
  } else if (vector.operation == 0x47024bU) {
    set_item_activation_47024b(receiver.data(), vector.x);
    std::int32_t activation = 0;
    std::memcpy(&activation, receiver.data() + 0x14, sizeof(activation));
    state = " state=" + hex_signed(activation);
  } else if (vector.operation == 0x4708f1U) {
    result = align_item_rectangle_4708f1(
        receiver.data(), nullptr, vector.mode, &target);
    state = " rect=" + rectangle_text(target);
  } else if (vector.operation == 0x470103U) {
    refresh_item_product_panel_470103(receiver.data(), nullptr);
  } else if (vector.operation == 0x47018CU) {
    paint_item_state_47018c(
        receiver.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(x)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(y)));
  } else if (vector.operation == 0x47026DU) {
    result = static_cast<std::int32_t>(dispatch_item_mouse_message_47026d(
        receiver.data(), nullptr, static_cast<std::uint32_t>(vector.mode),
        static_cast<std::uint32_t>(y), static_cast<std::uint32_t>(x)));
    std::int32_t activation = 0;
    std::memcpy(&activation, receiver.data() + 0x14, sizeof(activation));
    state = " state=" + hex_signed(activation);
  } else if (vector.operation == 0x470493U) {
    refresh_item_details_470493(receiver.data(), nullptr);
  } else if (vector.operation == 0x47072dU) {
    rebuild_item_list_47072d(receiver.data(), nullptr);
    std::int32_t columns = 0;
    std::int32_t rows_major = 0;
    std::int32_t visible = 0;
    std::int32_t rows = 0;
    std::memcpy(&columns, receiver.data() + 0x0c, sizeof(columns));
    std::memcpy(&rows_major, receiver.data() + 0x10, sizeof(rows_major));
    std::memcpy(&visible, receiver.data() + 0x14, sizeof(visible));
    std::memcpy(&rows, receiver.data() + 0x18, sizeof(rows));
    state += " state=";
    state += hex_signed(columns) + ':' + hex_signed(rows_major) + ':' +
             hex_signed(visible) + ':' + hex_signed(rows);
  } else if (vector.operation == 0x461EF3U) {
    std::array<char, 0x20> text{};
    text.fill('#');
    format_item_label_461ef3(text.data(), vector.x);
    state = " text=" + std::string(text.data());
  } else if (vector.operation == 0x4621BBU) {
    std::array<char, 0x20> text{};
    text.fill('#');
    text.back() = '\0';
    char* const output = vector.resource_result == 0U ? nullptr : text.data();
    result = static_cast<std::int32_t>(format_item_quantity_4621bb(
        vector.x, output));
    state = output == nullptr ? " text=<null>"
                              : " text=" + std::string(text.data());
  } else {
    throw std::runtime_error("unknown item layout operation");
  }

  reset_window_item_layout_dependencies();
  reset_item_label_dependencies();
  reset_item_quantity_dependencies();
  return "name=" + vector.name + " result=" + hex_signed(result) + state +
         " events=" + detail::events;
}

}  // namespace window_item_layout_test_support
