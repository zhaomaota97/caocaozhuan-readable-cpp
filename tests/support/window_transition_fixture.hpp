#pragma once

#include <caocao/native/window_transition.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_transition_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t window_valid = 0;
  std::uint32_t window_handle = 0;
  std::uint8_t object_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  void* object = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint8_t generated_byte(
    std::uint8_t seed, std::size_t index,
    std::size_t stride, std::size_t addend) {
  return static_cast<std::uint8_t>(seed + index * stride + addend);
}

inline std::uint32_t crc32(const std::uint8_t* data, std::size_t size) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    crc ^= data[index];
    for (int bit = 0; bit < 8; ++bit) {
      const auto mask = 0U - (crc & 1U);
      crc = (crc >> 1U) ^ (0xedb88320U & mask);
    }
  }
  return ~crc;
}

inline std::uint32_t method_offset(void* method_object) {
  return static_cast<std::uint32_t>(
      static_cast<std::uint8_t*>(method_object) -
      static_cast<std::uint8_t*>(context().object));
}

inline std::int32_t __stdcall record_is_window(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "iswindow=" + hex32(value) + ';';
  return context().vector->window_valid != 0 ? 1 : 0;
}

inline std::int32_t __stdcall record_lock_window_update(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "lock=" + hex32(value) + ';';
  return 1;
}

inline void __cdecl record_release_string(void* method_object) noexcept {
  context().trace += "m7c=" + hex32(method_offset(method_object)) + ';';
}

inline void __cdecl record_deactivate_string(void* method_object) noexcept {
  context().trace += "mdc9=" + hex32(method_offset(method_object)) + ';';
}

inline void __cdecl record_release_secondary(void* method_object) noexcept {
  context().trace += "m8d=" + hex32(method_offset(method_object)) + ';';
}

inline void __cdecl record_deactivate_secondary(void* method_object) noexcept {
  context().trace += "m111=" + hex32(method_offset(method_object)) + ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open window transition vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("window transition vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 5U) {
      throw std::runtime_error("malformed window transition vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.window_valid = number(2);
    vector.window_handle = number(3);
    vector.object_seed = static_cast<std::uint8_t>(number(4));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  std::array<std::uint8_t, 0x10c> object{};
  for (std::size_t index = 0; index < object.size(); ++index) {
    object[index] = generated_byte(vector.object_seed, index, 11U, 5U);
  }
  const auto window = static_cast<std::uintptr_t>(vector.window_handle);
  std::memcpy(object.data() + 8U, &window, sizeof(window));

  auto& current = context();
  current.vector = &vector;
  current.object = object.data();
  current.trace.clear();
  reset_window_transition_dependencies();
  window_transition_dependencies() = {
      &record_is_window,
      &record_lock_window_update,
      &record_release_string,
      &record_deactivate_string,
      &record_release_secondary,
      &record_deactivate_secondary,
  };

  if (vector.operation == 0x475efaU) {
    release_transition_object_475efa(object.data());
  } else if (vector.operation == 0x475f45U) {
    flush_transition_object_475f45(object.data());
  } else {
    throw std::runtime_error("unknown window transition operation");
  }

  return "name=" + vector.name + " trace=" + current.trace +
         " object=" + hex32(crc32(object.data(), object.size()));
}

}  // namespace window_transition_test_support
