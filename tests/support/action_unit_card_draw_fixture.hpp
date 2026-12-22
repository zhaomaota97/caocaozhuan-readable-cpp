#pragma once

#include <caocao/native/action_unit_card_draw.hpp>

#include <array>
#include <cstdarg>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_card_draw_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit, mode;
  std::int32_t attack_delta, movement_delta;
  std::uint32_t secondary_delta, first_extra, second_extra;
  std::int32_t delayed;
  std::uint32_t class_id;
  std::uint16_t packed;
  std::uint8_t clamped_x, clamped_y;
  std::uint32_t camera_x, camera_y;
  std::uint8_t blank_first, blank_second, state;
  std::uint8_t action_byte_2c, action_class;
  std::uint32_t attack_base, movement_base;
};

inline std::uint32_t parse32(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}
inline std::int32_t parse_s32(const std::string& text) {
  return static_cast<std::int32_t>(parse32(text));
}
inline std::uint8_t parse8(const std::string& text) {
  return static_cast<std::uint8_t>(parse32(text));
}
inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 22> fields{};
    std::size_t start = 0;
    for (auto& field : fields) {
      const auto end = line.find('\t', start);
      field = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0], parse32(fields[1]), parse32(fields[2]),
        parse_s32(fields[3]), parse_s32(fields[4]), parse32(fields[5]),
        parse32(fields[6]), parse32(fields[7]), parse_s32(fields[8]),
        parse32(fields[9]), static_cast<std::uint16_t>(parse32(fields[10])),
        parse8(fields[11]), parse8(fields[12]), parse32(fields[13]),
        parse32(fields[14]), parse8(fields[15]), parse8(fields[16]),
        parse8(fields[17]), parse8(fields[18]), parse8(fields[19]),
        parse32(fields[20]), parse32(fields[21]),
    });
  }
  return result;
}
inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}
inline std::string hex8(std::uint32_t value) { return hex32(value).substr(6); }
inline std::string hex16(std::uint32_t value) { return hex32(value).substr(4); }

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint16_t packed = 0;
  std::uint32_t blank_calls = 0;
};
inline Context& context() { static Context value; return value; }
inline void event(const std::string& text) { context().events += text + ';'; }
inline std::uint8_t unit_index(const void* p) {
  return static_cast<std::uint8_t>((reinterpret_cast<std::uintptr_t>(p) -
      0x004B2C50U) / 0x24U);
}
inline std::uint8_t action_index(const void* p) {
  return static_cast<std::uint8_t>((reinterpret_cast<std::uintptr_t>(p) -
      0x004A1B68U) / 0x48U);
}

inline std::uint32_t __fastcall blank(const void* record, void*) noexcept {
  const auto& v = *context().vector;
  const auto call = context().blank_calls++;
  const auto value = call == 0U ? v.blank_first : v.blank_second;
  event("blank:" + hex8(unit_index(record)) + ":" + hex8(value));
  return value;
}
inline std::uint32_t __fastcall record_class(const void*, void*) noexcept {
  event("class:" + hex32(context().vector->class_id));
  return context().vector->class_id;
}
inline std::uintptr_t __fastcall coordinates(const void*, void*) noexcept {
  context().packed = context().vector->packed;
  event("coords:" + hex16(context().packed));
  return reinterpret_cast<std::uintptr_t>(&context().packed);
}
inline std::uint16_t* __cdecl clamp_coordinates(
    std::uint16_t* output, std::uint32_t packed, std::uint32_t width,
    std::uint8_t height, std::uint8_t selection) noexcept {
  event("clamp:" + hex16(packed) + ":" + hex32(width) + ":" +
        hex8(height) + ":" + hex8(selection));
  output[0] = static_cast<std::uint16_t>(context().vector->clamped_x |
      (static_cast<std::uint16_t>(context().vector->clamped_y) << 8U));
  event("clamped:" + hex8(context().vector->clamped_x) + ":" +
        hex8(context().vector->clamped_y));
  return output;
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  event("camera-x:" + hex32(context().vector->camera_x));
  return context().vector->camera_x;
}
inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  event("camera-y:" + hex32(context().vector->camera_y));
  return context().vector->camera_y;
}
inline std::uint32_t __fastcall attack_value(const void*, void*) noexcept {
  event("attack-value:" + hex32(context().vector->attack_base));
  return context().vector->attack_base;
}
inline std::uint32_t __fastcall movement_value(const void*, void*) noexcept {
  event("movement-value:" + hex32(context().vector->movement_base));
  return context().vector->movement_base;
}
inline std::uint8_t __fastcall record_state(const void*, void*) noexcept {
  event("state:" + hex8(context().vector->state));
  return context().vector->state;
}
inline void __fastcall set_state(void*, void*, std::uint32_t value) noexcept {
  event("text-state:" + hex32(value));
}
inline void __fastcall set_shadow(void*, void*, std::uint32_t value) noexcept {
  event("shadow:" + hex32(value));
}
inline void __fastcall set_tail(void*, void*, std::uint32_t value) noexcept {
  event("tail:" + hex32(value));
}
inline void __fastcall set_color(void*, void*, std::uint32_t value) noexcept {
  event("color:" + hex32(value));
}
inline void __fastcall set_shadow_index(
    void*, void*, std::uint32_t value) noexcept {
  event("shadow-index:" + hex32(value));
}
inline void __fastcall move_text(
    void*, void*, std::uint32_t x, std::uint32_t y) noexcept {
  event("move:" + hex32(x) + ":" + hex32(y));
}

inline std::uint8_t* __fastcall action_name(
    const std::uint32_t*, void*) noexcept {
  event("name");
  return reinterpret_cast<std::uint8_t*>(0x00620000U);
}
inline std::uint8_t __fastcall action_byte_2c(
    const void*, void*) noexcept {
  event("action-byte-2c:" + hex8(context().vector->action_byte_2c));
  return context().vector->action_byte_2c;
}
inline std::uint8_t __fastcall action_class(
    const void* record, void*) noexcept {
  event("action-class:" + hex8(unit_index(record)) + ":" +
        hex8(context().vector->action_class));
  return context().vector->action_class;
}
inline const void* __cdecl class_text(std::uint32_t index) noexcept {
  (void)index;
  return reinterpret_cast<const void*>(0x00630000U);
}
inline void __cdecl draw_text(
    const void*, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  va_end(arguments);
  event("text:" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(format))) +
      ":" + hex32(value));
}
inline void __cdecl retain() noexcept { event("retain"); }
inline void __cdecl release() noexcept { event("release"); }
inline void __fastcall deadline(void*, void*, std::uint32_t value) noexcept {
  event("deadline:" + hex32(value));
}
inline void __cdecl wait() noexcept { event("wait"); }

inline void __fastcall map_region(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  event("region:" + hex8(x) + ":" + hex8(y) + ":" +
        hex32(width) + ":" + hex32(height));
}
inline void __fastcall store_map(void*, void*, std::uint32_t value) noexcept {
  event("store:" + hex32(value));
}
inline void __fastcall map_cursor(
    void*, void*, const std::uint8_t* p) noexcept {
  event("cursor:" + hex16(static_cast<std::uint32_t>(p[0]) |
      (static_cast<std::uint32_t>(p[1]) << 8U)));
}
inline void __fastcall prepare_map(void*, void*) noexcept {
  event("prepare-map");
}
inline void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

inline std::uint32_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first, std::uint32_t count) noexcept {
  const auto name = reinterpret_cast<std::uintptr_t>(container) == 0x004AEB50U
      ? "bitmap" : "image";
  event(std::string("lookup:") + name + ":" + hex32(offset) + ":" +
        hex32(first) + ":" + hex32(count));
  return 0x61000000U + offset;
}
inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  event("capture:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(bitmap) - 0x61000000U)));
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  event("bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(bitmap) - 0x61000000U)));
}
inline void __cdecl draw_map_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) noexcept {
  event("map-bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(bitmap) - 0x61000000U)) + ":" +
        hex32(state));
}

inline void __cdecl gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* action, std::uint32_t value) noexcept {
  event("gauge:" + hex32(mode) + ":" + hex32(x) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" +
        hex8(action_index(action)) + ":" + hex32(value));
}
inline void __cdecl special(
    std::uint32_t unit, std::uint8_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t secondary, std::uint32_t first,
    std::uint32_t second, std::int32_t delayed) noexcept {
  event("special:" + hex8(unit) + ":" + hex8(mode) + ":" +
        hex32(static_cast<std::uint32_t>(attack)) + ":" +
        hex32(static_cast<std::uint32_t>(movement)) + ":" +
        hex32(secondary) + ":" + hex32(first) + ":" + hex32(second) + ":" +
        hex32(static_cast<std::uint32_t>(delayed)));
}

inline std::string run_vector(const Vector& vector) {
  auto& current = context();
  current = {&vector, {}, 0, 0};
  caocao::native::action_unit_card_draw_dependencies() = {
      &blank, &record_class, &coordinates, &record_state, &clamp_coordinates,
      &camera_x, &camera_y, &attack_value, &movement_value, &set_state,
      &set_shadow, &set_tail, &set_color, &set_shadow_index, &move_text,
      &action_name, &action_byte_2c, &action_class, &class_text, &draw_text,
      &retain, &release, &deadline, &wait, &map_region, &store_map,
      &map_cursor, &prepare_map, &refresh_map, &lookup, &capture,
      &draw_bitmap, &draw_map_bitmap, &gauge, &special,
  };
  caocao::native::draw_action_unit_card_450984(
      vector.unit, vector.mode, vector.attack_delta, vector.movement_delta,
      vector.secondary_delta, vector.first_extra, vector.second_extra,
      vector.delayed);
  caocao::native::reset_action_unit_card_draw_dependencies();
  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_unit_card_draw_test_support
