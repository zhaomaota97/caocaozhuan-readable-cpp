#pragma once

#include <caocao/native/autodll_runtime_error.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_runtime_error_test_support {

struct Vector {
  std::string name;
  std::uint32_t shutdown_mode;
  std::uint32_t diagnostic_mode;
  std::uint32_t message;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 4> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], word(fields[1]), word(fields[2]), word(fields[3]),
    });
  }
  return result;
}

inline std::string trace;

inline void __cdecl display_banner() noexcept { trace += "banner;"; }
inline void __stdcall write_message(std::uint32_t message) noexcept {
  trace += "message:" + std::to_string(message) + ';';
}
inline void __cdecl exit_process(std::uint32_t code) noexcept {
  trace += "exit:" + std::to_string(code) + ';';
}

inline std::string run(const Vector& vector) {
  trace.clear();
  auto& hooks = caocao::native::autodll_runtime_error_dependencies();
  caocao::native::reset_autodll_runtime_error_dependencies();
  auto state = caocao::native::AutoDllRuntimeErrorState{
      vector.shutdown_mode, vector.diagnostic_mode};
  hooks.state = &state;
  hooks.display_banner = &display_banner;
  hooks.write_message = &write_message;
  hooks.exit_process = &exit_process;
  caocao::native::terminate_autodll_with_runtime_error(vector.message);
  const auto result = trace;
  caocao::native::reset_autodll_runtime_error_dependencies();
  return "name=" + vector.name + " trace=" + result;
}

}  // namespace autodll_runtime_error_test_support
