#pragma once

#include <caocao/native/koeicda_exit.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_exit_test_support {

struct Vector {
  std::string name;
  std::uint32_t termination_mode;
  int skip_handlers;
  int retain_lock;
  std::uint32_t handler_mask;
  std::uint32_t code;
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
    std::array<std::string, 6> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), std::stoi(fields[2]),
                      std::stoi(fields[3]), word(fields[4]),
                      word(fields[5])});
  }
  return result;
}

inline std::string trace;
inline std::array<caocao::native::KoeicdaExitTerminator, 4> handlers{};
inline std::array<caocao::native::KoeicdaExitTerminator, 1> early{};
inline std::array<caocao::native::KoeicdaExitTerminator, 1> late{};

inline void __cdecl handler0() noexcept { trace += "handler0;"; }
inline void __cdecl handler1() noexcept { trace += "handler1;"; }
inline void __cdecl handler2() noexcept { trace += "handler2;"; }
inline void __cdecl handler3() noexcept { trace += "handler3;"; }

inline void __cdecl lock(int number) noexcept {
  trace += "lock:" + std::to_string(number) + ';';
}

inline void __cdecl unlock(int number) noexcept {
  trace += "unlock:" + std::to_string(number) + ';';
}

inline void* __stdcall get_current_process() noexcept {
  trace += "get-process;";
  return reinterpret_cast<void*>(0x12345678U);
}

inline int __stdcall terminate_process(void* process, std::uint32_t code) noexcept {
  trace += "terminate:";
  trace += reinterpret_cast<std::uintptr_t>(process) == 0x12345678U
               ? "current:" : "other:";
  trace += std::to_string(code) + ';';
  return 1;
}

inline void __cdecl call_terminators(
    caocao::native::KoeicdaExitTerminator* begin,
    caocao::native::KoeicdaExitTerminator* end) noexcept {
  trace += begin == early.data() && end == early.data() + early.size()
               ? "early;" : "late;";
}

inline void __cdecl exit_process(int code) noexcept {
  trace += "exit:" + std::to_string(static_cast<std::uint32_t>(code)) + ';';
}

inline std::string run(const Vector& vector) {
  trace.clear();
  handlers = {(vector.handler_mask & 1U) != 0U ? &handler0 : nullptr,
              (vector.handler_mask & 2U) != 0U ? &handler1 : nullptr,
              (vector.handler_mask & 4U) != 0U ? &handler2 : nullptr,
              (vector.handler_mask & 8U) != 0U ? &handler3 : nullptr};
  early.fill(nullptr);
  late.fill(nullptr);
  std::uint32_t mode = vector.termination_mode;
  std::uint32_t started = 0U;
  std::uint8_t retained = 0xA5U;

  auto& hooks = caocao::native::koeicda_exit_dependencies();
  caocao::native::reset_koeicda_exit_dependencies();
  hooks.lock = &lock;
  hooks.unlock = &unlock;
  hooks.get_current_process = &get_current_process;
  hooks.terminate_process = &terminate_process;
  hooks.call_terminators = &call_terminators;
  hooks.exit_process = &exit_process;
  hooks.state.termination_mode = &mode;
  hooks.state.termination_started = &started;
  hooks.state.retain_lock_flag = &retained;
  hooks.state.handler_begin = handlers.data();
  hooks.state.handler_cursor = handlers.data() + handlers.size();
  hooks.state.early_begin = early.data();
  hooks.state.early_end = early.data() + early.size();
  hooks.state.late_begin = late.data();
  hooks.state.late_end = late.data() + late.size();

  caocao::native::perform_runtime_exit(
      vector.code, vector.skip_handlers, vector.retain_lock);
  const auto handler_cursor = static_cast<std::int32_t>(
      static_cast<std::intptr_t>(
          reinterpret_cast<std::uintptr_t>(hooks.state.handler_cursor) -
          reinterpret_cast<std::uintptr_t>(handlers.data())) /
      static_cast<std::intptr_t>(
          sizeof(caocao::native::KoeicdaExitTerminator)));
  caocao::native::reset_koeicda_exit_dependencies();

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace << " mode=" << mode
         << " started=" << started << " retained="
         << static_cast<std::uint32_t>(retained)
         << " cursor=" << handler_cursor;
  return output.str();
}

}  // namespace koeicda_exit_test_support
