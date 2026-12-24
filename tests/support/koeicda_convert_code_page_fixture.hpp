#pragma once

#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_runtime.hpp>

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

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace koeicda_convert_code_page_test_support {

struct Vector {
  std::string name;
  std::uint32_t source_code_page;
  std::uint32_t destination_code_page;
  std::vector<std::uint8_t> source;
  std::uint32_t length;
  std::int32_t destination_capacity;
  bool source_code_page_info;
  bool destination_code_page_info;
  bool multi_byte_query;
  bool multi_byte_convert;
  bool wide_byte_query;
  bool wide_byte_output;
  bool calloc;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::size_t allocated_size = 0;
  void* allocated_pointer = nullptr;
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
  result.reserve(text.size() / 2U);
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
    std::array<std::string, 13> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    if (fields[0].empty()) continue;
    vectors.push_back({
        fields[0], word(fields[1]), word(fields[2]), bytes(fields[3]),
        word(fields[4]), static_cast<std::int32_t>(word(fields[5])),
        word(fields[6]) != 0U, word(fields[7]) != 0U,
        word(fields[8]) != 0U, word(fields[9]) != 0U,
        word(fields[10]) != 0U, word(fields[11]) != 0U,
        word(fields[12]) != 0U,
    });
  }
  return vectors;
}

inline std::string hex(const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t __stdcall get_code_page_info(
    std::uint32_t code_page, caocao::native::KoeicdaCodePageInfo* information)
    noexcept {
  auto& current = context();
  const bool first =
      code_page == current.vector->source_code_page &&
      code_page != current.vector->destination_code_page;
  const bool second =
      code_page == current.vector->destination_code_page &&
      code_page != current.vector->source_code_page;
  const auto result = ::GetCPInfo(
      code_page, reinterpret_cast<CPINFO*>(information));
  const bool forced = first ? current.vector->source_code_page_info
                            : current.vector->destination_code_page_info;
  current.trace += "cp:" + hex32(code_page) + ':' +
      (result != 0 && forced ? "1;" : "0;");
  return result != 0 && forced ? 1U : 0U;
}

inline int __stdcall multi_byte_to_wide_char(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  auto& current = context();
  const bool query = destination == nullptr;
  const bool enabled = query ? current.vector->multi_byte_query
                             : current.vector->multi_byte_convert;
  std::string zero = "q";
  if (!query && destination_length > 0) {
    const auto* raw = reinterpret_cast<const std::uint8_t*>(destination);
    zero = std::all_of(
        raw, raw + static_cast<std::size_t>(destination_length) * 2U,
        [](std::uint8_t value) { return value == 0U; }) ? "1" : "0";
  }
  current.trace += "mb:" + hex32(code_page) + ':' + hex32(flags) + ':' +
      std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':' + zero + ';';
  return enabled ? ::MultiByteToWideChar(
      code_page, flags, source, source_length, destination,
      destination_length) : 0;
}

inline int __stdcall wide_char_to_multi_byte(
    std::uint32_t code_page, std::uint32_t flags, const wchar_t* source,
    int source_length, char* destination, int destination_length,
    const char* default_character, int* used_default_character) noexcept {
  auto& current = context();
  const bool query = destination == nullptr;
  const bool enabled = query ? current.vector->wide_byte_query
                             : current.vector->wide_byte_output;
  current.trace += "wc:" + hex32(code_page) + ':' + hex32(flags) + ':' +
      std::to_string(source_length) + ':' +
      std::to_string(destination_length) + ':'
      + (query ? "q;" : "o;");
  return enabled ? ::WideCharToMultiByte(
      code_page, flags, source, source_length, destination,
      destination_length, default_character, used_default_character) : 0;
}

inline void* __cdecl calloc_memory(
    std::uint32_t count, std::uint32_t size) noexcept {
  auto& current = context();
  if (!current.vector->calloc) {
    current.trace += "calloc:" + std::to_string(count) + ':' +
        std::to_string(size) + ":0;";
    return nullptr;
  }
  auto* result = std::calloc(count, size);
  current.trace += "calloc:" + std::to_string(count) + ':' +
      std::to_string(size) + (result == nullptr ? ":0;" : ":1;");
  if (result != nullptr) {
    current.allocated_pointer = result;
    current.allocated_size = static_cast<std::size_t>(count) * size;
  }
  return result;
}

inline void __cdecl free_memory(void* memory) noexcept {
  context().trace += std::string("free:") +
      (memory == context().allocated_pointer ? "owned;" : "foreign;");
  if (memory == context().allocated_pointer) {
    context().allocated_pointer = nullptr;
  }
  std::free(memory);
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  caocao::native::reset_koeicda_convert_code_page_dependencies();
  auto& hooks = caocao::native::koeicda_convert_code_page_dependencies();
  hooks.get_code_page_info = &get_code_page_info;
  hooks.multi_byte_to_wide_char = &multi_byte_to_wide_char;
  hooks.wide_char_to_multi_byte = &wide_char_to_multi_byte;
  hooks.calloc_memory = &calloc_memory;
  hooks.free_memory = &free_memory;

  std::vector<char> source(vector.source.begin(), vector.source.end());
  source.push_back('\0');
  auto length = vector.length;
  const bool caller_buffer = vector.destination_capacity >= 0;
  std::vector<char> destination;
  if (caller_buffer) {
    destination.resize(std::max<std::size_t>(
        static_cast<std::size_t>(vector.destination_capacity) + 16U, 64U),
        static_cast<char>(0xCC));
  }
  auto* result = caocao::native::convert_koeicda_code_page(
      vector.source_code_page, vector.destination_code_page, source.data(),
      &length, caller_buffer ? destination.data() : nullptr,
      vector.destination_capacity);

  std::string state;
  if (result == nullptr) {
    state = "null";
  } else if (caller_buffer && result == destination.data()) {
    state = "caller";
  } else {
    state = "owned";
  }
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << state
         << " length=" << hex32(length) << " output=";
  if (state == "owned" && result != nullptr) {
    output << hex(reinterpret_cast<const std::uint8_t*>(result),
                  current.allocated_size);
  }
  output << " destination=";
  if (caller_buffer) {
    output << hex(reinterpret_cast<const std::uint8_t*>(destination.data()),
                  destination.size());
  }
  output << " trace=" << current.trace;

  if (current.allocated_pointer != nullptr) std::free(
      current.allocated_pointer);
  caocao::native::reset_koeicda_convert_code_page_dependencies();
  current.vector = nullptr;
  return output.str();
}

}  // namespace koeicda_convert_code_page_test_support
