#pragma once

#include <caocao/native/scene_character_overlay.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/game_globals.hpp>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_character_overlay_test_support {

struct Vector {
  std::string name;
  std::uint8_t character = 0;
  std::uint8_t selected = 0;
  std::vector<std::uint8_t> links;
  std::vector<std::uint8_t> flags;
  std::vector<std::uint8_t> icons;
  std::vector<std::uint8_t> states;
  std::vector<std::uint8_t> masks;
  std::vector<std::int32_t> offsets;
  std::int32_t frame_selector = 0;
};

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::vector<std::string> split(const std::string& value) {
  std::vector<std::string> result;
  std::size_t start = 0;
  for (;;) {
    const auto comma = value.find(',', start);
    result.push_back(value.substr(start, comma - start));
    if (comma == std::string::npos) break;
    start = comma + 1;
  }
  return result;
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& value) {
  std::vector<std::uint8_t> result;
  for (const auto& item : split(value)) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(item, nullptr, 16)));
  }
  return result;
}

inline std::vector<std::int32_t> parse_s32(const std::string& value) {
  std::vector<std::int32_t> result;
  for (const auto& item : split(value)) {
    result.push_back(static_cast<std::int32_t>(
        std::stoul(item, nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    for (;;) {
      const auto tab = line.find('\t', start);
      fields.push_back(line.substr(start, tab - start));
      if (tab == std::string::npos) break;
      start = tab + 1;
    }
    if (fields.size() != 10U) continue;
    result.push_back({
        fields[0],
        static_cast<std::uint8_t>(std::stoul(fields[1], nullptr, 16)),
        static_cast<std::uint8_t>(std::stoul(fields[2], nullptr, 16)),
        parse_bytes(fields[3]),
        parse_bytes(fields[4]),
        parse_bytes(fields[5]),
        parse_bytes(fields[6]),
        parse_bytes(fields[7]),
        parse_s32(fields[8]),
        static_cast<std::int32_t>(std::stoul(fields[9], nullptr, 16)),
    });
  }
  return result;
}

constexpr std::size_t kObjectSize = 0x2d0U;
constexpr std::size_t kFrameSize = 0x2d00U;

struct Context {
  const Vector* vector = nullptr;
  std::uint8_t* object = nullptr;
  std::uint8_t* frame = nullptr;
  void* resource = nullptr;
  std::size_t current_index = 0;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void event(const std::string& text) {
  context().events += text + ';';
}

inline std::string frame_tag(const void* pointer) {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().frame);
  if (address >= base && address < base + kFrameSize) {
    return "frame+" + hex32(static_cast<std::uint32_t>(address - base));
  }
  if (pointer == context().resource) return "resource";
  return hex32(static_cast<std::uint32_t>(address));
}

inline std::size_t record_index(const void* pointer) {
  const auto base = reinterpret_cast<std::uintptr_t>(
      caocao::native::differential_unit_record(0));
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  return (address - base) / 0x24U;
}

inline std::size_t sequence_index(const void* pointer) {
  const auto linked_unit = record_index(pointer);
  const auto& links = context().vector->links;
  const auto found = std::find(links.begin(), links.end(), linked_unit);
  return found == links.end()
      ? linked_unit
      : static_cast<std::size_t>(found - links.begin());
}

inline void* __fastcall reset_resource(void* resource, void*) {
  auto* const words = static_cast<std::uint32_t*>(resource);
  words[0] = 0xa1b2c3d4U;
  event("reset:resource");
  return resource;
}

inline bool __fastcall open_resource(
    void*, void*, const char* path) {
  event("open:" + std::string(path));
  return true;
}

inline std::uint32_t __fastcall decode_resource(
    void*, void*, std::int32_t index, std::uint8_t* output) {
  output[0] = static_cast<std::uint8_t>(index ^ 0x5a);
  event("decode:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        frame_tag(output));
  return 1U;
}

inline std::uint32_t __fastcall close_resource(void*, void*) {
  event("close-resource");
  return 1U;
}

inline std::uint32_t __fastcall release_resource(void*, void*) {
  event("release-resource");
  return 1U;
}

inline std::uint8_t __fastcall action_icon(
    const void* record, void*, std::uint32_t selector) {
  const auto index = sequence_index(record);
  const auto icon = context().vector->icons.at(index);
  event("icon:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(selector) + ':' + hex32(icon));
  return icon;
}

inline std::uint8_t __fastcall record_state(const void* record, void*) {
  const auto index = sequence_index(record);
  const auto state = context().vector->states.at(index);
  event("state:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(state));
  return state;
}

inline std::uint32_t __fastcall record_mask(
    const void* record, void*, std::uint32_t mask) {
  const auto index = sequence_index(record);
  const auto configured = context().vector->masks.at(index);
  const auto result = (configured & mask) != 0U ? 1U : 0U;
  event("mask:" + hex32(static_cast<std::uint32_t>(index)) + ':' +
        hex32(mask) + ':' + hex32(result));
  return result;
}

inline void __cdecl shade(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t amount) {
  pixels[0] ^= 0x5aU;
  event("shade:" + frame_tag(pixels) + ':' + hex32(width) + ':' +
        hex32(static_cast<std::uint32_t>(height)) + ':' + hex32(amount));
}

inline std::uint8_t* __fastcall copy_prefix(
    std::uint8_t* destination, void*, const std::uint8_t* source) {
  destination[0] = source[0];
  destination[1] = source[1];
  const auto packed = static_cast<std::uint32_t>(source[0]) |
      (static_cast<std::uint32_t>(source[1]) << 8U);
  const auto base = reinterpret_cast<std::uintptr_t>(
      caocao::native::differential_unit_record(0));
  const auto address = reinterpret_cast<std::uintptr_t>(source);
  if (address >= base && address < base + 0x74U * 0x24U) {
    const auto index = static_cast<std::size_t>((address - base) / 0x24U);
    const auto& links = context().vector->links;
    const auto found = std::find(links.begin(), links.end(),
                                 static_cast<std::uint8_t>(index));
    const auto sequence = found == links.end()
        ? index : static_cast<std::size_t>(found - links.begin());
    event("prefix:" + hex32(static_cast<std::uint32_t>(sequence)) + ':' +
          hex32(packed));
  } else {
    event("prefix:relative:" + hex32(packed));
  }
  return destination;
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t packed) {
  const auto x = static_cast<std::uint32_t>(0x100U + packed);
  const auto y = static_cast<std::uint32_t>(0x200U + packed * 2U);
  event("origin:" + hex32(packed) + ':' + hex32(x) + ':' + hex32(y));
  return (static_cast<std::uint64_t>(y) << 32U) | x;
}

inline std::uint16_t* __cdecl relative_tile(
    std::uint16_t* output, std::uint32_t packed) {
  const auto result = static_cast<std::uint16_t>(packed ^ 0x1f3U);
  *output = result;
  event("relative:" + hex32(packed) + ':' + hex32(result));
  return output;
}

inline void __cdecl retain_frame() { event("retain-frame"); }
inline void __cdecl release_frame() { event("release-frame"); }

inline void __cdecl draw_tile(std::int32_t x, std::int32_t y) {
  event("draw-tile:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)));
}

inline void __cdecl render_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit, const std::uint8_t* pixels) {
  event("render:" + hex32(static_cast<std::uint32_t>(x)) + ':' +
        hex32(static_cast<std::uint32_t>(y)) + ':' + hex32(width) + ':' +
        hex32(height) + ':' + hex32(unit & 0xffU) + ':' + frame_tag(pixels));
}

inline void __cdecl draw_coordinate(
    std::uint32_t unit, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow) {
  event("label:" + hex32(unit) + ':' + hex32(value) + ':' + hex32(color) +
        ':' + hex32(shadow));
}

inline void __cdecl reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) {
  event("reverse:" + hex32(width) + ':' +
        hex32(static_cast<std::uint32_t>(rows)) + ':' +
        frame_tag(reinterpret_cast<const void*>(source)) + ':' +
        frame_tag(reinterpret_cast<const void*>(destination)));
}

inline std::uint32_t fnv1a(const std::uint8_t* data, std::size_t size) {
  auto hash = 0x811c9dc5U;
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= data[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;

  std::array<std::uint8_t, kObjectSize> object{};
  std::array<std::uint8_t, kFrameSize> frame{};
  std::array<std::uint8_t, 0x104> resource{};
  current.object = object.data();
  current.frame = frame.data();
  current.resource = resource.data();
  object[0x254] = vector.selected;

  const auto count = std::min(vector.links.size(), std::size_t{0x74});
  for (std::size_t index = 0; index < count; ++index) {
    object[0x0d + index] = vector.links[index];
    object[0x255 + index] = vector.flags.at(index);
    const auto offset = vector.offsets.at(index);
    std::memcpy(object.data() + 0x84 + index * 4, &offset, sizeof(offset));
    if (vector.links[index] != 0xffU) {
      auto* const record = static_cast<std::uint8_t*>(
          caocao::native::differential_unit_record(vector.links[index]));
      std::memset(record, 0, 0x24);
      record[6] = static_cast<std::uint8_t>(0x20U + index);
      record[7] = static_cast<std::uint8_t>(0x40U + index);
    }
  }

  const caocao::native::SceneCharacterOverlayDependencies dependencies = {
      &reset_resource, &open_resource, &decode_resource, &close_resource,
      &release_resource, &action_icon, &record_state, &record_mask, &shade,
      &copy_prefix, &tile_origin, &relative_tile, &retain_frame, &draw_tile,
      &render_image, &draw_coordinate, &release_frame, &reverse_rows,
  };
  caocao::native::render_scene_character_overlay(
      object.data(), nullptr, vector.character, frame.data(),
      vector.frame_selector, dependencies);

  return "name=" + vector.name + " frame=" + hex32(fnv1a(frame.data(),
      frame.size())) + " events=" + current.events;
}

}  // namespace scene_character_overlay_test_support
