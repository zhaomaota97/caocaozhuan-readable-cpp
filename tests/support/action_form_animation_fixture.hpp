#pragma once

#include <caocao/native/action_form_animation.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_form_animation_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode;
  std::uint32_t coordinate_x;
  std::uint32_t coordinate_y;
  std::uint32_t selected_class;
  std::uint32_t action_icon;
  std::uint64_t origin;
  std::uint32_t relative;
  std::uint32_t bit_initial;
};

inline std::uint32_t parse_hex32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::uint64_t parse_hex64(const std::string& value) {
  return static_cast<std::uint64_t>(std::stoull(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    Vector vector{};
    std::array<std::string, 8> fields{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.mode = parse_hex32(fields[0]);
    vector.coordinate_x = parse_hex32(fields[1]);
    vector.coordinate_y = parse_hex32(fields[2]);
    vector.selected_class = parse_hex32(fields[3]);
    vector.action_icon = parse_hex32(fields[4]);
    vector.origin = parse_hex64(fields[5]);
    vector.relative = parse_hex32(fields[6]);
    vector.bit_initial = parse_hex32(fields[7]);
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::string hex64(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(16) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* receiver = nullptr;
  std::uint32_t* resource = nullptr;
  std::uint16_t* relative = nullptr;
  std::array<std::uint8_t, 0x1000> animation_zero{};
  std::array<std::uint8_t, 0x1000> animation_900{};
  std::array<std::uint8_t, 0x1000> animation_6900{};
  std::array<std::uint8_t, 0x1000> sprite_3600{};
  std::array<std::uint8_t, 0x1000> sprite_5100{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  if (pointer == current.receiver) return "object";
  if (pointer == current.resource) return "resource";
  if (pointer == current.relative) return "relative";
  if (pointer == current.animation_zero.data()) return "animation0";
  if (pointer == current.animation_900.data()) return "animation900";
  if (pointer == current.animation_6900.data()) return "animation6900";
  if (pointer == current.sprite_3600.data()) return "sprite3600";
  if (pointer == current.sprite_5100.data()) return "sprite5100";
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (address == 0x004B4250U) return "map";
  if (address == 0x004B69B0U) return "sound";
  if (address == 0x004B1B18U) return "timing";
  return hex32(address);
}

inline std::uint64_t __cdecl capture_tile_origin(
    std::uint32_t coordinates) noexcept {
  const auto result = context().vector->origin;
  const auto object_high = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().receiver) >> 16U);
  context().events += "tile-origin:coordinate=" +
      hex32(coordinates & 0xFFFFU) + ":object-high=" +
      hex32((coordinates >> 16U) == object_high ? 1U : 0U) +
      ":result=" + hex64(result) + ";";
  return result;
}

inline std::uint16_t* __cdecl capture_relative_tile(
    std::uint16_t* output, std::uint32_t packed) noexcept {
  *output = static_cast<std::uint16_t>(context().vector->relative);
  context().relative = output;
  context().events += "relative-tile:packed=" + hex32(packed) +
      ":result=" + hex32(*output) + ";";
  return output;
}

inline std::uint8_t __fastcall capture_action_icon(
    const void* record, void*, std::uint32_t selected_class) noexcept {
  const auto result = static_cast<std::uint8_t>(context().vector->action_icon);
  context().events += "action-icon:" + label(record) + ":class=" +
      hex8(selected_class) + ":result=" + hex8(result) + ";";
  return result;
}

inline void __fastcall capture_reset_resource(void* resource, void*) noexcept {
  context().resource = static_cast<std::uint32_t*>(resource);
  context().resource[0] = 0x5A5A5A5AU;
  context().events += "reset-resource:" + label(resource) + ";";
}

inline std::uint32_t __fastcall capture_destroy_resource(
    void* resource) noexcept {
  context().events += "destroy-resource:" + label(resource) + ";";
  return 0x11223344U;
}

inline std::uint32_t __fastcall capture_refresh(void* object, void*) noexcept {
  context().events += "refresh-map:" + label(object) + ";";
  return 0xAABBCCDDU;
}

inline void __fastcall capture_refresh_action(void* object, void*) noexcept {
  context().events += "refresh-action-map:" + label(object) + ";";
}

inline void __fastcall capture_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  context().events += "deadline:" + label(timing) + ":amount=" +
      hex32(amount) + ";";
}

inline void __cdecl capture_wait() noexcept {
  context().events += "wait;";
}

inline std::uint32_t __fastcall capture_forwarded_refresh(
    void* object, void*) noexcept {
  context().events += "refresh-forwarded-map:" + label(object) + ";";
  return 0x55667788U;
}

inline bool __fastcall capture_open_resource(
    void* resource, void*, const char* path) noexcept {
  context().events += "open-resource:" + label(resource) + ":path=" +
      (path == nullptr ? std::string("null") : std::string(path)) + ";";
  return true;
}

inline std::uint32_t __fastcall capture_lookup(
    void* object, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  auto& current = context();
  void* result = nullptr;
  std::string container;
  const auto address = reinterpret_cast<std::uintptr_t>(object);
  if (address == 0x004AE4C8U) {
    container = "animation";
    if (offset == 0U) result = current.animation_zero.data();
    else if (offset == 0x900U) result = current.animation_900.data();
    else result = current.animation_6900.data();
  } else {
    container = "sprite";
    result = offset >= 0x5100U && (offset - 0x5100U) % 0x6300U == 0U
        ? static_cast<void*>(current.sprite_5100.data())
        : static_cast<void*>(current.sprite_3600.data());
  }
  current.events += "lookup:" + container + ":offset=" + hex32(offset) +
      ":first=" + hex32(first_index) + ":count=" + hex32(count) +
      ":result=" + label(result) + ";";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

inline std::uint32_t __fastcall capture_decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  context().events += "decode:" + label(resource) + ":index=" +
      hex32(static_cast<std::uint32_t>(index)) + ":output=" +
      label(output) + ";";
  return 0x1234U;
}

inline std::uint32_t __fastcall capture_close_resource(
    void* resource) noexcept {
  context().events += "close-resource:" + label(resource) + ";";
  return 0x5678U;
}

inline void __fastcall capture_sound(
    void* state, void*, std::int32_t sound, std::int32_t restart) noexcept {
  context().events += "sound:" + label(state) + ":sound=" +
      hex32(static_cast<std::uint32_t>(sound)) + ":restart=" +
      hex32(static_cast<std::uint32_t>(restart)) + ";";
}

inline void __cdecl capture_retain() noexcept {
  context().events += "retain;";
}

inline void __cdecl capture_release() noexcept {
  context().events += "release;";
}

inline void __cdecl capture_draw_tile(
    std::int32_t x, std::int32_t y) noexcept {
  context().events += "draw-tile:x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ";";
}

inline void __cdecl capture_render(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels) noexcept {
  context().events += "render:x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
      ":height=" + hex32(height) + ":class=" + hex8(unit_class) +
      ":pixels=" + label(pixels) + ";";
}

inline void __cdecl capture_copy(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  context().events += "copy:source=" + label(source) + ":destination=" +
      label(destination) + ":bytes=" + hex32(bytes) + ";";
}

inline void __fastcall capture_set_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  auto* const receiver = static_cast<std::uint8_t*>(object);
  receiver[0x0D] = static_cast<std::uint8_t>(
      receiver[0x0D] | static_cast<std::uint8_t>(bits));
  context().events += "set-bits:" + label(object) + ":bits=" +
      hex8(bits) + ";";
}

inline void __fastcall capture_clear_bits(
    void* object, void*, std::uint32_t bits) noexcept {
  auto* const receiver = static_cast<std::uint8_t*>(object);
  receiver[0x0D] = static_cast<std::uint8_t>(
      receiver[0x0D] & ~static_cast<std::uint8_t>(bits));
  context().events += "clear-bits:" + label(object) + ":bits=" +
      hex8(bits) + ";";
}

inline void __cdecl capture_tint(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t tint) noexcept {
  context().events += "tint:pixels=" + label(pixels) + ":width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":tint=" +
      hex8(tint) + ";";
}

inline void __cdecl capture_capture(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  context().events += "capture:x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":bitmap=" + label(bitmap) + ";";
}

inline void __cdecl capture_blend(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t blend_amount, std::int32_t mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept {
  context().events += "blend:width=" +
      hex32(static_cast<std::uint32_t>(width)) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":mask=" + label(mask) +
      ":source=" + label(source) + ":destination=" + label(destination) +
      ":amount=" + hex8(blend_amount) + ":mode=" +
      hex32(static_cast<std::uint32_t>(mode)) + ":palette=" +
      label(optional_palette) + ":factor=" + hex8(factor) + ";";
}

inline caocao::native::ActionFormAnimationDependencies dependencies() {
  return {
      &capture_tile_origin,
      &capture_relative_tile,
      &capture_action_icon,
      &capture_reset_resource,
      &capture_refresh,
      &capture_refresh_action,
      &capture_deadline,
      &capture_wait,
      &capture_forwarded_refresh,
      &capture_open_resource,
      &capture_lookup,
      &capture_decode,
      &capture_close_resource,
      &capture_sound,
      &capture_retain,
      &capture_draw_tile,
      &capture_render,
      &capture_release,
      &capture_copy,
      &capture_set_bits,
      &capture_clear_bits,
      &capture_tint,
      &capture_capture,
      &capture_blend,
      &capture_destroy_resource,
  };
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  std::array<std::uint8_t, 32> receiver{};
  receiver.fill(0xCCU);
  receiver[4] = static_cast<std::uint8_t>(vector.selected_class);
  receiver[6] = static_cast<std::uint8_t>(vector.coordinate_x);
  receiver[7] = static_cast<std::uint8_t>(vector.coordinate_y);
  receiver[0x0D] = static_cast<std::uint8_t>(vector.bit_initial);
  std::array<std::uint32_t, 0x41> resource{};
  std::uint16_t relative = 0U;
  current.receiver = receiver.data();
  current.resource = nullptr;
  current.relative = &relative;

  using namespace caocao::native;
  reset_action_form_animation_dependencies();
  action_form_animation_dependencies() = dependencies();
  animate_action_form_4419b6(
      receiver.data(), nullptr, static_cast<std::uint8_t>(vector.mode));
  reset_action_form_animation_dependencies();

  std::ostringstream object;
  object << std::hex << std::setfill('0');
  for (const auto byte : receiver) object << std::setw(2) << unsigned(byte);
  return "name=" + vector.name + " events=" + current.events +
      "object=" + object.str();
}

}  // namespace action_form_animation_test_support
