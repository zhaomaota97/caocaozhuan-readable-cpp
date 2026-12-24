#pragma once

#include <caocao/native/prepare_action_choice_presentation.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <initializer_list>
#include <sstream>
#include <string>
#include <vector>

namespace prepare_action_choice_presentation_test_support {

using namespace caocao::native;

constexpr std::size_t kObjectSize = 0x4B0U;
constexpr std::uint32_t kImageHandle = 0x13579BDFU;

struct Vector {
  std::string name;
  std::uint8_t action_class = 0U;
  std::uint8_t source = 0U;
  std::uint8_t restore_source_byte = 0U;
  std::array<std::uint8_t, 3> slots{};
  std::array<std::uint8_t, 3> selectors{};
  std::array<std::uint32_t, 3> attacks{};
  std::array<std::uint32_t, 3> heights{};
  std::array<std::uint32_t, 3> scores{};
  std::uint8_t scene_frame = 0U;
  std::array<std::uint32_t, 6> metrics{};
  std::array<std::uint32_t, 3> movements{};
  std::array<std::uint32_t, 3> classes{};
  std::uint32_t marker = 0U;
  std::uint32_t byte_5_zero = 0U;
  std::uint8_t binding = 0U;
  std::uint32_t image_visible = 0U;
  std::uint16_t coordinate = 0U;
  std::uint64_t tile_origin = 0U;
  std::uint16_t relative = 0U;
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty() || text == "-") return 0U;
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0U;
  while (true) {
    const auto end = line.find('\t', start);
    fields.push_back(line.substr(start, end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream input(path);
  std::string line;
  std::getline(input, line);
  std::vector<Vector> result;
  while (std::getline(input, line)) {
    if (line.empty()) continue;
    const auto fields = split(line);
    if (fields.size() != 40U) continue;
    Vector vector;
    vector.name = fields[0];
    vector.action_class = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.source = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.restore_source_byte =
        static_cast<std::uint8_t>(parse_hex(fields[3]));
    for (std::size_t index = 0U; index < 3U; ++index) {
      vector.slots[index] = static_cast<std::uint8_t>(parse_hex(fields[4 + index]));
      vector.selectors[index] =
          static_cast<std::uint8_t>(parse_hex(fields[7 + index]));
      vector.attacks[index] = parse_hex(fields[10 + index]);
      vector.heights[index] = parse_hex(fields[13 + index]);
      vector.scores[index] = parse_hex(fields[16 + index]);
    }
    vector.scene_frame = static_cast<std::uint8_t>(parse_hex(fields[19]));
    for (std::size_t index = 0U; index < 6U; ++index) {
      vector.metrics[index] = parse_hex(fields[20 + index]);
    }
    for (std::size_t index = 0U; index < 3U; ++index) {
      vector.movements[index] = parse_hex(fields[26 + index]);
      vector.classes[index] = parse_hex(fields[29 + index]);
    }
    vector.marker = parse_hex(fields[32]);
    vector.byte_5_zero = parse_hex(fields[33]);
    vector.binding = static_cast<std::uint8_t>(parse_hex(fields[34]));
    vector.image_visible = parse_hex(fields[35]);
    vector.coordinate = static_cast<std::uint16_t>(parse_hex(fields[36]));
    vector.tile_origin = static_cast<std::uint64_t>(parse_hex(fields[37])) |
        (static_cast<std::uint64_t>(parse_hex(fields[38])) << 32U);
    vector.relative = static_cast<std::uint16_t>(parse_hex(fields[39]));
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return output.str();
}

inline std::string hex16(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(4) << (value & 0xFFFFU);
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::string hex64(std::uint64_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << static_cast<std::uint32_t>(value >> 32U)
         << std::setw(8) << static_cast<std::uint32_t>(value);
  return output.str();
}

inline std::uint32_t pointer_value(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, kObjectSize> object{};
  std::uint16_t coordinates = 0U;
  std::size_t metric_index = 0U;
  std::size_t movement_index = 0U;
  std::size_t class_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline void __fastcall method(void* object, void*) noexcept {
  const auto* address = reinterpret_cast<const void*>(object);
  event(std::string("method:") +
        (address == context().object.data() ? "object" :
                                                hex32(pointer_value(object))));
}

inline std::uint8_t __fastcall scene_frame_counter(const void* object, void*) noexcept {
  event("scene-frame:" + hex32(pointer_value(object)) + ':' +
        hex8(context().vector->scene_frame));
  return context().vector->scene_frame;
}

inline void __fastcall advance_scene_frame(void* object, void*) noexcept {
  event("advance-frame:" + hex32(pointer_value(object)));
}

inline void __fastcall select_action(
    void* object, void*, std::uint32_t action, std::uint32_t mode) noexcept {
  event("select:" + hex32(pointer_value(object)) + ':' + hex8(action) + ':' +
        hex32(mode));
}

inline void __cdecl indicator(std::uint32_t kind, std::uint8_t action) noexcept {
  event("indicator:" + hex8(kind) + ':' + hex8(action));
}

inline std::uint32_t __fastcall action_metric(const void* object, void*) noexcept {
  auto& current = context();
  const auto index = std::min(current.metric_index,
                              current.vector->metrics.size() - 1U);
  const auto value = current.vector->metrics[index];
  ++current.metric_index;
  event("metric:" + hex32(pointer_value(object)) + ':' + hex32(value));
  return value;
}

inline void __fastcall clear_action_status(
    void* object, void*, std::uint32_t value) noexcept {
  event("clear:" + hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall acquire_image_handle(
    void* object, void*, std::uint32_t first, std::uint32_t second,
    std::uint32_t kind) noexcept {
  event("image-handle:" + hex32(pointer_value(object)) + ':' + hex32(first) +
        ':' + hex32(second) + ':' + hex32(kind));
  return kImageHandle;
}

inline void __fastcall load_action_image(
    void* object, void*, const char* resource, std::uint32_t index,
    std::uint32_t handle, std::uint32_t limit) noexcept {
  event("image-load:" + hex32(pointer_value(object)) + ':' + resource + ':' +
        hex8(index) + ':' + hex32(handle) + ':' + hex32(limit));
}

inline std::uint32_t __fastcall image_available(
    const void* object, void*, std::uint8_t action) noexcept {
  const auto value = context().vector->image_visible;
  event("image-available:" + hex32(pointer_value(object)) + ':' + hex8(action) +
        ':' + hex32(value));
  return value;
}

inline void __fastcall render_image(
    void* object, void*, std::uint32_t context_value,
    std::uint32_t finalize) noexcept {
  event("image-render:" + hex32(pointer_value(object)) + ':' +
        hex32(context_value) + ':' + hex32(finalize));
}

inline void __fastcall finalize_image(void* object, void*) noexcept {
  event("image-finalize:" + hex32(pointer_value(object)));
}

inline std::uint16_t* __fastcall action_coordinates(
    const void* record, void*) noexcept {
  auto& current = context();
  current.coordinates = current.vector->coordinate;
  event("coordinates:" + hex32(pointer_value(record)));
  return &current.coordinates;
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t coordinates) noexcept {
  const auto value = context().vector->tile_origin;
  event("tile-origin:" + hex16(coordinates) + ':' + hex64(value));
  return value;
}

inline void __cdecl camera_coordinate(
    std::uint16_t* output, std::uint16_t coordinates) noexcept {
  const auto value = context().vector->relative;
  event("camera-coordinate:" + hex16(coordinates) + ':' + hex16(value));
  *output = value;
}

inline void __cdecl no_arg() noexcept { event("no-arg"); }

inline void __cdecl draw_action_tile(
    std::uint32_t x, std::uint32_t y) noexcept {
  event("draw-tile:" + hex8(x) + ':' + hex8(y));
}

inline void __cdecl draw_unit_image(
    std::uint32_t low, std::uint32_t high, std::uint32_t action) noexcept {
  event("draw-unit:" + hex32(low) + ':' + hex32(high) + ':' + hex8(action));
}

inline void __fastcall set_timing_deadline(
    void* object, void*, std::uint32_t value) noexcept {
  event("deadline:" + hex32(pointer_value(object)) + ':' + hex32(value));
}

inline void __cdecl draw_unit_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t fifth, std::uint32_t sixth,
    std::uint32_t score, std::int32_t restore) noexcept {
  event("card:" + hex8(unit) + ':' + hex8(mode) + ':' +
        hex32(static_cast<std::uint32_t>(attack)) + ':' +
        hex32(static_cast<std::uint32_t>(movement)) + ':' + hex32(fifth) +
        ':' + hex32(sixth) + ':' + hex32(score) + ':' +
        hex32(static_cast<std::uint32_t>(restore)));
}

inline void __fastcall cap_attack(
    void* object, void*, std::uint32_t value) noexcept {
  event("cap-attack:" + hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall movement_value(const void* object, void*) noexcept {
  auto& current = context();
  const auto index = std::min(current.movement_index,
                              current.vector->movements.size() - 1U);
  const auto value = current.vector->movements[index];
  ++current.movement_index;
  event("movement:" + hex32(pointer_value(object)) + ':' + hex32(value));
  return value;
}

inline void __fastcall cap_movement(
    void* object, void*, std::uint32_t value) noexcept {
  event("cap-move:" + hex32(pointer_value(object)) + ':' + hex32(value));
}

inline std::uint32_t __fastcall action_class(
    const void* object, void*) noexcept {
  auto& current = context();
  const auto index = std::min(current.class_index,
                              current.vector->classes.size() - 1U);
  const auto value = current.vector->classes[index];
  ++current.class_index;
  event("class:" + hex32(pointer_value(object)) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __fastcall has_marker(
    const void* object, void*, std::uint32_t marker) noexcept {
  const auto value = context().vector->marker;
  event("marker:" + hex32(pointer_value(object)) + ':' + hex8(marker) + ':' +
        hex32(value));
  return value;
}

inline std::uint32_t __fastcall unit_byte_5_is_zero(
    const void* object, void*) noexcept {
  const auto value = context().vector->byte_5_zero;
  event("byte5-zero:" + hex32(pointer_value(object)) + ':' + hex32(value));
  return value;
}

inline std::uint8_t __fastcall configuration_binding(
    const void* object, void*, std::uint32_t value) noexcept {
  const auto result = context().vector->binding;
  event("binding:" + hex32(pointer_value(object)) + ':' + hex32(value) + ':' +
        hex8(result));
  return result;
}

inline std::uint32_t __fastcall dispatch_sound(
    void* object, void*, std::uint8_t sound, std::uint8_t action,
    std::int32_t zero, std::int32_t restart) noexcept {
  event("sound:" + hex32(pointer_value(object)) + ':' + hex8(sound) + ':' +
        hex8(action) + ':' + hex32(static_cast<std::uint32_t>(zero)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
  return 1U;
}

inline void __fastcall set_action_score(
    void* object, void*, std::uint32_t mode, std::int32_t score) noexcept {
  event("score:" + hex32(pointer_value(object)) + ':' + hex32(mode) + ':' +
        hex32(static_cast<std::uint32_t>(score)));
}

inline void __cdecl toggle_action_selection(std::uint32_t action) noexcept {
  event("toggle:" + hex32(action));
}

inline void store_u32(
    std::array<std::uint8_t, kObjectSize>& object, std::size_t offset,
    std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.metric_index = 0U;
  current.movement_index = 0U;
  current.class_index = 0U;
  current.events.clear();
  current.object.fill(0xA5U);
  current.object[0x00U] = vector.action_class;
  current.object[0x01U] = vector.source;
  current.object[0x2CAU] = vector.restore_source_byte;
  for (std::size_t index = 0U; index < 0x74U; ++index) {
    current.object[0x0DU + index] = 0xFFU;
  }
  for (std::size_t index = 0U; index < vector.slots.size(); ++index) {
    current.object[0x0DU + index] = vector.slots[index];
    current.object[0x255U + index] = vector.selectors[index];
    store_u32(current.object, 0x84U + index * 4U, vector.attacks[index]);
    store_u32(current.object, 0x88U + index * 4U, vector.heights[index]);
    store_u32(current.object, 0x2D8U + index * 4U, vector.scores[index]);
  }

  action_choice_presentation_dependencies() = {
      &method,
      &scene_frame_counter,
      &advance_scene_frame,
      &method,
      &select_action,
      &indicator,
      &indicator,
      &action_metric,
      &clear_action_status,
      &acquire_image_handle,
      &load_action_image,
      &image_available,
      &render_image,
      &finalize_image,
      &action_coordinates,
      &tile_origin,
      &camera_coordinate,
      &no_arg,
      &draw_action_tile,
      &draw_unit_image,
      &no_arg,
      &set_timing_deadline,
      &no_arg,
      &draw_unit_card,
      &cap_attack,
      &movement_value,
      &cap_movement,
      &action_class,
      &has_marker,
      &unit_byte_5_is_zero,
      &configuration_binding,
      &dispatch_sound,
      &set_action_score,
      &toggle_action_selection,
  };
  prepare_action_choice_presentation(current.object.data(), nullptr);
  reset_action_choice_presentation_dependencies();
  return "name=" + vector.name + " events=" + current.events +
         "state:c=" + hex8(current.object[0x0CU]);
}

}  // namespace prepare_action_choice_presentation_test_support
