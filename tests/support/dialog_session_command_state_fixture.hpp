#pragma once

#include <caocao/native/dialog_session_command_state.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace dialog_session_command_state_test_support {

struct Vector {
  std::string name;
  std::uint8_t seed{0};
};

struct Result {
  std::string name;
  std::array<std::uint8_t, 0x110> buffer{};
};

inline std::uint8_t parse_byte(const std::string& value) {
  return static_cast<std::uint8_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto separator = line.find('\t');
    if (separator == std::string::npos) continue;
    vectors.push_back({line.substr(0, separator), parse_byte(line.substr(separator + 1))});
  }
  return vectors;
}

inline Result run(const Vector& vector) {
  Result result;
  result.name = vector.name;
  for (std::size_t index = 0; index < result.buffer.size(); ++index) {
    result.buffer[index] = static_cast<std::uint8_t>(
        vector.seed + index * 73U + (index >> 3));
  }
  caocao::native::reset_dialog_session_command_state(
      result.buffer.data(), nullptr);
  return result;
}

inline std::string format(const Result& result) {
  std::ostringstream stream;
  stream << result.name << '|';
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto value : result.buffer) {
    stream << std::setw(2) << static_cast<unsigned>(value);
  }
  return stream.str();
}

}  // namespace dialog_session_command_state_test_support
