#pragma once

#include <caocao/native/koeicda_get_string_type_a.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_get_string_type_a_test_support {

struct Vector {
  std::string name;
  std::uint32_t initial_mode;
  std::uint32_t probe_result;
  std::uint32_t last_error;
  std::uint32_t information_type;
  std::vector<std::uint8_t> source;
  std::uint32_t source_length;
  bool caller_types;
  std::uint32_t initial_types;
  std::uint32_t code_page;
  std::uint32_t locale;
  std::uint32_t default_locale;
  std::uint32_t default_code_page;
  std::uint32_t default_types;
  std::uint32_t invalid_character_error;
  std::int32_t ansi_code_page;
  bool convert_failure;
  int wide_query;
  int wide_convert;
  int get_wide_result;
  int get_ansi_result;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::uint16_t default_types = 0U;
  void* converted = nullptr;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 21> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    if (fields[0].empty()) continue;
    vectors.push_back({
        fields[0], word(fields[1]), word(fields[2]), word(fields[3]),
        word(fields[4]), bytes(fields[5]), word(fields[6]),
        word(fields[7]) != 0U, word(fields[8]), word(fields[9]),
        word(fields[10]), word(fields[11]), word(fields[12]), word(fields[13]),
        word(fields[14]), static_cast<std::int32_t>(word(fields[15])),
        word(fields[16]) != 0U, std::stoi(fields[17]), std::stoi(fields[18]),
        std::stoi(fields[19]), std::stoi(fields[20]),
    });
  }
  return vectors;
}

inline std::string hex(const void* data, std::size_t size) {
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(bytes[index]);
  }
  return output.str();
}

int __stdcall get_string_type_w(
    std::uint32_t information_type, const wchar_t* source,
    int source_length, std::uint16_t* character_types) noexcept {
  auto& current = context();
  current.trace += "w:" + std::to_string(information_type) + ':' +
      std::to_string(source_length) + ':' +
      hex(source, static_cast<std::size_t>(source_length) * 2U) + ';';
  if (source_length == 1 && source[0] == L'\0') {
    character_types[0] = 0x9999U;
    return static_cast<int>(current.vector->probe_result);
  }
  character_types[0] = 0x1234U;
  return current.vector->get_wide_result;
}

int __stdcall get_string_type_a(
    std::uint32_t locale, std::uint32_t information_type, const char* source,
    int source_length, std::uint16_t* character_types) noexcept {
  auto& current = context();
  current.trace += "a:" + std::to_string(locale) + ':' +
      std::to_string(information_type) + ':';
  for (int index = 0; index < source_length; ++index) {
    std::ostringstream byte;
    byte << std::hex << std::setfill('0') << std::setw(2)
         << static_cast<unsigned>(static_cast<unsigned char>(source[index]));
    current.trace += byte.str();
  }
  current.trace += ';';
  character_types[0] = 0x2345U;
  return current.vector->get_ansi_result;
}

int __stdcall multi_byte_to_wide_char(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  auto& current = context();
  const bool query = destination == nullptr;
  std::string zero = "q";
  if (!query) {
    const auto* raw = reinterpret_cast<const std::uint8_t*>(destination);
    zero = std::all_of(
        raw, raw + static_cast<std::size_t>(destination_length) * 2U,
        [](std::uint8_t value) { return value == 0U; }) ? "1" : "0";
  }
  current.trace += "mb:" + std::to_string(code_page) + ':' +
      std::to_string(flags) + ':' + std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':' + zero + ';';
  if (query) return current.vector->wide_query;
  const auto count = std::min(
      destination_length,
      source_length < 0 ? static_cast<int>(std::strlen(source)) + 1
                        : source_length);
  for (int index = 0; index < count; ++index) {
    destination[index] = static_cast<unsigned char>(source[index]);
  }
  return current.vector->wide_convert;
}

std::uint32_t __stdcall get_last_error() noexcept {
  return context().vector->last_error;
}

std::int32_t __cdecl ansi_code_page(std::uint32_t locale) noexcept {
  context().trace += "ansi:" + std::to_string(locale) + ';';
  return context().vector->ansi_code_page;
}

char* __cdecl convert_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  auto& current = context();
  const auto length = *source_length == 0xffffffffU
      ? static_cast<std::uint32_t>(std::strlen(source)) + 1U : *source_length;
  current.trace += "convert:" + std::to_string(source_code_page) + ':' +
      std::to_string(destination_code_page) + ':' + std::to_string(length) +
      ':' + (destination == nullptr ? "null;" : "caller;");
  if (current.vector->convert_failure) return nullptr;
  if (destination != nullptr) {
    for (std::uint32_t index = 0; index < length; ++index) {
      destination[index] = static_cast<char>(source[index] - 0x20);
    }
    return destination;
  }
  current.converted = std::calloc(1U, length);
  auto* output = static_cast<char*>(current.converted);
  for (std::uint32_t index = 0; index < length; ++index) {
    output[index] = static_cast<char>(source[index] - 0x20);
  }
  *source_length = length;
  return output;
}

void __cdecl free_memory(void* memory) noexcept {
  context().trace += std::string("free:") +
      (memory == context().converted ? "converted;" : "foreign;");
  if (memory == context().converted) context().converted = nullptr;
  std::free(memory);
}

void* __cdecl calloc_memory(std::uint32_t count, std::uint32_t size) noexcept {
  return std::calloc(count, size);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  current.default_types = static_cast<std::uint16_t>(vector.initial_types);

  auto mode = vector.initial_mode;
  auto default_locale = vector.default_locale;
  auto default_code_page = vector.default_code_page;
  caocao::native::reset_koeicda_get_string_type_dependencies();
  auto& hooks = caocao::native::koeicda_get_string_type_dependencies();
  hooks.mode = &mode;
  hooks.default_locale = &default_locale;
  hooks.default_code_page = &default_code_page;
  hooks.get_string_type_w = &get_string_type_w;
  hooks.get_string_type_a = &get_string_type_a;
  hooks.multi_byte_to_wide_char = &multi_byte_to_wide_char;
  hooks.get_last_error = &get_last_error;
  hooks.ansi_code_page = &ansi_code_page;
  hooks.convert_code_page = &convert_code_page;
  hooks.calloc_memory = &calloc_memory;
  hooks.free_memory = &free_memory;

  std::vector<char> source(vector.source.begin(), vector.source.end());
  source.push_back('\0');
  auto source_length = static_cast<int>(vector.source_length);
  auto caller_types = static_cast<std::uint16_t>(vector.initial_types);
  const auto result = caocao::native::get_koeicda_string_type_a(
      vector.information_type, source.data(), source_length,
      vector.caller_types ? &caller_types : nullptr, vector.code_page,
      vector.locale,
      static_cast<int>(vector.invalid_character_error != 0U));

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << result
         << " mode=" << mode << " types=" << std::hex << std::setfill('0')
         << std::setw(4) << caller_types
         << " trace=" << current.trace;
  if (current.converted != nullptr) std::free(current.converted);
  caocao::native::reset_koeicda_get_string_type_dependencies();
  current.vector = nullptr;
  return output.str();
}

}  // namespace koeicda_get_string_type_a_test_support
