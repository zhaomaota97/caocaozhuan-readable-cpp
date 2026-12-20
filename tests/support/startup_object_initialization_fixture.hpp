#pragma once

#include <caocao/native/startup_object_initialization.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace startup_object_initialization_test_support {

constexpr std::size_t kBufferSize = 0xfe0;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
};

using Buffer = std::array<std::uint8_t, kBufferSize>;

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
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1);
    vectors.push_back({line.substr(0, first), parse_hex(
        line.substr(first + 1, second - first - 1)), line.substr(second + 1)});
  }
  return vectors;
}

inline void seed_buffer(Buffer& buffer, const std::string& seed) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < buffer.size(); ++index) {
      buffer[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
    return;
  }
  buffer.fill(static_cast<std::uint8_t>(parse_hex(seed)));
}

inline std::string encode(const Buffer& buffer) {
  static constexpr char kHex[] = "0123456789abcdef";
  std::string text;
  text.resize(buffer.size() * 2U);
  for (std::size_t index = 0; index < buffer.size(); ++index) {
    text[index * 2U] = kHex[buffer[index] >> 4U];
    text[index * 2U + 1U] = kHex[buffer[index] & 0x0fU];
  }
  return text;
}

inline std::string run(const Vector& vector, Buffer& buffer) {
  seed_buffer(buffer, vector.seed);
  void* result = nullptr;
  switch (vector.operation) {
    case 0x004033B0U:
      result = caocao::native::initialize_scene_storage_4033b0(buffer.data());
      break;
    case 0x00401265U:
      result = caocao::native::initialize_large_scene_401265(buffer.data());
      break;
    case 0x00403510U:
      result = caocao::native::initialize_registry_state_403510(buffer.data());
      break;
    default:
      return {};
  }
  const std::uint32_t result_offset = result == buffer.data()
      ? 0U : static_cast<std::uint32_t>(
            reinterpret_cast<std::uint8_t*>(result) - buffer.data());
  std::ostringstream output;
  output << "name=" << vector.name
         << " result=" << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << result_offset << " buffer=" << encode(buffer);
  return output.str();
}

}  // namespace startup_object_initialization_test_support
