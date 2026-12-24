#pragma once

#include <caocao/native/autodll_runtime_exit.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_runtime_exit_test_support {

struct Vector {
  std::string name;
  std::uint32_t code;
  bool module_found;
  bool procedure_found;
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
        fields[0], word(fields[1]), fields[2] == "1", fields[3] == "1",
    });
  }
  return result;
}

inline std::string trace;
inline bool module_found = false;
inline bool procedure_found = false;

inline void __stdcall cor_exit(std::uint32_t code) noexcept {
  trace += "managed:" + std::to_string(code) + ';';
}

inline void* __stdcall get_module(const char* name) noexcept {
  trace += "module:" + std::string(name) + ';';
  return module_found ? reinterpret_cast<void*>(0x12345678U) : nullptr;
}

inline std::uintptr_t __stdcall get_procedure(
    void* module, const char* name) noexcept {
  trace += "module-value:" +
           std::to_string(reinterpret_cast<std::uintptr_t>(module)) + ';';
  trace += "procedure:" + std::string(name) + ';';
  return procedure_found
             ? reinterpret_cast<std::uintptr_t>(&cor_exit)
             : 0U;
}

inline void __stdcall invoke_managed_exit(std::uint32_t code) noexcept {
  cor_exit(code);
}

inline void __cdecl exit_process(std::uint32_t code) noexcept {
  trace += "exit:" + std::to_string(code) + ';';
}

inline std::string run(const Vector& vector) {
  trace.clear();
  module_found = vector.module_found;
  procedure_found = vector.procedure_found;
  auto& hooks = caocao::native::autodll_runtime_exit_dependencies();
  caocao::native::reset_autodll_runtime_exit_dependencies();
  hooks.get_module = &get_module;
  hooks.get_procedure = &get_procedure;
  hooks.invoke_managed_exit = &invoke_managed_exit;
  hooks.exit_process = &exit_process;
  caocao::native::exit_autodll_process_through_runtime(vector.code);
  const auto result = trace;
  caocao::native::reset_autodll_runtime_exit_dependencies();
  return "name=" + vector.name + " trace=" + result;
}

}  // namespace autodll_runtime_exit_test_support
