#pragma once

#include <caocao/native/environment_argument_table.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace environment_argument_table_test_support {

struct Vector {
  std::string name;
  std::vector<std::uint8_t> environment;
  std::string expected_trace;
};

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
    if (line.empty() || line[0] == '#') continue;
    const auto first = line.find('\t');
    const auto second = line.find('\t', first + 1U);
    vectors.push_back({line.substr(0, first),
                       parse_bytes(line.substr(
                           first + 1U, second - first - 1U)),
                       line.substr(second + 1U)});
  }
  return vectors;
}

inline std::string hex_text(const char* text) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  while (text != nullptr && *text != '\0') {
    output << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(*text++));
  }
  return output.str();
}

inline std::string trace;
inline char* environment_pointer = nullptr;
inline char* expected_environment = nullptr;
inline bool environment_freed = false;
inline std::uint32_t exit_message = 0U;

inline std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(size) + ';';
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      std::malloc(size)));
}

inline void __cdecl release(std::uint32_t block) noexcept {
  auto* pointer = reinterpret_cast<char*>(static_cast<std::uintptr_t>(block));
  if (pointer == expected_environment) {
    trace += "free-env;";
    environment_freed = true;
  } else {
    trace += "free-other;";
  }
}

inline void __cdecl terminate(std::uint32_t message) noexcept {
  exit_message = message;
  trace += "exit:" + std::to_string(message) + ';';
}

inline std::string run(const Vector& vector) {
  auto bytes = vector.environment;
  auto* block = static_cast<char*>(std::malloc(bytes.size()));
  std::memcpy(block, bytes.data(), bytes.size());
  environment_pointer = block;
  expected_environment = block;
  environment_freed = false;
  exit_message = 0U;
  trace.clear();

  auto& hooks = caocao::native::environment_argument_table_dependencies();
  caocao::native::reset_environment_argument_table_dependencies();
  char** table = nullptr;
  hooks.environment_block = &environment_pointer;
  hooks.argument_table = &table;
  hooks.allocate = &allocate;
  hooks.release = &release;
  hooks.terminate = &terminate;
  caocao::native::build_environment_argument_table();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " argv=";
  if (table == nullptr) {
    output << "null";
  } else {
    for (std::size_t index = 0; table[index] != nullptr; ++index) {
      if (index != 0U) output << ',';
      output << hex_text(table[index]);
    }
    if (table[0] == nullptr) output << "null";
  }
  output << " env=" << (environment_pointer == nullptr ? "null" : "live");

  if (table != nullptr) {
    for (std::size_t index = 0; table[index] != nullptr; ++index) {
      std::free(table[index]);
    }
    std::free(table);
  }
  if (!environment_freed) std::free(block);
  caocao::native::reset_environment_argument_table_dependencies();
  environment_pointer = nullptr;
  expected_environment = nullptr;
  return output.str();
}

}  // namespace environment_argument_table_test_support
