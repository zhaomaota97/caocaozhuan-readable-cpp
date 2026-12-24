#pragma once

#include <caocao/native/koeicda_dll_main_crt_startup.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_dll_main_crt_startup_test_support {

struct Vector {
  std::string name;
  std::uint32_t reason;
  std::int32_t reference_count;
  int callback_present;
  int callback_result;
  int initial_crt_result;
  int rollback_crt_result;
  int teardown_crt_result;
  int fixed_result;
};

inline std::uint32_t word(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 0));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string line;
  std::getline(stream, line);
  std::vector<Vector> result;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::array<std::string, 9> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], word(fields[1]), std::stoi(fields[2]),
        std::stoi(fields[3]), std::stoi(fields[4]), std::stoi(fields[5]),
        std::stoi(fields[6]), std::stoi(fields[7]), std::stoi(fields[8]),
    });
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::uint32_t initial_calls = 0U;

inline std::string pointer_text(const void* pointer) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8)
         << static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
  return output.str();
}

inline int __stdcall callback(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  trace += "callback:" + pointer_text(instance) + ':' +
           std::to_string(reason) + ':' + pointer_text(reserved) + ';';
  return active->callback_result;
}

inline int __stdcall initialize_runtime(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  trace += "crt:" + pointer_text(instance) + ':' + std::to_string(reason) +
           ':' + pointer_text(reserved) + ';';
  if (reason == 1U || reason == 2U) {
    const std::uint32_t call_index = initial_calls++;
    return call_index == 0U ? active->initial_crt_result
                            : active->rollback_crt_result;
  }
  return active->teardown_crt_result;
}

inline int __stdcall fixed_callback(
    void* instance, std::uint32_t reason, void* reserved) noexcept {
  trace += "fixed:" + pointer_text(instance) + ':' + std::to_string(reason) +
           ':' + pointer_text(reserved) + ';';
  return active->fixed_result;
}

inline std::string run(const Vector& vector) {
  trace.clear();
  initial_calls = 0U;
  active = &vector;
  auto reference_count = vector.reference_count;
  caocao::native::KoeicdaDllMainCallback callback_slot =
      vector.callback_present != 0 ? &callback : nullptr;

  auto& hooks = caocao::native::koeicda_dll_main_crt_startup_dependencies();
  caocao::native::reset_koeicda_dll_main_crt_startup_dependencies();
  hooks.startup_reference_count = &reference_count;
  hooks.registered_callback = &callback_slot;
  hooks.fixed_callback = &fixed_callback;
  hooks.initialize_runtime = &initialize_runtime;

  auto* instance = reinterpret_cast<void*>(std::uintptr_t{0x11111111U});
  auto* reserved = reinterpret_cast<void*>(std::uintptr_t{0x33333333U});
  const int result = caocao::native::run_dll_main_crt_startup(
      instance, vector.reason, reserved);

  caocao::native::reset_koeicda_dll_main_crt_startup_dependencies();
  active = nullptr;

  return "name=" + vector.name + " trace=" + trace + " result=" +
         std::to_string(result) + " ref=" + std::to_string(reference_count);
}

}  // namespace koeicda_dll_main_crt_startup_test_support

