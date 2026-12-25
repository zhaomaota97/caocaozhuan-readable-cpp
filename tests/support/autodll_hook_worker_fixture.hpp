#pragma once

#include <caocao/native/autodll_hook_worker.hpp>

#include <array>
#include <cstdint>
#include <cstring>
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

inline std::intptr_t __stdcall cbt_callback(
    std::int32_t, std::uintptr_t, std::intptr_t) noexcept {
  return 0;
}

inline void __stdcall worker_callback() noexcept {}

inline std::uint32_t __stdcall get_thread_id() noexcept {
  trace += "thread-id;";
  return 0x1234U;
}

inline std::uintptr_t __stdcall set_hook(
    std::int32_t type, caocao::native::AutoDllCbtHookCallback callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept {
  trace += "hook:" + std::to_string(type) + ':' +
           (callback == &cbt_callback ? "cbt" : "other") + ':' +
           std::to_string(module) + ':' +
           std::to_string(thread_id) + ';';
  return hook_result;
}

inline std::uintptr_t __stdcall create_thread(
    void* attributes, std::uintptr_t stack_size,
    caocao::native::AutoDllWorkerThreadCallback start, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept {
  trace += "thread:";
  trace += attributes == nullptr ? "null:" : "nonnull:";
  trace += std::to_string(stack_size) + ':';
  trace += start == &worker_callback ? "worker:" : "other:";
  trace += parameter == nullptr ? "null:" : "nonnull:";
  trace += std::to_string(flags) + ':';
  trace += thread_id == nullptr ? "null;" : "nonnull;";
  return thread_result;
}

inline std::uint32_t __stdcall close_handle(std::uint32_t handle) noexcept {
  trace += "close:" + std::to_string(handle) + ';';
  return 1U;
}

inline std::string recovered_trace;
inline std::uintptr_t recovered_window = 0;
inline std::uint32_t recovered_sleep_limit = 0;
inline std::uint32_t recovered_sleep_count = 0;

inline std::intptr_t __stdcall recovered_call_next(
    std::uintptr_t hook, std::int32_t code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  recovered_trace += "next:" + std::to_string(hook) + ':' +
                     std::to_string(code) + ':' + std::to_string(w_param) +
                     ':' + std::to_string(l_param) + ';';
  return 100 + code;
}

inline void __stdcall recovered_sleep(std::uint32_t milliseconds) noexcept {
  recovered_trace += "sleep:" + std::to_string(milliseconds) + ';';
  ++recovered_sleep_count;
  if (recovered_sleep_count == recovered_sleep_limit) {
    caocao::native::autodll_hook_worker_dependencies()
        .state->shutdown_requested = 1U;
  }
}

inline std::uintptr_t __stdcall recovered_find_window(
    const char* class_name, const char* window_name) noexcept {
  constexpr char expected_class_name[] =
      "\xC8\xFD\xB9\xFA\xD6\xBE\xB2\xDC\xB2\xD9\xB4\xAB";
  const bool matches =
      class_name != nullptr && window_name == nullptr &&
      std::strcmp(class_name, expected_class_name) == 0;
  recovered_trace += matches ? "find; " : "find-bad; ";
  return recovered_window;
}

inline std::uint32_t __stdcall recovered_post_message(
    std::uintptr_t window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  recovered_trace += "post:" + std::to_string(window) + ':' +
                     std::to_string(message) + ':' + std::to_string(w_param) +
                     ':' + std::to_string(l_param) + ';';
  return 1U;
}

inline void __stdcall recovered_exit_thread(std::uint32_t code) noexcept {
  recovered_trace += "exit:" + std::to_string(code) + ';';
}

inline void install_recovered_callbacks() noexcept {
  auto& hooks = caocao::native::autodll_hook_worker_dependencies();
  hooks.call_next_hook = &recovered_call_next;
  hooks.sleep = &recovered_sleep;
  hooks.find_window = &recovered_find_window;
  hooks.post_message = &recovered_post_message;
  hooks.exit_thread = &recovered_exit_thread;
}

inline std::string run_callback_probe() {
  using namespace caocao::native;
  reset_autodll_hook_worker_dependencies();
  install_recovered_callbacks();
  auto& hooks = autodll_hook_worker_dependencies();
  AutoDllHookWorkerState state{1U, 0U, 0x4444U, 0x20U, 10U, 0U, 0U};
  hooks.state = &state;
  recovered_trace.clear();
  const auto first = run_autodll_cbt_hook(0, 0x20U, 0);
  const auto second = run_autodll_cbt_hook(0, 0x20U, 0);
  const auto negative_code = run_autodll_cbt_hook(-1, 0x20U, 0);
  const auto other_key = run_autodll_cbt_hook(0, 0x21U, 0);
  const auto negative_data = run_autodll_cbt_hook(0, 0x20U, -1);
  const auto result =
      "callback=" + std::to_string(first) + ',' + std::to_string(second) +
      ',' + std::to_string(negative_code) + ',' + std::to_string(other_key) +
      ',' + std::to_string(negative_data) +
      " active=" + std::to_string(state.fast_key_active) +
      " next=" + recovered_trace;
  reset_autodll_hook_worker_dependencies();
  return result;
}

inline std::string run_worker_probe() {
  using namespace caocao::native;
  auto& hooks = autodll_hook_worker_dependencies();

  reset_autodll_hook_worker_dependencies();
  install_recovered_callbacks();
  AutoDllHookWorkerState stopped{1U, 0U, 0U, 0x20U, 7U, 0U, 1U};
  hooks.state = &stopped;
  recovered_trace.clear();
  run_autodll_hook_worker();
  const auto initial = recovered_trace;

  reset_autodll_hook_worker_dependencies();
  install_recovered_callbacks();
  AutoDllHookWorkerState inactive{1U, 0U, 0U, 0x20U, 7U, 0U, 0U};
  hooks.state = &inactive;
  recovered_trace.clear();
  recovered_sleep_limit = 1;
  recovered_sleep_count = 0;
  recovered_window = 0x1234U;
  run_autodll_hook_worker();
  const auto waiting = recovered_trace;

  reset_autodll_hook_worker_dependencies();
  install_recovered_callbacks();
  AutoDllHookWorkerState active{1U, 0U, 0U, 0x20U, 7U, 1U, 0U};
  hooks.state = &active;
  recovered_trace.clear();
  recovered_sleep_limit = 2;
  recovered_sleep_count = 0;
  recovered_window = 0x1234U;
  run_autodll_hook_worker();
  const auto clicks = recovered_trace;

  reset_autodll_hook_worker_dependencies();
  return "worker-initial=" + initial + " worker-wait=" + waiting +
         " worker-clicks=" + clicks;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  hook_result = vector.hook_result;
  thread_result = vector.thread_result;
  auto& hooks = caocao::native::autodll_hook_worker_dependencies();
  caocao::native::reset_autodll_hook_worker_dependencies();
  auto state = caocao::native::AutoDllHookWorkerState{
      vector.enabled, vector.module_handle, 0U, 0U, 0U, 0U, 0U};
  hooks.state = &state;
  hooks.hook_callback = &cbt_callback;
  hooks.thread_callback = &worker_callback;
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
