#pragma once

#include <caocao/native/ansi_character_type.hpp>
#include <caocao/native/character_case_mapping.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace ansi_character_type_test_support {

struct Vector {
  std::string name;
  std::uint32_t character_type = 0;
  std::uint32_t input = 0;
  std::uint32_t input_length = 0;
  std::uint32_t code_page = 0;
  std::uint32_t default_code_page = 0;
  std::uint32_t locale = 0;
  std::uint32_t conversion_flags = 0;
  std::uint32_t initial_api_mode = 0;
  std::uint32_t wide_probe_result = 0;
  std::uint32_t ansi_probe_result = 0;
  std::uint32_t ansi_lookup_result = 0;
  std::uint32_t wide_count_first = 0;
  std::uint32_t wide_count_second = 0;
  std::uint32_t allocation_result = 0;
  std::uint32_t wide_lookup_result = 0;
  std::uint32_t wide_output = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<wchar_t, 16> wide_buffer{};
  std::uint32_t wide_calls = 0;
  std::uint32_t ansi_calls = 0;
  std::uint32_t mb_calls = 0;
  bool buffer_allocated = false;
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

inline std::string hex_wide(const wchar_t* input, std::int32_t length) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::int32_t index = 0; index < length; ++index) {
    stream << std::setw(4) << (static_cast<std::uint32_t>(input[index]) & 0xffffU);
  }
  return stream.str();
}

inline std::int32_t __stdcall lookup_wide(
    std::uint32_t character_type, const wchar_t* input,
    std::int32_t input_length, std::uint16_t* output) noexcept {
  auto& current = context();
  const bool probe = current.vector->initial_api_mode == 0U &&
      current.wide_calls == 0U;
  const auto result = probe ? current.vector->wide_probe_result
                            : current.vector->wide_lookup_result;
  current.events += std::string("wide:probe=") + (probe ? "1" : "0") +
      ":type=" + hex32(character_type) + ":text=" +
      hex_wide(input, input_length) + ":length=" +
      hex32(static_cast<std::uint32_t>(input_length)) + ":result=" +
      hex32(result) + ';';
  ++current.wide_calls;
  if (!probe && result != 0U) {
    *output = static_cast<std::uint16_t>(current.vector->wide_output);
  }
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall lookup_ansi(
    std::uint32_t locale, std::uint32_t character_type,
    const char* input, std::int32_t input_length,
    std::uint16_t* output) noexcept {
  auto& current = context();
  const bool probe = current.vector->initial_api_mode == 0U &&
      current.ansi_calls == 0U;
  const auto result = probe ? current.vector->ansi_probe_result
                            : current.vector->ansi_lookup_result;
  current.events += std::string("ansi:probe=") + (probe ? "1" : "0") +
      ":locale=" + hex32(locale) + ":type=" + hex32(character_type) +
      ":bytes=" + hex_bytes(input, input_length) + ":length=" +
      hex32(static_cast<std::uint32_t>(input_length)) + ":result=" +
      hex32(result) + ';';
  ++current.ansi_calls;
  if (!probe && result != 0U) {
    *output = static_cast<std::uint16_t>(current.vector->wide_output);
  }
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall multi_byte_to_wide(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  auto& current = context();
  const bool first = current.mb_calls == 0U;
  const auto result = first ? current.vector->wide_count_first
                            : current.vector->wide_count_second;
  current.events += std::string("mb:first=") + (first ? "1" : "0") +
      ":code-page=" + hex32(code_page) + ":flags=" + hex32(flags) +
      ":bytes=" + hex_bytes(input, input_length) + ":length=" +
      hex32(static_cast<std::uint32_t>(input_length)) + ":capacity=" +
      hex32(static_cast<std::uint32_t>(output_length)) + ":result=" +
      hex32(result) + ';';
  ++current.mb_calls;
  if (!first && result != 0U && output != nullptr) {
    for (std::int32_t index = 0; index < result; ++index) {
      output[index] = static_cast<wchar_t>(0x41 + index);
    }
  }
  return static_cast<std::int32_t>(result);
}

inline void* __cdecl allocate_buffer(
    std::int32_t element_size, std::int32_t element_count) noexcept {
  auto& current = context();
  current.events += "alloc:size=" + hex32(
      static_cast<std::uint32_t>(element_size)) + ":count=" +
      hex32(static_cast<std::uint32_t>(element_count)) + ":result=" +
      hex32(current.vector->allocation_result) + ';';
  current.buffer_allocated = current.vector->allocation_result != 0U;
  return current.buffer_allocated ? current.wide_buffer.data() : nullptr;
}

inline void __cdecl release_buffer(void* buffer) noexcept {
  auto& current = context();
  const bool matched = buffer != nullptr &&
      buffer == current.wide_buffer.data();
  current.events += std::string("release:") +
      (buffer == nullptr ? "null" : matched ? "buffer" : "foreign") + ';';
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
    vector.character_type = parse_hex(field(line, 1));
    vector.input = parse_hex(field(line, 2));
    vector.input_length = parse_hex(field(line, 3));
    vector.code_page = parse_hex(field(line, 4));
    vector.default_code_page = parse_hex(field(line, 5));
    vector.locale = parse_hex(field(line, 6));
    vector.conversion_flags = parse_hex(field(line, 7));
    vector.initial_api_mode = parse_hex(field(line, 8));
    vector.wide_probe_result = parse_hex(field(line, 9));
    vector.ansi_probe_result = parse_hex(field(line, 10));
    vector.ansi_lookup_result = parse_hex(field(line, 11));
    vector.wide_count_first = parse_hex(field(line, 12));
    vector.wide_count_second = parse_hex(field(line, 13));
    vector.allocation_result = parse_hex(field(line, 14));
    vector.wide_lookup_result = parse_hex(field(line, 15));
    vector.wide_output = parse_hex(field(line, 16));
    vector.expected = field(line, 17);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.wide_buffer.fill(0);
  current.wide_calls = 0;
  current.ansi_calls = 0;
  current.mb_calls = 0;
  current.buffer_allocated = false;
  caocao::native::reset_ansi_character_type_dependencies();
  caocao::native::reset_character_case_mapping_state();

  caocao::native::set_text_conversion_code_page(vector.default_code_page);
  caocao::native::set_text_conversion_api_mode(vector.initial_api_mode);
  caocao::native::character_case_mapping_state().locale =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.locale));
  caocao::native::ansi_character_type_dependencies() = {
      &lookup_wide,
      &lookup_ansi,
      &multi_byte_to_wide,
      &allocate_buffer,
      &release_buffer,
  };

  std::array<char, 16> input{};
  for (std::uint32_t index = 0; index < vector.input_length; ++index) {
    input[index] = static_cast<char>(vector.input >> (index * 8U));
  }
  std::uint16_t output = 0x7777U;
  const auto result = caocao::native::map_ansi_character_type(
      vector.character_type, input.data(),
      static_cast<std::int32_t>(vector.input_length), &output,
      vector.code_page, nullptr, vector.conversion_flags);

  caocao::native::reset_ansi_character_type_dependencies();
  caocao::native::set_text_conversion_code_page(0);
  caocao::native::set_text_conversion_api_mode(0);
  caocao::native::reset_character_case_mapping_state();
  return "name=" + vector.name + " ret=" + hex32(
      static_cast<std::uint32_t>(result)) + " out=" + hex32(output) +
      " events=" + current.events;
}

}  // namespace ansi_character_type_test_support
