#pragma once

#include <caocao/native/dialog_surface_blits.hpp>
#include <caocao/native/item_card_overlay.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace pause_transition_test_support {

struct Vector {
  std::string name;
  std::uint32_t front_extent;
  std::uint32_t front_x;
  std::uint32_t front_y;
  std::uint32_t front_compact;
  std::uint32_t back_extent;
  std::uint32_t back_x;
  std::uint32_t back_y;
  std::uint32_t back_compact;
  std::uint32_t receiver_y;
  std::uint32_t pause_x;
  std::uint32_t pause_y;
  std::uint32_t min_x;
  std::uint32_t max_x;
  std::uint32_t direct_side;
  std::uint32_t direct_shade;
  std::uint32_t front_requested;
  std::uint32_t state_zero;
  std::uint32_t palette_word;
  std::uint32_t front_word;
};

struct Context {
  std::string trace;
  const Vector* vector{nullptr};
  std::uint32_t active_extent{0};
  std::uint32_t compact_call{0};
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t as_u32(std::int32_t value) {
  return std::bit_cast<std::uint32_t>(value);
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

inline std::uint32_t pointer32(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, 4U);
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset, 4U);
  return value;
}

inline void __cdecl configure(
    std::uint32_t surface, std::uint32_t color, std::uint32_t tail) noexcept {
  context().trace += "configure=" + hex32(surface) + ':' + hex32(color) + ':' +
      hex32(tail) + ';';
}

inline void __cdecl retain_frame() noexcept { context().trace += "retain;"; }
inline void __cdecl release_frame() noexcept { context().trace += "release;"; }

inline std::int32_t __fastcall record_width(
    const void*, void*) noexcept {
  context().trace += "width=" + hex32(context().active_extent) + ';';
  return static_cast<std::int32_t>(context().active_extent);
}

inline void __cdecl cached_image(
    std::int32_t x, std::int32_t y, std::uint32_t width) noexcept {
  context().trace += "cached=" + hex32(as_u32(x)) + ':' + hex32(as_u32(y)) +
      ':' + hex32(width) + ';';
}

inline std::uintptr_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  const auto tag = pointer32(container) == 0x004AAB68U ? "pause" : "image";
  context().trace += "lookup=" + std::string(tag) + ':' + hex32(offset) + ':' +
      hex32(first) + ':' + hex32(count) + ';';
  return static_cast<std::uintptr_t>(0x70000000U + offset);
}

inline void* __fastcall item_lookup(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  return reinterpret_cast<void*>(lookup(container, unused_edx, offset,
                                        first, count));
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept {
  context().trace += "capture=" + hex32(as_u32(x)) + ':' + hex32(as_u32(y)) +
      ':' + hex32(width) + ':' + hex32(as_u32(height)) + ':' +
      hex32(pointer32(pixels)) + ';';
}

inline void __cdecl grayscale(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height) noexcept {
  context().trace += "gray=" + hex32(pointer32(pixels)) + ':' +
      hex32(as_u32(width)) + ':' + hex32(as_u32(height)) + ';';
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels) noexcept {
  context().trace += "draw=" + hex32(as_u32(x)) + ':' + hex32(as_u32(y)) +
      ':' + hex32(width) + ':' + hex32(as_u32(height)) + ':' +
      hex32(pointer32(pixels)) + ';';
}

inline void __cdecl copy_bytes(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  context().trace += "copy=" + hex32(pointer32(source)) + ':' +
      hex32(pointer32(destination)) + ':' + hex32(bytes) + ';';
}

inline void __fastcall set_deadline(
    void*, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl wait() noexcept { context().trace += "wait;"; }

inline std::uint32_t __fastcall state_is_zero(
    const void*, void*) noexcept {
  const auto value = context().vector->state_zero;
  context().trace += "state=" + hex32(value) + ';';
  return value;
}

inline std::uint8_t __fastcall compact_value(
    const void*, void*) noexcept {
  const auto& vector = *context().vector;
  const auto value = context().compact_call++ == 0U
      ? vector.back_compact
      : vector.front_compact;
  context().trace += "compact=" + hex32(value) + ';';
  return static_cast<std::uint8_t>(value);
}

inline std::uint16_t __fastcall palette_word(
    const void*, void*) noexcept {
  const auto value = context().vector->palette_word;
  context().trace += "palette=" + hex32(value) + ';';
  return static_cast<std::uint16_t>(value);
}

inline std::uint32_t __cdecl saturating_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  const auto value = first > second ? first - second : 0U;
  context().trace += "subtract=" + hex32(first) + ':' + hex32(second) + '=' +
      hex32(value) + ';';
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open pause vectors");
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::array<std::string, 20> fields{};
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("incomplete pause vector");
      }
    }
    vectors.push_back({
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_hex(fields[3]), parse_hex(fields[4]), parse_hex(fields[5]),
        parse_hex(fields[6]), parse_hex(fields[7]), parse_hex(fields[8]),
        parse_hex(fields[9]), parse_hex(fields[10]), parse_hex(fields[11]),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14]),
        parse_hex(fields[15]), parse_hex(fields[16]), parse_hex(fields[17]),
        parse_hex(fields[18]), parse_hex(fields[19]),
    });
  }
  return vectors;
}

struct PauseObject {
  alignas(4) std::array<std::uint8_t, 0x88> bytes{};
  alignas(4) std::uint32_t front_tag{0x11111110U};
  alignas(4) std::uint32_t back_tag{0x22222220U};
};

inline void prepare_record(
    PauseObject& object, std::size_t offset, std::uint32_t tag,
    std::uint32_t x, std::uint32_t y, std::uint32_t extent) {
  auto* record = object.bytes.data() + offset;
  store_u32(record, 0x00U, tag);
  store_u32(record, 0x08U, 0U);
  store_u32(record, 0x10U, x);
  store_u32(record, 0x14U, y);
  store_u32(record, 0x20U, x);
  store_u32(record, 0x24U, extent);
}

inline PauseObject prepare_object(const Vector& vector) {
  PauseObject object;
  object.bytes.fill(0xA5U);
  prepare_record(object, 0x04U, object.front_tag, vector.front_x,
                 vector.front_y, vector.front_extent);
  prepare_record(object, 0x30U, object.back_tag, vector.back_x,
                 vector.back_y, vector.back_extent);
  store_u32(object.bytes.data(), 0x68U, vector.pause_x);
  store_u32(object.bytes.data(), 0x70U, vector.pause_y);
  store_u32(object.bytes.data(), 0x78U, vector.min_x);
  store_u32(object.bytes.data(), 0x7CU, vector.max_x);
  store_u32(object.bytes.data(), 0x80U, vector.receiver_y);
  store_u32(object.bytes.data(), 0x84U, 0xA5A5A5A5U);
  return object;
}

inline void install_record_dependencies() {
  auto dependencies = caocao::native::dialog_record_surface_dependencies();
  dependencies.configure_surface_render_title_list_row = &configure;
  dependencies.retain_frame = &retain_frame;
  dependencies.record_width = &record_width;
  dependencies.draw_cached_record_image = &cached_image;
  dependencies.lookup_container_render_map_region = &lookup;
  dependencies.capture_bitmap = &capture;
  dependencies.apply_grayscale = &grayscale;
  dependencies.draw_bitmap_draw_map_viewport_border = &draw_bitmap;
  dependencies.release_frame = &release_frame;
  caocao::native::dialog_record_surface_dependencies() = dependencies;
}

inline void install_transition_dependencies() {
  auto item = caocao::native::item_card_overlay_dependencies();
  item.set_deadline = &set_deadline;
  item.wait_animate_action_unit_frames = &wait;
  item.retain_frame = &retain_frame;
  item.release_frame = &release_frame;
  item.lookup_container_render_map_region = &item_lookup;
  item.draw_bitmap_draw_map_viewport_border = &draw_bitmap;
  item.configure_primary_surface = &configure;
  item.draw_dialog_bitmap = &caocao::native::draw_dialog_bitmap;
  item.draw_dialog_record_surface =
      &caocao::native::draw_dialog_record_surface;
  item.record_state_is_zero = &state_is_zero;
  item.record_compact_value = &compact_value;
  item.record_palette_word = &palette_word;
  item.saturating_subtract = &saturating_subtract;
  item.copy_bytes = &copy_bytes;
  item.grayscale_bitmap = &grayscale;
  caocao::native::item_card_overlay_dependencies() = item;

  auto surface = caocao::native::dialog_surface_blit_dependencies();
  surface.configure_surface_render_title_list_row = &configure;
  surface.lookup_container_render_map_region = &lookup;
  surface.draw_bitmap_draw_map_viewport_border = &draw_bitmap;
  surface.copy_bytes = &copy_bytes;
  caocao::native::dialog_surface_blit_dependencies() = surface;
}

inline std::string run_direct(const Vector& vector) {
  auto& current = context();
  current = {std::string(), &vector, 0U, 0U};
  install_record_dependencies();
  auto object = prepare_object(vector);
  current.active_extent = vector.direct_side == 0U
      ? vector.front_extent : vector.back_extent;
  caocao::native::draw_dialog_record_surface(
      object.bytes.data(), nullptr, vector.direct_side, vector.direct_shade);
  caocao::native::reset_dialog_record_surface_dependencies();
  return "direct:" + vector.name + " trace=" + current.trace +
      " width=" + hex32(load_u32(object.bytes.data(), 0x84U));
}

inline std::string run_transition(const Vector& vector) {
  auto& current = context();
  current = {std::string(), &vector, 0U, 0U};
  install_record_dependencies();
  install_transition_dependencies();
  auto object = prepare_object(vector);
  store_u32(object.bytes.data(), 0x0CU, vector.front_word);
  store_u32(object.bytes.data(), 0x34U, object.back_tag);
  if (vector.front_requested != 0U) {
    store_u32(object.bytes.data(), 0x34U, object.back_tag);
  }
  current.active_extent = vector.front_requested != 0U
      ? vector.front_extent : vector.back_extent;
  caocao::native::draw_pause_record_transition(
      object.bytes.data(), nullptr, vector.front_requested);
  caocao::native::reset_dialog_surface_blit_dependencies();
  caocao::native::reset_item_card_overlay_dependencies();
  caocao::native::reset_dialog_record_surface_dependencies();
  return "transition:" + vector.name + " trace=" + current.trace +
      " width=" + hex32(load_u32(object.bytes.data(), 0x84U));
}

}  // namespace pause_transition_test_support
