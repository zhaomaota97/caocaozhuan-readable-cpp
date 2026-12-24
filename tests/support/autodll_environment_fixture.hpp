#pragma once

#include <caocao/native/autodll_environment.hpp>

#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_environment_test_support {

inline std::string hex_bytes(const std::uint8_t* data, std::size_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::size_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

inline std::vector<std::uint8_t> parse_hex(const std::string& text) {
  std::vector<std::uint8_t> result;
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2U), nullptr, 16)));
  }
  return result;
}

struct ProcessVector {
  std::string name;
  std::uint32_t char_initialized;
  std::uint32_t initialize_return;
  std::vector<std::uint8_t> block;
  bool vector_available;
  std::uint32_t string_failure;
  std::string expected;
};

inline std::vector<ProcessVector> load_process_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<ProcessVector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 7> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], static_cast<std::uint32_t>(std::stoul(fields[1])),
        static_cast<std::uint32_t>(std::stoul(fields[2])), parse_hex(fields[3]),
        fields[4][0] != '0', static_cast<std::uint32_t>(std::stoul(fields[5])),
        fields[6]});
  }
  return result;
}

inline std::string trace;
inline const ProcessVector* active = nullptr;
inline std::vector<std::uint8_t> block;
inline std::vector<char*> strings;
inline char** vector = nullptr;
inline std::uint32_t string_allocation_index = 0U;
inline std::uint32_t character_state_initialized = 0U;
inline char* environment_block = nullptr;
inline std::uint32_t environment_initialized = 0U;
inline std::uint32_t api_mode = 0U;

inline std::uint32_t __cdecl initialize_character_state() noexcept {
  trace += "init;";
  return active->initialize_return;
}

inline std::uint32_t __cdecl measure(const char* text) noexcept {
  return static_cast<std::uint32_t>(std::strlen(text));
}

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  if (vector == nullptr && string_allocation_index == 0U) {
    if (!active->vector_available) {
      trace += "fail-vector:" + std::to_string(size) + ';';
      return nullptr;
    }
    trace += "alloc-vector:" + std::to_string(size) + ';';
    vector = static_cast<char**>(std::calloc(1, size));
    return vector;
  }
  ++string_allocation_index;
  if (active->string_failure == string_allocation_index) {
    trace += "fail-string:" + std::to_string(size) + ';';
    return nullptr;
  }
  trace += "alloc-string:" + std::to_string(size) + ';';
  auto* value = static_cast<char*>(std::malloc(size));
  strings.push_back(value);
  return value;
}

inline void __cdecl release(void* pointer) noexcept {
  if (pointer == environment_block) {
    trace += "release-source;";
    return;
  }
  if (pointer == vector) {
    trace += "release-vector;";
    std::free(vector);
    vector = nullptr;
  }
}

inline char* __cdecl copy(char* destination, const char* source) noexcept {
  trace += "copy:" + std::string(source) + ';';
  return std::strcpy(destination, source);
}

inline std::string vector_text() {
  std::string result;
  if (vector == nullptr) return result;
  for (char** item = vector; *item != nullptr; ++item) {
    if (!result.empty()) result.push_back(',');
    result += *item;
  }
  return result;
}

inline std::string run(const ProcessVector& item) {
  active = &item;
  trace.clear();
  block = item.block;
  if (block.empty()) block.push_back(0U);
  strings.clear();
  vector = nullptr;
  string_allocation_index = 0U;
  character_state_initialized = item.char_initialized;
  environment_block = item.block.empty() ? nullptr :
      reinterpret_cast<char*>(block.data());
  environment_initialized = 0U;
  api_mode = 0U;

  auto& hooks = caocao::native::autodll_process_environment_dependencies();
  caocao::native::reset_autodll_process_environment_dependencies();
  hooks.initialize_character_state = &initialize_character_state;
  hooks.measure = &measure;
  hooks.allocate = &allocate;
  hooks.release = &release;
  hooks.copy = &copy;
  hooks.state = {&character_state_initialized, &environment_block,
                 &vector, &environment_initialized, &api_mode};
  const int result = caocao::native::initialize_autodll_process_environment();
  const auto rendered_vector = vector_text();
  const std::string rendered_block =
      environment_block == nullptr ? "null" : "retained";
  std::ostringstream output;
  output << "name=" << item.name << " trace=" << trace
         << " result=" << result << " block=" << rendered_block
         << " vector=" << rendered_vector
         << " initialized=" << environment_initialized;

  for (auto* pointer : strings) std::free(pointer);
  if (vector != nullptr) std::free(vector);
  caocao::native::reset_autodll_process_environment_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace autodll_environment_test_support
