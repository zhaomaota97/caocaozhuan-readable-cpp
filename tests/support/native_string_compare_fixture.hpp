#pragma once

#include <caocao/native/exact_helpers.hpp>

#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace native_string_compare_test_support {

struct Vector {
  std::string name;
  std::vector<std::uint8_t> left;
  std::vector<std::uint8_t> right;
  std::int32_t expected_result;
};

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream fields(line);
    std::string name;
    std::string left;
    std::string right;
    std::string expected;
    std::getline(fields, name, '\t');
    std::getline(fields, left, '\t');
    std::getline(fields, right, '\t');
    std::getline(fields, expected, '\t');
    vectors.push_back({name, parse_bytes(left), parse_bytes(right),
                       std::stoi(expected)});
  }
  return vectors;
}

inline std::int32_t run(const Vector& vector) {
  return caocao::native::compare_native_strings(
      vector.left.data(), vector.right.data());
}

}  // namespace native_string_compare_test_support
