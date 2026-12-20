#pragma once

#include <caocao/native/scene_resource_loading.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_resource_loading_test_support {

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

inline std::array<std::uint32_t, 8> parameters(const Vector& vector) {
  std::array<std::uint32_t, 8> values{};
  const auto fields = split_fields(vector.parameter, ':');
  for (std::size_t index = 0; index < values.size() && index < fields.size();
       ++index) {
    values[index] = parse_hex(fields[index]);
  }
  return values;
}

inline void __fastcall destroy_scene(void* scene, void*) noexcept {
  (void)scene;
  context().trace += "destroy-scene;";
}

inline void* __fastcall initialize_record(
    caocao::native::SceneResourceRecord* resource, void*) noexcept {
  context().trace += "initialize-record;";
  return resource;
}

inline std::uint32_t __fastcall open_resource(
    caocao::native::SceneResourceRecord* resource, void*,
    const char* path) noexcept {
  (void)resource;
  const auto result = parameters(*context().vector)[0];
  context().trace += "open:path=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(path))) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline std::uint32_t __fastcall decode_resource(
    caocao::native::SceneResourceRecord* resource, void*, std::uint32_t index,
    std::uint32_t output) noexcept {
  (void)resource;
  const auto fields = parameters(*context().vector);
  context().trace += "decode:index=" + hex32(index) +
      ":output=" + hex32(output) + ":result=" + hex32(fields[1]) + ";";
  return fields[1];
}

inline std::uint32_t __fastcall close_resource(
    caocao::native::SceneResourceRecord* resource, void*) noexcept {
  (void)resource;
  const auto result = parameters(*context().vector)[2];
  context().trace += "close:result=" + hex32(result) + ";";
  return result;
}

inline std::uint32_t __fastcall initialize_layout(
    void* scene, void*, const void* output) noexcept {
  (void)scene;
  const auto result = parameters(*context().vector)[3];
  context().trace += "initialize-layout:output=" + hex32(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output))) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall destroy_record(
    caocao::native::SceneResourceRecord* resource, void*) noexcept {
  (void)resource;
  context().trace += "destroy-record;";
}

inline constexpr caocao::native::SceneResourceLoadDependencies dependencies{
    &destroy_scene,
    &initialize_record,
    &open_resource,
    &decode_resource,
    &close_resource,
    &initialize_layout,
    &destroy_record,
};

inline std::uint32_t load_u32(const Buffer& buffer, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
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
  seed_buffer(buffer, vector.seed);
  apply_patch(buffer, vector.argument);
  const auto fields = parameters(vector);
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();

  const auto result = caocao::native::load_scene_resource_4014f8(
      buffer.data(),
      reinterpret_cast<const char*>(static_cast<std::uintptr_t>(fields[7])),
      fields[4], fields[5], fields[6], dependencies);

  return "name=" + vector.name + " result=" + hex32(result) +
      " buffer=" + encode(buffer) + " trace=" + current.trace;
}

}  // namespace scene_resource_loading_test_support
