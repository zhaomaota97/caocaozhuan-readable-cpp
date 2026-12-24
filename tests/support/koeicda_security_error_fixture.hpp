#pragma once

#include <caocao/native/koeicda_security_error.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_security_error_test_support {

struct Vector {
  std::string name;
  std::uint32_t handler_present;
  std::uint32_t code;
  std::uint32_t argument;
  std::string path_case;
};

struct Context {
  const Vector* vector = nullptr;
  std::string trace;
  std::string message;
  std::string path;
  std::uint32_t exit_code = 0U;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::string hex_bytes(const std::string& value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0');
  for (const auto byte : value) {
    stream << std::setw(2) << static_cast<unsigned>(
        static_cast<unsigned char>(byte));
  }
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 5> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) return {};
    }
    result.push_back({fields[0], word(fields[1]), word(fields[2]),
                      word(fields[3]), fields[4]});
  }
  return result;
}

inline std::string selected_path(const std::string& mode) {
  if (mode == "short") return "C:\\game\\Ekd5.exe";
  if (mode == "boundary") return std::string(49U, 'b');
  if (mode == "long") {
    return "C:\\a-very-long-directory-name\\another-long-directory\\Ekd5.exe";
  }
  return {};
}

inline void __cdecl custom_handler(
    std::uint32_t code, std::uint32_t argument) noexcept {
  context().trace += "handler=" + hex32(code) + ':' + hex32(argument) + ';';
}

inline std::uint32_t __stdcall get_module_file_name(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept {
  auto& current = context();
  current.trace += "module=" + hex32(module) + ':' + hex32(capacity) + ';';
  if (current.vector->path_case == "missing") return 0U;
  current.path = selected_path(current.vector->path_case);
  for (std::size_t index = 0; index < current.path.size(); ++index) {
    path[index] = current.path[index];
  }
  path[current.path.size()] = '\0';
  return static_cast<std::uint32_t>(current.path.size());
}

inline std::int32_t __cdecl message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  auto& current = context();
  current.message = text;
  current.trace += std::string("box=") + caption + ':' + hex32(type) + ';';
  return 1;
}

inline void __cdecl exit_process(std::uint32_t code) noexcept {
  context().exit_code = code;
  context().trace += "exit=" + hex32(code) + ';';
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.trace.clear();
  current.message.clear();
  current.path.clear();
  current.exit_code = 0U;

  auto& hooks = caocao::native::security_error_dependencies();
  hooks = {
      vector.handler_present != 0U ? &custom_handler : nullptr,
      &get_module_file_name,
      &message_box,
      &exit_process,
  };
  caocao::native::handle_security_error(vector.code, vector.argument);
  caocao::native::reset_security_error_dependencies();

  std::string output = vector.name + '|' + current.trace;
  output += "message=" + hex_bytes(current.message) + ';';
  output += "exit-code=" + hex32(current.exit_code) + ';';
  return output;
}

}  // namespace koeicda_security_error_test_support
