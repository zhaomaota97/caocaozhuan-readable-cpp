#pragma once

#include <caocao/native/autodll_runtime_doexit.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace autodll_runtime_doexit_test_support {

struct Vector {
  std::string name;
  std::int32_t already_exiting;
  std::int32_t terminate_quickly;
  std::int32_t retain_caller;
  std::uint32_t handler_count;
  std::uint32_t handler_mask;
};

inline std::uint32_t word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields;
    std::istringstream row(line);
    for (auto& field : fields) std::getline(row, field, '\t');
    result.push_back({fields[0], static_cast<std::int32_t>(word(fields[1])),
                      static_cast<std::int32_t>(word(fields[2])),
                      static_cast<std::int32_t>(word(fields[3])),
                      word(fields[4]), word(fields[5])});
  }
  return result;
}

inline std::string trace;
inline caocao::native::AutoDllExitState state{};
inline std::array<caocao::native::AutoDllExitHandlerEntry, 4> handlers{};
inline std::array<caocao::native::AutoDllExitHandlerEntry, 2> first_table{};
inline std::array<caocao::native::AutoDllExitHandlerEntry, 2> second_table{};

inline void handler0() noexcept { trace += "handler0;"; }
inline void handler1() noexcept { trace += "handler1;"; }
inline void handler2() noexcept { trace += "handler2;"; }
inline void handler3() noexcept { trace += "handler3;"; }
inline void table_first0() noexcept { trace += "final0;"; }
inline void table_first1() noexcept { trace += "final1;"; }
inline void table_second0() noexcept { trace += "flush0;"; }
inline void table_second1() noexcept { trace += "flush1;"; }

inline void __cdecl terminate_current_process(std::int32_t code) noexcept {
  trace += "terminate:" + std::to_string(code) + ';';
}

inline void __cdecl record_lock(std::int32_t index) noexcept {
  trace += "lock:" + std::to_string(index) + ';';
}

inline std::uint32_t __cdecl run_table(
    caocao::native::AutoDllExitHandlerEntry* begin,
    caocao::native::AutoDllExitHandlerEntry* end) noexcept {
  if (begin == first_table.data()) trace += "table1;";
  if (begin == second_table.data()) trace += "table2;";
  for (; begin < end; ++begin) {
    if (*begin != nullptr) (*begin)();
  }
  return 0;
}

inline void __cdecl unlock(std::int32_t index) noexcept {
  trace += "unlock:" + std::to_string(index) + ';';
}

inline void __cdecl exit_process(std::uint32_t code) noexcept {
  trace += "exit:" + std::to_string(code) + ';';
}

inline std::string run(const Vector& vector) {
  trace.clear();
  state = {};
  state.already_exiting = vector.already_exiting;
  handlers = {&handler0, &handler1, &handler2, &handler3};
  const auto count = static_cast<std::size_t>(vector.handler_count);
  for (std::size_t index = 0; index < count; ++index) {
    if ((vector.handler_mask & (1U << index)) == 0U) handlers[index] = nullptr;
  }
  state.handler_begin = handlers.data();
  state.handler_cursor = handlers.data() + count;
  first_table = {&table_first0, &table_first1};
  second_table = {&table_second0, &table_second1};

  auto& hooks = caocao::native::autodll_runtime_doexit_dependencies();
  hooks = {
      &state,
      &record_lock,
      &terminate_current_process,
      &run_table,
      &unlock,
      &exit_process,
      first_table.data(),
      first_table.data() + first_table.size(),
      second_table.data(),
      second_table.data() + second_table.size(),
  };
  caocao::native::do_exit_autodll_runtime(
      7, vector.terminate_quickly, vector.retain_caller);
  const auto final_state = state;
  caocao::native::reset_autodll_runtime_doexit_dependencies();

  std::ostringstream output;
  output << vector.name << '|' << trace
         << "state=" << final_state.already_exiting << ':'
         << final_state.process_termination_started << ':'
         << static_cast<unsigned>(final_state.retain_caller) << ';'
         << "cursor=" << (final_state.handler_cursor - handlers.data()) << ';';
  return output.str();
}

}  // namespace autodll_runtime_doexit_test_support
