#pragma once

#include <caocao/native/action_unit_commit_command.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace action_unit_commit_command_test_support {

struct Vector {
  std::string name;
  std::array<std::uint32_t, 11> selectors{};
  std::uint32_t mode = 0U;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::size_t selector_index = 0U;
  std::string events;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::uint32_t parse_hex(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream output;
  output << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return output.str();
}

inline void trace(const std::string& event) {
  context().events += event + ';';
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (stream.fail()) return {};
  std::string line;
  if (std::getline(stream, line).fail()) return {};
  std::vector<Vector> vectors;
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 15> columns;
    std::size_t start = 0U;
    for (std::size_t index = 0U; index < columns.size(); ++index) {
      const auto end = line.find('\t', start);
      columns[index] = line.substr(
          start, end == std::string::npos ? std::string::npos : end - start);
      if (end == std::string::npos) break;
      start = end + 1U;
    }
    Vector vector;
    vector.name = columns[0];
    for (std::size_t index = 0U; index < vector.selectors.size(); ++index) {
      vector.selectors[index] = parse_hex(columns[1U + index]);
    }
    vector.mode = parse_hex(columns[12]);
    vector.expected = columns[13];
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void*, void*, std::uint32_t selector) noexcept {
  auto& current = context();
  const auto index = current.selector_index++;
  const auto value = index < current.vector->selectors.size()
                         ? current.vector->selectors[index] : 0U;
  trace("select:" + hex32(selector) + ':' + hex32(value));
  return value;
}

inline std::uint32_t __cdecl mode_is_three() noexcept {
  const auto value = context().vector->mode;
  trace("mode:" + hex32(value));
  return value;
}

inline std::uint32_t __fastcall commit_single(
    void* receiver, void*, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept {
  trace(std::string("single:") +
        (reinterpret_cast<std::uintptr_t>(receiver) == 0x004b5df0U
             ? "fixed" : "other") + ':' + hex32(identity) + ':' +
        hex32(selector) + ':' + hex32(configuration_identity) + ':' +
        hex32(x & 0xffU) + ':' + hex32(y & 0xffU));
  return 0x12345678U;
}

inline void __fastcall commit_region(
    void* receiver, void*, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end,
    std::uint32_t y_end, std::uint32_t state_selector,
    std::uint32_t commit_selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept {
  trace(std::string("region:") +
        (reinterpret_cast<std::uintptr_t>(receiver) == 0x004b5df0U
             ? "fixed" : "other") + ':' + hex32(x_start & 0xffU) + ':' +
        hex32(y_start & 0xffU) + ':' + hex32(x_end & 0xffU) + ':' +
        hex32(y_end & 0xffU) + ':' +
        hex32(state_selector) + ':' + hex32(commit_selector) + ':' +
        hex32(configuration_identity) + ':' + hex32(x & 0xffU) + ':' +
        hex32(y & 0xffU));
}

inline caocao::native::ActionUnitCommitCommandDependencies dependencies() {
  return {&read_selector, &mode_is_three, &commit_single, &commit_region};
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current.vector = &vector;
  current.selector_index = 0U;
  current.events.clear();
  auto& hooks = caocao::native::action_unit_commit_command_dependencies();
  hooks = dependencies();
  const auto result = caocao::native::dispatch_action_unit_commit_command(
      nullptr);
  caocao::native::reset_action_unit_commit_command_dependencies();
  return "name=" + vector.name + " result=" + hex32(result) +
         " events=" + current.events;
}

}  // namespace action_unit_commit_command_test_support
