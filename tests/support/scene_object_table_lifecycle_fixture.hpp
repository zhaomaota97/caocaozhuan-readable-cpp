#pragma once

#include <caocao/native/scene_object_table_lifecycle.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_object_table_lifecycle_test_support {

constexpr std::size_t kObjectSize = 0x140U;
constexpr std::size_t kEntryCount = 0x28U;
constexpr std::size_t kSecondTableOffset = 0xa0U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::string table;
  std::uint32_t flag;
};

struct Context {
  Buffer* buffer = nullptr;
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
    std::array<std::string, 5> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2], fields[3],
                       parse_hex(fields[4])});
  }
  return vectors;
}

inline void store_u32(Buffer& buffer, std::size_t offset,
                      std::uint32_t value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline std::uint32_t load_u32(const Buffer& buffer, std::size_t offset) {
  std::uint32_t value = 0;
  std::memcpy(&value, buffer.data() + offset, sizeof(value));
  return value;
}

inline std::uint32_t pointer_value(void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline void seed_buffer(Buffer& buffer, const std::string& seed) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < buffer.size(); ++index) {
      buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    buffer.fill(static_cast<std::uint8_t>(parse_hex(seed)));
  }
}

inline void build_tables(Buffer& buffer, void* object,
                         const std::string& table) {
  for (std::size_t index = 0; index < kEntryCount; ++index) {
    std::uint32_t first = 0U;
    std::uint32_t second = 0U;
    if (table == "pattern") {
      first = pointer_value(static_cast<std::uint8_t*>(object) + index * 4U);
      second = pointer_value(static_cast<std::uint8_t*>(object) +
                             kSecondTableOffset + index * 4U);
    } else if (table == "duplicates") {
      first = pointer_value(static_cast<std::uint8_t*>(object) + 4U);
      second = pointer_value(static_cast<std::uint8_t*>(object) +
                             kSecondTableOffset + 0x10U);
    }
    store_u32(buffer, index * 4U, first);
    store_u32(buffer, kSecondTableOffset + index * 4U, second);
  }
}

inline void __cdecl release_scene_object(void* object) noexcept {
  auto& current = context();
  const auto pointer = reinterpret_cast<std::uintptr_t>(object);
  const auto base = reinterpret_cast<std::uintptr_t>(current.buffer->data());
  if (pointer == 0U) {
    current.trace += "null;";
  } else if (pointer >= base && pointer < base + kObjectSize) {
    current.trace += "offset=" + hex32(static_cast<std::uint32_t>(
        pointer - base)) + ";";
  } else {
    current.trace += "raw=" + hex32(static_cast<std::uint32_t>(pointer)) + ";";
  }
}

inline void normalize_tables(Buffer& buffer) {
  const auto base = reinterpret_cast<std::uintptr_t>(buffer.data());
  for (std::size_t index = 0; index < kEntryCount; ++index) {
    for (const auto offset : {index * 4U, kSecondTableOffset + index * 4U}) {
      const auto value = static_cast<std::uintptr_t>(load_u32(buffer, offset));
      if (value >= base && value < base + kObjectSize) {
        store_u32(buffer, offset, 0x80000000U |
            static_cast<std::uint32_t>(value - base));
      }
    }
  }
}

inline std::string encode(const Buffer& buffer) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : buffer) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  Buffer buffer{};
  seed_buffer(buffer, vector.seed);
  current.buffer = &buffer;
  current.trace.clear();
  build_tables(buffer, buffer.data(), vector.table);
  scene_object_table_lifecycle_dependencies() = {&release_scene_object};

  std::string result = "void";
  if (vector.operation == 0x00403470U) {
    const auto returned =
        initialize_scene_object_table_403470(buffer.data(), nullptr);
    result = returned == nullptr ? "null" : "object";
  } else if (vector.operation == 0x004034B0U) {
    release_scene_object_table_4034b0(buffer.data(), nullptr);
  } else if (vector.operation == 0x004032F0U) {
    const auto returned = destroy_scene_object_table_4032f0(
        buffer.data(), nullptr, vector.flag);
    result = returned == nullptr ? "null" : "object";
  }
  normalize_tables(buffer);
  reset_scene_object_table_lifecycle_dependencies();
  std::string output = "name=";
  output += vector.name;
  output += " result=";
  output += result;
  output += " buffer=";
  output += encode(buffer);
  output += " trace=";
  output += current.trace;
  return output;
}

}  // namespace scene_object_table_lifecycle_test_support

