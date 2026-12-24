#pragma once

#include <caocao/native/map_hover_popup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace map_hover_popup_test_support {

constexpr std::size_t kObjectBytes = 0x180U;
constexpr std::size_t kTextBytes = 0x100U;
constexpr std::size_t kPopupTextOffset = 0x0cU;

struct Vector {
  std::string name;
  std::uint32_t record_index;
  std::uint32_t record_04;
  std::uint32_t record_06;
  std::uint32_t record_08;
  std::uint32_t transformed_x;
  std::uint32_t transformed_y;
  std::array<std::uint8_t, kTextBytes> text;
  std::size_t text_size;
  std::array<std::uint8_t, kTextBytes> initial_text;
  std::size_t initial_text_size;
  std::uint32_t anchor_x;
  std::uint32_t anchor_y;
  std::uint32_t marker;
  std::uint32_t client_left;
  std::uint32_t client_top;
  std::uint32_t client_right;
  std::uint32_t client_bottom;
  std::uint32_t action_phase;
  std::uint32_t interaction;
  std::uint32_t body_width;
  std::uint32_t map_width;
  std::uint32_t popup_height;
  std::uint32_t game_window;
  std::uint32_t popup_window;
};

struct Context {
  const Vector* vector;
  std::array<std::uint8_t, kObjectBytes> object;
  std::array<std::uint8_t, 0x40> record;
  std::array<std::uint8_t, 0x40> map;
  std::array<std::uint8_t, 1> empty;
  const std::uint8_t* input;
  const std::uint8_t* empty_pointer;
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

inline std::string hex_text(const std::uint8_t* text) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0');
  for (std::size_t index = 0; text[index] != 0; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(text[index]);
  }
  return stream.str();
}

inline std::uint32_t crc32(const std::uint8_t* source, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= source[index];
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

template <typename T>
T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::array<std::uint8_t, kTextBytes> parse_text(
    const std::string& value, std::size_t& size) {
  std::array<std::uint8_t, kTextBytes> output{};
  size = 0;
  if (value == "-") return output;
  if (value.size() % 2 != 0 || value.size() / 2 >= output.size()) {
    throw std::runtime_error("invalid map hover text: " + value);
  }
  size = value.size() / 2;
  for (std::size_t index = 0; index < size; ++index) {
    output[index] = static_cast<std::uint8_t>(
        std::stoul(value.substr(index * 2, 2), nullptr, 16));
  }
  return output;
}

inline void* __cdecl look_up_record(std::uint16_t index) noexcept {
  auto& current = context();
  current.trace += "record=" + hex32(index) + ':' +
      hex32(current.vector->record_04) + ':' +
      hex32(current.vector->record_06) + ':' +
      hex32(current.vector->record_08) + ';';
  return current.record.data();
}

inline std::uint32_t __fastcall read_record_04(void*, void*) noexcept {
  return context().vector->record_04;
}

inline std::uint32_t __fastcall read_record_06(void*, void*) noexcept {
  return context().vector->record_06;
}

inline std::uint32_t __fastcall read_record_08(void*, void*) noexcept {
  return context().vector->record_08;
}

inline void __cdecl transform(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t layer) noexcept {
  auto& current = context();
  current.trace += "transform=" + hex32(*x) + ':' + hex32(*y) + ':' +
      hex32(layer & 0xffffU) + ';';
  *x = static_cast<std::uint16_t>(current.vector->transformed_x);
  *y = static_cast<std::uint16_t>(current.vector->transformed_y);
}

inline std::int32_t __stdcall client_rectangle(
    void* window, caocao::native::MapHoverPopupRectangle* rectangle) noexcept {
  auto& current = context();
  const auto& vector = *current.vector;
  current.trace += "client=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(vector.client_left) + ':' + hex32(vector.client_top) + ':' +
      hex32(vector.client_right) + ':' + hex32(vector.client_bottom) + ';';
  rectangle->left = static_cast<std::int32_t>(vector.client_left);
  rectangle->top = static_cast<std::int32_t>(vector.client_top);
  rectangle->right = static_cast<std::int32_t>(vector.client_right);
  rectangle->bottom = static_cast<std::int32_t>(vector.client_bottom);
  return 1;
}

inline std::int32_t __stdcall text_length(const void*) noexcept {
  auto& current = context();
  current.trace += "strlen=" + hex32(static_cast<std::uint32_t>(
      current.vector->text_size)) + ';';
  return static_cast<std::int32_t>(current.vector->text_size);
}

inline std::uint16_t __fastcall action_phase(void* object, void*) noexcept {
  auto& current = context();
  current.trace += "action=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' +
      hex32(current.vector->action_phase) + ';';
  return static_cast<std::uint16_t>(current.vector->action_phase);
}

inline void __fastcall hide_popup(void* object, void*) noexcept {
  auto& current = context();
  current.trace += "hide;show=" + hex32(current.vector->popup_window) + ":00000000;";
  if (load_value<std::uint32_t>(object, 0x08) == 0U) {
    store_value<std::uint32_t>(object, 0x08, 1U);
  }
}

inline void __fastcall draw_frame(void*, void*) noexcept {
  context().trace += "frame;";
}

inline std::int32_t __fastcall draw_body(
    void*, void*, const std::uint8_t* text,
    std::int32_t length) noexcept {
  auto& current = context();
  current.trace += "body=" + hex_text(text) + ':' +
      hex32(static_cast<std::uint32_t>(length)) + ';';
  return static_cast<std::int32_t>(current.vector->body_width);
}

inline std::uint32_t __fastcall interaction(void* object, void*) noexcept {
  auto& current = context();
  current.trace += "interaction=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' +
      hex32(current.vector->interaction) + ';';
  return current.vector->interaction;
}

inline std::int32_t __cdecl compare_text(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  auto& current = context();
  while (*left != 0 && *left == *right) {
    ++left;
    ++right;
  }
  const auto result = static_cast<std::int32_t>(*left) -
      static_cast<std::int32_t>(*right);
  current.trace += "compare=" + std::string(result == 0 ? "eq" : "ne") + ';';
  return result;
}

inline std::uint32_t __fastcall map_width(void* object, void*) noexcept {
  auto& current = context();
  current.trace += "map=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ':' +
      hex32(current.vector->map_width) + ';';
  return current.vector->map_width;
}

inline std::uint8_t* __cdecl copy_text(
    std::uint8_t* destination, const std::uint8_t* source) noexcept {
  auto& current = context();
  current.trace += "copy=" + hex_text(source) + ';';
  auto* const result = destination;
  while ((*destination++ = *source++) != 0) {
  }
  return result;
}

inline std::int32_t __stdcall move_window(
    void* window, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t repaint) noexcept {
  auto& current = context();
  current.trace += "move=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(x) + ':' + hex32(y) + ':' + hex32(width) + ':' +
      hex32(height) + ':' + hex32(repaint) + ';';
  return 1;
}

inline std::int32_t __stdcall show_window(
    void* window, std::int32_t command) noexcept {
  auto& current = context();
  current.trace += "show=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(command) + ';';
  return 1;
}

inline std::int32_t __stdcall update_window(void* window) noexcept {
  context().trace += "update=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ';';
  return 1;
}

inline void* __cdecl game_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->game_window));
}

inline void* __cdecl popup_window() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      context().vector->popup_window));
}

inline std::int32_t __cdecl popup_height() noexcept {
  return static_cast<std::int32_t>(context().vector->popup_height);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open map hover vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 23U) {
      throw std::runtime_error("malformed map hover vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.record_index = number(1);
    vector.record_04 = number(2);
    vector.record_06 = number(3);
    vector.record_08 = number(4);
    vector.transformed_x = number(5);
    vector.transformed_y = number(6);
    vector.text = parse_text(fields[7], vector.text_size);
    vector.initial_text = parse_text(fields[8], vector.initial_text_size);
    vector.anchor_x = number(9);
    vector.anchor_y = number(10);
    vector.marker = number(11);
    vector.client_left = number(12);
    vector.client_top = number(13);
    vector.client_right = number(14);
    vector.client_bottom = number(15);
    vector.action_phase = number(16);
    vector.interaction = number(17);
    vector.body_width = number(18);
    vector.map_width = number(19);
    vector.popup_height = number(20);
    vector.game_window = number(21);
    vector.popup_window = number(22);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.empty[0] = 0;
  current.input = vector.text.data();
  current.empty_pointer = current.empty.data();
  for (std::size_t index = 0; index < current.object.size(); ++index) {
    current.object[index] = static_cast<std::uint8_t>(index * 17U + 3U);
  }
  for (std::size_t index = 0; index < current.record.size(); ++index) {
    current.record[index] = static_cast<std::uint8_t>(index * 7U + 0x11U);
  }
  for (std::size_t index = 0; index < current.map.size(); ++index) {
    current.map[index] = static_cast<std::uint8_t>(index * 5U + 0x21U);
  }
  store_value(current.record.data(), 0x04, vector.record_04);
  store_value(current.record.data(), 0x06, vector.record_06);
  store_value(current.record.data(), 0x08, vector.record_08);
  store_value(current.map.data(), 0x14, vector.map_width);
  store_value(current.object.data(), 0x00, vector.anchor_x);
  store_value(current.object.data(), 0x04, vector.anchor_y);
  store_value(current.object.data(), 0x08, vector.marker);
  std::memcpy(current.object.data() + kPopupTextOffset,
              vector.initial_text.data(), vector.initial_text.size());

  caocao::native::map_hover_popup_dependencies() = {
      &look_up_record,
      &read_record_04,
      &read_record_06,
      &read_record_08,
      &transform,
      &client_rectangle,
      &text_length,
      &action_phase,
      &hide_popup,
      &draw_frame,
      &draw_body,
      &interaction,
      &compare_text,
      &map_width,
      &copy_text,
      &move_window,
      &show_window,
      &update_window,
      &game_window,
      &popup_window,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b0770U)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00497fb0U)),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b4250U)),
      &popup_height,
  };

  caocao::native::update_map_hover_popup(
      current.object.data(), nullptr, current.input,
      static_cast<std::uint16_t>(vector.record_index));
  caocao::native::reset_map_hover_popup_dependencies();

  std::ostringstream head;
  head << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < 0x10; ++index) {
    head << std::setw(2) << static_cast<unsigned>(current.object[index]);
  }
  const auto* popup_text = current.object.data() + kPopupTextOffset;
  return "name=" + vector.name + " trace=" + current.trace +
      " object=" + hex32(crc32(current.object.data(), current.object.size())) +
      " head=" + head.str() + " text=" + hex_text(popup_text);
}

}  // namespace map_hover_popup_test_support
