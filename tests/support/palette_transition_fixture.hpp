#pragma once

#include <caocao/native/palette_blend.hpp>
#include <caocao/native/palette_transition.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace palette_transition_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation = 0;
  std::uint32_t argument = 0;
  std::uint32_t device_depth = 0;
  std::uint8_t palette_seed = 0;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint8_t generated_byte(
    std::uint8_t seed, std::size_t index,
    std::size_t stride, std::size_t addend) {
  return static_cast<std::uint8_t>(seed + index * stride + addend);
}

inline void fill_bytes(
    std::uint8_t* target, std::size_t size, std::uint8_t seed,
    std::size_t stride, std::size_t addend) {
  for (std::size_t index = 0; index < size; ++index) {
    target[index] = generated_byte(seed, index, stride, addend);
  }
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

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t __cdecl record_depth() noexcept {
  const auto value = context().vector->device_depth;
  context().trace += "depth=" + hex32(value) + ';';
  return value;
}

inline void __cdecl record_pump() noexcept {
  context().trace += "pump;";
}

inline void __cdecl record_surface_mode(std::uint32_t mode) noexcept {
  context().trace += "mode=" + hex32(mode) + ';';
}

inline void __cdecl record_animate(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept {
  context().trace += "animate=" + hex32(
      static_cast<std::uint32_t>(first)) + ':' + hex32(count) + ':' +
      hex32(crc32(source, static_cast<std::size_t>(count) * 3U)) + ';';
}

inline void __cdecl record_deadline(std::uint32_t amount) noexcept {
  context().trace += "deadline=" + hex32(amount) + ';';
}

inline void __cdecl record_wait() noexcept {
  context().trace += "wait;";
}

inline void __cdecl record_release() noexcept {
  context().trace += "release-475efa;";
}

inline void __cdecl record_flush() noexcept {
  context().trace += "flush-475f45;";
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open palette transition vectors");
  std::string line;
  if (!std::getline(stream, line)) {
    throw std::runtime_error("palette transition vector file has no header");
  }

  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, '\t')) fields.push_back(field);
    if (fields.size() != 5U) {
      throw std::runtime_error("malformed palette transition vector row");
    }
    const auto number = [&fields](std::size_t index) {
      return static_cast<std::uint32_t>(std::stoul(fields[index], nullptr, 16));
    };
    Vector vector;
    vector.name = fields[0];
    vector.operation = number(1);
    vector.argument = number(2);
    vector.device_depth = number(3);
    vector.palette_seed = static_cast<std::uint8_t>(number(4));
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& state = palette_blend_state();
  reset_palette_blend_state();
  fill_bytes(state.palette_497770.data(), state.palette_497770.size(),
             vector.palette_seed, 7U, 3U);

  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  reset_palette_transition_dependencies();
  palette_transition_dependencies() = {
      &record_depth,
      &record_pump,
      &record_surface_mode,
      &record_animate,
      &record_deadline,
      &record_wait,
      &record_release,
      &record_flush,
  };

  if (vector.operation == 0x41e222U) {
    fade_palette_to_black_41e222();
  } else if (vector.operation == 0x41e231U) {
    fade_loaded_palette_41e231(
        static_cast<std::int32_t>(vector.argument));
  } else if (vector.operation == 0x41e405U) {
    restore_loaded_palette_41e405();
  } else if (vector.operation == 0x41e5c2U) {
    release_and_fade_loaded_palette_41e5c2();
  } else if (vector.operation == 0x413ee2U) {
    (void)release_and_fade_and_return_one_413ee2();
  } else {
    throw std::runtime_error("unknown palette transition operation");
  }

  return "name=" + vector.name + " trace=" + current.trace +
         " palette=" + hex32(crc32(
             state.palette_497770.data(), state.palette_497770.size()));
}

}  // namespace palette_transition_test_support
