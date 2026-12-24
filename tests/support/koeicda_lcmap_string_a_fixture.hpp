#pragma once

#include <caocao/native/koeicda_lcmap_string_a.hpp>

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

namespace koeicda_lcmap_string_a_test_support {

struct Vector {
  std::string name;
  std::uint32_t mode;
  std::uint32_t probe_result;
  std::uint32_t last_error;
  std::uint32_t locale;
  std::uint32_t default_locale;
  std::uint32_t default_code_page;
  std::uint32_t flags;
  std::vector<std::uint8_t> source;
  std::uint32_t source_length;
  std::int32_t destination_capacity;
  std::uint32_t code_page;
  std::uint32_t invalid_character_error;
  std::int32_t ansi_code_page;
  int wide_query;
  int wide_convert;
  int map_wide_query;
  int map_wide_output;
  int wide_byte_output;
  int map_ansi_query;
  int map_ansi_output;
  bool converted_allocation_failure;
  bool converted_output_failure;
  bool result_defined;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  void* converted = nullptr;
  std::size_t converted_size = 0;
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
    std::array<std::string, 24> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    if (fields[0].empty()) continue;
    vectors.push_back({
        fields[0], word(fields[1]), word(fields[2]), word(fields[3]),
        word(fields[4]), word(fields[5]), word(fields[6]), word(fields[7]),
        bytes(fields[8]), word(fields[9]),
        static_cast<std::int32_t>(word(fields[10])), word(fields[11]),
        word(fields[12]), static_cast<std::int32_t>(word(fields[13])),
        std::stoi(fields[14]), std::stoi(fields[15]), std::stoi(fields[16]),
        std::stoi(fields[17]), std::stoi(fields[18]), std::stoi(fields[19]),
        std::stoi(fields[20]), word(fields[21]) != 0U,
        word(fields[22]) != 0U, word(fields[23]) != 0U,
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

int __stdcall map_string_w(
    std::uint32_t locale, std::uint32_t flags, const wchar_t* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  auto& current = context();
  current.trace += "mw:" + std::to_string(locale) + ':' +
      std::to_string(flags) + ':' + std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':' +
      (destination == nullptr ? "q;" : "o;");
  if (source_length == 1 && source[0] == L'\0') {
    return static_cast<int>(current.vector->probe_result);
  }
  if (destination == nullptr) return current.vector->map_wide_query;
  const auto count = std::min(destination_length, source_length);
  for (int index = 0; index < count; ++index) {
    auto value = source[index];
    if (value >= L'a' && value <= L'z') value -= L'a' - L'A';
    destination[index] = value;
  }
  return current.vector->map_wide_output;
}

int __stdcall map_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length) noexcept {
  auto& current = context();
  current.trace += "ma:" + std::to_string(locale) + ':' +
      std::to_string(flags) + ':' + std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':' +
      (destination == nullptr ? "q;" : "o;");
  if (destination == nullptr) return current.vector->map_ansi_query;
  const auto count = std::min(destination_length, source_length);
  for (int index = 0; index < count; ++index) {
    char value = source[index];
    if (value >= 'a' && value <= 'z') value = static_cast<char>(value - 0x20);
    destination[index] = value;
  }
  return current.vector->map_ansi_output;
}

int __stdcall multi_byte_to_wide_char(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  auto& current = context();
  const bool query = destination == nullptr;
  current.trace += "mb:" + std::to_string(code_page) + ':' +
      std::to_string(flags) + ':' + std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':' + (query ? "q;" : "o;");
  if (query) return current.vector->wide_query;
  const auto count = std::min(destination_length, source_length);
  for (int index = 0; index < count; ++index) {
    destination[index] = static_cast<unsigned char>(source[index]);
  }
  return current.vector->wide_convert;
}

int __stdcall wide_char_to_multi_byte(
    std::uint32_t code_page, std::uint32_t flags, const wchar_t* source,
    int source_length, char* destination, int destination_length,
    const char*, int*) noexcept {
  auto& current = context();
  current.trace += "wc:" + std::to_string(code_page) + ':' +
      std::to_string(flags) + ':' + std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':'
      + (destination == nullptr ? "q;" : "o;");
  if (destination == nullptr) {
    return current.vector->wide_byte_output;
  }
  const auto count = std::min(destination_length, source_length);
  for (int index = 0; index < count; ++index) {
    destination[index] = static_cast<char>(source[index]);
  }
  return current.vector->wide_byte_output;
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
  current.trace += "cv:" + std::to_string(source_code_page) + ':' +
      std::to_string(destination_code_page) + ':' + std::to_string(length) +
      ':' + (destination == nullptr ? "null;" : "caller;");
  if (destination == nullptr) {
    if (current.vector->converted_allocation_failure) return nullptr;
    current.converted = std::calloc(1U, length);
    current.converted_size = length;
    auto* output = static_cast<char*>(current.converted);
    for (std::uint32_t index = 0; index < length; ++index) {
      output[index] = static_cast<char>(source[index] - 0x20);
    }
    *source_length = length;
    return output;
  }
  if (current.vector->converted_output_failure) return nullptr;
  for (std::uint32_t index = 0; index < length; ++index) {
    destination[index] = static_cast<char>(source[index] - 0x20);
  }
  return destination;
}

void* __cdecl allocate_memory(std::uint32_t size) noexcept {
  return std::malloc(size == 0U ? 1U : size);
}

void __cdecl free_memory(void* memory) noexcept {
  context().trace += std::string("free:") +
      (memory == context().converted ? "converted;" : "foreign;");
  if (memory == context().converted) context().converted = nullptr;
  std::free(memory);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  auto mode = vector.mode;
  auto default_locale = vector.default_locale;
  auto default_code_page = vector.default_code_page;
  caocao::native::reset_koeicda_lcmap_string_dependencies();
  auto& hooks = caocao::native::koeicda_lcmap_string_dependencies();
  hooks.mode = &mode;
  hooks.default_locale = &default_locale;
  hooks.default_code_page = &default_code_page;
  hooks.map_string_w = &map_string_w;
  hooks.map_string_a = &map_string_a;
  hooks.multi_byte_to_wide_char = &multi_byte_to_wide_char;
  hooks.wide_char_to_multi_byte = &wide_char_to_multi_byte;
  hooks.get_last_error = &get_last_error;
  hooks.ansi_code_page = &ansi_code_page;
  hooks.convert_code_page = &convert_code_page;
  hooks.allocate_memory = &allocate_memory;
  hooks.free_memory = &free_memory;

  std::vector<char> source(vector.source.begin(), vector.source.end());
  source.push_back('\0');
  auto source_length = static_cast<int>(vector.source_length);
  const bool caller_buffer = vector.destination_capacity >= 0;
  std::vector<char> destination;
  if (caller_buffer) {
    destination.resize(std::max<std::size_t>(
        static_cast<std::size_t>(vector.destination_capacity) + 16U, 64U),
        static_cast<char>(0xCC));
  }
  const auto result = caocao::native::map_koeicda_string_a(
      vector.locale, vector.flags, source.data(), source_length,
      caller_buffer ? destination.data() : nullptr, vector.destination_capacity,
      vector.code_page,
      static_cast<int>(vector.invalid_character_error != 0U));

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << result << " mode=" << mode
         << " length=" << std::hex << std::setw(8) << std::setfill('0')
         << static_cast<std::uint32_t>(source_length) << " destination=";
  if (caller_buffer) {
    output << hex(destination.data(), destination.size());
  }
  output << " trace=" << current.trace;
  if (current.converted != nullptr) std::free(current.converted);
  caocao::native::reset_koeicda_lcmap_string_dependencies();
  current.vector = nullptr;
  return output.str();
}

}  // namespace koeicda_lcmap_string_a_test_support
