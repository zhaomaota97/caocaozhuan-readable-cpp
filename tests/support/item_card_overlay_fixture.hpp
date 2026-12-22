#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/item_card_overlay.hpp>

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

namespace item_card_overlay_test_support {

struct Vector {
  std::string name;
  std::int32_t width{0};
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
  std::array<std::uint8_t, 3> slots{};
  std::uint32_t camera_mode{0};
  std::uint32_t camera_width{0};
  std::uint32_t camera_height{0};
  std::int32_t icon_x{0};
  std::int32_t icon_y{0};
  std::uint32_t icon_width{0};
  std::int32_t icon_height{0};
  std::uint32_t icon_state{0};
};

struct Context {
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

inline std::uint32_t as_u32(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
}

inline void store_u32(
    void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4U);
}

inline std::string bytes_hex(const char* text) {
  std::string result;
  if (text == nullptr) return "null";
  constexpr char digits[] = "0123456789abcdef";
  for (std::size_t index = 0U; text[index] != '\0'; ++index) {
    const auto value = static_cast<unsigned char>(text[index]);
    result += digits[value >> 4U];
    result += digits[value & 0x0FU];
  }
  return result;
}

inline std::string label_hex(const char* text) {
  const auto address = reinterpret_cast<std::uintptr_t>(text);
  return address == 0x0048E0F4U ? "fixed=0048e0f4" : bytes_hex(text);
}

inline void* pointer_from_code(std::uint32_t code) {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(code));
}

inline void* __fastcall construct_resource(void* object, void*) noexcept {
  *static_cast<std::uint32_t*>(object) = 0U;
  context().trace += "construct;";
  return object;
}

inline std::uint32_t __fastcall destroy_resource(
    std::uint32_t* object, void*) noexcept {
  context().trace += "destroy=" + hex32(*object) + ';';
  return 1U;
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().trace += "refresh;";
}

inline void __cdecl retain_frame() noexcept {
  context().trace += "retain;";
}

inline void __cdecl offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t mode, const char* text, std::uint32_t flag) noexcept {
  context().trace += "offset=" + hex32(as_u32(left)) + ':' +
      hex32(as_u32(top)) + ':' + hex32(as_u32(right)) + ':' +
      hex32(as_u32(bottom)) + ':' + hex32(as_u32(width)) + ':' +
      hex32(offset) + ':' + hex32(mode) + ':' + label_hex(text) + ':' +
      hex32(flag) + ';';
}

inline void __cdecl configure_secondary(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail) noexcept {
  context().trace += "secondary=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl draw_text(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center,
    std::uint32_t top_left, std::uint32_t length) noexcept {
  context().trace += "title=" + hex32(as_u32(rectangle[0])) + ':' +
      hex32(as_u32(rectangle[1])) + ':' + hex32(as_u32(rectangle[2])) + ':' +
      hex32(as_u32(rectangle[3])) + ':' + hex32(as_u32(half_width)) + ':' +
      hex32(as_u32(height)) + ':' + label_hex(text) + ':' +
      hex32(center) + ':' + hex32(top_left) + ':' + hex32(length) + ';';
}

inline void __cdecl release_frame() noexcept {
  context().trace += "release;";
}

inline void __fastcall set_deadline(void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait_deadline() noexcept {
  context().trace += "wait;";
}

inline void* __fastcall lookup_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  context().trace += "lookup=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(object))) +
      ':' + hex32(offset) + ':' + hex32(first) + ':' + hex32(count) + ';';
  return pointer_from_code(0x70000000U + (offset & 0xFFFFU));
}

inline std::uintptr_t __fastcall dialog_lookup_container(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  return reinterpret_cast<std::uintptr_t>(lookup_container(
      object, unused_edx, offset, first, count));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  context().trace += "bitmap=" + hex32(as_u32(x)) + ':' + hex32(as_u32(y)) +
      ':' + hex32(width) + ':' + hex32(as_u32(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ';';
}

inline void __cdecl configure_primary(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail) noexcept {
  context().trace += "primary=" + hex32(state) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl draw_line(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::uint32_t pattern) noexcept {
  context().trace += "line=" + hex32(as_u32(x1)) + ':' + hex32(as_u32(y1)) +
      ':' + hex32(as_u32(x2)) + ':' + hex32(as_u32(y2)) + ':' +
      hex32(pattern) + ';';
}

inline bool __fastcall open_resource(void*, void*, const char* path) noexcept {
  context().trace += "open=" + bytes_hex(path) + ';';
  return true;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t slot, void* output) noexcept {
  context().trace += "decode=" + hex32(as_u32(slot)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(output))) + ';';
  return 0x20U;
}

inline std::uint32_t __fastcall close_resource(std::uint32_t*) noexcept {
  context().trace += "close;";
  return 1U;
}

inline void __cdecl masked_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) noexcept {
  context().trace += "masked=" + hex32(as_u32(x)) + ':' + hex32(as_u32(y)) +
      ':' + hex32(width) + ':' + hex32(as_u32(height)) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(bitmap))) + ':' + hex32(state) + ';';
}

inline void __fastcall text_setter(void*, void*, std::uint32_t value) noexcept {
  context().trace += "text=" + hex32(value) + ';';
}

inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  context().trace += "move=" + hex32(x) + ':' + hex32(y) + ';';
}

inline std::uintptr_t __fastcall pointer_self(
    const void* object, void*) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  context().trace += "record=" + hex32(static_cast<std::uint32_t>(
      address - 0x004A1140U)) + ';';
  return address;
}

inline void __cdecl formatted_text(
    const void*, const std::uint8_t* format, ...) noexcept {
  context().trace += "formatted=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format) - 0x004A1140U)) + ';';
}

inline void __cdecl delay(std::int32_t amount) noexcept {
  context().trace += "delay=" + hex32(as_u32(amount)) + ';';
}

inline void __cdecl set_clip(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  context().trace += "clip=" + hex32(as_u32(left)) + ':' +
      hex32(as_u32(top)) + ':' + hex32(as_u32(right)) + ':' +
      hex32(as_u32(bottom)) + ';';
}

inline void __cdecl copy_bytes(
    const void*, void*, std::uint32_t bytes) noexcept {
  context().trace += "copy=" + hex32(bytes) + ';';
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open item-card vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> result;
  std::array<std::string, 17> f;
  while (stream >> f[0] >> f[1] >> f[2] >> f[3] >> f[4] >> f[5] >>
         f[6] >> f[7] >> f[8] >> f[9] >> f[10] >> f[11] >> f[12] >>
         f[13] >> f[14] >> f[15] >> f[16]) {
    const auto n = [&f](std::size_t i) {
      return static_cast<std::uint32_t>(std::stoul(f[i], nullptr, 16));
    };
    result.push_back({
        f[0], static_cast<std::int32_t>(n(1)),
        static_cast<std::int32_t>(n(2)),
        static_cast<std::int32_t>(n(3)),
        static_cast<std::int32_t>(n(4)),
        static_cast<std::int32_t>(n(5)),
        {static_cast<std::uint8_t>(n(6)),
         static_cast<std::uint8_t>(n(7)),
         static_cast<std::uint8_t>(n(8))},
        n(9), n(10), n(11), static_cast<std::int32_t>(n(12)),
        static_cast<std::int32_t>(n(13)), n(14),
        static_cast<std::int32_t>(n(15)), n(16)});
  }
  return result;
}

inline void set_camera(const Vector& vector) {
  auto layout = caocao::native::window_layout_snapshot();
  layout.rectangle_run.fill(0U);
  std::memcpy(layout.rectangle_run.data(), &vector.camera_mode, 4U);
  std::memcpy(layout.rectangle_run.data() + 0x14,
              &vector.camera_width, 4U);
  std::memcpy(layout.rectangle_run.data() + 0x18,
              &vector.camera_height, 4U);
  caocao::native::set_window_layout_state(layout);
}

inline void install_overlay_dependencies() {
  const auto defaults = caocao::native::item_card_overlay_dependencies();
  caocao::native::item_card_overlay_dependencies() = {
      &construct_resource, &destroy_resource, &refresh_map, &retain_frame,
      &offset_text, &configure_secondary, &draw_text, &release_frame,
      &set_deadline, &wait_deadline, &lookup_container, &draw_bitmap,
      &configure_primary, &draw_line, &open_resource, &decode_resource,
      &close_resource, &masked_bitmap, &text_setter, &text_setter,
      &text_setter, &text_setter, &move_text, &pointer_self,
      &formatted_text, &delay, &caocao::native::draw_dialog_bitmap,
      defaults.draw_dialog_record_surface, defaults.record_state_is_zero,
      defaults.record_compact_value, defaults.record_palette_word,
      defaults.saturating_subtract, defaults.copy_bytes,
      defaults.grayscale_bitmap};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  set_camera(vector);
  install_overlay_dependencies();
  caocao::native::ItemCardRectangle rectangle{
      vector.left, vector.top, vector.right, vector.bottom};
  caocao::native::render_item_card_overlay(
      nullptr, nullptr, &rectangle, vector.width, vector.slots.data());
  caocao::native::reset_item_card_overlay_dependencies();
  return "name=" + vector.name + " trace=" + current.trace +
      " rect=" + hex32(as_u32(rectangle.left)) + ':' +
      hex32(as_u32(rectangle.top)) + ':' + hex32(as_u32(rectangle.right)) +
      ':' + hex32(as_u32(rectangle.bottom));
}

inline std::string run_offset(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  set_camera(vector);
  const auto defaults = caocao::native::item_card_offset_bitmap_dependencies();
  caocao::native::item_card_offset_bitmap_dependencies() = {
      defaults.mode, defaults.width_campaign_transition_dependencies, defaults.height_campaign_transition_dependencies,
      &set_clip, &configure_primary, &draw_bitmap};
  caocao::native::draw_map_offset_bitmap(
      vector.icon_x, vector.icon_y, vector.icon_width, vector.icon_height,
      static_cast<const std::uint8_t*>(pointer_from_code(0x71000000U)),
      vector.icon_state);
  caocao::native::reset_item_card_offset_bitmap_dependencies();
  return "offset:" + vector.name + " trace=" + current.trace;
}

inline void prepare_pause_object(
    std::array<std::uint8_t, 0x84>& object, const Vector& vector) {
  object.fill(0xA5U);
  store_u32(object.data(), 0x68U, as_u32(vector.left));
  store_u32(object.data(), 0x6CU, as_u32(vector.right));
  store_u32(object.data(), 0x70U, as_u32(vector.top));
  store_u32(object.data(), 0x74U, as_u32(vector.bottom));
}

inline std::string run_focus(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  install_overlay_dependencies();
  alignas(4) std::array<std::uint8_t, 0x84> object{};
  prepare_pause_object(object, vector);
  caocao::native::draw_centered_pause_text(
      object.data(), nullptr);
  caocao::native::reset_item_card_overlay_dependencies();
  return "focus:" + vector.name + " trace=" + current.trace;
}

inline std::string run_restore(const Vector& vector) {
  auto& current = context();
  current.trace.clear();
  install_overlay_dependencies();
  alignas(4) std::array<std::uint8_t, 0x84> object{};
  prepare_pause_object(object, vector);
  caocao::native::dialog_surface_blit_dependencies() = {
      &configure_primary, &dialog_lookup_container, &draw_bitmap,
      &copy_bytes};
  caocao::native::restore_pause_screen(object.data(), nullptr);
  caocao::native::reset_dialog_surface_blit_dependencies();
  caocao::native::reset_item_card_overlay_dependencies();
  return "restore:" + vector.name + " trace=" + current.trace;
}

}  // namespace item_card_overlay_test_support
