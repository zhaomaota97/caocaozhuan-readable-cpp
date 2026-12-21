#pragma once

#include <caocao/native/scene_composition_render.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_composition_render_test_support {

constexpr std::size_t kObjectSize = 0x80U;
constexpr std::size_t kBitmapOffset = 0x70U;

struct Vector {
  std::string name;
  std::uint8_t seed;
  std::uint32_t state;
  std::uint32_t layers;
  std::uint32_t available_mask;
  std::uint32_t thread_result;
  std::int32_t center_x;
  std::int32_t center_y;
  std::uint32_t deadline;
  std::uint32_t bitmap_present;
};

struct Context {
  std::array<std::uint8_t, kObjectSize> object{};
  const Vector* vector = nullptr;
  std::uint32_t current_layer = 0;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto fields = split(line, '\t');
    if (fields.size() < 10U) continue;
    vectors.push_back({
        fields[0], static_cast<std::uint8_t>(parse_hex(fields[1])),
        parse_hex(fields[2]), parse_hex(fields[3]), parse_hex(fields[4]),
        parse_hex(fields[5]),
        static_cast<std::int32_t>(parse_hex(fields[6])),
        static_cast<std::int32_t>(parse_hex(fields[7])), parse_hex(fields[8]),
        parse_hex(fields[9])});
  }
  return vectors;
}

inline void store_u32(std::array<std::uint8_t, kObjectSize>& object,
                      std::size_t offset, std::uint32_t value) {
  std::memcpy(object.data() + offset, &value, sizeof(value));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string pointer_offset(const void* pointer) {
  const auto base = reinterpret_cast<std::uintptr_t>(context().object.data());
  const auto value = reinterpret_cast<std::uintptr_t>(pointer);
  return hex32(static_cast<std::uint32_t>(value - base));
}

inline void build_object(const Vector& vector) {
  auto& object = context().object;
  object.fill(vector.seed);
  context().vector = &vector;
  context().current_layer = 0U;
  context().trace.clear();
  store_u32(object, 0x00U, vector.state);
  store_u32(object, 0x1cU, vector.layers);
  store_u32(object, 0x20U, vector.deadline);
  store_u32(object, 0x24U, 0x00000140U);
  store_u32(object, 0x28U, 0x000000f0U);
  store_u32(object, 0x50U, vector.bitmap_present == 0U ? 0U
      : static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
            object.data() + kBitmapOffset)));
  store_u32(object, 0x5cU, 0xfffffffbU);
  store_u32(object, 0x60U, 0x00000011U);
}

inline std::uint32_t __fastcall wait_for_thread(void*, void*) noexcept {
  const auto result = context().vector->thread_result;
  context().trace += "thread=" + hex32(result) + ";";
  return result;
}

inline void record_retain() noexcept {
  context().trace += "retain;";
}

inline std::uint32_t __fastcall load_layer(
    void*, void*, std::uint32_t row) noexcept {
  context().current_layer = row;
  context().trace += "load:row=" + hex32(row) + ";";
  return 1U;
}

inline void __fastcall render_surface(
    void*, void*, std::int32_t center_x, std::int32_t center_y,
    std::uint32_t force) noexcept {
  context().trace += "surface:x=" + hex32(static_cast<std::uint32_t>(center_x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(center_y)) +
      ":force=" + hex32(force) + ";";
}

inline void record_wait() noexcept {
  context().trace += "wait;";
}

inline std::uint32_t __fastcall state_allows_action(const void*) noexcept {
  const auto layer = context().current_layer;
  const auto result = (context().vector->available_mask >> layer) & 1U;
  context().trace += "available:layer=" + hex32(layer) +
      ":result=" + hex32(result) + ";";
  return result;
}

inline void __fastcall restart_sound(void*) noexcept {
  context().trace += "sound;";
}

inline void record_release() noexcept {
  context().trace += "release;";
}

inline void __fastcall set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:timing=" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(timing))) +
      ":amount=" + hex32(amount) + ";";
}

inline void draw_bitmap(std::int32_t x, std::int32_t y, std::uint32_t width,
                        std::int32_t height,
                        const std::uint8_t* bitmap) noexcept {
  context().trace += "draw:x=" + hex32(static_cast<std::uint32_t>(x)) +
      ":y=" + hex32(static_cast<std::uint32_t>(y)) +
      ":width=" + hex32(width) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":bitmap=" + (bitmap == nullptr ? std::string("00000000")
                                     : pointer_offset(bitmap)) + ";";
}

inline void __fastcall reset_scene(void*, void*, std::uint32_t wait) noexcept {
  context().trace += "reset:wait=" + hex32(wait) + ";";
}

inline void __stdcall record_raise(
    std::uint32_t object, std::uint32_t type_info) noexcept {
  context().trace += "raise=" + hex32(object) + ":" + hex32(type_info) + ";";
}

inline constexpr caocao::native::SceneCompositionRenderDependencies dependencies{
    &wait_for_thread,
    &record_retain,
    &load_layer,
    &render_surface,
    &record_wait,
    &state_allows_action,
    &restart_sound,
    &record_release,
    &set_deadline,
    &draw_bitmap,
    &reset_scene,
    &record_raise,
};

inline std::string encode_object() {
  const auto& object = context().object;
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

inline std::string run(const Vector& vector) {
  build_object(vector);
  caocao::native::render_scene_composition_403014(
      context().object.data(), nullptr, vector.center_x, vector.center_y,
      dependencies);
  if (vector.bitmap_present != 0U) {
    store_u32(context().object, 0x50U, kBitmapOffset);
  }
  return "name=" + vector.name + " object=" + encode_object() +
      " trace=" + context().trace;
}

inline std::string run_exception_cleanup() {
  auto& object = context().object;
  object.fill(0xccU);
  context().trace.clear();
  const auto continuation =
      caocao::native::scene_composition_exception_cleanup_40310a(
          object.data(), dependencies);
  return "name=handler-exception object=" + encode_object() +
      " trace=" + context().trace + " continuation=" + hex32(
          static_cast<std::uint32_t>(continuation));
}

inline std::string run_final_cleanup() {
  auto& object = context().object;
  object.fill(0xccU);
  context().trace.clear();
  caocao::native::finalize_scene_composition_403123(
      object.data(), nullptr, dependencies);
  return "name=handler-finalizer object=" + encode_object() +
      " trace=" + context().trace;
}

}  // namespace scene_composition_render_test_support
