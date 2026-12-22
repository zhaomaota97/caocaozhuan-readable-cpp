#pragma once

#include <caocao/native/dialog_pause_layout.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_finalize_test_support {

constexpr std::uint32_t kFirstImage = 0x004B1000U;
constexpr std::uint32_t kSecondImage = 0x004B2000U;
constexpr std::uint32_t kSecondAction = 0x004A1BB0U;

struct Vector {
  std::string name;
  std::uint32_t first_state;
  std::uint32_t second_state;
  std::uint32_t track;
  std::uint32_t first_unit;
  std::uint32_t second_unit;
  std::uint32_t secondary_delta;
  std::uint32_t record_state;
  std::uint32_t record_byte;
};

struct Context {
  const Vector* vector{nullptr};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

inline std::uint32_t pointer32(const void* pointer) {
  return static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline void __fastcall refresh_image(
    void* record, void*, std::uint32_t state) noexcept {
  context().trace += "image=" + hex32(pointer32(record)) + ':' +
      hex32(state) + ';';
}

inline void __cdecl cursor_hold(std::uint32_t iterations) noexcept {
  context().trace += "cursor=" + hex32(iterations) + ';';
}

inline void __fastcall refresh_map(void*, void*) noexcept {
  context().trace += "map;";
}

inline void __fastcall refresh_map_with_trace(void* record, void*) noexcept {
  auto& output = context().trace;
  output.push_back('m');
  output.push_back('a');
  output.push_back('p');
  output.push_back('=');
  (void)record;
  output += hex32(0x004B4250U);
  output.push_back(';');
}

inline std::uint32_t __fastcall forward_audio(
    void* receiver, void*, std::uint32_t track) noexcept {
  context().trace += "audio=" + hex32(pointer32(receiver)) + ':' +
      hex32(track) + ';';
  return 0U;
}

inline std::uint32_t __fastcall record_state(
    const void* record, void*) noexcept {
  context().trace += "state=" + hex32(pointer32(record)) + ':' +
      hex32(context().vector->record_state) + ';';
  return context().vector->record_state;
}

inline void __cdecl draw_unit_card(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t secondary,
    std::uint32_t first, std::uint32_t second,
    std::int32_t delayed) noexcept {
  context().trace += "card=" + hex32(unit) + ':' + hex32(mode) + ':' +
      hex32(static_cast<std::uint32_t>(attack)) + ':' +
      hex32(static_cast<std::uint32_t>(movement)) + ':' +
      hex32(secondary) + ':' + hex32(first) + ':' + hex32(second) + ':' +
      hex32(static_cast<std::uint32_t>(delayed)) + ';';
}

inline std::uint8_t __fastcall record_byte(
    const void* record, void*) noexcept {
  context().trace += "byte=" + hex32(pointer32(record)) + ':' +
      hex32(context().vector->record_byte & 0xFFU) + ';';
  return static_cast<std::uint8_t>(context().vector->record_byte);
}

inline void __fastcall set_action_digit(
    void* record, void*, std::uint32_t value,
    std::int32_t refresh) noexcept {
  context().trace += "digit=" + hex32(pointer32(record)) + ':' +
      hex32(value) + ':' + hex32(static_cast<std::uint32_t>(refresh)) +
      ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  Vector vector;
  std::string first_state;
  std::string second_state;
  std::string track;
  std::string first_unit;
  std::string second_unit;
  std::string secondary_delta;
  std::string record_state;
  std::string record_byte;
  while (stream >> vector.name >> first_state >> second_state >> track >>
         first_unit >> second_unit >> secondary_delta >> record_state >>
         record_byte) {
    vector.first_state = std::stoul(first_state, nullptr, 16);
    vector.second_state = std::stoul(second_state, nullptr, 16);
    vector.track = std::stoul(track, nullptr, 16);
    vector.first_unit = std::stoul(first_unit, nullptr, 16);
    vector.second_unit = std::stoul(second_unit, nullptr, 16);
    vector.secondary_delta = std::stoul(secondary_delta, nullptr, 16);
    vector.record_state = std::stoul(record_state, nullptr, 16);
    vector.record_byte = std::stoul(record_byte, nullptr, 16);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  constexpr char digits[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                             '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  std::string output;
  output.reserve(count * 2U);
  for (std::size_t index = 0U; index < count; ++index) {
    output.push_back(digits[bytes[index] >> 4U]);
    output.push_back(digits[bytes[index] & 0xFU]);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, std::string()};

  auto dependencies = caocao::native::dialog_pause_finalize_dependencies();
  dependencies.refresh_image = &refresh_image;
  dependencies.hold_cursor = &cursor_hold;
  dependencies.refresh_map = &refresh_map_with_trace;
  dependencies.forward_audio = &forward_audio;
  dependencies.is_record_byte_zero = &record_state;
  dependencies.draw_unit_card = &draw_unit_card;
  dependencies.record_byte = &record_byte;
  dependencies.set_action_digit = &set_action_digit;
  caocao::native::dialog_pause_finalize_dependencies() = dependencies;

  std::array<std::uint8_t, 0x88> object{};
  object.fill(0xA5U);
  store_u32(object.data(), 0x00U, 0xDEADBEEFU);
  store_u32(object.data(), 0x08U, kFirstImage);
  store_u32(object.data(), 0x2CU, vector.first_state);
  store_u32(object.data(), 0x30U, kSecondAction);
  store_u32(object.data(), 0x34U, kSecondImage);
  store_u32(object.data(), 0x58U, vector.second_state);
  object[0x64U] = static_cast<std::uint8_t>(vector.track);
  object[0x11U] = static_cast<std::uint8_t>(vector.first_unit);
  object[0x3DU] = static_cast<std::uint8_t>(vector.second_unit);
  store_u32(object.data(), 0x84U, vector.secondary_delta);
  caocao::native::finalize_dialog_pause_layout(object.data(), nullptr);
  caocao::native::reset_dialog_pause_finalize_dependencies();
  return current.trace + hex32(load_u32(object.data(), 0x00U)) +
      hex32(load_u32(object.data(), 0x08U)) +
      hex32(load_u32(object.data(), 0x30U)) +
      hex32(load_u32(object.data(), 0x34U)) +
      hex_bytes(object.data(), object.size());
}
}  // namespace dialog_pause_finalize_test_support
