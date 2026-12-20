#pragma once

#include <caocao/native/scene_lifecycle_members.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_lifecycle_members_test_support {

constexpr std::size_t kBufferSize = 0xfe0;
using Buffer = std::array<std::uint8_t, kBufferSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t count;
  std::uint32_t target;
  std::uint32_t word_294;
  std::array<std::uint32_t, 6> slots;
};

inline std::string events;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 11> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    Vector vector{fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
                  parse_hex(fields[3]), parse_hex(fields[4]), {}};
    for (std::size_t index = 0; index < vector.slots.size(); ++index) {
      vector.slots[index] = parse_hex(fields[index + 5]);
    }
    vectors.push_back(vector);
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

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline void __cdecl record_free(std::uint32_t block) noexcept {
  events += "free=" + hex32(block) + ";";
}

inline std::string encode(const Buffer& buffer) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string text(buffer.size() * 2U, '0');
  for (std::size_t index = 0; index < buffer.size(); ++index) {
    text[index * 2U] = kHex[buffer[index] >> 4U];
    text[index * 2U + 1U] = kHex[buffer[index] & 0x0fU];
  }
  return text;
}

inline std::string run(const Vector& vector, Buffer& buffer) {
  for (std::size_t index = 0; index < buffer.size(); ++index) {
    buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
  }
  buffer[0x319] = static_cast<std::uint8_t>(vector.count);
  store_u32(buffer, 0x294, vector.word_294);
  for (std::size_t index = 0; index < vector.slots.size(); ++index) {
    store_u32(buffer, 0xdfc + index * 4U, vector.slots[index]);
  }
  events.clear();
  caocao::native::scene_tracked_free_entry() = &record_free;

  std::uint32_t result = 0;
  if (vector.operation == 0x004011F2U) {
    result = caocao::native::clear_scene_arrays_4011f2(buffer.data(), nullptr);
  } else if (vector.operation == 0x00401425U) {
    result = caocao::native::remove_tracked_scene_pointer_401425(
        buffer.data(), nullptr, vector.target);
  } else if (vector.operation == 0x004016ABU) {
    caocao::native::destroy_scene_members_4016ab(buffer.data(), nullptr);
  } else {
    return {};
  }
  caocao::native::reset_scene_tracked_free_entry();
  return "name=" + vector.name + " result=" + hex32(result) +
         " frees=" + events + " buffer=" + encode(buffer);
}

}  // namespace scene_lifecycle_members_test_support
