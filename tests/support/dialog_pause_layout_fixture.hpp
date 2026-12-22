#pragma once

#include <caocao/native/dialog_pause_layout.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_layout_test_support {

struct Vector {
  std::string name;
  std::uint32_t first_action_index;
  std::uint32_t second_action_index;
  std::uint32_t first_unit_index;
  std::uint32_t second_unit_index;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t first_mask;
  std::uint32_t second_mask;
};

struct Context {
  const Vector* vector{nullptr};
  std::uint32_t find_call{0U};
  std::uint32_t mask_call{0U};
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

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output;
  output.reserve(count * 2U);
  for (std::size_t index = 0U; index < count; ++index) {
    output.push_back(digits[bytes[index] >> 4U]);
    output.push_back(digits[bytes[index] & 0xFU]);
  }
  return output;
}

inline std::uint8_t __fastcall find_unit_index(
    const std::uint16_t* action_record, void*) noexcept {
  auto& current = context();
  const auto requested = current.find_call++ == 0U
      ? current.vector->first_unit_index
      : current.vector->second_unit_index;
  current.trace += "find=" + hex32(pointer32(action_record)) + ':' +
      hex32(requested & 0xFFU) + ';';
  return static_cast<std::uint8_t>(requested);
}

inline std::uint32_t __fastcall unit_mask(
    const void* unit_record, void*, std::uint32_t mask) noexcept {
  auto& current = context();
  const auto requested = current.mask_call++ == 0U
      ? current.vector->first_mask
      : current.vector->second_mask;
  current.trace += "mask=" + hex32(pointer32(unit_record)) + ':' +
      hex32(mask) + ':' + hex32(requested) + ';';
  return requested;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string header;
  std::getline(stream, header);
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string first_action;
    std::string second_action;
    std::string first_unit;
    std::string second_unit;
    std::string width;
    std::string height;
    std::string first_mask;
    std::string second_mask;
    row >> vector.name >> first_action >> second_action >> first_unit >>
        second_unit >> width >> height >> first_mask >> second_mask;
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vector.first_action_index = std::stoul(first_action, nullptr, 16);
    vector.second_action_index = std::stoul(second_action, nullptr, 16);
    vector.first_unit_index = std::stoul(first_unit, nullptr, 16);
    vector.second_unit_index = std::stoul(second_unit, nullptr, 16);
    vector.width = std::stoul(width, nullptr, 16);
    vector.height = std::stoul(height, nullptr, 16);
    vector.first_mask = std::stoul(first_mask, nullptr, 16);
    vector.second_mask = std::stoul(second_mask, nullptr, 16);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, 0U, 0U, std::string()};

  auto* const layout = static_cast<std::uint8_t*>(
      caocao::native::window_layout_object_4b4250());
  store_u32(layout, 0x14U, vector.width);
  store_u32(layout, 0x18U, vector.height);

  auto dependencies = caocao::native::dialog_pause_layout_dependencies();
  dependencies.find_unit_index = &find_unit_index;
  dependencies.byte_mask_is_set = &unit_mask;
  caocao::native::dialog_pause_layout_dependencies() = dependencies;

  std::array<std::uint8_t, 0x88> object{};
  object.fill(0xA5U);
  store_u32(object.data(), 0x0CU, vector.first_action_index);
  store_u32(object.data(), 0x38U, vector.second_action_index);
  const auto result = caocao::native::initialize_dialog_pause_layout(
      object.data(), nullptr);
  caocao::native::reset_dialog_pause_layout_dependencies();

  return "case=" + vector.name + " ret=" + hex32(result) +
      " trace=" + current.trace +
      " field04=" + hex32(load_u32(object.data(), 0x04U)) +
      " field08=" + hex32(load_u32(object.data(), 0x08U)) +
      " field30=" + hex32(load_u32(object.data(), 0x30U)) +
      " field34=" + hex32(load_u32(object.data(), 0x34U)) +
      " bytes=" + hex_bytes(object.data(), object.size());
}
}  // namespace dialog_pause_layout_test_support
