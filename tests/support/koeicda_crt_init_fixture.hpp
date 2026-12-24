#pragma once

#include <caocao/native/koeicda_crt_init.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace koeicda_crt_init_test_support {

struct Vector {
  std::string name;
  std::uint32_t reason;
  std::int32_t reference_count;
  std::uint32_t shutdown_started;
  int version_ok;
  std::uint32_t platform;
  std::uint32_t major;
  std::uint32_t minor;
  std::uint32_t build;
  int heap_ok;
  int mt_ok;
  int io_result;
  int args_result;
  int env_result;
  int cinit_result;
  int allocate_ok;
  int setter_ok;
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
    std::array<std::string, 17> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({
        fields[0], word(fields[1]), std::stoi(fields[2]), word(fields[3]),
        std::stoi(fields[4]), word(fields[5]), word(fields[6]),
        word(fields[7]), word(fields[8]), std::stoi(fields[9]),
        std::stoi(fields[10]), std::stoi(fields[11]), std::stoi(fields[12]),
        std::stoi(fields[13]), std::stoi(fields[14]), std::stoi(fields[15]),
        std::stoi(fields[16]),
    });
  }
  return result;
}

inline std::string trace;
inline const Vector* active = nullptr;
inline std::array<std::uint8_t, 0x8C> record{};
inline void* stored_thread_record = nullptr;

inline int __stdcall query_version(
    caocao::native::KoeicdaVersionInfo* information) noexcept {
  trace += "query:" + std::to_string(information->size) + ';';
  if (active->version_ok == 0) return 0;
  information->major_version = active->major;
  information->minor_version = active->minor;
  information->build_number = active->build;
  information->platform_id = active->platform;
  trace += "query-ok;";
  return 1;
}

inline int __cdecl initialize_heap(int flag) noexcept {
  trace += "heap:" + std::to_string(flag) + ';';
  return active->heap_ok;
}
inline int __cdecl initialize_multithreading() noexcept {
  trace += "mt;";
  return active->mt_ok;
}
inline void __cdecl runtime_checks() noexcept { trace += "rtc;"; }
inline char* __stdcall command_line() noexcept {
  trace += "command;";
  return reinterpret_cast<char*>(0x11111111U);
}
inline char* __cdecl environment_strings() noexcept {
  trace += "environment;";
  return reinterpret_cast<char*>(0x22222222U);
}
inline int __cdecl io_init() noexcept {
  trace += "io;";
  return active->io_result;
}
inline int __cdecl arguments_init() noexcept {
  trace += "args;";
  return active->args_result;
}
inline int __cdecl environment_init() noexcept {
  trace += "envp;";
  return active->env_result;
}
inline int __cdecl c_init(int mode) noexcept {
  trace += "cinit:" + std::to_string(mode) + ';';
  return active->cinit_result;
}
inline void __cdecl io_term() noexcept { trace += "io-term;"; }
inline void __cdecl mt_term() noexcept { trace += "mt-term;"; }
inline void __cdecl heap_term() noexcept { trace += "heap-term;"; }
inline void __cdecl cleanup_exit() noexcept { trace += "cleanup;"; }
inline void __cdecl release_current() noexcept { trace += "release-current;"; }

inline void* __cdecl allocate_thread(std::uint32_t count,
                                     std::uint32_t size) noexcept {
  trace += "alloc:" + std::to_string(count) + ':' + std::to_string(size) + ';';
  return active->allocate_ok != 0 ? record.data() : nullptr;
}
inline void __cdecl free_thread(void*) noexcept { trace += "free-record;"; }
inline void __cdecl initialize_thread(
    caocao::native::KoeicdaThreadData*) noexcept {
  trace += "init-thread;";
  *reinterpret_cast<std::uint32_t*>(record.data() + 8U) = 0x5A5A5A5AU;
}
inline int __stdcall set_thread_value(
    std::uint32_t index, void* value) noexcept {
  trace += "set:" + std::to_string(index) + ';';
  if (active->setter_ok == 0) return 0;
  stored_thread_record = value;
  return 1;
}
inline std::uint32_t __stdcall current_thread_id() noexcept {
  trace += "thread-id;";
  return 0x12345678U;
}

inline std::uint32_t pointer_id(const void* pointer) {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

inline std::string run(const Vector& vector) {
  trace.clear();
  record.fill(0);
  stored_thread_record = nullptr;
  active = &vector;
  std::uint32_t platform = 0U;
  std::uint32_t major = 0U;
  std::uint32_t minor = 0U;
  std::uint32_t build = 0U;
  std::uint32_t composed = 0U;
  char* command = nullptr;
  char* environment = nullptr;
  auto reference_count = vector.reference_count;
  auto shutdown_started = vector.shutdown_started;
  std::uint32_t tls_index = 7U;

  auto& hooks = caocao::native::koeicda_crt_init_dependencies();
  caocao::native::reset_koeicda_crt_init_dependencies();
  hooks.query_version = &query_version;
  hooks.initialize_heap = &initialize_heap;
  hooks.initialize_multithreading = &initialize_multithreading;
  hooks.initialize_runtime_checks = &runtime_checks;
  hooks.get_command_line = &command_line;
  hooks.get_environment_strings = &environment_strings;
  hooks.initialize_io = &io_init;
  hooks.initialize_arguments = &arguments_init;
  hooks.initialize_environment = &environment_init;
  hooks.initialize_c = &c_init;
  hooks.terminate_io = &io_term;
  hooks.terminate_multithreading = &mt_term;
  hooks.terminate_heap = &heap_term;
  hooks.cleanup_exit = &cleanup_exit;
  hooks.release_current_thread_data = &release_current;
  hooks.allocate_thread_data = &allocate_thread;
  hooks.free_thread_data = &free_thread;
  hooks.initialize_thread_data = &initialize_thread;
  hooks.set_thread_value = &set_thread_value;
  hooks.get_current_thread_id = &current_thread_id;
  hooks.state.platform_id = &platform;
  hooks.state.major_version = &major;
  hooks.state.minor_version = &minor;
  hooks.state.build_number = &build;
  hooks.state.composed_version = &composed;
  hooks.state.command_line = &command;
  hooks.state.environment_strings = &environment;
  hooks.state.startup_reference_count = &reference_count;
  hooks.state.shutdown_started = &shutdown_started;
  hooks.state.thread_local_index = &tls_index;

  const auto result = caocao::native::initialize_crt_runtime(
      nullptr, vector.reason, nullptr);
  caocao::native::reset_koeicda_crt_init_dependencies();
  active = nullptr;

  std::ostringstream output;
  output << "name=" << vector.name << " trace=" << trace
         << " result=" << result << " ref=" << reference_count
         << " shutdown=" << shutdown_started << " platform=" << platform
         << " major=" << major << " minor=" << minor << " build=" << build
         << " composed=" << composed << " command=" << pointer_id(command)
         << " environment=" << pointer_id(environment)
         << " tls=" << tls_index << " record="
         << *reinterpret_cast<const std::uint32_t*>(record.data()) << ':' <<
         *reinterpret_cast<const std::uint32_t*>(record.data() + 4U) << ':' <<
         *reinterpret_cast<const std::uint32_t*>(record.data() + 8U)
         << " stored="
         << (stored_thread_record == record.data() ? 1 : 0);
  return output.str();
}

}  // namespace koeicda_crt_init_test_support
