#pragma once

#include <caocao/native/stage_resource_name.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace stage_resource_name_test_support {

struct Vector {
  std::string name;
  std::uint32_t stage{0};
  std::int32_t kind{0};
  std::array<std::uint8_t, 32> expected{};
};

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split_tabs(const std::string& line) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto separator = line.find('\t', start);
    fields.push_back(line.substr(
        start, separator == std::string::npos ? std::string::npos
                                              : separator - start));
    if (separator == std::string::npos) return fields;
    start = separator + 1;
  }
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    const auto fields = split_tabs(line);
    if (fields.size() != 4U || fields[3].size() != 64U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.stage = parse_hex(fields[1]);
    vector.kind = static_cast<std::int32_t>(parse_hex(fields[2]));
    for (std::size_t index = 0; index < vector.expected.size(); ++index) {
      vector.expected[index] = static_cast<std::uint8_t>(
          parse_hex(fields[3].substr(index * 2U, 2U)));
    }
    result.push_back(vector);
  }
  return result;
}

inline std::string format_bytes(const std::array<std::uint8_t, 32>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::uppercase << std::setfill('0');
  for (const auto byte : bytes) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

inline std::string run(const Vector& vector) {
  std::array<std::uint8_t, 32> output;
  output.fill(0xA5U);
  caocao::native::format_stage_resource_name_41a995(
      reinterpret_cast<char*>(output.data()), vector.stage, vector.kind);
  return format_bytes(output);
}

}  // namespace stage_resource_name_test_support
