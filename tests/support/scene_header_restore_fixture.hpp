#pragma once

#include <caocao/native/scene_lifecycle_reset.hpp>
#include <caocao/native/small_forwarder_variants.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace scene_header_restore_test_support {

constexpr std::size_t kObjectSize = 0x40U;
using Buffer = std::array<std::uint8_t, kObjectSize>;

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::string seed;
  std::uint32_t duration;
  std::uint32_t first_result;
  std::uint32_t second_result;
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
    vectors.push_back({fields[0], parse_hex(fields[1]), fields[2],
                       parse_hex(fields[3]), parse_hex(fields[4]),
                       parse_hex(fields[5])});
  }
  return vectors;
}

inline void seed_object(Buffer& object, const std::string& seed,
                        std::uint32_t duration) {
  if (seed == "pattern") {
    for (std::size_t index = 0; index < object.size(); ++index) {
      object[index] = static_cast<std::uint8_t>(index * 37U + 11U);
    }
  } else {
    object.fill(static_cast<std::uint8_t>(parse_hex(seed)));
  }
  std::memcpy(object.data() + 0x20U, &duration, sizeof(duration));
}

inline std::string argument_offset(std::uint32_t value) {
  const auto base = reinterpret_cast<std::uintptr_t>(context().object->data());
  if (value >= base && value < base + kObjectSize) {
    return hex32(static_cast<std::uint32_t>(value - base));
  }
  return hex32(value);
}

inline std::uint32_t __fastcall call_forward_slot_2(
    void*, void*, std::uint32_t first, std::uint32_t second) noexcept {
  auto& current = context();
  current.trace += "seek=" + argument_offset(first) + "," + hex32(second) + ";";
  return current.vector->first_result;
}

inline std::uint32_t __fastcall call_forward_slot_1(
    void*, void*, std::uint32_t first, std::uint32_t second) noexcept {
  auto& current = context();
  current.trace += "read=" + argument_offset(first) + "," + hex32(second) + ";";
  return current.vector->second_result;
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
  seed_object(object, vector.seed, vector.duration);

  if (vector.operation == 0x00402F21U) {
    std::memcpy(object.data() + 0x24U, &vector.first_result,
                sizeof(vector.first_result));
    std::memcpy(object.data() + 0x28U, &vector.second_result,
                sizeof(vector.second_result));
  }

  auto& dependencies = caocao::native::small_forwarder_variant_dependencies();
  dependencies.call_forward_slot_2 = &call_forward_slot_2;
  dependencies.call_forward_slot_1 = &call_forward_slot_1;

  std::uint32_t result = 0;
  if (vector.operation == 0x00419184U) {
    result = caocao::native::forward_default_read_at(
        object.data(), nullptr, vector.duration,
        vector.first_result, vector.second_result);
  } else if (vector.operation == 0x00402805U) {
    result = caocao::native::restore_scene_header(
        object.data(), nullptr);
  } else if (vector.operation == 0x00402F21U) {
    result = caocao::native::scene_file_size(
        object.data(), nullptr);
  } else {
    caocao::native::reset_small_forwarder_variant_dependencies();
    current.object = nullptr;
    current.vector = nullptr;
    return {};
  }

  caocao::native::reset_small_forwarder_variant_dependencies();
  const auto row = "name=" + vector.name + " result=" + hex32(result) +
                   " object=" + encode(object) + " events=" + current.trace;
  current.object = nullptr;
  current.vector = nullptr;
  return row;
}

}  // namespace scene_header_restore_test_support
