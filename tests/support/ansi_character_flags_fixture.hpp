#pragma once

#include <caocao/native/character_case_mapping.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace ansi_character_flags_test_support {

struct Vector {
  std::string name;
  std::uint32_t character;
  std::uint32_t flags;
  std::uint32_t table_word;
  std::uint32_t type_result;
  std::uint32_t type_output;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::string hex_bytes(const char* input, std::int32_t length) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::int32_t index = 0; index < length; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(
        static_cast<unsigned char>(input[index]));
  }
  return stream.str();
}

inline std::int32_t __cdecl lookup_character_type(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept {
  context().events += "type=" + hex32(character_type) + ":bytes=" +
      hex_bytes(input, input_length) + ":length=" +
      hex32(static_cast<std::uint32_t>(input_length)) + ":code-page=" +
      hex32(code_page) + ":locale=" + hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(locale))) + ":conversion=" +
      hex32(conversion_flags) + ":result=" +
      hex32(context().vector->type_result) + ';';
  if (context().vector->type_result != 0U) {
    *output = static_cast<std::uint16_t>(context().vector->type_output);
  }
  return static_cast<std::int32_t>(context().vector->type_result);
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::string field(const std::string& line, std::size_t index) {
  std::size_t start = 0;
  for (std::size_t current = 0; current < index; ++current) {
    const auto separator = line.find('\t', start);
    if (separator == std::string::npos) return {};
    start = separator + 1;
  }
  const auto separator = line.find('\t', start);
  return line.substr(start, separator == std::string::npos
                                ? std::string::npos
                                : separator - start);
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    Vector vector{field(line, 0)};
    vector.character = parse_hex(field(line, 1));
    vector.flags = parse_hex(field(line, 2));
    vector.table_word = parse_hex(field(line, 3));
    vector.type_result = parse_hex(field(line, 4));
    vector.type_output = parse_hex(field(line, 5));
    vector.expected = field(line, 6);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::reset_character_case_mapping_state();
  caocao::native::reset_character_case_mapping_dependencies();

  std::array<std::uint16_t, 0x100> table{};
  table[vector.character & 0xFFU] =
      static_cast<std::uint16_t>(vector.table_word);
  table[(vector.character >> 8) & 0xFFU] =
      static_cast<std::uint16_t>(vector.table_word);
  auto& state = caocao::native::character_case_mapping_state();
  state.ansi_character_flags = table.data();
  caocao::native::character_case_mapping_dependencies().lookup_character_type =
      &lookup_character_type;

  const auto result = caocao::native::lookup_ansi_character_flags(
      vector.character, vector.flags);
  caocao::native::reset_character_case_mapping_dependencies();
  caocao::native::reset_character_case_mapping_state();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace ansi_character_flags_test_support
