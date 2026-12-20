#pragma once

#include <caocao/native/window_item_layout.hpp>
#include <caocao/native/window_scroll_layout.hpp>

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

namespace window_scroll_layout_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window = 0;
  std::uint32_t cell_window = 0;
  std::int32_t item_width = 0;
  std::int32_t item_height = 0;
  std::int32_t input_width = 0;
  std::int32_t input_height = 0;
  std::int32_t columns = 0;
  std::int32_t pages = 0;
  std::int32_t scroll_position = 0;
  std::int32_t scroll_minimum = 0;
  std::int32_t scroll_maximum = 0;
  std::int32_t target_position = 0;
  std::int32_t action = 0;
  std::int32_t action_position = 0;
  NativeLayoutRectangle client_rectangle{};
  std::int32_t is_window_result = 0;
  std::int32_t lock_result = 0;
  std::int32_t set_scroll_info_result = 0;
  std::int32_t set_scroll_position_result = 0;
  std::int32_t scroll_window_result = 0;
  std::int32_t invalidate_result = 0;
};

inline std::uint32_t parse_word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::int32_t parse_signed(const std::string& text) {
  return std::bit_cast<std::int32_t>(parse_word(text));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open scroll layout vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("scroll layout vector file is empty");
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
    if (fields.size() != 26U) {
      throw std::runtime_error("scroll layout vector has " +
                               std::to_string(fields.size()) +
                               " columns, expected 26");
    }
    Vector vector;
    vector.name = fields[0];
    vector.operation = parse_word(fields[1]);
    vector.window = parse_word(fields[2]);
    vector.cell_window = parse_word(fields[3]);
    vector.item_width = parse_signed(fields[4]);
    vector.item_height = parse_signed(fields[5]);
    vector.input_width = parse_signed(fields[6]);
    vector.input_height = parse_signed(fields[7]);
    vector.columns = parse_signed(fields[8]);
    vector.pages = parse_signed(fields[9]);
    vector.scroll_position = parse_signed(fields[10]);
    vector.scroll_minimum = parse_signed(fields[11]);
    vector.scroll_maximum = parse_signed(fields[12]);
    vector.target_position = parse_signed(fields[13]);
    vector.action = parse_signed(fields[14]);
    vector.action_position = parse_signed(fields[15]);
    vector.client_rectangle = {
        parse_signed(fields[16]), parse_signed(fields[17]),
        parse_signed(fields[18]), parse_signed(fields[19])};
    vector.is_window_result = parse_signed(fields[20]);
    vector.lock_result = parse_signed(fields[21]);
    vector.set_scroll_info_result = parse_signed(fields[22]);
    vector.set_scroll_position_result = parse_signed(fields[23]);
    vector.scroll_window_result = parse_signed(fields[24]);
    vector.invalidate_result = parse_signed(fields[25]);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("scroll layout vectors empty");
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
  *rectangle = {0, 0, active->item_width, active->item_height};
  events += "get_window_rect=" + hex32(pointer_word(window)) + ':' +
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
            hex_signed(height) + ':' + hex32(flags) + ":1;";
  return 1;
}

inline std::int32_t __stdcall get_scroll_position(
    void* window, std::int32_t bar) noexcept {
  events += "get_scroll_pos=" + hex32(pointer_word(window)) + ':' +
            hex_signed(bar) + ':' + hex_signed(active->scroll_position) + ';';
  return active->scroll_position;
}

inline std::int32_t __stdcall set_scroll_position(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept {
  events += "set_scroll_pos=" + hex32(pointer_word(window)) + ':' +
            hex_signed(bar) + ':' + hex_signed(position) + ':' +
            hex_signed(redraw) + ':' +
            hex_signed(active->set_scroll_position_result) + ';';
  return active->set_scroll_position_result;
}

inline std::int32_t __stdcall get_scroll_range(
    void* window, std::int32_t bar, std::int32_t* minimum,
    std::int32_t* maximum) noexcept {
  *minimum = active->scroll_minimum;
  *maximum = active->scroll_maximum;
  events += "get_scroll_range=" + hex32(pointer_word(window)) + ':' +
            hex_signed(bar) + ':' + hex_signed(*minimum) + ':' +
            hex_signed(*maximum) + ';';
  return 1;
}

inline std::int32_t __stdcall set_scroll_info(
    void* window, std::int32_t bar, NativeScrollInfo* information,
    std::int32_t redraw) noexcept {
  events += "set_scroll_info=" + hex32(pointer_word(window)) + ':' +
            hex_signed(bar) + ':' + hex32(information->size) + ':' +
            hex32(information->mask) + ':' + hex_signed(information->minimum) +
            ':' + hex_signed(information->maximum) + ':' +
            hex32(information->page) + ':' + hex_signed(information->position) +
            ':' + hex_signed(redraw) + ':' + hex_signed(active->set_scroll_info_result) +
            ';';
  return active->set_scroll_info_result;
}

inline std::int32_t __stdcall lock_window_update(void* window) noexcept {
  events += "lock_update=" + hex32(pointer_word(window)) + ':' +
            hex_signed(active->lock_result) + ';';
  return active->lock_result;
}

inline std::int32_t __stdcall get_client_rectangle(
    void* window, NativeLayoutRectangle* rectangle) noexcept {
  *rectangle = active->client_rectangle;
  events += "get_client_rect=" + hex32(pointer_word(window)) + ':' +
            rectangle_text(*rectangle) + ';';
  return 1;
}

inline std::int32_t __stdcall scroll_window_ex(
    void* window, std::int32_t x, std::int32_t y,
    const NativeLayoutRectangle* scroll_rectangle,
    const NativeLayoutRectangle* clip_rectangle, void* update_region,
    NativeLayoutRectangle* update_rectangle,
    std::uint32_t flags) noexcept {
  events += "scroll_window_ex=" + hex32(pointer_word(window)) + ':' +
            hex_signed(x) + ':' + hex_signed(y) + ':' +
            rectangle_text(*scroll_rectangle) + ':' +
            rectangle_text(*clip_rectangle) + ':' +
            hex32(pointer_word(update_region)) + ':' +
            hex32(pointer_word(update_rectangle)) + ':' + hex32(flags) + ':' +
            hex_signed(active->scroll_window_result) + ';';
  return active->scroll_window_result;
}

inline std::int32_t __stdcall invalidate_rectangle(
    void* window, const NativeLayoutRectangle* rectangle,
    std::int32_t erase) noexcept {
  events += "invalidate=" + hex32(pointer_word(window)) + ':' +
            rectangle_text(*rectangle) + ':' + hex_signed(erase) + ':' +
            hex_signed(active->invalidate_result) + ';';
  return active->invalidate_result;
}

}  // namespace detail

inline std::string run(const Vector& vector) {
  detail::active = &vector;
  detail::events.clear();

  auto& item_hooks = window_item_layout_dependencies();
  item_hooks.is_window = &detail::is_window;
  item_hooks.get_window_rectangle = &detail::get_window_rectangle;
  item_hooks.set_window_position = &detail::set_window_position;

  auto& hooks = window_scroll_layout_dependencies();
  hooks.measure_item = &measure_item_470431;
  hooks.move_item = &move_item_4703f5;
  hooks.get_scroll_position = &detail::get_scroll_position;
  hooks.set_scroll_position = &detail::set_scroll_position;
  hooks.get_scroll_range = &detail::get_scroll_range;
  hooks.set_scroll_info = &detail::set_scroll_info;
  hooks.lock_window_update = &detail::lock_window_update;
  hooks.get_client_rectangle = &detail::get_client_rectangle;
  hooks.scroll_window_ex = &detail::scroll_window_ex;
  hooks.invalidate_rectangle = &detail::invalidate_rectangle;

  std::array<std::uint8_t, 0x1000> receiver{};
  receiver.fill(0xa5);
  const auto window = vector.window;
  const auto cell_window = vector.cell_window;
  const auto columns = vector.columns;
  const auto pages = vector.pages;
  std::memcpy(receiver.data() + 0x04, &window, sizeof(window));
  std::memcpy(receiver.data() + 0x0c, &columns, sizeof(columns));
  std::memcpy(receiver.data() + 0x10, &pages, sizeof(pages));
  for (std::int32_t index = 0; index < 0x32; ++index) {
    std::memcpy(receiver.data() + 0x20 + index * 0x34, &cell_window,
                sizeof(cell_window));
  }

  if (vector.operation == 0x470b00U) {
    layout_scroll_items_470b00(
        receiver.data(), nullptr, vector.input_width, vector.input_height);
  } else if (vector.operation == 0x470c62U) {
    scroll_items_to_470c62(
        receiver.data(), nullptr, vector.target_position);
  } else if (vector.operation == 0x470df3U) {
    dispatch_scroll_action_470df3(
        receiver.data(), nullptr, vector.action,
        static_cast<std::int16_t>(vector.action_position));
  } else {
    throw std::runtime_error("unknown scroll layout operation");
  }

  std::int32_t stored_columns = 0;
  std::int32_t stored_pages = 0;
  std::memcpy(&stored_columns, receiver.data() + 0x0c,
              sizeof(stored_columns));
  std::memcpy(&stored_pages, receiver.data() + 0x10, sizeof(stored_pages));
  std::string items;
  for (std::int32_t index = 0; index < 0x32; ++index) {
    std::int32_t x = 0;
    std::int32_t y = 0;
    const auto base = 0x1cU + index * 0x34U;
    std::memcpy(&x, receiver.data() + base + 0x18U, sizeof(x));
    std::memcpy(&y, receiver.data() + base + 0x1cU, sizeof(y));
    items += hex_signed(x) + ':' + hex_signed(y);
    if (index != 0x31) items += ',';
  }

  reset_window_scroll_layout_dependencies();
  reset_window_item_layout_dependencies();
  return "name=" + vector.name + " state=" + hex_signed(stored_columns) +
         ':' + hex_signed(stored_pages) + " items=" + items +
         " events=" + detail::events;
}

}  // namespace window_scroll_layout_test_support
