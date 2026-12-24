#pragma once

#include <caocao/native/autodll_hook_worker.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_hook_worker_test_support {

struct Vector {
  std::string name;
  std::uint8_t enabled;
  std::uint32_t module_handle;
  std::uint32_t hook_result;
  std::uint32_t thread_result;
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
    std::array<std::string, 5> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], static_cast<std::uint8_t>(std::stoi(fields[1])),
        word(fields[2]), word(fields[3]), word(fields[4]),
    });
  }
  return result;
}

inline std::string trace;
inline std::uint32_t hook_result = 0;
inline std::uint32_t thread_result = 0;

inline std::uint32_t __stdcall get_thread_id() noexcept {
  trace += "thread-id;";
  return 0x1234U;
}

inline std::uintptr_t __stdcall set_hook(
    std::int32_t type, std::uintptr_t callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept {
  trace += "hook:" + std::to_string(type) + ':' +
           std::to_string(callback) + ':' + std::to_string(module) + ':' +
           std::to_string(thread_id) + ';';
  return hook_result;
}

inline std::uintptr_t __stdcall create_thread(
    void* attributes, std::uintptr_t stack_size,
    std::uintptr_t start, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept {
  trace += "thread:";
  trace += attributes == nullptr ? "null:" : "nonnull:";
  trace += std::to_string(stack_size) + ':' + std::to_string(start) + ':';
  trace += parameter == nullptr ? "null:" : "nonnull:";
  trace += std::to_string(flags) + ':';
  trace += thread_id == nullptr ? "null;" : "nonnull;";
  return thread_result;
}

inline std::uint32_t __stdcall close_handle(std::uint32_t handle) noexcept {
  trace += "close:" + std::to_string(handle) + ';';
  return 1U;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  hook_result = vector.hook_result;
  thread_result = vector.thread_result;
  auto& hooks = caocao::native::autodll_hook_worker_dependencies();
  caocao::native::reset_autodll_hook_worker_dependencies();
  auto state = caocao::native::AutoDllHookWorkerState{
      vector.enabled, vector.module_handle, 0U};
  hooks.state = &state;
  hooks.hook_callback = 0x1130U;
  hooks.thread_callback = 0x1180U;
  hooks.get_current_thread_id = &get_thread_id;
  hooks.set_hook = &set_hook;
  hooks.create_thread = &create_thread;
  hooks.close_handle = &close_handle;
  caocao::native::install_autodll_cbt_hook_and_worker();
  const auto result = trace;
  caocao::native::reset_autodll_hook_worker_dependencies();
  return "name=" + vector.name + " trace=" + result +
         " hook=" + std::to_string(state.hook_handle);
}

}  // namespace autodll_hook_worker_test_support
