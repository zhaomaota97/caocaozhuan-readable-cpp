#pragma once

#include <caocao/native/scene_layer_presentation.hpp>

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

namespace scene_layer_presentation_test_support {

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
  std::array<std::uint8_t, 0x20> current_descriptor{};
  std::array<std::uint8_t, 0x20> previous_descriptor{};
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

inline std::string hex4(std::uint32_t value) {
  return hex32(value).substr(4U);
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

inline std::uint32_t record_value(
    const Vector& vector, std::size_t record, const std::string& field,
    std::uint32_t fallback) {
  const auto key = "r" + std::to_string(record) + "_" + field;
  const auto text = parameter(vector.parameter, key, hex32(fallback));
  return parse_hex(text);
}

inline void build_scene(Buffer& buffer, const Vector& vector) {
  seed_buffer(buffer, vector.seed);
  for (std::size_t offset = 0x10U; offset < 0x30U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }

  auto& current = context();
  current.buffer = &buffer;
  current.current_descriptor.fill(0U);
  current.previous_descriptor.fill(0U);
  current.trace.clear();

  const auto layer = static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "layer")));
  store_u32(buffer, 0x14U + static_cast<std::size_t>(layer) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                current.current_descriptor.data())));
  store_u32(buffer, 0x10U + static_cast<std::size_t>(layer) * 4U,
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                current.previous_descriptor.data())));

  const auto current_x = parse_hex(parameter(vector.parameter, "current_x"));
  const auto current_y = parse_hex(parameter(vector.parameter, "current_y"));
  const auto current_flag =
      parse_hex(parameter(vector.parameter, "current_flag"));
  const auto previous_x = parse_hex(parameter(vector.parameter, "previous_x"));
  const auto previous_y = parse_hex(parameter(vector.parameter, "previous_y"));
  std::memcpy(current.current_descriptor.data() + 8U, &current_x, 4U);
  std::memcpy(current.current_descriptor.data() + 0xcU, &current_y, 4U);
  std::memcpy(current.current_descriptor.data() + 0x10U, &current_flag, 4U);
  std::memcpy(current.previous_descriptor.data() + 8U, &previous_x, 4U);
  std::memcpy(current.previous_descriptor.data() + 0xcU, &previous_y, 4U);

  store_u32(buffer, 8U, parse_hex(parameter(vector.parameter, "width", "00000010")));
  store_u32(buffer, 0xcU, parse_hex(parameter(vector.parameter, "height", "00000014")));
  store_u8(buffer, 0x2a4U, static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "count"))));
  store_u8(buffer, 0x10U, static_cast<std::uint8_t>(
      parse_hex(parameter(vector.parameter, "sound_byte"))));

  const auto count = parse_hex(parameter(vector.parameter, "count"));
  for (std::size_t index = 0; index < std::min<std::size_t>(count, 8U);
       ++index) {
    const auto base_x = record_value(
        vector, index, "base_x", static_cast<std::uint32_t>(index * 0x10U));
    const auto base_y = record_value(
        vector, index, "base_y", static_cast<std::uint32_t>(index * 0x20U));
    const auto tail_x = record_value(vector, index, "tail_x", base_x);
    const auto tail_y = record_value(vector, index, "tail_y", base_y);
    const auto collision = record_value(vector, index, "collision", 0U);
    const auto pixel_offset = record_value(
        vector, index, "pixel_offset",
        static_cast<std::uint32_t>(0xd00U + index * 0x10U));
    store_u32(buffer, 0x31cU + index * 8U, base_x);
    store_u32(buffer, 0x320U + index * 8U, base_y);
    store_u32(buffer, 0x6bcU + index * 8U, tail_x);
    store_u32(buffer, 0x6c0U + index * 8U, tail_y);
    store_u32(buffer, 0xa5cU + index * 4U, collision);
    store_u32(buffer, 0xc2cU + index * 4U,
              static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  buffer.data() + pixel_offset)));
  }

  apply_patch(buffer, vector.argument);
}

inline std::string pointer_offset(const void* pointer) {
  const auto& current = context();
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(current.buffer->data())));
}

inline void __fastcall stop_fixed_sound(void* object, void*) noexcept {
  context().trace += "stop:object=" + hex4(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ";";
}

inline void __cdecl play_fixed_sound(
    void* object, std::int32_t volume, std::int32_t flags) noexcept {
  context().trace += "play:object=" + hex4(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":volume=" +
      hex4(static_cast<std::uint32_t>(volume)) + ":flags=" +
      std::to_string(flags) + ";";
}

inline void __cdecl select_surface_state(
    std::uint32_t state, std::uint32_t first,
    std::uint32_t second) noexcept {
  context().trace += "state=" + std::to_string(state) + "," +
      std::to_string(first) + "," + std::to_string(second) + ";";
}

inline void __cdecl begin_frame() noexcept {
  context().trace += "begin;";
}

inline void __cdecl end_frame() noexcept {
  context().trace += "end;";
}

inline void __cdecl draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* pixels) noexcept {
  context().trace += "draw:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) + ":pixels=" +
      pointer_offset(pixels) + ";";
}

inline void __cdecl capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* pixels) noexcept {
  context().trace += "capture:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) + ":width=" + hex32(width) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) + ":pixels=" +
      pointer_offset(pixels) + ";";
}

inline constexpr caocao::native::SceneLayerPresentationDependencies
    dependencies{
        &stop_fixed_sound,
        &play_fixed_sound,
        &select_surface_state,
        &begin_frame,
        &draw_bitmap,
        &end_frame,
        &capture_bitmap,
    };

inline void normalize_pointers(Buffer& buffer) {
  for (std::size_t offset = 0x10U; offset < 0x30U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }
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
  std::uint32_t result = 0;
  if (vector.operation == 0x0040205EU) {
    caocao::native::update_scene_sound_40205e(buffer.data(), dependencies);
  } else if (vector.operation == 0x0040208BU) {
    result = caocao::native::present_scene_layer_40208b(
        buffer.data(), parse_hex(parameter(vector.parameter, "layer")),
        parse_hex(parameter(vector.parameter, "capture")), dependencies);
  } else if (vector.operation == 0x00402221U) {
    caocao::native::capture_scene_record_402221(
        buffer.data(), parse_hex(parameter(vector.parameter, "index")),
        dependencies);
  }
  normalize_pointers(buffer);
  return "name=" + vector.name + " result=" + hex32(result) +
      " buffer=" + encode(buffer) + " trace=" + context().trace;
}

}  // namespace scene_layer_presentation_test_support
