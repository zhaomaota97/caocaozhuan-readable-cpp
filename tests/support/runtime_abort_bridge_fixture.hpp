#pragma once

#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace runtime_abort_bridge_test_support {

struct Vector {
  std::string name;
  std::uint32_t result = 0;
  std::uint32_t calls = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::vector<std::uint32_t> results;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::setfill('0') << std::setw(8) << value;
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
    if (columns.size() != 4U) return {};
    vectors.push_back({columns[0], parse_hex(columns[1]),
                       parse_hex(columns[2]), columns[3]});
  }
  return vectors;
}

inline std::uint32_t __cdecl abort_entry() noexcept {
  const auto result = context().vector->result;
  context().results.push_back(result);
  return result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.results.clear();
  caocao::native::runtime_termination_dependencies() = {&abort_entry};
  for (std::uint32_t index = 0; index < vector.calls; ++index) {
    (void)caocao::native::abort_via_482770_48286e();
  }
  caocao::native::reset_runtime_termination_dependencies();

  std::string output = "name=" + vector.name +
                       " calls=" + std::to_string(current.results.size()) +
                       " results=";
  for (std::size_t index = 0; index < current.results.size(); ++index) {
    if (index != 0U) output += ',';
    output += hex32(current.results[index]);
  }
  return output;
}

}  // namespace runtime_abort_bridge_test_support
