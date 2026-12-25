#pragma once

#include <caocao/native/autodll_process_notification.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_process_notification_test_support {

struct Vector {
  std::string name;
  std::uint32_t reason;
  std::uint32_t instance;
  std::uint8_t enabled;
  std::uint32_t hook_handle;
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
        fields[0], word(fields[1]), word(fields[2]),
        static_cast<std::uint8_t>(std::stoi(fields[3])), word(fields[4]),
    });
  }
  return result;
}

inline std::string trace;

inline void __cdecl initialize_module() noexcept { trace += "initialize;"; }
inline void __cdecl install_hook_worker() noexcept { trace += "install;"; }

inline std::uint32_t __stdcall unhook(std::uint32_t handle) noexcept {
  trace += "unhook:" + std::to_string(handle) + ';';
  return 1U;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  auto& hooks = caocao::native::autodll_process_notification_dependencies();
  caocao::native::reset_autodll_process_notification_dependencies();
  auto state = caocao::native::AutoDllProcessNotificationState{
      vector.enabled, 0U, vector.hook_handle, 0U};
  hooks.state = &state;
  hooks.initialize_module = &initialize_module;
  hooks.install_hook_worker = &install_hook_worker;
  hooks.request_worker_shutdown = []() noexcept {};
  hooks.unhook = &unhook;
  const auto result = caocao::native::run_autodll_process_notification(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(vector.instance)),
      vector.reason, nullptr);
  const auto output = trace;
  caocao::native::reset_autodll_process_notification_dependencies();
  std::ostringstream text;
  text << "name=" << vector.name << " result=" << result
       << " trace=" << output << " module=" << state.module_handle
       << " shutdown=" << static_cast<std::uint32_t>(state.shutdown_started);
  return text.str();
}

}  // namespace autodll_process_notification_test_support
