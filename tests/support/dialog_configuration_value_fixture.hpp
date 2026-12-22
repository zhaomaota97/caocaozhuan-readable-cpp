#pragma once

#include <caocao/native/dialog_configuration_value.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace dialog_configuration_value_test_support {

struct Vector {
  std::string name;
  bool mode{false};
  std::uint32_t selector{0};
  std::uint32_t value{0};
  std::uint8_t base{0};
  std::uint8_t current{0};
};

struct Context {
  const Vector* vector{nullptr};
  void* stream{nullptr};
  std::size_t read_index{0};
  std::string trace;
};

inline Context& context() {
  static Context value;
  return value;
}

inline std::string hex32(std::uint32_t value) {
  constexpr char digits[] = "0123456789abcdef";
  std::string output(8U, '0');
  for (auto index = output.size(); index != 0U; --index) {
    output[index - 1U] = digits[value & 0xFU];
    value >>= 4U;
  }
  return output;
}

inline std::uint32_t parse_u32(const std::string& value) {
  return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open " + path);
  std::vector<Vector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::istringstream row(line);
    Vector vector;
    std::string mode;
    std::string selector;
    std::string value;
    std::string base;
    std::string current;
    row >> vector.name >> mode >> selector >> value >> base >> current;
    vector.mode = parse_u32(mode) != 0U;
    vector.selector = parse_u32(selector);
    vector.value = parse_u32(value);
    vector.base = static_cast<std::uint8_t>(parse_u32(base));
    vector.current = static_cast<std::uint8_t>(parse_u32(current));
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.read_index++;
  const auto value = index == 0U
      ? state.vector->selector : state.vector->value;
  state.trace += "select=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline bool __cdecl mode_is_three() noexcept {
  context().trace += context().vector->mode ? "mode=three;" : "mode=other;";
  return context().vector->mode;
}

inline void __fastcall dispatch_configuration(void* state, void*) noexcept {
  context().trace += state == caocao::native::fixed_condition_state_4b3d08()
      ? "dispatch=004b3d08;" : "dispatch=other;";
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  auto* const state = caocao::native::fixed_condition_state_4b3d08();
  state[0] = 0xA1U;
  state[1] = 0xA2U;
  state[2] = vector.base;
  state[3] = vector.current;
  state[4] = 0xA5U;
  caocao::native::dialog_configuration_value_dependencies() = {
      &read_selector,
      &mode_is_three,
      &dispatch_configuration,
  };
  const auto result =
      caocao::native::update_dialog_configuration_value(stream.data());
  const auto trace = context().trace;
  const auto snapshot = hex32(state[0]) + ':' + hex32(state[1]) + ':' +
      hex32(state[2]) + ':' + hex32(state[3]) + ':' + hex32(state[4]);
  state[0] = 0U;
  state[1] = 0U;
  state[2] = 0U;
  state[3] = 0U;
  state[4] = 0U;
  caocao::native::reset_dialog_configuration_value_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      trace + " state=" + snapshot;
}

}  // namespace dialog_configuration_value_test_support
