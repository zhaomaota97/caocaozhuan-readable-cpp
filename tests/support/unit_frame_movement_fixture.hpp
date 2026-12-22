#pragma once

#include <caocao/native/game_globals.hpp>
#include <caocao/native/unit_frame_movement.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_frame_movement_test_support {

constexpr std::size_t kObjectSize = 0x4000U;
constexpr std::size_t kWorkspaceSize = 0x30000U;
using Workspace = std::array<std::uint8_t, kWorkspaceSize>;

struct Vector {
  std::string name;
  std::string operation;
  std::uint32_t index;
  std::uint32_t identity;
  std::uint32_t lookup;
  std::uint32_t table_930;
  std::uint32_t table_950;
  std::uint32_t record_index;
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t target_x;
  std::uint32_t target_y;
  std::uint32_t prepare;
  std::uint32_t animate;
  std::int32_t width;
};

struct Context {
  Workspace* workspace = nullptr;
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

inline std::int32_t parse_signed_hex(const std::string& text) {
  return static_cast<std::int32_t>(parse_hex(text));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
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
    std::istringstream fields(line);
    std::array<std::string, 15> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    vectors.push_back({
        values[0], values[1], parse_hex(values[2]), parse_hex(values[3]),
        parse_hex(values[4]), parse_hex(values[5]), parse_hex(values[6]),
        parse_hex(values[7]), parse_hex(values[8]), parse_hex(values[9]),
        parse_hex(values[10]), parse_hex(values[11]), parse_hex(values[12]),
        parse_hex(values[13]), parse_signed_hex(values[14])});
  }
  return vectors;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::string object_label(const void* pointer) {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(context().workspace->data()));
  return value >= base && value < base + kWorkspaceSize
      ? "object:" + hex32(value - base) : "object:" + hex32(value);
}

inline std::string record_label(const void* pointer) {
  const auto base = caocao::native::differential_action_record(0U);
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
  const auto base_value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(base));
  if (pointer == nullptr) return "record:null";
  if (value >= base_value) {
    const auto delta = value - base_value;
    if (delta % 0x48U == 0U) return "record:" + hex32(delta / 0x48U);
  }
  return "record:" + hex32(value);
}

inline std::uint32_t __fastcall table_930(std::uint32_t) noexcept {
  return context().vector->table_930;
}

inline std::uint32_t __fastcall table_950(std::uint32_t) noexcept {
  return context().vector->table_950;
}

inline void __fastcall capture_animation(
    void* object, void*, std::uint32_t index) noexcept {
  context().trace += "capture:index=" + hex32(index & 0xffU) +
      ":x=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 4U)) +
      ":y=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 8U)) + ";";
}

inline std::uint32_t __fastcall lookup(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  auto* const result = context().workspace->data() + offset;
  context().trace += "lookup:container:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(container))) +
      ":offset=" + hex32(offset) + ":first=" + hex32(first_index) +
      ":count=" + hex32(count) + ":result=" +
      object_label(result) + ";";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(result));
}

inline std::int32_t __fastcall record_width(
    const void* record, void*) noexcept {
  context().trace += "width:record:" + record_label(record) + ";";
  return context().vector->width;
}

inline void __fastcall decode(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept {
  context().trace += "decode:resource:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(resource))) +
      ":index=" + hex32(static_cast<std::uint32_t>(index)) +
      ":output=" + object_label(output) + ";";
}

inline void __cdecl retain() noexcept {
  context().trace += "retain;";
}

inline void __cdecl blend(
    std::int32_t width, std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* source, std::uint8_t* destination,
    std::uint8_t amount, std::int32_t mode,
    const std::uint8_t* palette, std::uint8_t factor) noexcept {
  context().trace += "blend:width=" + hex32(static_cast<std::uint32_t>(width)) +
      ":height=" + hex32(static_cast<std::uint32_t>(height)) +
      ":mask=" + object_label(mask) + ":source=" + object_label(source) +
      ":destination=" + object_label(destination) + ":amount=" +
      hex32(amount) + ":mode=" + hex32(static_cast<std::uint32_t>(mode)) +
      ":palette=" + (palette == nullptr ? std::string("null")
                                        : object_label(palette)) +
      ":factor=" + hex32(factor) + ";";
}

inline void __cdecl draw(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept {
  context().trace += "draw:x=" + hex32(x) + ":y=" + hex32(y) +
      ":width=" + hex32(width) + ":height=" + hex32(height) +
      ":bitmap=" + object_label(bitmap) + ";";
}

inline void __cdecl release() noexcept {
  context().trace += "release;";
}

inline void __fastcall deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  context().trace += "deadline:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(timing))) +
      ":amount=" + hex32(amount) + ";";
}

inline void __cdecl wait() noexcept {
  context().trace += "wait;";
}

inline void __fastcall draw_indexed(
    void* object, void*, std::uint32_t index) noexcept {
  context().trace += "draw-indexed:index=" + hex32(index & 0xffU) +
      ":x=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 4U)) +
      ":y=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 8U)) + ";";
}

inline void __fastcall capture_indexed(
    void* object, void*, std::uint32_t index) noexcept {
  context().trace += "capture:index=" + hex32(index & 0xffU) +
      ":x=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 4U)) +
      ":y=" + hex32(load_u32(object, (index & 0xffU) * 0x0cU + 8U)) + ";";
}

inline void __fastcall animate_indexed(
    void*, void*, std::uint32_t index, std::uint32_t prepare,
    std::uint32_t animate) noexcept {
  context().trace += "animate:index=" + hex32(index & 0xffU) +
      ":prepare=" + hex32(prepare) + ":animate=" + hex32(animate) + ";";
}

inline void __cdecl palette(std::int32_t first_index, std::int32_t count,
                            std::uint8_t* output) noexcept {
  output[0] = static_cast<std::uint8_t>(context().vector->width);
  output[1] = static_cast<std::uint8_t>(context().vector->width >> 8U);
  output[2] = static_cast<std::uint8_t>(context().vector->width >> 16U);
  context().trace += "palette:first=" +
      hex32(static_cast<std::uint32_t>(first_index)) +
      ":count=" + hex32(static_cast<std::uint32_t>(count)) +
      ":colors=" + hex32(static_cast<std::uint32_t>(output[0])) + "," +
      hex32(static_cast<std::uint32_t>(output[1])) + "," +
      hex32(static_cast<std::uint32_t>(output[2])) + ";";
}

inline void install_animation_dependencies() {
  auto& hooks = caocao::native::unit_frame_animation_dependencies();
  hooks.table_930 = &table_930;
  hooks.table_950 = &table_950;
  hooks.capture_unit_frame_animation_dependencies = &capture_animation;
  hooks.container = &lookup;
  hooks.record_width = &record_width;
  hooks.decode = &decode;
  hooks.retain = &retain;
  hooks.blend = &blend;
  hooks.draw_animate_unit_frame = &draw;
  hooks.release_animate_unit_frame = &release;
  hooks.deadline_unit_frame_animation_dependencies = &deadline;
  hooks.wait_animate_action_unit_frames = &wait;
}

inline void install_movement_dependencies() {
  auto& hooks = caocao::native::unit_frame_movement_dependencies();
  hooks.draw_unit_frame_movement_dependencies = &draw_indexed;
  hooks.capture_unit_frame_animation_dependencies = &capture_indexed;
  hooks.animate_show_unit_frame = &animate_indexed;
  hooks.retain = &retain;
  hooks.release_animate_unit_frame = &release;
  hooks.deadline_unit_frame_animation_dependencies = &deadline;
  hooks.wait_animate_action_unit_frames = &wait;
}

inline void install_presence_dependencies() {
  auto& hooks = caocao::native::unit_frame_presence_dependencies();
  hooks.table_930 = &table_930;
  hooks.table_950 = &table_950;
  hooks.container = &lookup;
  hooks.blend = &blend;
  hooks.draw_animate_unit_frame = &draw;
  hooks.draw_unit_frame_movement_dependencies = &draw_indexed;
  hooks.animate_show_unit_frame = &animate_indexed;
  hooks.retain = &retain;
  hooks.release_animate_unit_frame = &release;
  hooks.deadline_unit_frame_animation_dependencies = &deadline;
  hooks.wait_animate_action_unit_frames = &wait;
  hooks.palette_unit_frame_presence_dependencies = &palette;
}

inline std::string encode(const Workspace& workspace) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < kObjectSize; ++index) {
    stream << std::setw(2) << static_cast<unsigned>(workspace[index]);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  Workspace workspace{};
  for (std::size_t index = 0; index < workspace.size(); ++index) {
    workspace[index] = static_cast<std::uint8_t>((index * 37U + 11U) & 0xffU);
  }
  for (std::uint32_t index = 0; index < 8U; ++index) {
    store_u32(workspace.data(), index * 0x0cU, 0x70000000U + index);
  }
  const auto low_index = vector.index & 0xffU;
  store_u32(workspace.data(), low_index * 0x0cU, vector.identity);
  store_u32(workspace.data(), low_index * 0x0cU + 4U, vector.x);
  store_u32(workspace.data(), low_index * 0x0cU + 8U, vector.y);
  if (vector.operation == "show") {
    store_u32(workspace.data(), low_index * 0x0cU, 0xffffU);
  } else if (vector.operation == "hide") {
    store_u32(workspace.data(), low_index * 0x0cU, vector.lookup);
  } else if (vector.operation == "animation") {
    store_u32(workspace.data(), low_index * 0x0cU, vector.record_index);
  } else {
    store_u32(workspace.data(), low_index * 0x0cU, vector.identity);
  }
  store_u32(workspace.data(), low_index * 0x0cU + 4U, vector.x);
  store_u32(workspace.data(), low_index * 0x0cU + 8U, vector.y);

  auto& current = context();
  current.workspace = &workspace;
  current.vector = &vector;
  current.trace.clear();

  if (vector.operation == "move") {
    install_movement_dependencies();
    caocao::native::move_unit_frame(
        workspace.data(), nullptr, vector.lookup,
        static_cast<std::int32_t>(vector.target_x),
        static_cast<std::int32_t>(vector.target_y));
    caocao::native::reset_unit_frame_movement_dependencies();
  } else if (vector.operation == "hide" || vector.operation == "show") {
    install_presence_dependencies();
    if (vector.operation == "hide") {
      caocao::native::hide_unit_frame(
          workspace.data(), nullptr, vector.lookup);
    } else {
      caocao::native::show_unit_frame(
          workspace.data(), nullptr, vector.identity, vector.x,
          static_cast<std::int32_t>(vector.target_y));
    }
    caocao::native::reset_unit_frame_presence_dependencies();
  } else {
    install_animation_dependencies();
    caocao::native::animate_unit_frame(
        workspace.data(), nullptr, vector.index, vector.prepare,
        vector.animate);
    caocao::native::reset_unit_frame_animation_dependencies();
  }

  const auto row = "name=" + vector.name + " object=" + encode(workspace) +
                   " events=" + current.trace;
  current.workspace = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace unit_frame_movement_test_support
