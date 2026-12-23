#pragma once

#include <caocao/native/global_unwind.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace global_unwind_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  std::uint32_t frame = 0U;
};

struct Context {
  void* frame = nullptr;
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t parse_word(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream input(path);
  if (!input) return {};
  std::string line;
  std::getline(input, line);
  std::vector<Vector> vectors;
  while (std::getline(input, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream row(line);
    std::vector<std::string> fields;
    std::string field;
    while (std::getline(row, field, static_cast<char>(9))) {
      fields.push_back(field);
    }
    if (fields.size() != 2U) return {};
    vectors.push_back({fields[0], parse_word(fields[1])});
  }
  return vectors;
}

inline void __cdecl unwind(
    void* frame, void* continuation, void* exception_record,
    void* return_value) noexcept {
  auto& current = context();
  current.trace += "unwind:";
  current.trace += frame == current.frame ? "FRAME" : "MISMATCH";
  current.trace += ":" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(continuation)));
  current.trace += ":" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(exception_record)));
  current.trace += ":" + hex8(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(return_value))) + "/";
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.frame = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(vector.frame));
  current.trace.clear();
  reset_global_unwind_dependencies();
  global_unwind_dependencies() = &unwind;
  global_unwind(current.frame);
  reset_global_unwind_dependencies();

  std::string output = "name=";
  output.append(vector.name);
  output.append(" trace=");
  output.append(current.trace);
  return output;
}

}  // namespace global_unwind_test_support
