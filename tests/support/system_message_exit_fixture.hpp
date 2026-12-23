#pragma once

#include <caocao/native/runtime_message_exit.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace system_message_exit_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t shutdown_mode = 0U;
  std::uint32_t message = 0U;
};

struct Context {
  std::uint32_t shutdown_count = 0U;
  std::uint32_t reported_message = 0U;
  std::uint32_t exit_code = 0U;
};

inline Context context;

inline void __cdecl record_shutdown() noexcept {
  ++context.shutdown_count;
}

inline void __cdecl record_message(std::uint32_t message) noexcept {
  context.reported_message = message;
}

inline void __stdcall record_exit(std::uint32_t code) noexcept {
  context.exit_code = code;
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 3U) return {};
    vectors.push_back(
        {fields[0], parse_word(fields[1]), parse_word(fields[2])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::string run(const Vector& vector) {
  std::uint32_t shutdown_mode = vector.shutdown_mode;
  context = {};
  reset_runtime_system_message_exit_dependencies();
  auto& hooks = runtime_system_message_exit_dependencies();
  hooks.shutdown_mode = &shutdown_mode;
  hooks.shutdown = &record_shutdown;
  hooks.report_message = &record_message;
  hooks.exit_process = &record_exit;
  terminate_with_system_message(vector.message);
  reset_runtime_system_message_exit_dependencies();

  std::string output = vector.name;
  output.push_back(' ');
  output.append(std::to_string(context.shutdown_count));
  output.push_back(' ');
  output.append(hex8(context.reported_message));
  output.push_back(' ');
  output.append(hex8(context.exit_code));
  output.push_back(' ');
  output.append(hex8(shutdown_mode));
  return output;
}

}  // namespace system_message_exit_test_support
