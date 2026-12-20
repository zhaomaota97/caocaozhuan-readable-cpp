#pragma once

#include <caocao/native/scene_record_presentation.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_record_presentation_test_support {

constexpr std::size_t kBufferSize = 0xfe0U;
using Buffer = std::array<std::uint8_t, kBufferSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::string argument;
  std::string parameter;
  std::string expected_result;
  std::string expected_trace;
};

struct Context {
  Buffer* buffer = nullptr;
  std::array<std::uint8_t, 0x20> descriptor{};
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

inline std::vector<std::string> split_fields(
    const std::string& text, char separator) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= text.size()) {
    const auto end = text.find(separator, start);
    fields.push_back(text.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1U;
  }
  return fields;
}

inline std::string parameter(
    const std::string& text, const std::string& key,
    const std::string& fallback = "0") {
  for (const auto& token : split_fields(text, ';')) {
    const auto equals = token.find('=');
    if (equals != std::string::npos && token.substr(0, equals) == key) {
      return token.substr(equals + 1U);
    }
  }
  return fallback;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_fields(line, '\t');
    if (fields.size() < 7U) continue;
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2], fields[3],
                       fields[4], fields[5], fields[6]});
  }
  return vectors;
}

inline void store_u8(Buffer& buffer, std::size_t offset,
                     std::uint8_t value) {
  buffer[offset] = value;
}

inline void store_u32(Buffer& buffer, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline void seed_buffer(Buffer& buffer, const std::string& seed) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < buffer.size(); ++index) {
      buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    buffer.fill(static_cast<std::uint8_t>(parse_hex(seed)));
  }
}

inline void apply_patch(Buffer& buffer, const std::string& patch) {
  if (patch.empty()) return;
  for (const auto& token : split_fields(patch, ';')) {
    const auto fields = split_fields(token, ':');
    if (fields.size() != 3U) continue;
    const auto offset = parse_hex(fields[0]);
    const auto length = parse_hex(fields[1]);
    for (std::uint32_t index = 0; index < length; ++index) {
      store_u8(buffer, offset + index, static_cast<std::uint8_t>(parse_hex(
          fields[2].substr(index * 2U, 2U))));
    }
  }
}

inline void build_scene(Buffer& buffer, const Vector& vector) {
  seed_buffer(buffer, vector.seed);
  auto& current = context();
  current.buffer = &buffer;
  current.descriptor.fill(0U);
  current.trace.clear();

  const auto layer = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "layer")));
  const auto record = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "record")));
  for (std::size_t offset = 0x14U; offset < 0x30U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }
  store_u32(buffer, 0x14U + static_cast<std::size_t>(layer) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                current.descriptor.data())));

  const auto image_index = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "image_index")));
  const auto overlay_index = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "overlay_index", "28")));
  const auto selector = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "selector")));
  const auto variant = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "variant")));
  current.descriptor[0] = image_index;
  current.descriptor[1] = overlay_index;
  current.descriptor[2] = selector;
  current.descriptor[3] = variant;
  const auto layered = parse_hex(parameter(vector.parameter, "layered"));
  std::memcpy(current.descriptor.data() + 4U, &layered, 4U);

  const auto image_offset = parse_hex(parameter(
      vector.parameter, "image_offset", hex32(0xe00U + image_index * 0x10U)));
  store_u32(buffer, 0xb4U + static_cast<std::size_t>(image_index) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                buffer.data() + image_offset)));
  const auto second_offset = parse_hex(parameter(
      vector.parameter, "second_offset",
      hex32(0xea0U + selector * 0x10U)));
  store_u32(buffer, 0x154U + static_cast<std::size_t>(selector) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                buffer.data() + second_offset)));
  if (overlay_index < 0x28U) {
    const auto overlay_offset = parse_hex(parameter(
        vector.parameter, "overlay_offset",
        hex32(0xec0U + overlay_index * 0x10U)));
    store_u32(buffer, 0x1f4U + static_cast<std::size_t>(overlay_index) * 4U,
              static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  buffer.data() + overlay_offset)));
  }
  const auto target_offset = parse_hex(
      parameter(vector.parameter, "target_offset", "0ed0"));
  store_u32(buffer, 0xfd0U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                buffer.data() + target_offset)));
  const auto pixel_offset = parse_hex(parameter(
      vector.parameter, "pixel_offset",
      hex32(0xd00U + record * 0x10U)));
  store_u32(buffer, 0xc2cU + static_cast<std::size_t>(record) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                buffer.data() + pixel_offset)));

  store_u32(buffer, 8U,
            parse_hex(parameter(vector.parameter, "width", "00000010")));
  store_u32(buffer, 0xcU,
            parse_hex(parameter(vector.parameter, "height", "00000014")));
  store_u32(buffer, 0x6bcU + static_cast<std::size_t>(record) * 8U,
            parse_hex(parameter(vector.parameter, "tail_x", "00000021")));
  store_u32(buffer, 0x6c0U + static_cast<std::size_t>(record) * 8U,
            parse_hex(parameter(vector.parameter, "tail_y", "00000032")));
  apply_patch(buffer, vector.argument);
}

inline std::string pointer_offset(const void* pointer) {
  if (pointer == nullptr) return "null";
  const auto& current = context();
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(current.buffer->data())));
}

inline void __cdecl begin_frame() noexcept {
  context().trace += "begin;";
}

inline void __cdecl end_frame() noexcept {
  context().trace += "end;";
}

inline void __cdecl select_surface_state(
    std::uint32_t state, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().trace += "state=" + std::to_string(state) + "," +
      std::to_string(first) + "," + std::to_string(second) + ";";
}

inline void append_bitmap_trace(
    const char* kind, std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image) {
  context().trace += std::string(kind) + ":x=" +
      hex32(static_cast<std::uint32_t>(x)) + ":y=" +
      hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) + ":image=" +
      pointer_offset(image) + ";";
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image) noexcept {
  append_bitmap_trace("draw", x, y, width, height, image);
}

inline void __cdecl draw_blended_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* pixels, void* target,
    std::uint32_t state, std::uint8_t selector, std::int32_t mode,
    void* overlay, std::uint8_t variant) noexcept {
  context().trace += "blend:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":image=" + pointer_offset(image) + ":pixels=" + pointer_offset(pixels) +
      ":target=" + pointer_offset(target) + ":state=" + std::to_string(state) +
      ":selector=" + std::to_string(selector) + ":mode=" +
      std::to_string(mode) + ":overlay=" + pointer_offset(overlay) +
      ":variant=" + std::to_string(variant) + ";";
}

inline void __cdecl draw_combined_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* second, void* pixels,
    void* target, std::uint32_t state, void* overlay,
    std::uint8_t variant) noexcept {
  context().trace += "combine:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" +
      hex32(width) + ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":image=" + pointer_offset(image) + ":second=" +
      pointer_offset(second) + ":pixels=" + pointer_offset(pixels) +
      ":target=" + pointer_offset(target) + ":state=" + std::to_string(state) +
      ":overlay=" + pointer_offset(overlay) + ":variant=" +
      std::to_string(variant) + ";";
}

inline constexpr caocao::native::SceneRecordPresentationDependencies
    dependencies{
        &begin_frame,
        &end_frame,
        &select_surface_state,
        &draw_bitmap,
        &draw_blended_bitmap,
        &draw_combined_bitmap,
    };

inline void normalize_pointers(Buffer& buffer) {
  for (std::size_t offset = 0x14U; offset < 0x30U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }
  for (std::size_t offset = 0xb4U; offset < 0x294U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }
  store_u32(buffer, 0xfd0U, 0U);
  for (std::size_t index = 0; index < 0x74U; ++index) {
    store_u32(buffer, 0xc2cU + index * 4U, 0U);
  }
}

inline std::string encode(const Buffer& buffer) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string text(buffer.size() * 2U, '0');
  for (std::size_t index = 0; index < buffer.size(); ++index) {
    text[index * 2U] = kHex[buffer[index] >> 4U];
    text[index * 2U + 1U] = kHex[buffer[index] & 0x0fU];
  }
  return text;
}

inline std::string run(const Vector& vector, Buffer& buffer) {
  build_scene(buffer, vector);
  caocao::native::render_scene_record_40227f(
      buffer.data(), parse_hex(parameter(vector.parameter, "layer")),
      parse_hex(parameter(vector.parameter, "record")), dependencies);
  normalize_pointers(buffer);
  return "name=" + vector.name + " result=00000000 buffer=" +
      encode(buffer) + " trace=" + context().trace;
}

}  // namespace scene_record_presentation_test_support
