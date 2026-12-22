#pragma once

#include <caocao/native/dialog_pause_selection_panel.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_selection_panel_test_support {

struct Vector {
  std::string name;
  std::string function;
  std::uint32_t side{0};
  std::uint32_t state{0};
  std::uint32_t field68{0};
  std::uint32_t field6c{0};
  std::uint32_t field70{0};
  std::uint32_t field74{0};
  std::uint32_t record0{0};
  std::uint32_t record1{0};
  std::uint32_t record4{0};
  std::uint32_t record5{0};
  std::uint32_t record6{0};
  std::uint32_t record7{0};
  std::uint32_t width{0};
  std::string text;
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::string text_token(const char* text) {
  return context().vector->function == "marker"
      ? std::string(text)
      : hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(text)));
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __cdecl render_offset(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t mode, const char* text, std::uint32_t flag) noexcept {
  context().trace += "offset=" + hex32(static_cast<std::uint32_t>(left)) +
      ':' + hex32(static_cast<std::uint32_t>(top)) + ':' +
      hex32(static_cast<std::uint32_t>(right)) + ':' +
      hex32(static_cast<std::uint32_t>(bottom)) + ':' +
      hex32(static_cast<std::uint32_t>(width)) + ':' + hex32(offset) +
      ':' + hex32(mode) + ':' + text_token(text) + ':' +
      hex32(flag) + ';';
}

inline void __cdecl configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail) noexcept {
  context().trace += "surface=" + hex32(state) + ':' + hex32(color) +
      ':' + hex32(tail) + ';';
}

inline void __cdecl draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  context().trace += "draw=" +
      hex32(static_cast<std::uint32_t>(rectangle[0])) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle[1])) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle[2])) + ':' +
      hex32(static_cast<std::uint32_t>(rectangle[3])) + ':' +
      hex32(static_cast<std::uint32_t>(half_width)) + ':' +
      hex32(static_cast<std::uint32_t>(height)) + ':' +
      text_token(text) + ':' +
      hex32(center) + ':' + hex32(top_left) + ':' + hex32(length) + ';';
}

inline std::uint8_t* __fastcall copy_nondigits(
    void* record, void*) noexcept {
  const auto side = context().vector->side;
  (void)record;
  context().trace += "copy;";
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(0x33330000U + side * 0x1000U));
}

inline std::uint32_t __cdecl string_length(const char* text) noexcept {
  context().trace += "length=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(text))) + ';';
  return context().vector->width;
}

inline void __fastcall set_surface_state(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "state=" + hex32(value) + ';';
}

inline void __fastcall set_shadow(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "shadow=" + hex32(value) + ';';
}

inline void __fastcall set_color(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "color=" + hex32(value) + ';';
}

inline void __fastcall set_tail(
    void*, void*, std::uint32_t value) noexcept {
  context().trace += "tail=" + hex32(value) + ';';
}

inline void __fastcall move_text(
    caocao::native::TextLayoutCursor*, void*, std::uint32_t x,
    std::uint32_t y) noexcept {
  context().trace += "move=" + hex32(x) + ':' + hex32(y) + ';';
}

inline void __fastcall render_status(
    void* record, void*, std::uint32_t highlighted) noexcept {
  context().trace += "status=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          record))) + ':' + hex32(highlighted) + ';';
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string side;
    std::string state;
    std::string field68;
    std::string field6c;
    std::string field70;
    std::string field74;
    std::string record0;
    std::string record1;
    std::string record4;
    std::string record5;
    std::string record6;
    std::string record7;
    std::string width;
    row >> vector.name >> vector.function >> side >> state >> field68 >>
        field6c >> field70 >> field74 >> record0 >> record1 >> record4 >>
        record5 >> record6 >> record7 >> width >> vector.text;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.side = parse_hex(side);
    vector.state = parse_hex(state);
    vector.field68 = parse_hex(field68);
    vector.field6c = parse_hex(field6c);
    vector.field70 = parse_hex(field70);
    vector.field74 = parse_hex(field74);
    vector.record0 = parse_hex(record0);
    vector.record1 = parse_hex(record1);
    vector.record4 = parse_hex(record4);
    vector.record5 = parse_hex(record5);
    vector.record6 = parse_hex(record6);
    vector.record7 = parse_hex(record7);
    vector.width = parse_hex(width);
    vectors.push_back(std::move(vector));
  }
  if (vectors.empty()) throw std::runtime_error("empty vector file");
  return vectors;
}

inline std::string run(const Vector& vector) {
  context() = {&vector, std::string()};
  auto dependencies = caocao::native::dialog_pause_selection_dependencies();
  dependencies.retain_frame = &retain_frame;
  dependencies.release_frame = &release_frame;
  dependencies.render_offset = &render_offset;
  dependencies.configure_surface = &configure_surface;
  dependencies.draw_text = &draw_text;
  dependencies.copy_nondigits = &copy_nondigits;
  dependencies.string_length = &string_length;
  dependencies.set_surface_state = &set_surface_state;
  dependencies.set_shadow_enabled = &set_shadow;
  dependencies.set_color = &set_color;
  dependencies.set_tail_color = &set_tail;
  dependencies.move_text = &move_text;
  dependencies.render_status = &render_status;
  caocao::native::dialog_pause_selection_dependencies() = dependencies;

  std::vector<std::uint8_t> receiver(0x88, 0xA5U);
  store_u32(receiver.data(), 0x68U, vector.field68);
  store_u32(receiver.data(), 0x6CU, vector.field6c);
  store_u32(receiver.data(), 0x70U, vector.field70);
  store_u32(receiver.data(), 0x74U, vector.field74);
  const auto side_offset = vector.side != 0U ? 0x2CU : 0U;
  const auto record_offset = side_offset + 4U;
  store_u32(receiver.data(), record_offset, vector.record0);
  store_u32(receiver.data(), record_offset + 4U, vector.record1);
  store_u32(receiver.data(), record_offset + 0x10U, vector.record4);
  store_u32(receiver.data(), record_offset + 0x14U, vector.record5);
  store_u32(receiver.data(), record_offset + 0x18U, vector.record6);
  store_u32(receiver.data(), record_offset + 0x1CU, vector.record7);

  if (vector.function == "marker") {
    caocao::native::draw_dialog_pause_position_marker(
        receiver.data(), nullptr);
  } else if (vector.function == "selection") {
    caocao::native::draw_dialog_pause_selection(
        receiver.data(), nullptr, vector.side, vector.state);
  } else {
    throw std::runtime_error("unknown function " + vector.function);
  }
  caocao::native::reset_dialog_pause_selection_dependencies();

  return "case=" + vector.name + " trace=" + context().trace +
      " record0=" + hex32(load_u32(receiver.data(), record_offset)) +
      " record4=" +
      hex32(load_u32(receiver.data(), record_offset + 0x10U)) +
      " record5=" +
      hex32(load_u32(receiver.data(), record_offset + 0x14U));
}

}  // namespace dialog_pause_selection_panel_test_support
