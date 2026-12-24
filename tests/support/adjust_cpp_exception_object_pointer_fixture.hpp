#pragma once

#include <caocao/native/exact_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace adjust_cpp_exception_object_pointer_test_support {

struct Vector {
  std::string name;
  std::uint32_t base_offset = 0U;
  std::int32_t virtual_base_index = 0;
  std::int32_t virtual_base_delta = 0;
  std::int32_t value = 0;
  std::uint32_t expected_delta = 0U;
};

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 6U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]),
                       static_cast<std::int32_t>(parse_word(fields[2])),
                       static_cast<std::int32_t>(parse_word(fields[3])),
                       static_cast<std::int32_t>(parse_word(fields[4])),
                       parse_word(fields[5])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string run(const Vector& vector) {
  alignas(8) std::array<std::uint8_t, 64> object{};
  alignas(4) std::array<std::uint32_t, 8> virtual_base{};
  virtual_base.fill(0xA5A5A5A5U);

  if (vector.virtual_base_index >= 0) {
    const auto pointer = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(virtual_base.data() + 2));
    std::memcpy(object.data() + vector.virtual_base_index, &pointer,
                sizeof(pointer));
    auto* destination =
        reinterpret_cast<std::uint8_t*>(virtual_base.data() + 2) +
        vector.virtual_base_delta;
    std::memcpy(destination, &vector.value, sizeof(vector.value));
  }

  const auto base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(object.data()));
  const std::array<std::uint32_t, 3> adjustment = {
      vector.base_offset,
      static_cast<std::uint32_t>(vector.virtual_base_index),
      static_cast<std::uint32_t>(vector.virtual_base_delta),
  };
  const auto result = static_cast<std::uint32_t>(
      caocao::native::indexed_member_address(
          base, reinterpret_cast<const std::uint8_t*>(adjustment.data())));
  return "name=" + vector.name + " delta=" + hex8(result - base);
}

}  // namespace adjust_cpp_exception_object_pointer_test_support
