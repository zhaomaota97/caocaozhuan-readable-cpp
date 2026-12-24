#pragma once

#include <caocao/native/scene_render_loop.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_render_loop_test_support {

constexpr std::size_t kBufferSize = 0x1000U;
constexpr std::size_t kDescriptorBase = 0x400U;
constexpr std::size_t kFrameTargetFieldOffset = 0x0fd0U;
constexpr std::size_t kFrameTargetStorageOffset = 0x0e00U;
constexpr std::size_t kContextOffset = 0x0f00U;
constexpr std::uintptr_t kWindowHandle = 0x12345678U;

using Buffer = std::array<std::uint8_t, kBufferSize>;

struct Vector {
  std::string name;
  std::string seed;
  std::uint32_t target;
  std::uint32_t layers;
  std::uint32_t records;
  std::uint32_t context;
  std::uint32_t cleanup;
  std::uint32_t present;
  std::uint32_t cursor;
  std::uint32_t available;
  std::uint32_t deadline;
  std::vector<std::uint32_t> collisions;
  std::vector<std::uint32_t> descriptor_flags;
  std::string expected_trace;
};

struct Context {
  Buffer* buffer = nullptr;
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

inline std::string hex4(std::uint32_t value) {
  return hex32(value).substr(4U);
}

inline std::string hex2(std::uint32_t value) {
  return hex32(value).substr(6U);
}

inline std::vector<std::string> split(const std::string& text, char separator) {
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

inline std::vector<std::uint32_t> parse_list(const std::string& text) {
  std::vector<std::uint32_t> values;
  if (text.empty()) return values;
  for (const auto& token : split(text, ',')) values.push_back(parse_hex(token));
  return values;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() < 14U) continue;
    const auto expected_trace = fields[13] == "-" ? std::string{} : fields[13];
    vectors.push_back({
        fields[0], fields[1], parse_hex(fields[2]), parse_hex(fields[3]),
        parse_hex(fields[4]), parse_hex(fields[5]), parse_hex(fields[6]),
        parse_hex(fields[7]), parse_hex(fields[8]), parse_hex(fields[9]),
        parse_hex(fields[10]), parse_list(fields[11]),
        parse_list(fields[12]), expected_trace});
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

inline std::uint32_t pointer_offset(const void* pointer) {
  const auto& current = context();
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer) -
      reinterpret_cast<std::uintptr_t>(current.buffer->data()));
}

inline void build_scene(Buffer& buffer, const Vector& vector) {
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < buffer.size(); ++index) {
      buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    buffer.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }

  context().buffer = &buffer;
  context().vector = &vector;
  context().trace.clear();
  caocao::native::set_game_window_handle(kWindowHandle);

  store_u8(buffer, 0, static_cast<std::uint8_t>(vector.layers));
  store_u32(buffer, 4, vector.deadline);
  store_u8(buffer, 0x10, 0x5a);
  store_u8(buffer, 0x2a4, static_cast<std::uint8_t>(vector.records));
  store_u32(buffer, 0x294, 0x100);
  store_u32(buffer, 0x29c, 0x10d);
  store_u32(buffer, kFrameTargetFieldOffset,
            vector.target == 0U
                ? 0U
                : static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                      buffer.data() + kFrameTargetStorageOffset)));

  for (std::uint32_t layer = 0; layer < vector.layers; ++layer) {
    const auto descriptor_offset =
        kDescriptorBase + static_cast<std::size_t>(layer) * 0x20U;
    store_u32(buffer, 0x14U + static_cast<std::size_t>(layer) * 4U,
              static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                  buffer.data() + descriptor_offset)));
    const auto flag = layer < vector.descriptor_flags.size()
        ? vector.descriptor_flags[layer] : 0U;
    store_u8(buffer, descriptor_offset + 0x10U,
             static_cast<std::uint8_t>(flag));
  }
  for (std::uint32_t record = 0; record < vector.records; ++record) {
    const auto collision = record < vector.collisions.size()
        ? vector.collisions[record] : 0U;
    store_u32(buffer, 0xa5cU + static_cast<std::size_t>(record) * 4U,
              collision);
  }
}

inline void __fastcall record_sort(void*, void*) {
  context().trace += "sort;";
}

inline void __fastcall record_collisions(void*, void*) {
  context().trace += "collisions;";
}

inline std::intptr_t __stdcall record_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) {
  context().trace += "message:window=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window))) + ":msg=" + hex32(message) +
      ":wparam=" + hex32(static_cast<std::uint32_t>(wparam)) +
      ":lparam=" + hex32(static_cast<std::uint32_t>(lparam)) + ";";
  return 0;
}

inline void record_retain() {
  context().trace += "retain;";
}

inline std::uint32_t __fastcall record_present(
    void*, void*, std::uint32_t layer, std::uint32_t capture) {
  const auto result = context().vector->present;
  context().trace += "present:layer=" + hex2(layer) + ":capture=" +
      hex2(capture) + ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall record_refresh(
    void* render_context, void*, std::int32_t character, void* frame,
    std::int32_t frame_selector) {
  if (frame_selector != 0x0d) {
    context().trace += "selector-mismatch=" +
        hex32(static_cast<std::uint32_t>(frame_selector)) + ";";
  }
  context().trace += "refresh:context=" + hex32(pointer_offset(render_context)) +
      ":character=" + hex2(static_cast<std::uint32_t>(character)) +
      ":frame=" + hex32(pointer_offset(frame)) + ";";
}

inline void __fastcall record_capture(void*, void*, std::uint32_t index) {
  context().trace += "capture:index=" + hex2(index) + ";";
}

inline void __fastcall record_render(
    void*, void*, std::uint32_t layer, std::uint32_t record) {
  context().trace += "render:layer=" + hex2(layer) + ":record=" +
      hex2(record) + ";";
}

inline std::uint32_t record_cursor() {
  const auto result = context().vector->cursor;
  context().trace += "cursor=" + std::to_string(result) + ";";
  return result;
}

inline void record_wait() {
  context().trace += "wait;";
}

inline std::uint32_t __fastcall record_available(
    const void*, void*, std::uint32_t layer) {
  const auto result = context().vector->available;
  context().trace += "available:layer=" + hex2(layer) + ":result=" +
      std::to_string(result) + ";";
  return result;
}

inline void __fastcall record_sound(void*, void*) {
  context().trace += "sound;";
}

inline void record_release() {
  context().trace += "release;";
}

inline void __fastcall record_deadline(
    void* object, void*, std::uint32_t amount) {
  context().trace += "deadline:object=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object))) + ":amount=" +
      hex32(amount) + ";";
}

inline void __fastcall record_destroy(void*, void*) {
  context().trace += "destroy;";
}

inline void __stdcall record_raise(
    std::uint32_t object, std::uint32_t type_info) {
  context().trace += "raise=" + hex32(object) + ":" + hex32(type_info) + ";";
}

inline constexpr caocao::native::SceneRenderLoopDependencies dependencies{
    &record_sort,
    &record_collisions,
    &record_message,
    &record_retain,
    &record_present,
    &record_refresh,
    &record_capture,
    &record_render,
    &record_cursor,
    &record_wait,
    &record_available,
    &record_sound,
    &record_release,
    &record_deadline,
    &record_destroy,
    &record_raise,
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

inline void normalize_pointers(Buffer& buffer) {
  for (std::size_t offset = 0x10U; offset < 0x30U; offset += 4U) {
    store_u32(buffer, offset, 0U);
  }
  store_u32(buffer, kFrameTargetFieldOffset, 0U);
}

inline std::string run(const Vector& vector, Buffer& buffer) {
  build_scene(buffer, vector);
  void* render_context = vector.context == 0U
      ? nullptr : buffer.data() + kContextOffset;
  caocao::native::run_scene_render_loop(
      buffer.data(), nullptr, render_context, vector.cleanup, dependencies);
  normalize_pointers(buffer);
  return "name=" + vector.name + " buffer=" + encode(buffer) +
      " trace=" + context().trace;
}

}  // namespace scene_render_loop_test_support
