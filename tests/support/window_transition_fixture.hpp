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
  std::uint32_t visible_valid = 0;
  std::uint32_t window_handle = 0;
  std::uint32_t visible_handle = 0;
  std::uint32_t activation_count = 0;
  std::uint32_t surface_count = 0;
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

inline std::int32_t __stdcall record_is_window_visible(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "visible=" + hex32(value) + ';';
  return context().vector->visible_valid != 0 ? 1 : 0;
}

inline void* __stdcall record_get_device_context(void* window) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window));
  context().trace += "getdc=" + hex32(value) + ';';
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x50000000U));
}

inline std::int32_t __stdcall record_release_device_context(
    void* window, void* device_context) noexcept {
  context().trace += "releasedc=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return 1;
}

inline std::int32_t __stdcall record_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  context().trace += "invalidate=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ':' +
      std::to_string(erase) + ':' +
      (rectangle == nullptr ? "0" : "1") + ';';
  return 1;
}

inline std::int32_t __stdcall record_update_window(void* window) noexcept {
  context().trace += "update=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(window))) + ';';
  return 1;
}

inline void __cdecl record_begin_visible(void*) noexcept {
  context().trace += "begin462bde;";
}

inline void __cdecl record_end_visible(void*) noexcept {
  context().trace += "end462cf4;";
}

inline void* __cdecl record_initialize_surface(
    void* surface_object, void* device_context) noexcept {
  context().trace += "init409b08=" + hex32(method_offset(surface_object)) +
      ':' + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(device_context))) + ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x42424242U));
}

inline void* __cdecl record_refresh_surface(void* surface_object) noexcept {
  context().trace += "refresh40a51c=" + hex32(method_offset(surface_object)) +
      ';';
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x43434343U));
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
    if (fields.size() != 9U) {
      throw std::runtime_error("malformed window transition vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.window_valid = number(2);
    vector.visible_valid = number(3);
    vector.window_handle = number(4);
    vector.visible_handle = number(5);
    vector.activation_count = number(6);
    vector.surface_count = number(7);
    vector.object_seed = static_cast<std::uint8_t>(number(8));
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
  const auto visible_window = static_cast<std::uintptr_t>(
      vector.visible_handle);
  std::memcpy(object.data() + 8U, &window, sizeof(window));
  std::memcpy(object.data() + 0x14U, &vector.activation_count,
              sizeof(vector.activation_count));
  if (vector.operation == 0x46308dU || vector.operation == 0x463111U) {
    std::memcpy(object.data() + 0x0cU, &vector.surface_count,
                sizeof(vector.surface_count));
  } else {
    std::memcpy(object.data() + 0x0cU, &visible_window,
                sizeof(visible_window));
  }
  if (vector.operation == 0x475efaU || vector.operation == 0x475f45U) {
    constexpr std::size_t string_offsets[] = {0x18U, 0x4cU, 0x80U};
    for (const auto offset : string_offsets) {
      std::memcpy(object.data() + offset + 8U, &window, sizeof(window));
      std::memcpy(object.data() + offset + 0x0cU, &visible_window,
                  sizeof(visible_window));
      std::memcpy(object.data() + offset + 0x14U, &vector.activation_count,
                  sizeof(vector.activation_count));
    }
    constexpr std::size_t secondary_offsets[] = {0xb4U, 0xe0U};
    for (const auto offset : secondary_offsets) {
      std::memcpy(object.data() + offset + 8U, &window, sizeof(window));
      std::memcpy(object.data() + offset + 0x0cU, &vector.surface_count,
                  sizeof(vector.surface_count));
    }
  }

  auto& current = context();
  current.vector = &vector;
  current.object = object.data();
  current.trace.clear();
  reset_window_transition_dependencies();
  window_transition_dependencies() = {
      &record_is_window,
      &record_lock_window_update,
      &retain_window_activation_462d7c,
      &release_window_activation_462dc9,
      &retain_window_surface_46308d,
      &release_window_surface_463111,
      &record_is_window_visible,
      &record_get_device_context,
      &record_release_device_context,
      &record_invalidate_rect,
      &record_update_window,
      &record_begin_visible,
      &record_end_visible,
      &record_initialize_surface,
      &record_refresh_surface,
  };

  if (vector.operation == 0x475efaU) {
    release_transition_object_475efa(object.data());
  } else if (vector.operation == 0x475f45U) {
    flush_transition_object_475f45(object.data());
  } else if (vector.operation == 0x462d7cU) {
    retain_window_activation_462d7c(object.data());
  } else if (vector.operation == 0x462dc9U) {
    release_window_activation_462dc9(object.data());
  } else if (vector.operation == 0x46308dU) {
    retain_window_surface_46308d(object.data());
  } else if (vector.operation == 0x463111U) {
    release_window_surface_463111(object.data());
  } else {
    throw std::runtime_error("unknown window transition operation");
  }

  return "name=" + vector.name + " trace=" + current.trace +
         " object=" + hex32(crc32(object.data(), object.size()));
}

}  // namespace window_transition_test_support
