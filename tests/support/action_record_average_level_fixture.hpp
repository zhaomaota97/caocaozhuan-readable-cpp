#pragma once

#include <caocao/native/action_record_average_level.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_record_average_level_test_support {

struct Vector {
  std::string name;
  std::uint32_t eligible_mask{0};
  std::array<std::uint8_t, 26> levels{};
  std::uint8_t expected{0};
};

struct Output {
  std::string events;
  std::uint8_t result{0};
};

struct Context {
  const Vector* vector{nullptr};
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string fixed(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0') << std::setw(8)
         << value;
  return stream.str();
}

inline std::vector<std::string> split(const std::string& text, char separator) {
  std::vector<std::string> fields;
  std::size_t start = 0;
  while (true) {
    const auto position = text.find(separator, start);
    fields.push_back(text.substr(
        start, position == std::string::npos ? std::string::npos
                                              : position - start));
    if (position == std::string::npos) return fields;
    start = position + 1;
  }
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
    const auto fields = split(line, '\t');
    if (fields.size() != 4U) return {};
    const auto values = split(fields[2], ',');
    if (values.size() != 26U) return {};
    Vector vector;
    vector.name = fields[0];
    vector.eligible_mask = parse_hex(fields[1]);
    vector.expected = static_cast<std::uint8_t>(parse_hex(fields[3]));
    for (std::size_t index = 0; index < values.size(); ++index)
      vector.levels[index] = static_cast<std::uint8_t>(parse_hex(values[index]));
    result.push_back(vector);
  }
  return result;
}

inline bool __cdecl configuration_clear(std::uint32_t index) noexcept {
  auto& ctx = context();
  const bool result = ((ctx.vector->eligible_mask >> index) & 1U) != 0U;
  ctx.events += "eligible:index=" + fixed(index) + ":result=" +
      fixed(result ? 1U : 0U) + ';';
  return result;
}

inline std::uint8_t __fastcall record_level(
    const void* record, void*) noexcept {
  auto& ctx = context();
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto index = static_cast<std::uint32_t>(
      (address - 0x004A1B68U) / 0x48U);
  const auto level = ctx.vector->levels[index];
  ctx.events += "level:index=" + fixed(index) + ":result=" +
      fixed(level) + ';';
  return level;
}

inline Output run(const Vector& vector) {
  auto& ctx = context();
  ctx.vector = &vector;
  ctx.events.clear();
  using namespace caocao::native;
  action_record_average_level_dependencies() = {
      &configuration_clear,
      &record_level,
  };
  Output output;
  output.result = average_action_record_level_40c14f();
  reset_action_record_average_level_dependencies();
  output.events = ctx.events;
  return output;
}

inline std::string format(const Output& output) {
  return output.events + "result=" + fixed(output.result);
}

}  // namespace action_record_average_level_test_support
