#pragma once

#include <caocao/native/exit_dispatch.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace exit_dispatch_test_support {

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t code = 0;
  std::uint32_t second = 0;
  std::uint32_t third = 0;
  std::uint32_t exit_initialized = 0;
  std::uint32_t dynamic_begin = 0;
  std::uint32_t dynamic_end = 0;
  std::string dynamic_callbacks;
  std::string first_callback;
  std::string second_callback_a;
  std::string second_callback_b;
  std::uint32_t range_begin = 0;
  std::uint32_t range_end = 0;
  std::string expected;
};

struct Context {
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline std::uint32_t parse_hex(const std::string& value) {
  return value.empty()
             ? 0U
             : static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& value, char delimiter) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (start <= value.size()) {
    const auto end = value.find(delimiter, start);
    fields.push_back(value.substr(start, end == std::string::npos
                                             ? std::string::npos
                                             : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return fields;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    const auto columns = split(line, '\t');
    if (columns.size() != 15U) return {};
    vectors.push_back({
        columns[0], parse_hex(columns[1]), parse_hex(columns[2]),
        parse_hex(columns[3]), parse_hex(columns[4]), parse_hex(columns[5]),
        parse_hex(columns[6]), parse_hex(columns[7]), columns[8], columns[9],
        columns[10], columns[11], parse_hex(columns[12]),
        parse_hex(columns[13]), columns[14]});
  }
  return vectors;
}

inline std::uint32_t __cdecl callback_a() noexcept {
  context().events += "A;";
  return 0U;
}

inline std::uint32_t __cdecl callback_b() noexcept {
  context().events += "B;";
  return 0U;
}

inline std::uint32_t __cdecl callback_c() noexcept {
  context().events += "C;";
  return 0U;
}

inline std::uint32_t __cdecl callback_d() noexcept {
  context().events += "D;";
  return 0U;
}

inline std::uintptr_t __stdcall get_current_process() noexcept {
  return 0xCAFEBABEU;
}

inline std::uint32_t __stdcall terminate_process(
    std::uintptr_t process, std::uint32_t code) noexcept {
  context().events += "terminate:" + hex32(
      static_cast<std::uint32_t>(process)) + ':' + hex32(code) + ';';
  return 0xA5U;
}

inline std::uint32_t __stdcall exit_process(std::uint32_t code) noexcept {
  context().events += "exit:" + hex32(code) + ';';
  return 0x5AU;
}

inline std::string callback_name(std::uintptr_t callback) {
  if (callback == 0U) return "0";
  if (callback == reinterpret_cast<std::uintptr_t>(&callback_a)) return "A";
  if (callback == reinterpret_cast<std::uintptr_t>(&callback_b)) return "B";
  if (callback == reinterpret_cast<std::uintptr_t>(&callback_c)) return "C";
  if (callback == reinterpret_cast<std::uintptr_t>(&callback_d)) return "D";
  return hex32(static_cast<std::uint32_t>(callback));
}

inline std::uintptr_t callback_from_name(const std::string& name) {
  if (name == "A") {
    return reinterpret_cast<std::uintptr_t>(&callback_a);
  }
  if (name == "B") {
    return reinterpret_cast<std::uintptr_t>(&callback_b);
  }
  if (name == "C") {
    return reinterpret_cast<std::uintptr_t>(&callback_c);
  }
  if (name == "D") {
    return reinterpret_cast<std::uintptr_t>(&callback_d);
  }
  return 0U;
}

inline std::string run(const Vector& vector) {
  using namespace caocao::native;
  auto& current = context();
  current.events.clear();

  reset_exit_dispatch_state();
  reset_exit_dispatch_dependencies();
  auto& state = exit_dispatch_state();
  state.exit_initialized = vector.exit_initialized;
  state.shutdown_mode = 0xCCU;
  if (vector.dynamic_begin != 0xFFFFFFFFU) {
    state.dynamic_storage_begin = reinterpret_cast<std::uintptr_t>(
        state.dynamic_callbacks.data() + vector.dynamic_begin);
    state.dynamic_storage_end = reinterpret_cast<std::uintptr_t>(
        state.dynamic_callbacks.data() + vector.dynamic_end);
  }
  const auto callbacks = split(vector.dynamic_callbacks, ',');
  for (std::size_t index = 0;
       index < callbacks.size() && index < state.dynamic_callbacks.size();
       ++index) {
    state.dynamic_callbacks[index] = callback_from_name(callbacks[index]);
  }
  state.first_registered_callbacks[0] =
      callback_from_name(vector.first_callback);
  state.second_registered_callbacks[0] =
      callback_from_name(vector.second_callback_a);
  state.second_registered_callbacks[1] =
      callback_from_name(vector.second_callback_b);
  exit_dispatch_dependencies() = {
      &get_current_process, &terminate_process, &exit_process};

  if (vector.function == 0x00481720U) {
    if (vector.range_begin < state.dynamic_callbacks.size() &&
        vector.range_end <= state.dynamic_callbacks.size()) {
      call_exit_callback_range(
          state.dynamic_callbacks.data() + vector.range_begin,
          state.dynamic_callbacks.data() + vector.range_end);
    }
  } else {
    exit_process_dispatch(vector.code, vector.second, vector.third);
  }

  std::string output = "name=" + vector.name + " events=" + current.events +
      " initialized=" + hex32(state.exit_initialized) +
      " started=" + hex32(state.shutdown_started) +
      " mode=" + hex32(state.shutdown_mode) +
      " begin=" + hex32(vector.dynamic_begin) +
      " end=" + hex32(vector.dynamic_end) + " dynamic=";
  for (std::size_t index = 0; index < state.dynamic_callbacks.size(); ++index) {
    if (index != 0U) output += ',';
    output += callback_name(state.dynamic_callbacks[index]);
  }
  output += " first=" +
      callback_name(state.first_registered_callbacks[0]) + " second=" +
      callback_name(state.second_registered_callbacks[0]) + ',' +
      callback_name(state.second_registered_callbacks[1]);

  reset_exit_dispatch_dependencies();
  reset_exit_dispatch_state();
  return output;
}

}  // namespace exit_dispatch_test_support
