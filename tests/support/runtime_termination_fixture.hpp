#pragma once

#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_termination_test_support {

struct Vector {
  std::string name;
  std::uint32_t function = 0;
  std::uint32_t callback_present = 0;
  std::uint32_t callback_result = 0;
  std::uint32_t abort_result = 0;
  std::uint32_t report_result = 0;
  std::uint32_t dispatch_result = 0;
  std::uint32_t exit_result = 0;
  std::uint32_t calls = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::uint32_t> results;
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
    if (columns.size() != 10U) return {};
    vectors.push_back({
        columns[0], parse_hex(columns[1]), parse_hex(columns[2]),
        parse_hex(columns[3]), parse_hex(columns[4]), parse_hex(columns[5]),
        parse_hex(columns[6]), parse_hex(columns[7]), parse_hex(columns[8]),
        columns[9]});
  }
  return vectors;
}

inline std::uint32_t __cdecl registered_callback() noexcept {
  const auto& current = *context().vector;
  context().events += "callback:" + hex32(current.callback_result) + ';';
  return current.callback_result;
}

inline std::uint32_t __cdecl crt_abort_entry() noexcept {
  const auto& current = *context().vector;
  context().events += "abort:" + hex32(current.abort_result) + ';';
  return current.abort_result;
}

inline std::uint32_t __cdecl report_entry(std::uint32_t code) noexcept {
  const auto& current = *context().vector;
  context().events += "report:" + hex32(code) + ':' +
                      hex32(current.report_result) + ';';
  return current.report_result;
}

inline std::uint32_t __cdecl dispatch_entry(std::uint32_t code) noexcept {
  const auto& current = *context().vector;
  context().events += "dispatch:" + hex32(code) + ':' +
                      hex32(current.dispatch_result) + ';';
  return current.dispatch_result;
}

inline std::uint32_t __cdecl exit_entry(std::uint32_t code) noexcept {
  const auto& current = *context().vector;
  context().events += "exit:" + hex32(code) + ':' +
                      hex32(current.exit_result) + ';';
  return current.exit_result;
}

inline void install_crt_dependencies() {
  caocao::native::crt_abort_dependencies() = {
      &report_entry, &dispatch_entry, &exit_entry};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.results.clear();
  current.events.clear();
  install_crt_dependencies();

  caocao::native::RuntimeTerminationEntry callback =
      vector.callback_present != 0U ? &registered_callback : nullptr;
  caocao::native::main_runtime_abort_dependencies() = {
      &callback, &crt_abort_entry};

  for (std::uint32_t index = 0; index < vector.calls; ++index) {
    current.results.push_back(
        vector.function == 0x00482770U
            ? caocao::native::abort_main_runtime()
            : caocao::native::abort_crt_runtime());
  }

  caocao::native::reset_main_runtime_abort_dependencies();
  caocao::native::reset_crt_abort_dependencies();

  std::string output = "name=" + vector.name +
                       " calls=" + std::to_string(current.results.size()) +
                       " results=";
  for (std::size_t index = 0; index < current.results.size(); ++index) {
    if (index != 0U) output += ',';
    output += hex32(current.results[index]);
  }
  output += " events=" + current.events;
  return output;
}

}  // namespace runtime_termination_test_support
