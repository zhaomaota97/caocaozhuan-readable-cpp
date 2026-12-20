#pragma once

#include <caocao/native/scene_thread_start.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_thread_start_test_support {

constexpr std::size_t kObjectSize = 0x80U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::string seed;
  std::uint32_t first;
  std::uint32_t second;
  std::uint32_t open_result;
  std::uint32_t thread_handle;
};

struct Context {
  Buffer* object = nullptr;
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

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], fields[1], parse_hex(fields[2]),
                       parse_hex(fields[3]), parse_hex(fields[4]),
                       parse_hex(fields[5])});
  }
  return vectors;
}

inline std::uint32_t object_offset(const void* pointer) {
  const auto numeric = reinterpret_cast<std::uintptr_t>(pointer);
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  if (numeric >= base && numeric < base + kObjectSize) {
    return static_cast<std::uint32_t>(numeric - base);
  }
  return static_cast<std::uint32_t>(numeric);
}

inline std::uint32_t __cdecl open_file(
    void* handle_slot, const std::uint32_t* path, std::uint16_t mode) noexcept {
  auto& current = context();
  current.trace += "open=handle:" + hex32(object_offset(handle_slot)) +
                   ",path:" + hex32(object_offset(path)) +
                   ",mode:" + hex32(mode) + ";";
  return current.vector->open_result;
}

inline std::uint32_t __stdcall create_thread(
    void*, std::uint32_t, void* start_address, void* parameter,
    std::uint32_t creation_flags, std::uint32_t*) noexcept {
  auto& current = context();
  current.trace += "thread=start:" + hex32(object_offset(start_address)) +
                   ",parameter:" + hex32(object_offset(parameter)) +
                   ",flags:" + hex32(creation_flags) + ";";
  return current.vector->thread_handle;
}

inline int __stdcall set_thread_priority(void* thread, int priority) noexcept {
  auto& current = context();
  current.trace += "priority=handle:" + hex32(object_offset(thread)) +
                   ",value:" + hex32(static_cast<std::uint32_t>(priority)) +
                   ";";
  return 1;
}

inline std::string encode(const Buffer& object) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : object) {
    stream << std::setw(2) << static_cast<unsigned>(byte);
  }
  return stream.str();
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  Buffer object{};
  current.object = &object;
  current.vector = &vector;
  current.trace.clear();
  if (vector.seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(vector.seed)));
  }
  std::memset(object.data(), 0, 4U);
  std::memset(object.data() + 4U, 0, 4U);
  std::memset(object.data() + 8U, 0, 4U);
  std::memset(object.data() + 0xcU, 0, 4U);
  const auto path = reinterpret_cast<const std::uint32_t*>(object.data() + 0x68U);
  const auto path_bytes = reinterpret_cast<std::uint8_t*>(object.data() + 0x68U);
  const std::array<std::uint8_t, 8> path_text{
      'S', 'C', 'E', 'N', 'E', '.', 'D', 'A'};
  std::memcpy(path_bytes, path_text.data(), path_text.size());

  auto& dependencies = caocao::native::scene_thread_start_dependencies();
  dependencies.open_file = &open_file;
  dependencies.create_thread = &create_thread;
  dependencies.set_thread_priority = &set_thread_priority;
  const auto result = caocao::native::start_scene_file_thread_402f7f(
      object.data(), nullptr, path, vector.first, vector.second);
  caocao::native::reset_scene_thread_start_dependencies();

  const auto row = "name=" + vector.name + " result=" + hex32(result) +
                   " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_thread_start_test_support
