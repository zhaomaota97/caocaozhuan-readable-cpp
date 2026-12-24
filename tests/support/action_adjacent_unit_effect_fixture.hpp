#pragma once

#include <caocao/native/action_adjacent_unit_effect.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_adjacent_unit_effect_test_support {

constexpr std::uint32_t kImageBase = 0xA0000000U;
constexpr std::uint32_t kImageContainer = 0x004AE4C8U;
constexpr std::uint32_t kMapState = 0x004B4250U;
constexpr std::uint32_t kTimingState = 0x004B1B18U;

struct Vector {
  std::string name;
  std::uint32_t source_x{0};
  std::uint32_t source_y{0};
  std::uint32_t source_group{0};
  std::uint64_t origin{0};
  std::uint16_t relative{0};
  std::uint32_t action_icon{0};
  std::uint32_t unit_class{0};
  std::array<std::uint16_t, 8> neighbors{};
  std::array<std::uint8_t, 8> occupants{};
  std::array<std::uint8_t, 8> classes{};
  std::array<std::uint8_t, 8> groups{};
  std::array<std::uint8_t, 8> configurations{};
};

inline std::vector<std::string> split(
    const std::string& line, char separator) {
  std::vector<std::string> result;
  std::size_t start = 0U;
  for (;;) {
    const auto position = line.find(separator, start);
    result.push_back(line.substr(start, position - start));
    if (position == std::string::npos) return result;
    start = position + 1U;
  }
}

inline std::uint32_t parse_hex(const std::string& text) {
  return text.empty() ? 0U : static_cast<std::uint32_t>(
      std::stoul(text, nullptr, 16));
}

inline std::uint64_t parse_hex64(const std::string& text) {
  return text.empty() ? 0U : static_cast<std::uint64_t>(
      std::stoull(text, nullptr, 16));
}

inline std::array<std::uint8_t, 8> parse_bytes(const std::string& text) {
  std::array<std::uint8_t, 8> result{};
  for (std::size_t index = 0U; index < result.size(); ++index) {
    result[index] = static_cast<std::uint8_t>(parse_hex(
        text.substr(index * 2U, 2U)));
  }
  return result;
}

inline std::array<std::uint16_t, 8> parse_words(const std::string& text) {
  std::array<std::uint16_t, 8> result{};
  for (std::size_t index = 0U; index < result.size(); ++index) {
    result[index] = static_cast<std::uint16_t>(parse_hex(
        text.substr(index * 4U, 4U)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() != 13U) continue;
    Vector vector{};
    vector.name = fields[0];
    vector.source_x = parse_hex(fields[1]);
    vector.source_y = parse_hex(fields[2]);
    vector.source_group = parse_hex(fields[3]);
    vector.origin = parse_hex64(fields[4]);
    vector.relative = static_cast<std::uint16_t>(parse_hex(fields[5]));
    vector.action_icon = parse_hex(fields[6]);
    vector.unit_class = parse_hex(fields[7]);
    vector.neighbors = parse_words(fields[8]);
    vector.occupants = parse_bytes(fields[9]);
    vector.classes = parse_bytes(fields[10]);
    vector.groups = parse_bytes(fields[11]);
    vector.configurations = parse_bytes(fields[12]);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << (value & 0xFFU);
  return stream.str();
}

inline std::string hex16(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(4) << (value & 0xFFFFU);
  return stream.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex64(std::uint64_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(16) << value;
  return stream.str();
}

struct Context {
  const Vector* vector = nullptr;
  std::array<std::uint8_t, 0x24> source{};
  std::vector<std::uint8_t> targets;
  std::array<std::uint8_t, 2> coordinates{};
  std::array<std::uint32_t, 0x41> resource{};
  const void* active_resource = nullptr;
  std::uint32_t current_direction{0};
  std::array<std::int16_t, 0x100> direction_for_unit{};
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string unit_label(const void* pointer) {
  auto& state = context();
  if (pointer == state.source.data()) return "source";
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(state.targets.data());
  if (address >= base && address < base + state.targets.size()) {
    return "unit" + hex8(static_cast<std::uint32_t>((address - base) / 0x24U));
  }
  return hex32(static_cast<std::uint32_t>(address));
}

inline std::string label(const void* pointer) {
  if (pointer == nullptr) return "null";
  auto& state = context();
  if (pointer == state.resource.data() || pointer == state.active_resource) {
    return "resource";
  }
  if (pointer == state.coordinates.data()) return "coordinates";
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  if (address == kImageContainer) return "image-container";
  if (address == kMapState) return "map";
  if (address == kTimingState) return "timing";
  if (address >= kImageBase && address < kImageBase + 0x8000U) {
    return "image" + hex16(address - kImageBase);
  }
  return unit_label(pointer);
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::uint32_t record_index(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().targets.data());
  return static_cast<std::uint32_t>((address - base) / 0x24U);
}

inline std::uintptr_t __fastcall capture_record_coordinates(
    const void* source, void*) noexcept {
  event("record-coordinates:" + unit_label(source));
  return reinterpret_cast<std::uintptr_t>(
      static_cast<const std::uint8_t*>(source) + 6U);
}

inline std::uint8_t* __fastcall capture_set_coordinates(
    std::uint8_t* coordinates, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  coordinates[0] = static_cast<std::uint8_t>(first);
  coordinates[1] = static_cast<std::uint8_t>(second);
  event("set:" + hex8(first) + ":" + hex8(second));
  return coordinates;
}

inline std::uint8_t* __cdecl capture_neighbor_coordinates(
    const std::uint8_t* source, std::uint32_t direction) noexcept {
  auto& state = context();
  const auto packed = state.vector->neighbors[direction & 7U];
  state.coordinates[0] = static_cast<std::uint8_t>(packed);
  state.coordinates[1] = static_cast<std::uint8_t>(packed >> 8U);
  state.current_direction = direction & 7U;
  event("neighbor:" + hex8(direction) + ":" + hex16(packed));
  return state.coordinates.data();
}

inline std::uint8_t* __fastcall capture_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  destination[0] = source[0];
  destination[1] = source[1];
  event("copy-coordinates:" + hex8(source[0]) + ":" + hex8(source[1]));
  return destination;
}

inline std::uint8_t __cdecl capture_occupant(
    const std::uint8_t* coordinates) noexcept {
  const auto value = context().vector->occupants[context().current_direction];
  event("occupant:" + hex8(coordinates[0]) + ":" + hex8(coordinates[1]) +
        ":" + hex8(value));
  return value;
}

inline std::uint8_t* __cdecl capture_unit_record(std::uint32_t index) noexcept {
  context().direction_for_unit[index & 0xFFU] = static_cast<std::int16_t>(
      context().current_direction);
  return context().targets.data() + (index & 0xFFU) * 0x24U;
}

inline std::uint32_t __fastcall capture_action_class(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto direction = context().direction_for_unit[index & 0xFFU];
  const auto value = context().vector->classes[direction & 7U];
  event("class:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline bool __fastcall capture_same_group(
    const void* record, void*) noexcept {
  if (record == context().source.data()) {
    const auto value = context().vector->source_group != 0U;
    event("group:source:" + hex8(value));
    return value;
  }
  const auto index = record_index(record);
  const auto direction = context().direction_for_unit[index & 0xFFU];
  const auto value = context().vector->groups[direction & 7U] != 0U;
  event("group:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline std::uint8_t __fastcall capture_configuration(
    const void* record, void*) noexcept {
  const auto index = record_index(record);
  const auto direction = context().direction_for_unit[index & 0xFFU];
  const auto value = context().vector->configurations[direction & 7U];
  event("configuration:" + hex8(index) + ":" + hex8(value));
  return value;
}

inline void __fastcall capture_reset_resource(void* resource, void*) noexcept {
  context().active_resource = resource;
  static_cast<std::uint32_t*>(resource)[0] = 0U;
  event("reset:" + label(resource));
}

inline bool __fastcall capture_open_resource(
    void* resource, void*, const char* path) noexcept {
  event("open:" + label(resource) + ":" + path);
  return true;
}

inline std::uint32_t __fastcall capture_container(
    void* container, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  event("container:" + label(container) + ":" + hex16(offset) + ":" +
        hex8(first) + ":" + hex8(count));
  return kImageBase + offset;
}

inline std::uint32_t __fastcall capture_decode(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  event("decode:" + label(resource) + ":" + hex8(index) + ":" +
        label(output));
  return 0x900U;
}

inline std::uint8_t __fastcall capture_unit_class(
    const void* record, void*) noexcept {
  event("unit-class:" + unit_label(record) + ":" +
        hex8(context().vector->unit_class));
  return static_cast<std::uint8_t>(context().vector->unit_class);
}

inline std::uint8_t __fastcall capture_icon(
    const std::uint32_t* record, void*, std::uint32_t unit_class) noexcept {
  event("icon:" + unit_label(record) + ":" + hex8(unit_class) + ":" +
        hex8(context().vector->action_icon));
  return static_cast<std::uint8_t>(context().vector->action_icon);
}

inline std::uint32_t __fastcall capture_close_resource(
    std::uint32_t* resource) noexcept {
  event("close:" + label(resource));
  return 0U;
}

inline void __cdecl capture_reverse(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  event("reverse:" + hex8(width) + ":" + hex8(rows) + ":" +
        label(reinterpret_cast<const void*>(source)) + ":" +
        label(reinterpret_cast<const void*>(destination)));
}

inline void __cdecl capture_copy_image(
    const void* source, void* destination, std::uint32_t bytes) noexcept {
  event("copy-image:" + label(source) + ":" + label(destination) + ":" +
        hex32(bytes));
}

inline void __fastcall capture_origin(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  event("origin:" + label(map) + ":" + hex8(x) + ":" + hex8(y));
}

inline std::uint64_t __cdecl capture_tile_origin(
    std::uint16_t coordinates) noexcept {
  const auto value = context().vector->origin;
  event("tile-origin:" + hex16(coordinates) + ":" + hex64(value));
  return value;
}

inline std::uint16_t* __cdecl capture_relative(
    std::uint16_t* output, std::uint32_t packed) noexcept {
  *output = context().vector->relative;
  event("relative:" + hex16(packed) + ":" + hex16(*output));
  return output;
}

inline void __cdecl capture_retain() noexcept { event("retain"); }

inline void __cdecl capture_draw(std::int32_t x, std::int32_t y) noexcept {
  event("draw:" + hex8(static_cast<std::uint32_t>(x)) + ":" +
        hex8(static_cast<std::uint32_t>(y)));
}

inline void __cdecl capture_render(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit, const std::uint8_t* pixels) noexcept {
  event("render:" + hex32(static_cast<std::uint32_t>(x)) + ":" +
        hex32(static_cast<std::uint32_t>(y)) + ":" + hex8(width) + ":" +
        hex8(height) + ":" + hex8(unit) + ":" + label(pixels));
}

inline void __cdecl capture_release() noexcept { event("release"); }

inline void __fastcall capture_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  event("deadline:" + label(timing) + ":" + hex32(amount));
}

inline void __cdecl capture_wait() noexcept { event("wait"); }

inline std::uint32_t __fastcall capture_destroy(
    std::uint32_t* resource) noexcept {
  event("destroy:" + label(resource));
  return 0U;
}

inline caocao::native::ActionAdjacentUnitEffectDependencies dependencies() {
  return {
      &capture_record_coordinates,
      &capture_set_coordinates,
      &capture_neighbor_coordinates,
      &capture_copy_coordinates,
      &capture_occupant,
      &capture_unit_record,
      &capture_action_class,
      &capture_same_group,
      &capture_configuration,
      &capture_reset_resource,
      &capture_open_resource,
      &capture_container,
      &capture_decode,
      &capture_unit_class,
      &capture_icon,
      &capture_close_resource,
      &capture_reverse,
      &capture_copy_image,
      &capture_origin,
      &capture_tile_origin,
      &capture_relative,
      &capture_retain,
      &capture_draw,
      &capture_render,
      &capture_release,
      &capture_deadline,
      &capture_wait,
      &capture_destroy,
  };
}

inline std::string run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.source.fill(0);
  state.source[4] = static_cast<std::uint8_t>(vector.source_group);
  state.source[6] = static_cast<std::uint8_t>(vector.source_x);
  state.source[7] = static_cast<std::uint8_t>(vector.source_y);
  state.targets.assign(0x100U * 0x24U, 0U);
  state.resource.fill(0xCCCCCCCCU);
  state.active_resource = nullptr;
  state.coordinates = {};
  state.current_direction = 0U;
  state.direction_for_unit.fill(-1);
  state.events.clear();

  using namespace caocao::native;
  reset_action_adjacent_unit_effect_dependencies();
  action_adjacent_unit_effect_dependencies() = dependencies();
  const auto result = animate_action_adjacent_unit_effect(
      state.source.data(), nullptr);
  reset_action_adjacent_unit_effect_dependencies();

  return "name=" + vector.name + " result=" + hex32(result) +
      " events=" + state.events;
}

}  // namespace action_adjacent_unit_effect_test_support
