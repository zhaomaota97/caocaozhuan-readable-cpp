#pragma once

#include <caocao/native/list_control_grade.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace list_control_grade_test_support {

struct Vector {
  std::string name;
  std::int32_t grade{0};
  std::uint32_t first{0};
  std::uint32_t second{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

struct Output {
  std::string events;
  std::uint32_t result{0};
  std::array<std::uint8_t, 16> buffer{};
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string grade;
    std::string first;
    std::string second;
    fields >> vector.name >> grade >> first >> second;
    vector.grade = static_cast<std::int32_t>(parse_hex(grade));
    vector.first = parse_hex(first);
    vector.second = parse_hex(second);
    result.push_back(vector);
  }
  return result;
}

inline std::int32_t __fastcall query(
    void*, void*, std::uint32_t first, std::uint32_t second) noexcept {
  context().events += "query:" + hex32(first) + ':' + hex32(second) + ';';
  return context().vector->grade;
}

inline int __cdecl format(char* output, const char* literal) noexcept {
  context().events += "format:" + hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(literal))) + ';';
  output[0] = 'O';
  output[1] = 'U';
  output[2] = 'T';
  output[3] = '\0';
  return 3;
}

inline caocao::native::ListControlGradeDependencies dependencies() {
  return {&query, &format};
}

inline Output run(const Vector& vector) {
  auto& state = context();
  state.vector = &vector;
  state.events.clear();
  std::array<std::uint8_t, 16> buffer;
  buffer.fill(0xa5U);
  using namespace caocao::native;
  list_control_grade_dependencies() = dependencies();
  const auto result = format_list_control_grade_46cc75(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x52000000U)),
      nullptr, reinterpret_cast<char*>(buffer.data()), vector.first,
      vector.second);
  reset_list_control_grade_dependencies();
  return {state.events, result, buffer};
}

}  // namespace list_control_grade_test_support
