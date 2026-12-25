#pragma once

#include <caocao/native/autodll_dll_entry.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_dll_entry_test_support {

struct Vector {
  std::string name;
  std::uint32_t reason;
  std::int32_t startup_count;
  std::uint32_t callback_present;
  std::uint32_t callback_result;
  std::uint32_t init_result;
  std::uint32_t process_result;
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
    std::array<std::string, 7> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]),
                      static_cast<std::int32_t>(word(fields[2])),
                      word(fields[3]), word(fields[4]), word(fields[5]),
                      word(fields[6])});
  }
  return result;
}

inline const Vector* active = nullptr;
inline std::string trace;
inline std::size_t initialization_count = 0U;

inline std::int32_t __stdcall registered_callback(
    void*, std::uint32_t reason, void*) noexcept {
  trace += "callback:" + std::to_string(reason) + ';';
  return static_cast<std::int32_t>(active->callback_result);
}

inline std::int32_t __stdcall initialize_runtime(
    void*, std::uint32_t reason, void*) noexcept {
  trace += "init:" + std::to_string(reason) + ';';
  return initialization_count < active->init_result ? 1 : 0;
}

inline std::int32_t __stdcall process_notification(
    void*, std::uint32_t reason, void*) noexcept {
  trace += "process:" + std::to_string(reason) + ';';
  return static_cast<std::int32_t>(active->process_result);
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  active = &vector;
  trace.clear();
  initialization_count = 0U;
  std::int32_t startup_count = vector.startup_count;
  AutoDllDllMainCallback callback = vector.callback_present == 0U
                                        ? nullptr
                                        : &registered_callback;
  auto& dependencies = autodll_dll_entry_dependencies();
  dependencies.startup_reference_count = &startup_count;
  dependencies.registered_callback = &callback;
  dependencies.initialize_runtime = &initialize_runtime;
  dependencies.process_notification = &process_notification;
  const auto result = run_autodll_dll_entry(nullptr, vector.reason, nullptr);
  std::ostringstream output;
  output << "name=" << vector.name << " result=" << result
         << " ref=" << startup_count << " trace=" << trace;
  reset_autodll_dll_entry_dependencies();
  active = nullptr;
  return output.str();
}

}  // namespace autodll_dll_entry_test_support
