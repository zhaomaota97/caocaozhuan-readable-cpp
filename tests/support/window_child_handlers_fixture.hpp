#pragma once

#include <caocao/native/window_child_handlers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace window_child_handlers_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t message;
  std::uint32_t wparam;
  std::uint32_t lparam;
  std::uint32_t old_procedure;
  std::uint32_t window;
  std::uint32_t child;
  std::uint32_t device_context;
  std::uint32_t provided_result;
  std::uint8_t object_seed;
};

struct Context {
  const Vector* vector;
  std::array<std::uint8_t, 0x20> object;
  std::string trace;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::setfill('0') << std::setw(8) << value;
  return stream.str();
}

inline std::uint32_t crc32_masked(const std::uint8_t* source, std::size_t size,
                                  std::size_t skip_start,
                                  std::size_t skip_end) {
  std::uint32_t crc = 0xffffffffU;
  for (std::size_t index = 0; index < size; ++index) {
    const auto value = index >= skip_start && index < skip_end ? 0U : source[index];
    crc ^= value;
    for (int bit = 0; bit < 8; ++bit) {
      crc = (crc >> 1U) ^ (0xedb88320U & (0U - (crc & 1U)));
    }
  }
  return ~crc;
}

inline std::intptr_t __stdcall call_window_proc(
    void* previous, void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  current.trace += "call-proc=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(previous))) +
      ':' + hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + hex32(message) + ':' + hex32(static_cast<std::uint32_t>(wparam)) +
      ':' + hex32(static_cast<std::uint32_t>(lparam)) + ';';
  return static_cast<std::intptr_t>(current.vector->provided_result);
}

inline void __cdecl paint_child(void* device_context, void* window,
                                const void* rectangle, std::uint32_t flags,
                                const void* extra) noexcept {
  auto& current = context();
  current.trace += "paint=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(device_context))) +
      ':' + hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + (rectangle == nullptr ? std::string("null") : std::string("rect")) +
      ':' + hex32(flags) + ':' + (extra == nullptr ? "null" : "extra") + ';';
}

inline std::int32_t __stdcall show_window(void* window, std::int32_t command) noexcept {
  auto& current = context();
  current.trace += "show=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window))) +
      ':' + hex32(static_cast<std::uint32_t>(command)) + ';';
  return 1;
}

inline void* __stdcall set_parent(void* child, void* parent) noexcept {
  auto& current = context();
  current.trace += "parent=" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(child))) +
      ':' + (parent == nullptr ? "null" : "parent") + ';';
  return nullptr;
}

inline std::uint32_t __fastcall dispatch_virtual(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& current = context();
  std::uint32_t child = 0;
  std::memcpy(&child, static_cast<const std::uint8_t*>(object) + 0x0cU,
              sizeof(child));
  current.trace += "virtual=" + hex32(message) + ':' +
      hex32(static_cast<std::uint32_t>(wparam)) + ':' +
      hex32(static_cast<std::uint32_t>(lparam)) + ':' + hex32(child) + ';';
  return current.vector->provided_result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("failed to open child handler vectors");
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 11U) {
      throw std::runtime_error("malformed child handler vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.message = number(2);
    vector.wparam = number(3);
    vector.lparam = number(4);
    vector.old_procedure = number(5);
    vector.window = number(6);
    vector.child = number(7);
    vector.device_context = number(8);
    vector.provided_result = number(9);
    vector.object_seed = static_cast<std::uint8_t>(number(10));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  for (std::size_t index = 0; index < current.object.size(); ++index) {
    current.object[index] = static_cast<std::uint8_t>(
        vector.object_seed + index * 7U + 3U);
  }
  std::memcpy(current.object.data() + 0x04U, &vector.old_procedure, 4U);
  std::memcpy(current.object.data() + 0x08U, &vector.window, 4U);
  std::memcpy(current.object.data() + 0x0cU, &vector.child, 4U);

  caocao::native::window_child_handler_dependencies() = {
      &call_window_proc,
      &paint_child,
      &show_window,
      &set_parent,
      &dispatch_virtual,
  };

  std::uint32_t result = 0;
  if (vector.operation == 0x4629dfU) {
    result = static_cast<std::uint32_t>(
        caocao::native::forward_child_window_message_4629df(
            current.object.data(), nullptr, vector.message, vector.wparam,
            static_cast<std::intptr_t>(vector.lparam)));
  } else if (vector.operation == 0x462a0cU) {
    caocao::native::paint_attached_child_window_462a0c(
        current.object.data(), nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(
            vector.device_context)));
  } else if (vector.operation == 0x462af9U) {
    caocao::native::detach_child_window_462af9(current.object.data(), nullptr);
  } else if (vector.operation == 0x462f3dU) {
    result = caocao::native::handle_child_window_message_462f3d(
        current.object.data(), nullptr, vector.message, vector.wparam,
        static_cast<std::intptr_t>(vector.lparam));
  } else {
    throw std::runtime_error("unknown child handler operation");
  }

  caocao::native::reset_window_child_handler_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      current.trace + " object=" +
      hex32(crc32_masked(current.object.data(), current.object.size(), 0U, 4U));
}

}  // namespace window_child_handlers_test_support
