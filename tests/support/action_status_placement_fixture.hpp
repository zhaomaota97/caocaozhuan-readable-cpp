#pragma once

#include <caocao/native/action_status_placement.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_status_placement_test_support {

struct Vector {
  std::string name;
  bool mode{false};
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
    std::string mode;
    row >> vector.name >> mode;
    vector.mode = parse_u32(mode) != 0U;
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

inline bool __cdecl mode_is_three() noexcept {
  context().trace += context().vector->mode ? "mode=three;" : "mode=other;";
  return context().vector->mode;
}

inline void __stdcall apply_combined(
    std::uint32_t first, std::uint32_t second, std::uint32_t kind,
    std::uint32_t flag, std::uint32_t fifth,
    std::uint32_t sixth) noexcept {
  context().trace += "combined=" + hex32(first & 0xFFU) + ':' +
      hex32(second & 0xFFU) + ':' + hex32(kind & 0xFFU) + ':' +
      hex32(flag & 0xFFU) + ':' + hex32(fifth & 0xFFFFU) + ':' +
      hex32(sixth & 0xFFFFU) + ';';
}

inline void __stdcall apply_single(
    std::uint32_t first, std::uint32_t second, std::uint32_t flag,
    std::uint32_t fifth) noexcept {
  context().trace += "single=" + hex32(first & 0xFFU) + ':' +
      hex32(second & 0xFFU) + ':' + hex32(flag & 0xFFU) + ':' +
      hex32(fifth & 0xFFFFU) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::action_status_placement_dependencies() = {
      &read_selector,
      &mode_is_three,
      &apply_combined,
      &apply_single,
  };
  const auto result = caocao::native::dispatch_action_status_placement(
      stream.data());
  const auto trace = context().trace;
  caocao::native::reset_action_status_placement_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + trace;
}

}  // namespace action_status_placement_test_support
