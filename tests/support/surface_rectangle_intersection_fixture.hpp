#pragma once

#include <caocao/native/game_globals.hpp>

#include <array>
#include <bit>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace surface_rectangle_intersection_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::array<std::int32_t, 4> rectangle;
  std::array<std::int32_t, 4> clip;
};

inline std::int32_t parse_hex(const std::string& text) {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(std::stoull(text, nullptr, 16)));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open rectangle vector file");
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 9> fields;
    std::size_t start = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto separator = line.find('\t', start);
      const auto length = separator == std::string::npos
                              ? std::string::npos
                              : separator - start;
      fields[index] = line.substr(start, length);
      if (index + 1 != fields.size()) start = separator + 1;
    }
    vectors.push_back({
        fields[0],
        {parse_hex(fields[1]), parse_hex(fields[2]), parse_hex(fields[3]),
         parse_hex(fields[4])},
        {parse_hex(fields[5]), parse_hex(fields[6]), parse_hex(fields[7]),
         parse_hex(fields[8])}});
  }
  return vectors;
}

inline std::string hex8(std::int32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << std::bit_cast<std::uint32_t>(value);
  return output.str();
}

inline std::string run(const Vector& vector) {
  std::array<std::int32_t, 4> output = {
      0x11223344, 0x55667788, 0x55667788, 0x55667788};
  const auto result = intersect_surface_rectangle_47d689(
      output, vector.rectangle, vector.clip);
  std::ostringstream stream;
  stream << "name=" << vector.name << " result=" << result << " output="
         << hex8(output[0]) << ',' << hex8(output[1]) << ','
         << hex8(output[2]) << ',' << hex8(output[3]);
  return stream.str();
}

}  // namespace surface_rectangle_intersection_test_support
