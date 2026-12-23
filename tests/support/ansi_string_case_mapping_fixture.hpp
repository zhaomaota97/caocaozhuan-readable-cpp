#pragma once

#include <caocao/native/ansi_string_case_mapping.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace ansi_string_case_mapping_test_support {

struct Vector {
  std::string name;
  std::uint32_t locale = 0;
  std::uint32_t flags = 0;
  std::uint32_t input_lo = 0;
  std::uint32_t input_hi = 0;
  std::uint32_t input_length = 0;
  std::uint32_t output_length = 0;
  std::uint32_t code_page = 0;
  std::uint32_t default_code_page = 0;
  std::uint32_t conversion_flags = 0;
  std::uint32_t initial_mode = 0;
  std::uint32_t wide_probe_result = 0;
  std::uint32_t ansi_probe_result = 0;
  std::uint32_t ansi_result = 0;
  std::uint32_t wide_length_result = 0;
  std::uint32_t wide_map_result = 0;
  std::uint32_t wide_count_first = 0;
  std::uint32_t wide_count_second = 0;
  std::uint32_t allocation_first_result = 0;
  std::uint32_t allocation_second_result = 0;
  std::uint32_t wide_to_narrow_result = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
  std::array<std::uint8_t, 0x40> first_buffer{};
  std::array<std::uint8_t, 0x40> second_buffer{};
  std::array<std::uint8_t, 0x10> output_buffer{};
  std::uint32_t wide_calls = 0;
  std::uint32_t ansi_calls = 0;
  std::uint32_t multi_byte_calls = 0;
  std::uint32_t allocation_calls = 0;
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

inline std::string hex_bytes(const std::uint8_t* input, std::int32_t length) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::int32_t index = 0; index < length; ++index) {
    stream << std::setw(2) << static_cast<std::uint32_t>(input[index]);
  }
  return stream.str();
}

inline std::string hex_wide(const wchar_t* input, std::int32_t length) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (std::int32_t index = 0; index < length; ++index) {
    stream << std::setw(4)
           << (static_cast<std::uint32_t>(input[index]) & 0xffffU);
  }
  return stream.str();
}

inline std::string output_kind(const void* output) {
  auto& current = context();
  if (output == nullptr) return "query";
  if (output == current.first_buffer.data()) return "first";
  if (output == current.second_buffer.data()) return "second";
  if (output == current.output_buffer.data()) return "output";
  return "foreign";
}

inline std::int32_t __stdcall map_ansi(
    std::uint32_t locale, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    char* output, std::int32_t output_length) noexcept {
  auto& current = context();
  const bool probe = current.vector->initial_mode == 0U &&
      current.ansi_calls == 0U;
  const auto result = probe ? current.vector->ansi_probe_result
                            : current.vector->ansi_result;
  current.events += "ansi:probe=" + std::string(probe ? "1" : "0") +
      ":locale=" + hex32(locale) + ":flags=" + hex32(flags) +
      ":bytes=" + hex_bytes(
          reinterpret_cast<const std::uint8_t*>(input), input_length) +
      ":length=" + hex32(static_cast<std::uint32_t>(input_length)) +
      ":capacity=" + hex32(static_cast<std::uint32_t>(output_length)) +
      ":out=" + output_kind(output) + ":result=" + hex32(
          static_cast<std::uint32_t>(result)) + ';';
  ++current.ansi_calls;
  if (output != nullptr && result != 0) {
    output[0] = 'a';
    output[1] = 'b';
    output[2] = 'c';
    output[3] = 'd';
  }
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall map_wide(
    std::uint32_t locale, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  auto& current = context();
  const bool probe = current.vector->initial_mode == 0U &&
      current.wide_calls == 0U;
  const auto nonprobe_index = current.wide_calls - (probe ? 0U : 1U);
  const auto result = probe ? current.vector->wide_probe_result
      : nonprobe_index == 0U ? current.vector->wide_length_result
                             : current.vector->wide_map_result;
  current.events += "wide:probe=" + std::string(probe ? "1" : "0") +
      ":locale=" + hex32(locale) + ":flags=" + hex32(flags) +
      ":text=" + hex_wide(input, input_length) + ":length=" +
      hex32(static_cast<std::uint32_t>(input_length)) + ":capacity=" +
      hex32(static_cast<std::uint32_t>(output_length)) + ":out=" +
      output_kind(output) + ":result=" + hex32(
          static_cast<std::uint32_t>(result)) + ';';
  ++current.wide_calls;
  if (!probe && nonprobe_index != 0U && output != nullptr && result != 0) {
    for (std::int32_t index = 0; index < input_length; ++index) {
      output[index] = static_cast<wchar_t>(0x51 + index);
    }
  }
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall multi_byte_to_wide(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  auto& current = context();
  const bool first = current.multi_byte_calls == 0U;
  const auto result = first ? current.vector->wide_count_first
                            : current.vector->wide_count_second;
  current.events += "mb:first=" + std::string(first ? "1" : "0") +
      ":code-page=" + hex32(code_page) + ":flags=" + hex32(flags) +
      ":bytes=" + hex_bytes(
          reinterpret_cast<const std::uint8_t*>(input), input_length) +
      ":length=" + hex32(static_cast<std::uint32_t>(input_length)) +
      ":capacity=" + hex32(static_cast<std::uint32_t>(output_length)) +
      ":out=" + output_kind(output) + ":result=" + hex32(result) + ';';
  ++current.multi_byte_calls;
  if (!first && output != nullptr && result != 0) {
    for (std::int32_t index = 0; index < result; ++index) {
      output[index] = static_cast<wchar_t>(0x41 + index);
    }
  }
  return static_cast<std::int32_t>(result);
}

inline std::int32_t __stdcall wide_to_multi_byte(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    char* output, std::int32_t output_length,
    const char*, std::int32_t*) noexcept {
  auto& current = context();
  const auto result = current.vector->wide_to_narrow_result;
  current.events += "narrow:code-page=" + hex32(code_page) +
      ":flags=" + hex32(flags) + ":text=" +
      hex_wide(input, input_length) + ":length=" + hex32(
          static_cast<std::uint32_t>(input_length)) + ":capacity=" +
      hex32(static_cast<std::uint32_t>(output_length)) + ":out=" +
      output_kind(output) + ":result=" + hex32(result) + ';';
  const auto signed_result = static_cast<std::int32_t>(result);
  if (output != nullptr && signed_result > 0) {
    for (std::int32_t index = 0; index < signed_result; ++index) {
      output[index] = static_cast<char>(0x31 + index);
    }
  }
  return signed_result;
}

inline void* __cdecl allocate_buffer(std::int32_t bytes) noexcept {
  auto& current = context();
  ++current.allocation_calls;
  const bool first = current.allocation_calls == 1U;
  const auto result = first ? current.vector->allocation_first_result
                            : current.vector->allocation_second_result;
  current.events += "alloc:call=" +
      std::string(first ? "1" : "2") + ":bytes=" +
      hex32(static_cast<std::uint32_t>(bytes)) + ":result=" +
      hex32(result) + ';';
  return result == 0U ? nullptr
      : first ? static_cast<void*>(current.first_buffer.data())
              : static_cast<void*>(current.second_buffer.data());
}

inline void __cdecl release_buffer(void* buffer) noexcept {
  auto& current = context();
  const auto kind = buffer == nullptr ? "null"
      : buffer == current.first_buffer.data() ? "first"
      : buffer == current.second_buffer.data() ? "second" : "foreign";
  current.events += std::string("release:") + kind + ';';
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
    vector.locale = parse_hex(field(line, 1));
    vector.flags = parse_hex(field(line, 2));
    vector.input_lo = parse_hex(field(line, 3));
    vector.input_hi = parse_hex(field(line, 4));
    vector.input_length = parse_hex(field(line, 5));
    vector.output_length = parse_hex(field(line, 6));
    vector.code_page = parse_hex(field(line, 7));
    vector.default_code_page = parse_hex(field(line, 8));
    vector.conversion_flags = parse_hex(field(line, 9));
    vector.initial_mode = parse_hex(field(line, 10));
    vector.wide_probe_result = parse_hex(field(line, 11));
    vector.ansi_probe_result = parse_hex(field(line, 12));
    vector.ansi_result = parse_hex(field(line, 13));
    vector.wide_length_result = parse_hex(field(line, 14));
    vector.wide_map_result = parse_hex(field(line, 15));
    vector.wide_count_first = parse_hex(field(line, 16));
    vector.wide_count_second = parse_hex(field(line, 17));
    vector.allocation_first_result = parse_hex(field(line, 18));
    vector.allocation_second_result = parse_hex(field(line, 19));
    vector.wide_to_narrow_result = parse_hex(field(line, 20));
    vector.expected = field(line, 21);
    vectors.push_back(vector);
  }
  return vectors;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  current.first_buffer.fill(0);
  current.second_buffer.fill(0);
  current.output_buffer.fill(0x77);
  current.wide_calls = 0;
  current.ansi_calls = 0;
  current.multi_byte_calls = 0;
  current.allocation_calls = 0;
  caocao::native::reset_ansi_string_case_dependencies();
  caocao::native::set_text_case_api_mode(vector.initial_mode);
  caocao::native::set_text_conversion_code_page(vector.default_code_page);
  caocao::native::ansi_string_case_dependencies() = {
      &map_ansi,
      &map_wide,
      &multi_byte_to_wide,
      &wide_to_multi_byte,
      &allocate_buffer,
      &release_buffer,
  };

  std::array<char, 16> input{};
  for (std::uint32_t index = 0; index < 8U; ++index) {
    input[index] = static_cast<char>(vector.input_lo >> (index * 8U));
  }
  for (std::uint32_t index = 0; index < 8U; ++index) {
    input[index + 8U] = static_cast<char>(vector.input_hi >> (index * 8U));
  }
  const auto result = caocao::native::map_ansi_string_case(
      vector.locale, vector.flags, input.data(),
      static_cast<std::int32_t>(vector.input_length),
      reinterpret_cast<char*>(current.output_buffer.data()),
      static_cast<std::int32_t>(vector.output_length), vector.code_page,
      vector.conversion_flags);

  caocao::native::reset_ansi_string_case_dependencies();
  caocao::native::set_text_case_api_mode(0);
  caocao::native::set_text_conversion_code_page(0);
  std::string output = "name=" + vector.name;
  output += " ret=" + hex32(static_cast<std::uint32_t>(result));
  output += " out=" + hex_bytes(current.output_buffer.data(), 8);
  output += " events=" + current.events;
  return output;
}

}  // namespace ansi_string_case_mapping_test_support
