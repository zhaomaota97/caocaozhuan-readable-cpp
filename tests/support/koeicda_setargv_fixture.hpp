#pragma once

#include <caocao/native/koeicda_command_line.hpp>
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

namespace koeicda_setargv_test_support {

struct Vector {
  std::string name;
  std::uint32_t multibyte_initialized;
  std::uint32_t command_mode;
  std::vector<std::uint8_t> command;
  std::vector<std::uint8_t> module_path;
  bool allocation_available;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> bytes(const std::string& text) {
  std::vector<std::uint8_t> result;
  result.reserve(text.size() / 2U);
  for (std::size_t index = 0; index + 1U < text.size(); index += 2U) {
    result.push_back(static_cast<std::uint8_t>(
        std::stoul(text.substr(index, 2), nullptr, 16)));
  }
  return result;
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 6> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), word(fields[2]),
                      bytes(fields[3]), bytes(fields[4]),
                      word(fields[5]) != 0U});
  }
  return result;
}

inline std::string hex(const std::uint8_t* data, std::uint32_t size) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  for (std::uint32_t index = 0; index < size; ++index) {
    output << std::setw(2) << static_cast<unsigned>(data[index]);
  }
  return output.str();
}

inline std::string hex_text(const char* text) {
  std::uint32_t size = 0;
  while (text[size] != '\0') ++size;
  return hex(reinterpret_cast<const std::uint8_t*>(text), size);
}

inline std::string trace;
inline const Vector* active = nullptr;
inline char* allocation = nullptr;

inline std::uint32_t __stdcall get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  trace += "module:";
  trace += module == nullptr ? "null:" : "other:";
  trace += std::to_string(capacity) + ';';
  const auto copied = std::min<std::size_t>(
      active->module_path.size(), capacity - 1U);
  std::memcpy(path, active->module_path.data(), copied);
  path[copied] = '\0';
  return static_cast<std::uint32_t>(copied);
}

inline void* __cdecl allocate(std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(size) + ';';
  if (!active->allocation_available) return nullptr;
  allocation = static_cast<char*>(std::malloc(size));
  std::memset(allocation, 0xCD, size);
  return allocation;
}

inline void __cdecl parse(
    char* command, char** argv, char* output, int* argument_count,
    int* character_count) noexcept {
  trace += argv == nullptr ? "measure;" : "materialize;";
  caocao::native::parse_koeicda_command_line(
      command, argv, output, argument_count, character_count);
}

inline std::string run(const Vector& vector) {
  active = &vector;
  trace.clear();
  allocation = nullptr;
  std::vector<char> command(vector.command.begin(), vector.command.end());
  command.push_back('\0');
  char* command_pointer = vector.command_mode == 2U ? command.data() : nullptr;
  if (vector.command_mode == 1U) command_pointer = command.data();

  std::array<char, 0x104> module_buffer;
  module_buffer.fill(static_cast<char>(0x7F));
  char* module_pointer = nullptr;
  char** arguments = nullptr;
  int argument_count = -1;
  std::uint32_t multibyte_initialized = vector.multibyte_initialized;
  std::uint8_t compatibility_state = 0xA5U;

  caocao::native::reset_koeicda_runtime_dependencies();
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  runtime.multibyte_initialized = multibyte_initialized;
  runtime.set_multibyte_code_page = [](int code_page) noexcept -> int {
    trace += "page:" + std::to_string(code_page) + ';';
    return 0;
  };

  caocao::native::reset_koeicda_command_line_dependencies();
  auto& hooks = caocao::native::koeicda_command_line_dependencies();
  hooks.get_module_file_name = &get_module_file_name;
  hooks.allocate = &allocate;
  hooks.parse = &parse;
  hooks.state.multibyte_initialized = &runtime.multibyte_initialized;
  hooks.state.startup_compatibility_state = &compatibility_state;
  hooks.state.process_command_line = &command_pointer;
  hooks.state.module_path = &module_pointer;
  hooks.state.module_path_buffer = module_buffer.data();
  hooks.state.module_path_capacity =
      static_cast<std::uint32_t>(module_buffer.size());
  hooks.state.argument_vector = &arguments;
  hooks.state.argument_count_without_program = &argument_count;

  const int result =
      caocao::native::initialize_koeicda_argument_vector();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " result="
         << result << " mb=" << runtime.multibyte_initialized << " app="
         << static_cast<std::uint32_t>(compatibility_state) << " module="
         << (module_pointer == module_buffer.data() ? "fixed" : "other")
         << ':' << hex_text(module_buffer.data()) << " argv=";
  if (arguments == nullptr) {
    output << "null";
  } else {
    for (int index = 0; arguments[index] != nullptr; ++index) {
      if (index != 0) output << ',';
      output << (reinterpret_cast<char*>(arguments[index]) -
                 reinterpret_cast<char*>(arguments))
            << ':' << hex_text(arguments[index]);
    }
    output << ",null";
  }
  output << " argc=" << argument_count;

  std::free(allocation);
  caocao::native::reset_koeicda_command_line_dependencies();
  caocao::native::reset_koeicda_runtime_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace koeicda_setargv_test_support
