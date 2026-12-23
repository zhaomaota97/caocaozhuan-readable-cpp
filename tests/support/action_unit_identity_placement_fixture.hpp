#pragma once

#include <caocao/native/action_unit_identity_placement.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_identity_placement_test_support {

struct Vector {
  std::string name;
  std::uint32_t identity = 0U;
  std::uint32_t first = 0U;
  std::uint32_t second = 0U;
  std::uint32_t resolved = 1U;
  std::uint32_t configuration_type = 1U;
  std::uint32_t extended = 0U;
  std::uint32_t match_index = 0U;
  std::uint32_t entry_x = 0U;
  std::uint32_t entry_y = 0U;
  std::uint32_t entry_flags = 0U;
  std::uint32_t coordinate_x = 0U;
  std::uint32_t coordinate_y = 0U;
  std::uint32_t origin_low = 0U;
  std::uint32_t origin_high = 0U;
  std::uint32_t relative = 0U;
  std::uint32_t unit_byte_four = 0U;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x24> unit_record{};
  std::array<std::array<std::uint8_t, 0x10>, 0x73> map_entries{};
  std::array<std::uint8_t, 0x900> image_buffer{};
  std::array<std::uint8_t, 0x900> sprite{};
  std::array<std::uint8_t, 2> coordinates{};
};

inline Context& context() {
  static Context value;
  return value;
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
         << std::setw(16) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string values[16];
    fields >> vector.name;
    for (auto& value : values) fields >> value;
    vector.identity = parse_hex(values[0]);
    vector.first = parse_hex(values[1]);
    vector.second = parse_hex(values[2]);
    vector.resolved = parse_hex(values[3]);
    vector.configuration_type = parse_hex(values[4]);
    vector.extended = parse_hex(values[5]);
    vector.match_index = parse_hex(values[6]);
    vector.entry_x = parse_hex(values[7]);
    vector.entry_y = parse_hex(values[8]);
    vector.entry_flags = parse_hex(values[9]);
    vector.coordinate_x = parse_hex(values[10]);
    vector.coordinate_y = parse_hex(values[11]);
    vector.origin_low = parse_hex(values[12]);
    vector.origin_high = parse_hex(values[13]);
    vector.relative = parse_hex(values[14]);
    vector.unit_byte_four = parse_hex(values[15]);
    std::getline(fields, vector.expected);
    if (!vector.expected.empty() && vector.expected.front() == ' ') {
      vector.expected.erase(vector.expected.begin());
    }
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::uint32_t fnv1a(const std::uint8_t* bytes, std::size_t count) {
  std::uint32_t hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < count; ++index) {
    hash = (hash ^ bytes[index]) * 0x01000193U;
  }
  return hash;
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::uint32_t offset(const void* pointer,
                            const void* base,
                            std::size_t size) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto start = reinterpret_cast<std::uintptr_t>(base);
  if (address < start || address - start >= size) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>(address - start);
}

inline std::string fixed(const void* pointer, std::uintptr_t expected) {
  return reinterpret_cast<std::uintptr_t>(pointer) == expected
             ? "fixed"
             : "other";
}

inline const void* __cdecl resolve_identity(std::uint32_t identity) {
  const auto* const vector = context().vector;
  const bool present = vector->resolved != 0U;
  trace("resolve:" + hex32(identity) + ':' +
        (present ? "unit" : "missing"));
  return present ? static_cast<const void*>(context().unit_record.data())
                 : reinterpret_cast<const void*>(
                       static_cast<std::uintptr_t>(0xFFFFFFFFU));
}

inline std::uint8_t __fastcall configuration_type(
    const void* record, void*) {
  const auto value = static_cast<std::uint8_t>(
      context().vector->configuration_type);
  trace("type:" + hex32(offset(record, context().unit_record.data(),
                               context().unit_record.size())) + ':' +
        hex32(value));
  return value;
}

inline std::uint8_t* __fastcall lookup_map_entry(
    void* record, void*, std::uint32_t index) {
  auto* const entry = context().map_entries[index].data();
  trace("lookup:" + fixed(record, 0x00492f90U) + ':' + hex32(index) +
        ':' + hex32(index) + ":fixture");
  return entry;
}

inline std::uint32_t __cdecl uses_extended_animation(const void* record) {
  const auto value = context().vector->extended;
  trace("extended:" + hex32(offset(record, context().unit_record.data(),
                                   context().unit_record.size())) + ':' +
        hex32(value));
  return value;
}

inline std::uintptr_t __fastcall record_coordinates(
    const void* record, void*) {
  trace("coordinates:" + hex32(offset(record, context().unit_record.data(),
                                      context().unit_record.size())) +
        ":fixture");
  return reinterpret_cast<std::uintptr_t>(context().coordinates.data());
}

inline std::uint8_t* __fastcall copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) {
  const auto before = static_cast<std::uint32_t>(destination[0]) |
      (static_cast<std::uint32_t>(destination[1]) << 8U);
  destination[0] = source[0];
  destination[1] = source[1];
  const auto after = static_cast<std::uint32_t>(destination[0]) |
      (static_cast<std::uint32_t>(destination[1]) << 8U);
  trace("copy:" + hex32(before) + ':' + hex32(after) + ':' +
        hex32(offset(source, context().coordinates.data(),
                     context().coordinates.size())));
  return destination;
}

inline std::uint32_t __fastcall apply_map_position(
    void* record, void*, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update) {
  trace("position:" + hex32(offset(record, context().unit_record.data(),
                                   context().unit_record.size())) + ':' +
        hex32(x) + ':' + hex32(y) + ':' +
        hex32(image_flags) + ':' + hex32(skip_state_update));
  return 1U;
}

inline void __fastcall set_map_origin(
    void* state, void*, std::uint8_t x, std::uint8_t y) {
  trace("origin:" + fixed(state, 0x004b4250U) + ':' + hex32(x) +
        ':' + hex32(y));
}

inline void __fastcall play_sound_reset(
    void* state, void*, std::int32_t sound, std::int32_t restart) {
  trace("sound:" + fixed(state, 0x004b69b0U) + ':' +
        hex32(static_cast<std::uint32_t>(sound)) + ':' +
        hex32(static_cast<std::uint32_t>(restart)));
}

inline void __fastcall refresh_action_map(void* record, void*) {
  trace("refresh:" + hex32(offset(record, context().unit_record.data(),
                                  context().unit_record.size())));
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t coordinates) {
  const auto* const vector = context().vector;
  const auto value = static_cast<std::uint64_t>(vector->origin_low) |
      (static_cast<std::uint64_t>(vector->origin_high) << 32U);
  trace("tile-origin:" + hex32(coordinates) + ':' + hex64(value));
  return value;
}

inline std::uint16_t* __cdecl camera_relative_tile(
    std::uint16_t* output, std::uint32_t coordinates) {
  *output = static_cast<std::uint16_t>(context().vector->relative);
  trace("relative:" + hex32(coordinates) + ':' + hex32(*output));
  return output;
}

inline std::uintptr_t __cdecl select_unit_sprite(std::uint32_t unit_index) {
  trace("sprite:" + hex32(unit_index) + ":fixture");
  return reinterpret_cast<std::uintptr_t>(context().sprite.data());
}

inline std::uintptr_t __fastcall image_container_initial(
    void* container, void*) {
  trace("initial:" + fixed(container, 0x004ae4c8U) + ":fixture");
  return reinterpret_cast<std::uintptr_t>(context().image_buffer.data());
}

inline void __cdecl fill_image_bytes(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value) {
  const auto destination_offset = offset(
      destination, context().image_buffer.data(),
      context().image_buffer.size());
  trace("fill:" + hex32(destination_offset) + ':' +
        hex32(count) + ':' + hex32(value));
  std::memset(destination, static_cast<int>(value), count);
}

inline std::uintptr_t __fastcall image_container_extent(
    void* container, void*, std::uint32_t image_offset,
    std::uint32_t first_index, std::uint32_t count) {
  trace("extent:" + fixed(container, 0x004ae4c8U) + ':' +
        hex32(image_offset) + ':' + hex32(first_index) + ':' +
        hex32(count) + ':' + hex32(image_offset));
  return reinterpret_cast<std::uintptr_t>(
      context().image_buffer.data() + image_offset);
}

inline void __cdecl copy_image_bytes(
    const void* source, void* destination, std::uint32_t count) {
  const auto source_offset = offset(
      source, context().sprite.data(), context().sprite.size());
  const auto destination_offset = offset(
      destination, context().image_buffer.data(),
      context().image_buffer.size());
  trace("image-copy:" + hex32(source_offset) + ':' +
        hex32(destination_offset) + ':' + hex32(count));
  std::memmove(destination, source, count);
}

inline void retain_frame() {
  trace("retain");
}

inline void release_frame() {
  trace("release");
}

inline void __cdecl draw_action_form_tile(std::int32_t x, std::int32_t y) {
  trace("tile:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
}

inline void __cdecl render_unit_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) {
  const auto pixels_offset = offset(
      pixels, context().image_buffer.data(),
      context().image_buffer.size());
  trace("render:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unit_index) + ':' +
        hex32(pixels_offset));
}

inline void __fastcall set_timing_deadline(
    void* state, void*, std::uint32_t amount) {
  trace("deadline:" + fixed(state, 0x004b1b18U) + ':' +
        hex32(amount));
}

inline void wait_for_timing() {
  trace("wait");
}

inline void __fastcall initialize_map(void* state, void*) {
  trace("initialize:" + fixed(state, 0x004b3d08U));
}

inline caocao::native::ActionUnitIdentityPlacementDependencies
dependencies() {
  return {&resolve_identity,
          &configuration_type,
          &lookup_map_entry,
          &uses_extended_animation,
          &record_coordinates,
          &copy_coordinates,
          &apply_map_position,
          &set_map_origin,
          &play_sound_reset,
          &refresh_action_map,
          &tile_origin,
          &camera_relative_tile,
          &select_unit_sprite,
          &image_container_initial,
          &fill_image_bytes,
          &image_container_extent,
          &copy_image_bytes,
          &retain_frame,
          &draw_action_form_tile,
          &render_unit_image,
          &release_frame,
          &set_timing_deadline,
          &wait_for_timing,
          &initialize_map};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.unit_record.fill(0xA5);
  current.unit_record[4] = static_cast<std::uint8_t>(vector.unit_byte_four);
  current.image_buffer.fill(0U);
  for (std::size_t index = 0; index < current.sprite.size(); ++index) {
    current.sprite[index] = static_cast<std::uint8_t>(
        (index * 37U + 11U) & 0xFFU);
  }
  current.coordinates[0] = static_cast<std::uint8_t>(vector.coordinate_x);
  current.coordinates[1] = static_cast<std::uint8_t>(vector.coordinate_y);
  for (auto& entry : current.map_entries) {
    entry.fill(0U);
    const std::uint32_t nonmatching = 0xDEADBEEFU;
    std::memcpy(entry.data(), &nonmatching, sizeof(nonmatching));
  }
  if (vector.match_index < current.map_entries.size()) {
    auto& entry = current.map_entries[vector.match_index];
    std::memcpy(entry.data(), &vector.identity, sizeof(vector.identity));
    const auto position = static_cast<std::uint16_t>(
        vector.entry_x | (vector.entry_y << 8U));
    std::memcpy(entry.data() + 4, &position, sizeof(position));
    std::memcpy(entry.data() + 8, &vector.entry_flags,
                sizeof(vector.entry_flags));
  }

  caocao::native::action_unit_identity_placement_dependencies() =
      dependencies();
  const auto result = caocao::native::place_action_unit_identity(
      nullptr, nullptr, vector.identity, vector.first, vector.second);
  caocao::native::reset_action_unit_identity_placement_dependencies();
  return "name=" + vector.name + " result=" +
      hex32(static_cast<std::uint32_t>(result)) + " events=" +
      hex32(fnv1a(
          reinterpret_cast<const std::uint8_t*>(current.events.data()),
          current.events.size())) + " image=" +
      hex32(fnv1a(current.image_buffer.data(), current.image_buffer.size()));
}

}  // namespace action_unit_identity_placement_test_support
