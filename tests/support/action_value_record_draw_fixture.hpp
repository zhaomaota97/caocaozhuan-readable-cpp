#pragma once

#include <caocao/native/action_value_record_draw.hpp>

#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_value_record_draw_test_support {

struct Vector {
  std::string name;
  std::uint32_t unit = 0;
  std::uint8_t mode = 0;
  std::int32_t attack_delta = 0;
  std::int32_t movement_delta = 0;
  std::uint32_t secondary_delta = 0;
  std::uint32_t first_extra = 0;
  std::uint32_t second_extra = 0;
  std::int32_t delayed = 0;
  std::uint32_t class_id = 0;
  std::uint16_t packed = 0;
  std::uint8_t clamped_x = 0;
  std::uint8_t clamped_y = 0;
  std::uint32_t camera_x = 0;
  std::uint32_t camera_y = 0;
  std::uint8_t first_present = 0;
  std::uint8_t second_present = 0;
  std::uint8_t first_value = 0;
  std::uint8_t second_value = 0;
  std::uint8_t secondary_value = 0;
  std::uint8_t action_byte_2c = 0;
  std::uint8_t action_class = 0;
  std::uint32_t attack_base = 0;
  std::uint32_t movement_base = 0;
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
    std::array<std::string, 24> fields{};
    std::size_t start = 0;
    for (std::size_t field = 0; field < fields.size(); ++field) {
      const auto end = line.find('\t', start);
      fields[field] = line.substr(start, end - start);
      start = end == std::string::npos ? line.size() : end + 1;
    }
    result.push_back({
        fields[0], parse32(fields[1]), parse8(fields[2]),
        parse_s32(fields[3]), parse_s32(fields[4]), parse32(fields[5]),
        parse32(fields[6]), parse32(fields[7]), parse_s32(fields[8]),
        parse32(fields[9]),
        static_cast<std::uint16_t>(parse32(fields[10])),
        parse8(fields[11]), parse8(fields[12]), parse32(fields[13]),
        parse32(fields[14]), parse8(fields[15]), parse8(fields[16]),
        parse8(fields[17]), parse8(fields[18]), parse8(fields[19]),
        parse8(fields[20]), parse8(fields[21]), parse32(fields[22]),
        parse32(fields[23]),
    });
  }
  return result;
}

inline std::string hex(std::uint32_t value, std::size_t width) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(
      static_cast<int>(width)) << value;
  return stream.str();
}

inline std::string hex8(std::uint32_t value) { return hex(value, 2); }
inline std::string hex16(std::uint32_t value) { return hex(value, 4); }
inline std::string hex32(std::uint32_t value) { return hex(value, 8); }

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::uint16_t packed = 0;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint8_t unit_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint8_t>((address - 0x004B2C50U) / 0x24U);
}

inline std::uint8_t action_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  return static_cast<std::uint8_t>((address - 0x004A1B68U) / 0x48U);
}

inline std::uint32_t __fastcall record_class(
    const void*, void*) noexcept {
  event("class:" + hex32(context().vector->class_id));
  return context().vector->class_id;
}

inline std::uintptr_t __fastcall coordinates(
    const void*, void*) noexcept {
  context().packed = context().vector->packed;
  event("coords:" + hex16(context().packed));
  return reinterpret_cast<std::uintptr_t>(&context().packed);
}

inline std::uint16_t* __cdecl clamp_coordinates(
    std::uint16_t* output, std::uint32_t packed, std::uint32_t width,
    std::uint8_t height, std::uint8_t selected_record) noexcept {
  event("clamp:" + hex16(packed & 0xFFFFU) + ":" + hex32(width) + ":" +
        hex8(height) + ":" + hex8(selected_record));
  output[0] = static_cast<std::uint16_t>(
      context().vector->clamped_x |
      (static_cast<std::uint16_t>(context().vector->clamped_y) << 8U));
  event("clamped:" + hex8(context().vector->clamped_x) + ":" +
        hex8(context().vector->clamped_y));
  return output;
}

inline std::uint8_t value_at(std::uint32_t index) noexcept {
  const auto& vector = *context().vector;
  const auto value = index == 0U ? vector.first_value : vector.second_value;
  event("triple:" + hex32(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall value_draw_action_value_record_slot_1(
    const void*, void*, std::uint32_t index) noexcept {
  const auto& vector = *context().vector;
  const auto value = index == 0U ? vector.first_present : vector.second_present;
  event("present-value:" + hex32(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall value_draw_action_value_record_slot_2(
    const void*, void*, std::uint32_t index) noexcept {
  return value_at(index);
}

inline std::uint8_t __fastcall action_byte_2d(const void*, void*) noexcept {
  const auto value = context().vector->secondary_value;
  event("secondary-byte:" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall action_byte_2c(const void*, void*) noexcept {
  const auto value = context().vector->action_byte_2c;
  event("action-byte-2c:" + hex8(value));
  return value;
}

inline std::uint8_t* __fastcall action_name(
    const std::uint32_t*, void*) noexcept {
  event("action-name");
  return reinterpret_cast<std::uint8_t*>(0x62000000U);
}

inline std::uint8_t __fastcall action_class(const void*, void*) noexcept {
  const auto value = context().vector->action_class;
  event("action-class:" + hex8(value));
  return value;
}

inline const void* __cdecl class_text(std::uint32_t index) noexcept {
  (void)index;
  return reinterpret_cast<const void*>(0x63000000U);
}

inline std::uint32_t __fastcall camera_x(const void*, void*) noexcept {
  const auto value = context().vector->camera_x;
  event("camera-x:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall camera_y(const void*, void*) noexcept {
  const auto value = context().vector->camera_y;
  event("camera-y:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall attack_value(const void*, void*) noexcept {
  const auto value = context().vector->attack_base;
  event("attack:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall movement_value(const void*, void*) noexcept {
  const auto value = context().vector->movement_base;
  event("movement:" + hex32(value));
  return value;
}

inline void __fastcall set_text_state(
    void*, void*, std::uint32_t value) noexcept {
  event("text-state:" + hex32(value));
}

inline void __fastcall set_shadow(void*, void*, std::uint32_t value) noexcept {
  event("shadow:" + hex32(value));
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

inline void __cdecl draw_text(
    const void*, const std::uint8_t* format, ...) noexcept {
  const auto format_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(format));
  if (format_address == 0x0048E284U || format_address == 0x0048E28CU ||
      format_address == 0x0048E294U || format_address == 0x0048E29CU) {
    event("text:" + hex32(format_address));
    return;
  }
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  va_end(arguments);
  event("text:" + hex32(format_address) + ":" +
        (reinterpret_cast<std::uintptr_t>(format) == 0x0048E274U
             ? hex32(value)
             : (value == 0x62000000U ? std::string("name")
                                     : hex32(value))));
}

inline void __cdecl retain() noexcept { event("retain"); }
inline void __cdecl release() noexcept { event("release"); }

inline void __fastcall deadline(void*, void*, std::uint32_t amount) noexcept {
  event("deadline:" + hex32(amount));
}

inline void __cdecl wait() noexcept { event("wait"); }

inline void __fastcall map_region(
    void*, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  event("region:" + hex32(x & 0xFFU) + ":" + hex32(y & 0xFFU) + ":" +
        hex32(width) + ":" +
        hex32(height));
}

inline void __fastcall store_map(void*, void*, std::uint32_t value) noexcept {
  event("store:" + hex32(value));
}

inline void __fastcall map_cursor(
    void*, void*, const std::uint8_t* coordinates_ptr) noexcept {
  event("cursor:" + hex16(
      *reinterpret_cast<const std::uint16_t*>(coordinates_ptr)));
}

inline void __fastcall prepare_map(void*, void*) noexcept {
  event("prepare-map");
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  event("refresh-map");
}

inline void __cdecl gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* action, std::uint32_t value) noexcept {
  event("gauge:" + hex32(mode) + ":" + hex32(x) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" +
        hex8(action_index(action)) + ":" + hex32(value));
}

inline std::uint32_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  const auto container_address = reinterpret_cast<std::uintptr_t>(container);
  const auto name = container_address == 0x004AEB50U ? "bitmap" : "image";
  event(std::string("lookup:") + name + ":" + hex32(offset) + ":" +
        hex32(first_index) + ":" + hex32(count));
  return 0x61000000U + offset;
}

inline void __cdecl capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  event("capture:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(bitmap))) );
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
    std::uint32_t surface_state) noexcept {
  event("map-bitmap:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex32(width) + ":" +
        hex32(static_cast<std::uint32_t>(height)) + ":" +
        hex32(static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(bitmap) - 0x61000000U)) + ":" +
        hex32(surface_state));
}

inline std::string run_vector(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.packed = 0;

  caocao::native::action_value_record_draw_dependencies() = {
      &record_class,
      &coordinates,
      &clamp_coordinates,
      &value_draw_action_value_record_slot_1,
      &value_draw_action_value_record_slot_2,
      &action_byte_2d,
      &action_byte_2c,
      &action_name,
      &action_class,
      &class_text,
      &camera_x,
      &camera_y,
      &attack_value,
      &movement_value,
      &set_text_state,
      &set_shadow,
      &set_color,
      &set_shadow_index,
      &move_text,
      &draw_text,
      &retain,
      &release,
      &deadline,
      &wait,
      &map_region,
      &store_map,
      &map_cursor,
      &prepare_map,
      &refresh_map,
      &gauge,
      &lookup,
      &capture,
      &draw_bitmap,
      &draw_map_bitmap,
  };
  caocao::native::draw_action_value_record(
      vector.unit, vector.mode, vector.attack_delta,
      vector.movement_delta, vector.secondary_delta,
      vector.first_extra, vector.second_extra, vector.delayed);
  caocao::native::reset_action_value_record_draw_dependencies();

  return "name=" + vector.name + " events=" + current.events;
}

}  // namespace action_value_record_draw_test_support
