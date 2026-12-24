#pragma once

#include <caocao/native/startup_command_line.hpp>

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

namespace startup_command_line_test_support {

struct Vector {
  std::string name;
  std::string command;
  std::string module_path;
  std::string expected_trace;
};

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty() || line[0] == '#') continue;
    std::array<std::string, 4> fields{};
    std::istringstream row(line);
    for (auto& field : fields) {
      std::getline(row, field, '\t');
    }
    vectors.push_back({fields[0], fields[1], fields[2], fields[3]});
  }
  return vectors;
}

inline std::string hex_text(const char* text) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0');
  while (text != nullptr && *text != '\0') {
    output << std::setw(2)
           << static_cast<unsigned>(static_cast<unsigned char>(*text++));
  }
  return output.str();
}

inline std::string trace;
inline std::string expected_module_path;

inline std::uint32_t __stdcall get_module_file_name(
    void*, char* path, std::uint32_t capacity) noexcept {
  trace += "module:" + std::to_string(capacity) + ';';
  const auto length = std::min<std::size_t>(
      expected_module_path.size(), capacity - 1U);
  std::memcpy(path, expected_module_path.data(), length);
  path[length] = '\0';
  return static_cast<std::uint32_t>(length);
}

inline std::uint32_t __cdecl allocate(std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(size) + ';';
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
      std::malloc(size)));
}

inline void __cdecl terminate(std::uint32_t message) noexcept {
  trace += "exit:" + std::to_string(message) + ';';
}

inline std::string run(const Vector& vector) {
  std::vector<char> command(vector.command.begin(), vector.command.end());
  command.push_back('\0');
  std::array<char, 0x104> module_buffer{};
  char* module_pointer = nullptr;
  char** arguments = nullptr;
  int argument_count = 0;
  trace.clear();
  expected_module_path = vector.module_path;

  auto& hooks = caocao::native::startup_command_line_dependencies();
  caocao::native::reset_startup_command_line_dependencies();
  hooks.get_module_file_name = &get_module_file_name;
  hooks.allocate = &allocate;
  hooks.terminate = &terminate;
  hooks.module_path_buffer = module_buffer.data();
  hooks.module_path_capacity = static_cast<std::uint32_t>(module_buffer.size());
  char* command_pointer = command.data();
  hooks.command_line = &command_pointer;
  hooks.module_path = &module_pointer;
  hooks.argument_vector = &arguments;
  hooks.argument_count_without_program = &argument_count;
  caocao::native::initialize_startup_command_line();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " module=" << (module_pointer == module_buffer.data() ? "fixed" : "other")
         << ':' << hex_text(module_buffer.data()) << " argv=";
  if (arguments == nullptr) {
    output << "null";
  } else {
    for (int index = 0; arguments[index] != nullptr; ++index) {
      if (index != 0) output << ',';
      output << hex_text(arguments[index]);
    }
  }
  output << " argc=" << argument_count;

  std::free(arguments);
  caocao::native::reset_startup_command_line_dependencies();
  return output.str();
}

}  // namespace startup_command_line_test_support
