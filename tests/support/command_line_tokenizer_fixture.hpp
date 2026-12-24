#pragma once

#include <caocao/native/command_line_tokenizer.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace command_line_tokenizer_test_support {

struct Vector {
  std::string name;
  std::vector<std::uint8_t> command;
  bool argv_enabled{false};
  bool output_enabled{false};
  std::string expected_trace;
};

inline std::uint32_t parse_hex(const std::string& text) {
  if (text.empty()) return 0;
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> bytes;
  bytes.reserve(text.size() / 2U);
  for (std::size_t offset = 0; offset + 1U < text.size(); offset += 2U) {
    bytes.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(offset, 2), nullptr, 16)));
  }
  return bytes;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    std::istringstream fields(line);
    std::array<std::string, 5> values;
    for (auto& value : values) std::getline(fields, value, '\t');
    vectors.push_back({values[0], parse_bytes(values[1]),
                       parse_hex(values[2]) != 0U,
                       parse_hex(values[3]) != 0U, values[4]});
  }
  return vectors;
}

inline std::string hex_byte(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(value);
  return stream.str();
}

using CommandLineEntry = void(__cdecl*)(char*, char**, char*, int*, int*);

inline std::string run_with(const Vector& vector, CommandLineEntry entry) {
  std::vector<std::uint8_t> command = vector.command;
  command.push_back(0U);
  std::array<std::uint8_t, 2048> output;
  output.fill(0xCDU);
  std::array<char*, 64> argv;
  argv.fill(reinterpret_cast<char*>(static_cast<std::uintptr_t>(0xCDCDCDCDU)));
  int argument_count = -1;
  int character_count = -1;

  entry(
      reinterpret_cast<char*>(command.data()),
      vector.argv_enabled ? argv.data() : nullptr,
      vector.output_enabled ? reinterpret_cast<char*>(output.data()) : nullptr,
      &argument_count, &character_count);

  std::ostringstream trace;
  trace << "name=" << vector.name << " argc=" << argument_count
        << " chars=" << character_count << " argv=";
  if (!vector.argv_enabled) {
    trace << "null";
  } else {
    for (int index = 0; index < argument_count; ++index) {
      if (index != 0) trace << ',';
      const auto pointer = argv[static_cast<std::size_t>(index)];
      if (pointer == nullptr) {
        trace << "null";
      } else {
        trace << (pointer - reinterpret_cast<char*>(output.data()));
      }
    }
  }
  trace << " buffer=";
  if (!vector.output_enabled) {
    trace << "null";
  } else {
    for (int index = 0; index < character_count; ++index) {
      trace << hex_byte(output[static_cast<std::size_t>(index)]);
    }
  }
  return trace.str();
}

inline std::string run(const Vector& vector) {
  return run_with(
      vector, &caocao::native::tokenize_native_command_line);
}

}  // namespace command_line_tokenizer_test_support
