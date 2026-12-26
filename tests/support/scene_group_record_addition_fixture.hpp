#pragma once

#include <caocao/native/scene_group_record_addition.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_group_record_addition_test_support {

constexpr std::size_t kBufferSize = 0xfe0U;
using Buffer = std::array<std::uint8_t, kBufferSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::string argument;
  std::string parameter;
};

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::uint64_t> origins;
  std::size_t origin_index = 0;
  std::array<std::uint8_t, 0x30> record{};
  std::string trace;
  bool screen_width_called = false;
  bool screen_height_called = false;
  bool screen_width_received_camera = false;
  bool screen_height_received_camera = false;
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split_fields(line, '\t');
    if (fields.size() < 5U) continue;
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2],
                       fields[3], fields[4]});
  }
  return vectors;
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
  for (const auto& token : split_fields(patch, ';')) {
    const auto fields = split_fields(token, ':');
    if (fields.size() != 3U) continue;
    const auto offset = parse_hex(fields[0]);
    const auto length = parse_hex(fields[1]);
    const auto value = fields[2];
    for (std::uint32_t index = 0; index < length; ++index) {
      buffer[offset + index] = static_cast<std::uint8_t>(parse_hex(
          value.substr(index * 2U, 2U)));
    }
  }
}

inline std::vector<std::uint64_t> parse_origins(const std::string& text) {
  std::vector<std::uint64_t> origins;
  if (text.empty()) return origins;
  const auto fields = split_fields(text, ',');
  for (std::size_t index = 0; index + 1U < fields.size(); index += 2U) {
    origins.push_back(static_cast<std::uint64_t>(parse_hex(fields[index])) |
        (static_cast<std::uint64_t>(parse_hex(fields[index + 1U])) << 32U));
  }
  return origins;
}

inline const uint8_t* __cdecl record_for_id(std::uint8_t id) noexcept {
  auto& current = context();
  current.trace += "record:id=" + hex32(id).substr(6U) + ";";
  const auto coordinate = static_cast<std::uint16_t>(
      0x1200U + current.origin_index);
  std::memcpy(current.record.data() + 6U, &coordinate,
              sizeof(coordinate));
  return current.record.data();
}

inline const uint8_t* __fastcall record_offset(
    const void* record, void*) noexcept {
  context().trace += "offset;";
  return static_cast<const std::uint8_t*>(record) + 6U;
}

inline std::uint64_t __cdecl tile_origin(std::uint16_t coordinates) noexcept {
  auto& current = context();
  current.trace += "origin:" + hex32(coordinates).substr(4U) + ";";
  const auto index = current.origin_index < current.origins.size()
      ? current.origin_index : current.origins.size() - 1U;
  ++current.origin_index;
  const auto result = current.origins.empty() ? 0U : current.origins[index];
  (void)coordinates;
  current.trace += "return=" +
      hex32(static_cast<std::uint32_t>(result)) + "," +
      hex32(static_cast<std::uint32_t>(result >> 32U)) + ";";
  return result;
}

inline std::int32_t __fastcall screen_width(const void* camera, void*) noexcept {
  context().screen_width_called = true;
  context().screen_width_received_camera =
      camera == reinterpret_cast<const void*>(0x004b4250U);
  context().trace += "width;";
  return static_cast<std::int32_t>(parse_hex(split_fields(
      context().vector->parameter, ':')[2]));
}

inline std::int32_t __fastcall screen_height(const void* camera, void*) noexcept {
  context().screen_height_called = true;
  context().screen_height_received_camera =
      camera == reinterpret_cast<const void*>(0x004b4250U);
  context().trace += "height;";
  return static_cast<std::int32_t>(parse_hex(split_fields(
      context().vector->parameter, ':')[3]));
}

inline std::uint8_t __fastcall add_records(
    void*, void*, std::uint8_t count,
    const std::int32_t* positions) noexcept {
  auto& current = context();
  current.trace += "add:count=" + hex32(count).substr(6U) + ':';
  if (count != 0U) {
    current.trace += "first=" +
        hex32(static_cast<std::uint32_t>(positions[0])) + "," +
        hex32(static_cast<std::uint32_t>(positions[1])) + ":positions=";
  }
  for (std::uint8_t index = 0; index < count; ++index) {
    if (index != 0) current.trace += ',';
    current.trace += hex32(static_cast<std::uint32_t>(positions[index * 2U]));
    current.trace += ',';
    current.trace += hex32(static_cast<std::uint32_t>(positions[index * 2U + 1U]));
  }
  current.trace += ';';
  return static_cast<std::uint8_t>(parse_hex(split_fields(
      current.vector->parameter, ':')[4]));
}

inline constexpr caocao::native::SceneGroupRecordAdditionDependencies
    dependencies{
        &record_for_id,
        &record_offset,
        &tile_origin,
        &screen_width,
        &screen_height,
        &add_records,
    };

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
  seed_buffer(buffer, vector.seed);
  apply_patch(buffer, vector.argument);
  auto& current = context();
  current.vector = &vector;
  current.origins = parse_origins(split_fields(vector.parameter, ':')[1]);
  current.origin_index = 0U;
  current.record.fill(0U);
  current.trace.clear();
  current.screen_width_called = false;
  current.screen_height_called = false;
  current.screen_width_received_camera = false;
  current.screen_height_received_camera = false;

  const auto requested = split_fields(vector.parameter, ':')[0];
  std::uint32_t result = 0;
  if (vector.operation == 0x00401C88U) {
    result = caocao::native::add_scene_group_records(
        buffer.data(), parse_hex(requested), buffer.data() + 0xe00,
        dependencies);
  } else {
    result = caocao::native::add_single_scene_group_record(
        buffer.data(), parse_hex(requested), dependencies);
  }

  return "name=" + vector.name + " result=" + hex32(result) +
      " buffer=" + encode(buffer) + " trace=" + current.trace;
}

}  // namespace scene_group_record_addition_test_support
