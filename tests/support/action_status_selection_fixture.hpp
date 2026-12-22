#pragma once

#include <caocao/native/action_status_selection.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_status_selection_test_support {

struct Vector {
  std::string name;
  std::uint32_t transition{0};
  std::uint32_t state0{0};
  std::array<std::uint32_t, 5> selectors{};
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
    std::string transition;
    std::string state0;
    row >> vector.name >> transition >> state0;
    vector.transition = parse_u32(transition);
    vector.state0 = parse_u32(state0);
    for (auto& value : vector.selectors) {
      std::string selector;
      row >> selector;
      value = parse_u32(selector);
    }
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.read_index++;
  const auto value = index < state.vector->selectors.size()
      ? state.vector->selectors[index] : 0U;
  state.trace += "select=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline void __cdecl set_startup_mode(
    std::uint32_t first, std::uint32_t second) noexcept {
  context().trace += "mode=" + hex32(first & 0xFFU) + ':' +
      hex32(second & 0xFFU) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::action_status_selection_dependencies() = {
      &read_selector,
      &set_startup_mode,
  };
  caocao::native::attract_transition_state_4abf9c() = vector.transition;
  caocao::native::fixed_condition_state_4b3d08()[0U] =
      static_cast<std::uint8_t>(vector.state0);

  const auto result = caocao::native::update_action_status_selection(
      stream.data());
  const auto transition =
      caocao::native::attract_transition_state_4abf9c();
  const auto state0 = caocao::native::fixed_condition_state_4b3d08()[0U];
  const auto trace = context().trace;
  caocao::native::reset_action_status_selection_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " transition=" + hex32(transition) + " state0=" + hex32(state0) +
      " trace=" + trace;
}

}  // namespace action_status_selection_test_support
