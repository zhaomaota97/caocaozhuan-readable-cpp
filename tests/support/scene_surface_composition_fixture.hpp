#pragma once

#include <caocao/native/palette_blend.hpp>
#include <caocao/native/scene_surface_composition.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_surface_composition_test_support {

constexpr std::size_t kObjectSize = 0x80U;
constexpr std::size_t kMaskOffset = 0x200U;
constexpr std::size_t kSecondaryOffset = 0x300U;
constexpr std::size_t kSourceOffset = 0x400U;
constexpr std::size_t kDestinationOffset = 0x500U;
constexpr std::size_t kPaletteOffset = 0x600U;

struct Vector {
  std::string name;
  std::string operation;
  std::int32_t width;
  std::int32_t height;
  std::int32_t x;
  std::int32_t y;
  std::uint8_t factor;
  std::uint32_t optional_palette;
  std::uint32_t mask_pattern;
  std::uint8_t palette_seed;
  std::uint8_t lookup_seed;
  std::uint8_t source_seed;
  std::uint32_t render_c;
  std::uint32_t destination_present;
  std::uint32_t terrain_index;
  std::uint32_t layer_count;
  std::int32_t old_x;
  std::int32_t old_y;
  std::uint32_t force;
};

struct Context {
  std::array<std::uint8_t, 0xA00> memory{};
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t size) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 19> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1U != fields.size()) start = separator + 1U;
    }
    vectors.push_back({
        fields[0], fields[1],
        static_cast<std::int32_t>(parse_hex(fields[2])),
        static_cast<std::int32_t>(parse_hex(fields[3])),
        static_cast<std::int32_t>(parse_hex(fields[4])),
        static_cast<std::int32_t>(parse_hex(fields[5])),
        static_cast<std::uint8_t>(parse_hex(fields[6])),
        parse_hex(fields[7]), parse_hex(fields[8]),
        static_cast<std::uint8_t>(parse_hex(fields[9])),
        static_cast<std::uint8_t>(parse_hex(fields[10])),
        static_cast<std::uint8_t>(parse_hex(fields[11])),
        parse_hex(fields[12]), parse_hex(fields[13]), parse_hex(fields[14]),
        parse_hex(fields[15]),
        static_cast<std::int32_t>(parse_hex(fields[16])),
        static_cast<std::int32_t>(parse_hex(fields[17])),
        parse_hex(fields[18])});
  }
  return vectors;
}

inline std::uint8_t generated(std::uint8_t seed, std::size_t index,
                              std::uint32_t stride,
                              std::uint8_t addend) {
  return static_cast<std::uint8_t>(seed + index * stride + addend);
}

inline std::uint8_t mask_byte(const Vector& vector, std::size_t index) {
  if (vector.mask_pattern == 0U) return 0U;
  if (vector.mask_pattern == 1U && index % 3U == 0U) return 0U;
  return generated(vector.source_seed, index, 13U, 0U);
}

inline std::uint8_t alpha_byte(const Vector& vector, std::size_t index) {
  switch (vector.mask_pattern) {
    case 0U: return 0U;
    case 2U: return 0U;
    case 3U: return 0xffU;
    default: return generated(vector.source_seed, index, 17U,
                             vector.factor);
  }
}

inline void fill_palette(std::uint8_t* palette, std::uint8_t seed) {
  for (std::size_t index = 0; index < 0x300U; ++index) {
    palette[index] = generated(seed, index, 7U, 3U) & 0x0fU;
  }
}

inline void fill_lookup(std::uint8_t* lookup, std::uint8_t seed) {
  for (std::size_t index = 0; index < 0x1000U; ++index) {
    lookup[index] = generated(seed, index, 37U, 11U);
  }
}

inline std::uint32_t pointer_value(std::size_t offset) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().memory.data() + offset));
}

inline std::string pointer_offset(const void* pointer) {
  const auto numeric = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().memory.data());
  if (numeric >= base && numeric < base + context().memory.size()) {
    return hex32(static_cast<std::uint32_t>(numeric - base));
  }
  return hex32(static_cast<std::uint32_t>(numeric));
}

inline void configure(std::uint32_t state, std::uint32_t color,
                      std::uint32_t tail) noexcept {
  context().trace += "config=" + hex32(state) + "," + hex32(color) + "," +
                     hex32(tail) + ";";
}

inline bool advance_frame(std::int32_t operation) noexcept {
  context().trace += "frame=" + hex32(static_cast<std::uint32_t>(operation)) +
                     ";";
  return false;
}

inline void draw(std::int32_t x, std::int32_t y, std::uint32_t width,
                 std::int32_t height,
                 const std::uint8_t* bitmap) noexcept {
  context().trace += "draw=" + hex32(static_cast<std::uint32_t>(x)) + "," +
                     hex32(static_cast<std::uint32_t>(y)) + "," +
                     hex32(width) + "," +
                     hex32(static_cast<std::uint32_t>(height)) + "," +
                     pointer_offset(bitmap) + ";";
}

inline void capture(std::int32_t x, std::int32_t y, std::uint32_t width,
                    std::int32_t height, std::uint8_t* bitmap) noexcept {
  context().trace += "capture=" + hex32(static_cast<std::uint32_t>(x)) +
                     "," + hex32(static_cast<std::uint32_t>(y)) + "," +
                     hex32(width) + "," +
                     hex32(static_cast<std::uint32_t>(height)) + "," +
                     pointer_offset(bitmap) + ";";
}

inline std::uint32_t __fastcall advance(void* object,
                                        std::uint32_t amount) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  std::uint32_t field_10 = 0;
  std::uint32_t field_18 = 0;
  std::memcpy(&field_10, bytes + 0x10, sizeof(field_10));
  std::memcpy(&field_18, bytes + 0x18, sizeof(field_18));
  const auto previous = field_18;
  field_18 += amount;
  std::memcpy(bytes + 0x18, &field_18, sizeof(field_18));
  return field_10 + previous;
}

inline void shade(std::int32_t x, std::int32_t y, std::uint32_t width,
                  std::int32_t height, const std::uint8_t* mask,
                  std::uint8_t* source, std::uint8_t* destination,
                  std::uint32_t ignored, std::uint8_t amount,
                  std::int32_t mode, std::uint8_t* palette,
                  std::uint8_t factor) noexcept {
  context().trace += "shade=" + hex32(static_cast<std::uint32_t>(x)) + "," +
                     hex32(static_cast<std::uint32_t>(y)) + "," +
                     hex32(width) + "," +
                     hex32(static_cast<std::uint32_t>(height)) + "," +
                     pointer_offset(mask) + "," + pointer_offset(source) +
                     "," + pointer_offset(destination) + "," +
                     hex32(ignored) + "," + hex32(amount) + "," +
                     hex32(static_cast<std::uint32_t>(mode)) + "," +
                     pointer_offset(palette) + "," + hex32(factor) + ";";
}

inline void layers(std::int32_t x, std::int32_t y, std::uint32_t width,
                   std::int32_t height, const std::uint8_t* mask,
                   const std::uint8_t* blend_mask, const std::uint8_t* source,
                   std::uint8_t* destination, std::uint32_t ignored,
                   const std::uint8_t* palette,
                   std::uint8_t factor) noexcept {
  context().trace += "layers=" + hex32(static_cast<std::uint32_t>(x)) +
                     "," + hex32(static_cast<std::uint32_t>(y)) + "," +
                     hex32(width) + "," +
                     hex32(static_cast<std::uint32_t>(height)) + "," +
                     pointer_offset(mask) + "," +
                     pointer_offset(blend_mask) + "," +
                     pointer_offset(source) + "," +
                     pointer_offset(destination) + "," +
                     hex32(ignored) + "," + pointer_offset(palette) + "," +
                     hex32(factor) + ";";
  caocao::native::draw_layered_bitmap_430369(
      x, y, width, height, mask, blend_mask, source, destination, ignored,
      palette, factor);
}

inline void blend(std::int32_t width, std::int32_t height,
                  const std::uint8_t* mask, const std::uint8_t* blend_mask,
                  const std::uint8_t* source, std::uint8_t* destination,
                  const std::uint8_t* palette,
                  std::uint8_t factor) noexcept {
  caocao::native::blend_layered_bitmaps_4300c8(
      width, height, mask, blend_mask, source, destination, palette, factor);
}

inline void seed_memory(const Vector& vector) {
  auto& current = context();
  current.memory.fill(0xccU);
  std::memset(current.memory.data(), 0, kObjectSize);
  auto& state = caocao::native::palette_blend_state();
  caocao::native::reset_palette_blend_state();
  fill_palette(state.palette_497770.data(), vector.palette_seed);
  fill_lookup(state.lookup_4b1b28.data(), vector.lookup_seed);
  fill_palette(current.memory.data() + kPaletteOffset,
               static_cast<std::uint8_t>(vector.palette_seed ^ 0x5aU));
  auto* const mask = current.memory.data() + kMaskOffset;
  auto* const secondary = current.memory.data() + kSecondaryOffset;
  auto* const source = current.memory.data() + kSourceOffset;
  auto* const destination = current.memory.data() + kDestinationOffset;
  const auto count = static_cast<std::size_t>(vector.width) *
                     static_cast<std::size_t>(vector.height);
  for (std::size_t index = 0; index < count; ++index) {
    mask[index] = mask_byte(vector, index);
    secondary[index] = alpha_byte(vector, index);
    source[index] = generated(vector.source_seed, index, 29U, 5U);
    destination[index] = static_cast<std::uint8_t>(
        vector.palette_seed ^ vector.lookup_seed ^ index * 31U ^ 0xa5U);
  }
}

inline void seed_object(const Vector& vector) {
  auto& object = context().memory;
  auto store32 = [&object](std::size_t offset, std::uint32_t value) {
    std::memcpy(object.data() + offset, &value, sizeof(value));
  };
  store32(0x24U, static_cast<std::uint32_t>(vector.width));
  store32(0x28U, static_cast<std::uint32_t>(vector.height));
  store32(0x38U, 7U);
  store32(0x3cU, 9U);
  store32(0x44U, pointer_value(kMaskOffset));
  store32(0x48U, pointer_value(kSecondaryOffset));
  store32(0x4cU, pointer_value(kPaletteOffset));
  store32(0x50U, pointer_value(kSourceOffset));
  store32(0x54U, vector.destination_present != 0U
                      ? pointer_value(kDestinationOffset) : 0U);
  store32(0x5cU, static_cast<std::uint32_t>(vector.old_x));
  store32(0x60U, static_cast<std::uint32_t>(vector.old_y));
  store32(0x10U, pointer_value(kDestinationOffset));
  store32(0x18U, 0U);
  store32(0x0cU, vector.render_c);
  store32(0x34U, vector.layer_count);
  object[0x31U] = static_cast<std::uint8_t>(vector.terrain_index);
  object[0x32U] = vector.factor;
  object[0x33U] = static_cast<std::uint8_t>(vector.source_seed & 0x0fU);
}

inline std::string normalized_object() {
  auto object = context().memory;
  auto normalize = [&object](std::size_t offset) {
    std::uint32_t value = 0;
    std::memcpy(&value, object.data() + offset, sizeof(value));
    if (value == pointer_value(kMaskOffset)) value = kMaskOffset;
    if (value == pointer_value(kSecondaryOffset)) value = kSecondaryOffset;
    if (value == pointer_value(kPaletteOffset)) value = kPaletteOffset;
    if (value == pointer_value(kSourceOffset)) value = kSourceOffset;
    if (value == pointer_value(kDestinationOffset)) value = kDestinationOffset;
    std::memcpy(object.data() + offset, &value, sizeof(value));
  };
  for (const auto offset : {0x10U, 0x44U, 0x48U, 0x4cU, 0x50U, 0x54U}) {
    normalize(offset);
  }
  return hex_bytes(object.data(), kObjectSize);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  seed_memory(vector);
  auto& hooks = caocao::native::scene_surface_composition_dependencies();
  caocao::native::reset_scene_surface_composition_dependencies();

  if (vector.operation == "blend") {
    caocao::native::blend_layered_bitmaps_4300c8(
        vector.width, vector.height, current.memory.data() + kMaskOffset,
        current.memory.data() + kSecondaryOffset,
        current.memory.data() + kSourceOffset,
        current.memory.data() + kDestinationOffset,
        vector.optional_palette != 0U
            ? current.memory.data() + kPaletteOffset : nullptr,
        vector.factor);
  } else if (vector.operation == "layer") {
    hooks.configure_surface = &configure;
    hooks.draw_bitmap = &draw;
    hooks.blend_layers = &blend;
    caocao::native::draw_layered_bitmap_430369(
        vector.x, vector.y, static_cast<std::uint32_t>(vector.width),
        vector.height, current.memory.data() + kMaskOffset,
        current.memory.data() + kSecondaryOffset,
        current.memory.data() + kSourceOffset,
        current.memory.data() + kDestinationOffset, 4U,
        vector.optional_palette != 0U
            ? current.memory.data() + kPaletteOffset : nullptr,
        vector.factor);
  } else {
    seed_object(vector);
    hooks.configure_surface = &configure;
    hooks.advance_frame = &advance_frame;
    hooks.draw_bitmap = &draw;
    hooks.capture_bitmap = &capture;
    hooks.advance = &advance;
    hooks.shade_layers = &shade;
    hooks.draw_layers = &layers;
    caocao::native::render_scene_surface_402cb5(
        current.memory.data(), nullptr, vector.x, vector.y, vector.force);
  }

  caocao::native::reset_scene_surface_composition_dependencies();
  const auto count = static_cast<std::size_t>(vector.width) *
                     static_cast<std::size_t>(vector.height);
  const auto object = normalized_object();
  const auto destination = hex_bytes(
      current.memory.data() + kDestinationOffset, count);
  const auto trace = current.trace;
  const auto row = "name=" + vector.name + " dest=" +
      destination + " object=" + object + " trace=" + trace;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_surface_composition_test_support
