#pragma once

#include <caocao/native/character_case_mapping.hpp>

#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace character_case_mapping_test_support {

struct Vector {
  std::string name;
  std::uint32_t character;
  std::uint32_t locale;
  std::uint32_t code_page_version;
  std::uint32_t low_flags;
  std::uint32_t high_flags;
  std::uint32_t classify_result;
  std::uint32_t map_result;
  std::uint32_t mapped_value;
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

inline std::uint16_t __cdecl lookup_flags(std::uint32_t index) noexcept {
  const auto low = context().vector->character & 0xFFU;
  if ((index & 0xFFU) == ((context().vector->character >> 8) & 0xFFU)) {
    return static_cast<std::uint16_t>(context().vector->high_flags);
  }
  if ((index & 0xFFU) == low) {
    return static_cast<std::uint16_t>(context().vector->low_flags);
  }
  return 0U;
}

inline std::uint32_t __cdecl classify_character(
    std::uint32_t character, std::uint32_t flags) noexcept {
  context().events += "classify:character=" + hex32(character) +
      ":flags=" + hex32(flags) + ":result=" +
      hex32(context().vector->classify_result) + ';';
  return context().vector->classify_result;
}

inline std::int32_t __cdecl map_case(
    void* locale, std::uint32_t map_flags, const char* input,
    std::uint32_t input_length, std::uint32_t* output,
    std::uint32_t output_length, std::uint32_t code_page,
    std::uint32_t conversion_flags) noexcept {
  std::ostringstream bytes;
  bytes << std::hex << std::nouppercase << std::setfill('0');
  for (std::uint32_t index = 0; index < input_length; ++index) {
    bytes << std::setw(2) << static_cast<std::uint32_t>(
        static_cast<unsigned char>(input[index]));
  }
  context().events += "map:locale=" +
      hex32(static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(locale))) +
      ":flags=" + hex32(map_flags) + ":bytes=" + bytes.str() +
      ":length=" + hex32(input_length) + ":capacity=" +
      hex32(output_length) + ":code-page=" + hex32(code_page) +
      ":conversion=" + hex32(conversion_flags) + ":result=" +
      hex32(context().vector->map_result) + ';';
  if (context().vector->map_result != 0U) {
    *output = context().vector->mapped_value;
  }
  return static_cast<std::int32_t>(context().vector->map_result);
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
    vector.locale = parse_hex(field(line, 2));
    vector.code_page_version = parse_hex(field(line, 3));
    vector.low_flags = parse_hex(field(line, 4));
    vector.high_flags = parse_hex(field(line, 5));
    vector.classify_result = parse_hex(field(line, 6));
    vector.map_result = parse_hex(field(line, 7));
    vector.mapped_value = parse_hex(field(line, 8));
    vector.expected = field(line, 9);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::reset_character_case_mapping_state();
  auto& state = caocao::native::character_case_mapping_state();
  state.locale = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.locale));
  state.code_page_version =
      static_cast<std::int32_t>(vector.code_page_version);
  caocao::native::character_case_mapping_dependencies() = {
      &lookup_flags,
      &classify_character,
      &map_case,
      nullptr,
  };
  const auto result = caocao::native::lowercase_narrow_character(
      vector.character);
  caocao::native::reset_character_case_mapping_dependencies();
  caocao::native::reset_character_case_mapping_state();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " events=" + current.events;
}

}  // namespace character_case_mapping_test_support
