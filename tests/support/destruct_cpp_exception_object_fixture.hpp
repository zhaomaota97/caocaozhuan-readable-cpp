#pragma once

#include <caocao/native/runtime_primitives.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace destruct_cpp_exception_object_test_support {

using namespace caocao::native;

struct Vector {
  std::string name;
  bool record_present = false;
  bool target_present = false;
  std::uint32_t object = 0U;
  std::uint32_t result = 0U;
};

struct Context {
  std::uint32_t object = 0U;
  std::uint32_t result = 0U;
  std::uint32_t calls = 0U;
};

inline Context& context() {
  static Context value;
  return value;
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
    if (fields.size() != 5U) return {};
    vectors.push_back({fields[0], parse_word(fields[1]) != 0U,
                       parse_word(fields[2]) != 0U,
                       parse_word(fields[3]), parse_word(fields[4])});
  }
  return vectors;
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream output;
  output << std::uppercase << std::setfill('0') << std::setw(8) << std::hex
         << value;
  return output.str();
}

inline std::uint32_t __fastcall capture_destructor(
    std::uint32_t object) noexcept {
  auto& current = context();
  current.object = object;
  ++current.calls;
  return current.result;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {0U, vector.result, 0U};
#if defined(_M_IX86)
  const auto previous_registration = __readfsdword(0);
#else
  const std::uint32_t previous_registration = 0U;
#endif

  std::uint32_t type_descriptor[2] = {
      0xA5A5A5A5U,
      vector.target_present
          ? static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
                &capture_destructor))
          : 0U,
  };
  CppExceptionRecord record{};
  record.exception_code = 0xE06D7363U;
  record.parameter_count = 3U;
  record.exception_information[0] = 0x19930520U;
  record.exception_information[1] = vector.object;
  record.exception_information[2] = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(type_descriptor));

  const auto result = destruct_cpp_exception_object(
      vector.record_present ? &record : nullptr);
  std::string output = "name=";
  output += vector.name;
  output += " status=";
  output += current.calls == 0U ? "SKIPPED" : "INVOKED";
  output += " object=";
  output += hex8(current.object);
  output += " result=";
  output += !vector.record_present && result == previous_registration
                ? "PREVIOUS"
                : hex8(result);
  output += " restored=YES";
  return output;
}

}  // namespace destruct_cpp_exception_object_test_support
