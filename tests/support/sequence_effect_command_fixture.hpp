#pragma once

#include <caocao/native/sequence_effect_command.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_effect_command_test_support {

struct Vector {
  std::string name;
  std::string entry;
  std::array<std::uint32_t, 3> selectors{};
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
    row >> vector.name >> vector.entry;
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

inline void __fastcall record_application(
    const char* name, void* receiver, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  context().trace += std::string(name) + '=' +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          receiver))) + ':' + hex32(side & 0xFFFFU) + ':' +
      hex32(action & 0xFFU) + ':' + hex32(value & 0xFFFFU) + ';';
}

inline void __fastcall apply_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  record_application("command", receiver, side, action, value);
}

inline void __fastcall apply_clear_command(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t action, std::uint32_t value) noexcept {
  record_application("clear", receiver, side, action, value);
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::sequence_effect_command_dependencies() = {
      &read_selector,
      &apply_command,
      &apply_clear_command,
  };
  const auto result = vector.entry == "command"
      ? caocao::native::dispatch_sequence_effect_command(stream.data())
      : caocao::native::dispatch_sequence_effect_clear_command(stream.data());
  const auto trace = context().trace;
  caocao::native::reset_sequence_effect_command_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) +
      " trace=" + trace;
}

}  // namespace sequence_effect_command_test_support
