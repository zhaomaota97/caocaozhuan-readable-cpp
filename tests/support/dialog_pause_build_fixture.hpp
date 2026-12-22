#pragma once

#include <caocao/native/dialog_pause_layout.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_pause_build_test_support {

constexpr std::uint32_t kFirstImage = 0x004B1000U;
constexpr std::uint32_t kSecondImage = 0x004B2000U;
constexpr std::uint32_t kActionBase = 0x004A1B68U;
constexpr std::uint32_t kUnitBase = 0x004B2C50U;

struct Vector {
  std::string name;
  std::uint32_t first_action;
  std::uint32_t second_action;
  std::uint32_t first_clear;
  std::uint32_t second_clear;
  std::uint32_t unit_index;
  std::uint32_t unit_below_limit;
  std::uint32_t initialized;
};

struct Context {
  const Vector* vector{nullptr};
  std::uint32_t predicate_call{0U};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline void append(std::string& output, std::initializer_list<char> text) {
  output.append(text.begin(), text.end());
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                             '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t load_u32(const void* object, std::size_t offset) {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

inline void store_u32(void* object, std::size_t offset, std::uint32_t value) {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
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

inline std::uint8_t __cdecl action_record_is_clear(
    std::uint32_t action_index) noexcept {
  auto& current = context();
  const auto value = current.predicate_call++ == 0U
      ? current.vector->first_clear : current.vector->second_clear;
  append(current.trace, {'c', 'l', 'e', 'a', 'r', '='});
  current.trace += hex32(action_index);
  current.trace.push_back(':');
  current.trace += hex32(value & 0xFFU);
  current.trace.push_back(';');
  return static_cast<std::uint8_t>(value);
}

inline std::uint8_t __fastcall find_unit_index(
    const std::uint16_t* action_record, void*) noexcept {
  auto& current = context();
  append(current.trace, {'f', 'i', 'n', 'd', '='});
  current.trace += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(action_record)));
  current.trace.push_back(':');
  current.trace += hex32(current.vector->unit_index & 0xFFU);
  current.trace.push_back(';');
  return static_cast<std::uint8_t>(current.vector->unit_index);
}

inline std::uint8_t __fastcall record_is_below_class_limit(
    const void* unit_record, void*) noexcept {
  auto& current = context();
  append(current.trace, {'u', 'n', 'i', 't', '='});
  current.trace += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(unit_record)));
  current.trace.push_back(':');
  current.trace += hex32(current.vector->unit_below_limit & 0xFFU);
  current.trace.push_back(';');
  return static_cast<std::uint8_t>(current.vector->unit_below_limit);
}

inline std::uint32_t __fastcall initialize_layout(void* receiver, void*) noexcept {
  auto& current = context();
  append(current.trace, {'i', 'n', 'i', 't', '='});
  current.trace += hex32(load_u32(receiver, 0x0CU));
  current.trace.push_back(':');
  current.trace += hex32(load_u32(receiver, 0x38U));
  current.trace.push_back(';');
  return current.vector->initialized;
}

inline void __fastcall run_transition(void*, void*) noexcept {
  append(context().trace, {'t', 'r', 'a', 'n', 's', 'i', 't', 'i', 'o', 'n',
                           ';'});
}

inline void __fastcall refresh_image(
    void* image, void*, std::uint32_t state) noexcept {
  auto& current = context();
  append(current.trace, {'i', 'm', 'a', 'g', 'e', '='});
  current.trace += hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(image)));
  current.trace.push_back(':');
  current.trace += hex32(state);
  current.trace.push_back(';');
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  Vector vector;
  std::string first_action;
  std::string second_action;
  std::string first_clear;
  std::string second_clear;
  std::string unit_index;
  std::string unit_below_limit;
  std::string initialized;
  while (stream >> vector.name >> first_action >> second_action >>
         first_clear >> second_clear >> unit_index >> unit_below_limit >>
         initialized) {
    vector.first_action = std::stoul(first_action, nullptr, 16);
    vector.second_action = std::stoul(second_action, nullptr, 16);
    vector.first_clear = std::stoul(first_clear, nullptr, 16);
    vector.second_clear = std::stoul(second_clear, nullptr, 16);
    vector.unit_index = std::stoul(unit_index, nullptr, 16);
    vector.unit_below_limit = std::stoul(unit_below_limit, nullptr, 16);
    vector.initialized = std::stoul(initialized, nullptr, 16);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {&vector, 0U, std::string()};

  auto dependencies = caocao::native::dialog_pause_build_dependencies();
  dependencies.action_record_is_clear = &action_record_is_clear;
  dependencies.find_unit_index = &find_unit_index;
  dependencies.record_is_below_class_limit = &record_is_below_class_limit;
  dependencies.initialize_layout = &initialize_layout;
  dependencies.run_transition = &run_transition;
  dependencies.refresh_image = &refresh_image;
  caocao::native::dialog_pause_build_dependencies() = dependencies;

  std::array<std::uint8_t, 0x88> object{};
  object.fill(0xA5U);
  store_u32(object.data(), 0x08U, kFirstImage);
  store_u32(object.data(), 0x34U, kSecondImage);
  caocao::native::build_dialog_pause_pair(
      object.data(), nullptr, vector.first_action, vector.second_action);
  caocao::native::reset_dialog_pause_build_dependencies();

  return current.trace + hex32(load_u32(object.data(), 0x00U)) +
      hex32(load_u32(object.data(), 0x0CU)) +
      hex32(load_u32(object.data(), 0x38U)) +
      hex32(load_u32(object.data(), 0x08U)) +
      hex32(load_u32(object.data(), 0x34U)) +
      hex_bytes(object.data(), object.size());
}

}  // namespace dialog_pause_build_test_support
