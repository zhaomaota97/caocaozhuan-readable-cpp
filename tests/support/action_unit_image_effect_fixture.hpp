#pragma once

#include <caocao/native/action_unit_image_effect.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_image_effect_test_support {

struct Vector {
  std::string name;
  std::uint32_t effect = 0U;
  std::uint32_t unit_image = 0U;
  std::uint32_t item_image = 0U;
  std::uint32_t action_class = 0U;
  std::uint32_t appended_unit = 0U;
  std::uint32_t coordinate_a = 0U;
  std::uint32_t coordinate_b = 0U;
  std::uint64_t origin_a = 0U;
  std::uint64_t origin_b = 0U;
  std::uint32_t relative_a = 0U;
  std::uint32_t relative_b = 0U;
  std::uint32_t action_icon = 0U;
};

inline std::uint32_t parse_hex(std::uint64_t value) {
  return static_cast<std::uint32_t>(value);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::array<std::string, 12> fields{};
    Vector vector{};
    if (!(row >> vector.name)) continue;
    bool valid = true;
    for (auto& field : fields) valid = valid && static_cast<bool>(row >> field);
    if (!valid) continue;
    vector.effect = parse_hex(std::stoull(fields[0], nullptr, 16));
    vector.unit_image = parse_hex(std::stoull(fields[1], nullptr, 16));
    vector.item_image = parse_hex(std::stoull(fields[2], nullptr, 16));
    vector.action_class = parse_hex(std::stoull(fields[3], nullptr, 16));
    vector.appended_unit = parse_hex(std::stoull(fields[4], nullptr, 16));
    vector.coordinate_a = parse_hex(std::stoull(fields[5], nullptr, 16));
    vector.coordinate_b = parse_hex(std::stoull(fields[6], nullptr, 16));
    vector.origin_a = std::stoull(fields[7], nullptr, 16);
    vector.origin_b = std::stoull(fields[8], nullptr, 16);
    vector.relative_a = parse_hex(std::stoull(fields[9], nullptr, 16));
    vector.relative_b = parse_hex(std::stoull(fields[10], nullptr, 16));
    vector.action_icon = parse_hex(std::stoull(fields[11], nullptr, 16));
    result.push_back(vector);
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(2)
         << (value & 0xFFU);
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
  std::uint8_t* object = nullptr;
  std::array<std::uint8_t, 16>* record_a = nullptr;
  std::array<std::uint8_t, 16>* record_b = nullptr;
  void* resource = nullptr;
  std::uint16_t relative_a = 0U;
  std::uint16_t relative_b = 0U;
  std::array<std::uint8_t, 0x1000> image0{};
  std::array<std::uint8_t, 0x1000> image900{};
  std::array<std::uint8_t, 0x1000> image6900{};
  std::array<std::uint8_t, 0x1000> image7200{};
  std::array<std::uint8_t, 0x1000> image8d00{};
  std::array<std::uint8_t, 0x1000> sprite{};
  std::uint32_t relative_count = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string label(const void* pointer) {
  auto& current = context();
  if (pointer == nullptr) return "null";
  if (pointer == current.object) return "object";
  if (pointer == current.record_a) return "record-a";
  if (pointer == current.record_b) return "record-b";
  if (pointer == current.resource) return "resource";
  if (pointer == current.image0.data()) return "image0";
  if (pointer == current.image900.data()) return "image900";
  if (pointer == current.image6900.data()) return "image6900";
  if (pointer == current.image7200.data()) return "image7200";
  if (pointer == current.image8d00.data()) return "image8d00";
  if (pointer == current.sprite.data()) return "sprite";
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (value == 0x004AE4C8U) return "image-container";
  if (value == 0x004AAB80U) return "sprite-container";
  if (value == 0x004917B0U) return "effect-scene";
  if (value == 0x004B69B0U) return "sound";
  if (value == 0x004B1B18U) return "timing";
  return hex32(value);
}

template <typename T>
T load_value(const void* object, std::size_t offset) {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void __fastcall capture_reset(void* resource, void*) {
  context().resource = resource;
  context().events += "reset:" + label(resource) + ";";
}

inline bool __fastcall capture_open(
    void* resource, void*, const char* path) {
  context().events += "open:" + label(resource) + ":path=" + path + ";";
  return true;
}

inline std::uint32_t __fastcall capture_decode(
    void* resource, void*, std::int32_t index, void* output) {
  context().events += "decode:" + label(resource) + ":index=" +
      hex32(static_cast<std::uint32_t>(index)) + ":output=" +
      label(output) + ";";
  return 1U;
}

inline std::uint32_t __fastcall capture_close(void* resource) {
  context().events += "close:" + label(resource) + ";";
  return 1U;
}

inline std::uint32_t __fastcall capture_lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) {
  auto& current = context();
  void* result = nullptr;
  if (container == reinterpret_cast<void*>(0x004AAB80U)) {
    result = current.sprite.data();
  } else if (offset == 0U) {
    result = current.image0.data();
  } else if (offset == 0x900U) {
    result = current.image900.data();
  } else if (offset == 0x6900U) {
    result = current.image6900.data();
  } else if (offset == 0x7200U) {
    result = current.image7200.data();
  } else if (offset == 0x8D00U) {
    result = current.image8d00.data();
  }
  current.events += "lookup:container=" + label(container) + ":offset=" +
      hex32(offset) + ":first=" + hex32(first_index) + ":count=" +
      hex32(count) + ":result=" + label(result) + ";";
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(result));
}

inline std::uint8_t __fastcall capture_icon(
    const void* record, void*, std::uint32_t unit_class) {
  const auto result = static_cast<std::uint8_t>(context().vector->action_icon);
  context().events += "icon:" + label(record) + ":class=" +
      hex8(unit_class) + ":result=" + hex8(result) + ";";
  return result;
}

inline std::uintptr_t __fastcall capture_coordinates(
    const void* record, void*) {
  auto& current = context();
  const auto* address = reinterpret_cast<const std::uint8_t*>(record) + 6U;
  current.events += "coordinates:" + label(record) + ":value=" +
      hex8(address[0]) + hex8(address[1]) + ";";
  return reinterpret_cast<std::uintptr_t>(address);
}

inline std::uint64_t __cdecl capture_origin(std::uint16_t coordinate) {
  const auto first = coordinate == static_cast<std::uint16_t>(
      context().vector->coordinate_a);
  const auto result = first ? context().vector->origin_a
                            : context().vector->origin_b;
  context().events += "origin:coordinate=" + hex32(coordinate) +
      ":result=" + hex64(result) + ";";
  return result;
}

inline std::uint16_t* __cdecl capture_relative(
    std::uint16_t* output, std::uint32_t packed) {
  auto& current = context();
  const auto value = current.relative_count++ == 0U
      ? current.vector->relative_a : current.vector->relative_b;
  *output = static_cast<std::uint16_t>(value);
  current.events += "relative:coordinate=" + hex32(packed & 0xFFFFU) +
      ":result=" + hex32(*output) + ";";
  return output;
}

inline std::uint8_t* __cdecl capture_copy_prefix(
    std::uint8_t* destination, const std::uint8_t* source) {
  destination[0] = source[0];
  destination[1] = source[1];
  context().events += "copy-prefix:value=" + hex8(destination[0]) +
      hex8(destination[1]) + ";";
  return destination;
}

inline void __fastcall capture_refresh(void* record, void*) {
  context().events += "refresh:" + label(record) + ";";
}

inline void __cdecl capture_retain() { context().events += "retain;"; }
inline void __cdecl capture_release() { context().events += "release;"; }

inline void __cdecl capture_draw_tile(std::int32_t x, std::int32_t y) {
  context().events += "draw-tile:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ";";
}

inline void __cdecl capture_render(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_class,
    const std::uint8_t* pixels) {
  context().events += "render:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" + hex32(height) + ":class=" +
      hex8(unit_class) + ":pixels=" + label(pixels) + ";";
}

inline void __cdecl capture_surface(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) {
  context().events += "capture:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":bitmap=" +
      label(bitmap) + ";";
}

inline void __cdecl capture_blend(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t amount, std::int32_t mode,
    const std::uint8_t* palette, std::uint8_t factor) {
  context().events += "blend:width=" + hex32(width) + ":height=" +
      hex32(height) + ":mask=" + label(mask) + ":source=" +
      label(source) + ":destination=" + label(destination) + ":amount=" +
      hex8(amount) + ":mode=" + hex32(mode) + ":palette=" +
      label(palette) + ":factor=" + hex8(factor) + ";";
}

inline void __cdecl capture_offset(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t state) {
  context().events += "offset:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" +
      hex32(static_cast<std::uint32_t>(height)) + ":bitmap=" +
      label(bitmap) + ":state=" + hex32(state) + ";";
}

inline void __fastcall capture_deadline(
    void* timing, void*, std::uint32_t amount) {
  context().events += "deadline:" + label(timing) + ":amount=" +
      hex32(amount) + ";";
}

inline void __cdecl capture_wait() { context().events += "wait;"; }

inline void __fastcall capture_sound(
    void* state, void*, std::int32_t sound, std::int32_t restart) {
  context().events += "sound:" + label(state) + ":sound=" +
      hex32(static_cast<std::uint32_t>(sound)) + ":restart=" +
      hex32(static_cast<std::uint32_t>(restart)) + ";";
}

inline std::uint32_t __cdecl capture_load(
    void* scene, const char* path, std::uint32_t index,
    std::uint32_t output, std::uint32_t limit) {
  context().events += "load:" + label(scene) + ":path=" + path + ":index=" +
      hex8(index) + ":output=" + label(reinterpret_cast<void*>(output)) +
      ":limit=" + hex32(limit) + ";";
  return 1U;
}

inline std::uint8_t __fastcall capture_add(
    void* scene, void*, std::uint32_t unit_index) {
  context().events += "add:" + label(scene) + ":unit=" + hex8(unit_index) +
      ";";
  return 1U;
}

inline void __fastcall capture_present(
    void* scene, void*, std::uint32_t render_context,
    std::uint32_t finalize) {
  context().events += "present:" + label(scene) + ":context=" +
      hex32(render_context) + ":finalize=" + hex32(finalize) + ";";
}

inline void __fastcall capture_destroy(void* scene, void*) {
  context().events += "destroy:" + label(scene) + ";";
}

constexpr caocao::native::ActionUnitImageEffectDependencies dependencies = {
    &capture_reset,
    &capture_open,
    &capture_decode,
    &capture_close,
    &capture_lookup,
    &capture_icon,
    &capture_coordinates,
    &capture_origin,
    &capture_relative,
    &capture_copy_prefix,
    &capture_refresh,
    &capture_retain,
    &capture_draw_tile,
    &capture_render,
    &capture_surface,
    &capture_blend,
    &capture_offset,
    &capture_release,
    &capture_deadline,
    &capture_wait,
    &capture_sound,
    &capture_load,
    &capture_add,
    &capture_present,
    &capture_destroy,
};

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = Context{};
  current.vector = &vector;
  std::array<std::uint8_t, 0x20> object{};
  object.fill(0xCCU);
  std::array<std::uint8_t, 16> record_a{};
  std::array<std::uint8_t, 16> record_b{};
  record_a.fill(0xAAU);
  record_b.fill(0xBBU);
  record_a[6] = static_cast<std::uint8_t>(vector.coordinate_a);
  record_a[7] = static_cast<std::uint8_t>(vector.coordinate_a >> 8U);
  record_b[6] = static_cast<std::uint8_t>(vector.coordinate_b);
  record_b[7] = static_cast<std::uint8_t>(vector.coordinate_b >> 8U);
  const auto address_a = reinterpret_cast<std::uintptr_t>(record_a.data());
  const auto address_b = reinterpret_cast<std::uintptr_t>(record_b.data());
  std::memcpy(object.data() + 4U, &address_a, sizeof(address_a));
  std::memcpy(object.data() + 8U, &address_b, sizeof(address_b));
  object[0] = static_cast<std::uint8_t>(vector.item_image);
  object[2] = static_cast<std::uint8_t>(vector.action_class);
  object[3] = static_cast<std::uint8_t>(vector.appended_unit);
  current.object = object.data();
  current.record_a = &record_a;
  current.record_b = &record_b;

  caocao::native::reset_action_unit_image_effect_dependencies();
  caocao::native::action_unit_image_effect_dependencies() = dependencies;
  caocao::native::show_action_unit_image_effect(
      object.data(), nullptr, static_cast<char>(vector.effect));
  caocao::native::reset_action_unit_image_effect_dependencies();
  object[4] = object[5] = object[6] = object[7] = 0U;
  object[8] = object[9] = object[10] = object[11] = 0U;

  std::ostringstream bytes;
  bytes << std::hex << std::setfill('0');
  for (const auto byte : object) bytes << std::setw(2) << unsigned(byte);
  return "name=" + vector.name + " events=" + current.events +
      "object=" + bytes.str();
}

}  // namespace action_unit_image_effect_test_support
