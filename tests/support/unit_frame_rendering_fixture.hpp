#pragma once

#include <caocao/native/unit_frame_rendering.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace unit_frame_rendering_test_support {

constexpr std::size_t kObjectSize = 0x4000U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t address;
  std::uint32_t index;
  std::uint32_t table_offset;
  std::uint32_t pointer_offset;
  std::uint32_t y;
};

struct Context {
  Buffer* object = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t fixture_table_value = 0;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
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
    std::string name;
    std::string address;
    std::string index;
    std::string table_offset;
    std::string pointer_offset;
    std::string y;
    std::getline(fields, name, '\t');
    std::getline(fields, address, '\t');
    std::getline(fields, index, '\t');
    std::getline(fields, table_offset, '\t');
    std::getline(fields, pointer_offset, '\t');
    std::getline(fields, y, '\t');
    vectors.push_back({name, parse_hex(address), parse_hex(index),
                       parse_hex(table_offset), parse_hex(pointer_offset),
                       parse_hex(y)});
  }
  return vectors;
}

inline std::uint32_t object_offset_value(std::uint32_t value) {
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  if (value >= base && value < base + kObjectSize) {
    return value - static_cast<std::uint32_t>(base);
  }
  return value;
}

inline std::uint32_t __fastcall table_entry(std::uint32_t) noexcept {
  return fixture_table_value;
}

inline std::uint32_t __fastcall container_entry(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  context().trace += "lookup=container:" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(container))) +
      " offset:" + hex32(offset) + " first:" + hex32(first_index) +
      " count:" + hex32(count) + ";";
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      context().object->data() + 0x2000U));
}

inline void __cdecl draw_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, const void* bitmap) noexcept {
  context().trace += "draw=x:" + hex32(object_offset_value(x)) +
      " y:" + hex32(y) + " width:" + hex32(width) +
      " height:" + hex32(height) + " bitmap:" +
      hex32(object_offset_value(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bitmap)))) +
      ";";
}

inline void __cdecl capture_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, void* bitmap) noexcept {
  context().trace += "capture=x:" + hex32(object_offset_value(x)) +
      " y:" + hex32(y) + " width:" + hex32(width) +
      " height:" + hex32(height) + " bitmap:" +
      hex32(object_offset_value(
          static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(bitmap)))) +
      ";";
}

inline void install_dependencies(const Vector& vector) noexcept {
  auto& hooks = caocao::native::unit_frame_rendering_dependencies();
  fixture_table_value = vector.table_offset;
  hooks.table_entry = &table_entry;
  hooks.container_entry = &container_entry;
  hooks.draw_bitmap = &draw_bitmap;
  hooks.capture_bitmap = &capture_bitmap;
  (void)vector;
}

inline std::string encode(const Buffer& object) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline void normalize_object_pointer(Buffer& object, const Vector& vector) {
  const auto field_offset = (vector.index & 0xffU) * 0x0cU + 0x04U;
  std::uint32_t pointer = 0;
  std::memcpy(&pointer, object.data() + field_offset, sizeof(pointer));
  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object.data()));
  if (pointer >= base && pointer < base + kObjectSize) {
    pointer -= base;
    std::memcpy(object.data() + field_offset, &pointer, sizeof(pointer));
  }
}

inline std::string run(const Vector& vector) {
  Buffer object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = static_cast<std::uint8_t>((index * 29U + 17U) & 0xffU);
  }
  auto& current = context();
  current.object = &object;
  current.trace.clear();

  auto& hooks = caocao::native::unit_frame_rendering_dependencies();
  install_dependencies(vector);

  const auto low_index = vector.index & 0xffU;
  const auto entry_offset = low_index * 0x0cU;
  const auto bitmap = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      object.data() + vector.pointer_offset));
  std::memcpy(object.data() + entry_offset + 0x04U, &bitmap, sizeof(bitmap));
  std::memcpy(object.data() + entry_offset + 0x08U, &vector.y,
              sizeof(vector.y));

  if (vector.address == 0x00432E21U) {
    caocao::native::draw_unit_frame_432e21(
        object.data(), nullptr, vector.index);
  } else {
    caocao::native::capture_unit_frame_432e7d(
        object.data(), nullptr, vector.index);
  }

  caocao::native::reset_unit_frame_rendering_dependencies();
  normalize_object_pointer(object, vector);
  const auto row = "name=" + vector.name + " object=" + encode(object) +
                   " events=" + current.trace;
  current.object = nullptr;
  return row;
}

}  // namespace unit_frame_rendering_test_support
