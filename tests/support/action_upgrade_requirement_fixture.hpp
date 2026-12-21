#pragma once

#include <caocao/native/action_upgrade_requirement.hpp>

#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_upgrade_requirement_test_support {

struct Vector {
  std::string name;
  std::uint32_t item = 0;
  std::uint32_t unit = 0;
  std::uint32_t suppress_errors = 0;
  std::uint32_t condition = 0;
  std::uint32_t action_index = 0;
  std::uint32_t level = 0;
  std::uint32_t source = 0;
  std::uint32_t bits = 0;
  std::uint32_t state = 0;
  std::uint32_t expected = 0;
  std::string expected_events;
};

struct Context {
  const Vector* vector = nullptr;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t number(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::string> split(const std::string& text) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto end = text.find('\t', start);
    fields.push_back(text.substr(start, end - start));
    if (end == std::string::npos) return fields;
    start = end + 1;
  }
}

inline std::string hex8(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  if (!stream) return {};
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    const auto fields = split(line);
    if (fields.size() != 12U) continue;
    vectors.push_back({fields[0], number(fields[1]), number(fields[2]),
                       number(fields[3]), number(fields[4]), number(fields[5]),
                       number(fields[6]), number(fields[7]), number(fields[8]),
                       number(fields[9]), number(fields[10]), fields[11]});
  }
  return vectors;
}

inline std::uint8_t __fastcall condition(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->condition);
  context().events += "condition=" + hex8(value) + '/';
  return value;
}

inline std::uint32_t __fastcall action_index(const void*, void*) noexcept {
  context().events += "index=" + hex8(context().vector->action_index) + '/';
  return context().vector->action_index;
}

inline std::uint8_t __fastcall level(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->level);
  context().events += "level=" + hex8(value) + '/';
  return value;
}

inline std::uint8_t __fastcall source(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->source);
  context().events += "source=" + hex8(value) + '/';
  return value;
}

inline std::uint8_t __fastcall bits(
    const void*, void*, std::uint32_t mask) noexcept {
  const auto value = static_cast<std::uint8_t>(
      context().vector->bits & mask);
  context().events += "bits=" + hex8(mask) + '/' + hex8(value) + '/';
  return value;
}

inline std::uint8_t __fastcall state(const void*, void*) noexcept {
  const auto value = static_cast<std::uint8_t>(context().vector->state);
  context().events += "state=" + hex8(value) + '/';
  return value;
}

inline std::uint32_t __cdecl dispatch_error(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept {
  context().events += "error=" + hex8(mode) + '/' +
      hex8(arguments[0]) + '/';
  if (arguments[0] == 0x0048b67cU) {
    context().events += "threshold=" + hex8(arguments[1]) + '/';
  }
  return 0;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.events.clear();
  caocao::native::action_upgrade_requirement_dependencies() = {
      &condition,
      &action_index,
      &level,
      &source,
      &bits,
      &state,
      &dispatch_error,
  };
  const auto result = caocao::native::upgrade_action_availability_41c4e9(
      vector.item, vector.unit, static_cast<int>(vector.suppress_errors));
  caocao::native::reset_action_upgrade_requirement_dependencies();
  return "name=" + vector.name + " result=" + hex8(result) +
      " events=" + current.events;
}

}  // namespace action_upgrade_requirement_test_support
