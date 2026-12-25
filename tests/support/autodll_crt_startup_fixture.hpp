#pragma once

#include <caocao/native/autodll_crt_startup.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_crt_startup_test_support {

struct Vector {
  std::string name;
  std::uint32_t reason;
  std::int32_t startup_count;
  std::uint32_t shutdown_state;
  std::uint32_t query_result;
  std::uint32_t heap_result;
  std::uint32_t thread_result;
  std::uint32_t io_result;
  std::uint32_t command_line_result;
  std::uint32_t environment_result;
  std::uint32_t initializer_result;
  std::uint32_t allocation_result;
  std::uint32_t set_result;
  std::uint32_t thread_id;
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
    std::array<std::string, 14> fields{};
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], word(fields[1]), static_cast<std::int32_t>(word(fields[2])),
                      word(fields[3]), word(fields[4]), word(fields[5]),
                      word(fields[6]), word(fields[7]), word(fields[8]),
                      word(fields[9]), word(fields[10]), word(fields[11]),
                      word(fields[12]), word(fields[13])});
  }
  return result;
}

inline const Vector* active = nullptr;
inline std::string trace;
inline std::array<std::uint8_t, 0x8C> record{};

inline void traced(const char* name, std::uint32_t result) {
  trace += name;
  trace += ':';
  trace += std::to_string(result);
  trace += ';';
}

inline std::int32_t __stdcall query_version(
    caocao::native::AutoDllVersionInformation* version) noexcept {
  traced("ver", active->query_result);
  if (active->query_result == 0U) return 0;
  version->bytes.fill(0U);
  const std::array<std::uint32_t, 4> fields{5U, 1U, 2600U, 2U};
  for (std::size_t index = 0; index < fields.size(); ++index) {
    std::memcpy(version->bytes.data() + 4U + index * 4U, &fields[index], 4U);
  }
  return 1;
}

inline std::uint32_t __cdecl heap(std::uint32_t argument) noexcept {
  traced("heap", argument + (active->heap_result << 8U));
  return active->heap_result;
}
inline std::uint32_t __cdecl thread() noexcept {
  traced("thread", active->thread_result); return active->thread_result;
}
inline void __cdecl destroy_heap() noexcept { trace += "destroy-heap;"; }
inline void __cdecl checks() noexcept { trace += "checks;"; }
inline char* __stdcall command_line() noexcept {
  trace += "command;";
  return active->command_line_result == 0U ? nullptr : reinterpret_cast<char*>(0x11110000U);
}
inline char* __cdecl environment() noexcept {
  trace += "environment;";
  return active->environment_result == 0U ? nullptr : reinterpret_cast<char*>(0x22220000U);
}
inline std::int32_t __cdecl io() noexcept {
  traced("io", active->io_result); return static_cast<std::int32_t>(active->io_result);
}
inline std::int32_t __cdecl arguments() noexcept {
  traced("arguments", active->command_line_result); return static_cast<std::int32_t>(active->command_line_result);
}
inline std::int32_t __cdecl environment_table() noexcept {
  traced("environment-table", active->environment_result); return static_cast<std::int32_t>(active->environment_result);
}
inline std::uint32_t __cdecl initializers(std::uint32_t argument) noexcept {
  traced("initializers", argument + (active->initializer_result << 8U)); return active->initializer_result;
}
inline void __cdecl destroy_io() noexcept { trace += "destroy-io;"; }
inline void __cdecl terminate_thread() noexcept { trace += "terminate-thread;"; }
inline std::uint32_t __cdecl notify_empty() noexcept { trace += "notify-empty;"; return 1U; }
inline void* __cdecl allocate(std::uint32_t count, std::uint32_t size) noexcept {
  traced("allocate", count + (size << 8U));
  return active->allocation_result == 0U ? nullptr : record.data();
}
inline void __cdecl free_block(void*) noexcept { trace += "free;"; }
inline void __cdecl initialize_record(void* data) noexcept {
  trace += "record;"; std::memset(data, 0xAA, record.size());
}
inline std::uint32_t __stdcall current_thread_id() noexcept {
  trace += "thread-id;"; return active->thread_id;
}
inline std::uint32_t __stdcall set_thread(std::uint32_t index, void* value) noexcept {
  traced("set", index + (value == nullptr ? 0U : 65U)); return active->set_result;
}
inline void __cdecl cleanup_record(void*) noexcept { trace += "cleanup;"; }

inline std::string record_text() {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result;
  for (std::size_t index = 0; index < 8U; ++index) {
    result.push_back(digits[record[index] >> 4U]);
    result.push_back(digits[record[index] & 0x0FU]);
  }
  return result;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  active = &vector; trace.clear(); record.fill(0U);
  std::uint32_t platform = 0U, major = 0U, minor = 0U, build = 0U, composed = 0U;
  char* command = nullptr; char* environment_strings = nullptr;
  std::int32_t startup_count = vector.startup_count;
  std::uint32_t shutdown_state = vector.shutdown_state;
  std::int32_t thread_slot = 7;
  AutoDllCrtStartupState state{&platform, &major, &minor, &build, &composed,
      &command, &environment_strings, &startup_count, &shutdown_state, &thread_slot};
  auto& dependencies = autodll_crt_startup_dependencies();
  reset_autodll_crt_startup_dependencies();
  dependencies.state = state;
  dependencies.query_version = &query_version;
  dependencies.initialize_heap = &heap;
  dependencies.initialize_thread_runtime = &thread;
  dependencies.destroy_heap = &destroy_heap;
  dependencies.initialize_runtime_checks = &checks;
  dependencies.get_command_line = &command_line;
  dependencies.convert_environment_strings = &environment;
  dependencies.initialize_io = &io;
  dependencies.initialize_command_line = &arguments;
  dependencies.initialize_environment = &environment_table;
  dependencies.run_initializers = &initializers;
  dependencies.destroy_io = &destroy_io;
  dependencies.terminate_thread_state = &terminate_thread;
  dependencies.notify_empty_thread = &notify_empty;
  dependencies.allocate_zeroed = &allocate;
  dependencies.free_block = &free_block;
  dependencies.initialize_thread_record = &initialize_record;
  dependencies.get_current_thread_id = &current_thread_id;
  dependencies.set_thread_value = &set_thread;
  dependencies.cleanup_thread_record = &cleanup_record;
  const auto result = run_autodll_crt_startup(nullptr, vector.reason, nullptr);

  std::ostringstream output;
  output << "name=" << vector.name << " result=" << result << " trace=" << trace
         << " platform=" << platform << " major=" << major << " minor=" << minor
         << " build=" << build << " composed=" << composed
         << " ref=" << startup_count << " shutdown=" << shutdown_state
         << " command=" << (command != nullptr)
         << " environment=" << (environment_strings != nullptr)
         << " record=" << record_text();
  reset_autodll_crt_startup_dependencies(); active = nullptr;
  return output.str();
}

}  // namespace autodll_crt_startup_test_support
