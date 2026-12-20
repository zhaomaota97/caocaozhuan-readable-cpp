#pragma once

#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_text_helpers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace text_formatting_test_support {

struct Vector {
  std::string name;
  std::uint32_t operation;
  std::uint32_t mode;
  std::vector<std::uint8_t> format;
  std::array<std::uint32_t, 6> arguments;
  std::uint32_t string_mask;
  std::array<std::vector<std::uint8_t>, 6> strings;
  std::uint32_t process_result;
  std::uint8_t initial_byte;
};

struct Context {
  const Vector* vector = nullptr;
  std::string process;
  std::string order;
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

inline std::string hex8(std::uint8_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(2) << static_cast<unsigned>(value);
  return stream.str();
}

inline std::string hex_bytes(const std::vector<std::uint8_t>& bytes) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : bytes) stream << std::setw(2) << unsigned(byte);
  return stream.str();
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoull(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1 < text.size(); index += 2) {
    result.push_back(static_cast<std::uint8_t>(
        parse_hex(text.substr(index, 2))));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::vector<std::string> fields;
    std::size_t start = 0;
    for (;;) {
      const auto separator = line.find('\t', start);
      fields.push_back(line.substr(start, separator - start));
      if (separator == std::string::npos) break;
      start = separator + 1;
    }
    if (fields.size() < 14U) continue;
    const auto process_result = fields[fields.size() - 2U];
    const auto initial_byte = fields.back();
    Vector vector{
        fields[0], parse_hex(fields[1]), parse_hex(fields[2]),
        parse_bytes(fields[3]),
        {parse_hex(fields[4]), parse_hex(fields[5]),
         parse_hex(fields[6]), parse_hex(fields[7]),
         parse_hex(fields[8]), parse_hex(fields[9])},
        parse_hex(fields[10]), {}, parse_hex(process_result),
        static_cast<std::uint8_t>(parse_hex(initial_byte))};
    vector.strings[0] = parse_bytes(fields[11]);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __cdecl process_character(
    void* object, std::uint8_t character) noexcept {
  auto& current = context();
  const bool expected =
      object == &caocao::native::fixed_text_layout_cursor_492f38();
  current.process += "process:object=" + hex32(expected ? 1U : 0U) +
      ":char=" + hex8(character) + ":trailing=00000000;";
  return current.vector->process_result;
}

inline std::uint32_t __cdecl begin() noexcept {
  context().order += "begin;";
  return 0;
}

inline std::uint32_t __cdecl end() noexcept {
  context().order += "end;";
  return 0;
}

inline std::uint32_t __cdecl unused_three(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

inline std::uint32_t __cdecl unused_five(
    std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

inline std::uint32_t __fastcall unused_walk(
    void*, void*, std::uint32_t, std::uint32_t) noexcept {
  return 0;
}

inline std::uint32_t __cdecl unused_append(
    void*, const std::uint8_t*) noexcept {
  return 0;
}

inline void install_dependencies() {
  caocao::native::formatted_text_dependencies() = {
      &process_character,
  };
  caocao::native::tile_text_helper_dependencies() = {
      &unused_three, &unused_five, &unused_walk,
      &begin, &unused_append, &end,
  };
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.vector = &vector;
  current.process.clear();
  current.order.clear();
  install_dependencies();

  auto& output = formatted_text_buffer_492e30();
  output.fill(vector.initial_byte);
  formatted_text_output_mode_492f30() = vector.mode;

  std::array<std::vector<std::uint8_t>, 6> string_storage;
  auto arguments = vector.arguments;
  for (std::size_t index = 0; index < arguments.size(); ++index) {
    const auto bit = 1U << index;
    if ((vector.string_mask & bit) == 0U ||
        vector.strings[index].empty()) {
      continue;
    }
    string_storage[index] = vector.strings[index];
    string_storage[index].push_back(0U);
    arguments[index] = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(string_storage[index].data()));
  }

  const auto arguments_before = arguments;
  std::vector<std::uint8_t> format = vector.format;
  format.push_back(0U);
  std::uint32_t result = 0;
  switch (vector.operation) {
    case 0x0040E56BU:
      result = format_text_40e56b(format.data(), arguments.data());
      break;
    case 0x0040FAA0U:
      draw_formatted_text_40faa0(
          nullptr, format.data(), arguments[0], arguments[1], arguments[2],
          arguments[3], arguments[4], arguments[5]);
      arguments = arguments_before;
      break;
    default:
      reset_formatted_text_dependencies();
      reset_tile_text_helper_dependencies();
      return {};
  }

  std::ostringstream output_text;
  output_text << "name=" << vector.name << " result=" << hex32(result)
              << " args=";
  for (std::size_t index = 0; index < arguments.size(); ++index) {
    const bool pointer = (vector.string_mask & (1U << index)) != 0U;
    output_text << hex32(
        pointer ? (string_storage[index].empty() ? 0U : index + 1U)
                : arguments[index]);
  }
  output_text << " process=" << current.process
              << " order=" << current.order
              << " buffer=" << hex_bytes(std::vector<std::uint8_t>(
                     output.begin(), output.end()));

  reset_formatted_text_dependencies();
  reset_tile_text_helper_dependencies();
  return output_text.str();
}

}  // namespace text_formatting_test_support
