#pragma once

#include <caocao/native/action_unit_identity_update.hpp>
#include <caocao/native/game_globals.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_unit_identity_update_test_support {

struct Vector {
  std::string name;
  bool mode{false};
  std::uint32_t action{0};
  std::uint32_t value{0};
  std::uint32_t unit{0};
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
    std::string action;
    std::string value;
    std::string unit;
    row >> vector.name >> mode >> action >> value >> unit;
    vector.mode = parse_u32(mode) != 0U;
    vector.action = parse_u32(action);
    vector.value = parse_u32(value);
    vector.unit = parse_u32(unit);
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.read_index++;
  const auto value = index == 0U ? state.vector->action : state.vector->value;
  state.trace += "select=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline bool __cdecl mode_is_three() noexcept {
  context().trace += context().vector->mode ? "mode=three;" : "mode=other;";
  return context().vector->mode;
}

inline std::uint8_t find_unit_by_action(std::uint32_t action) noexcept {
  context().trace += "lookup=" + hex32(action) + ';';
  return static_cast<std::uint8_t>(context().vector->unit);
}

inline void store_unit_field(
    std::uint8_t* unit, std::uint32_t value) noexcept {
  const auto* const base =
      caocao::native::differential_unit_record_4b2c50(0U);
  const auto index = static_cast<std::uint32_t>(unit - base) / 0x24U;
  context().trace += "store=" +
      hex32(0x004B2C50U + index * 0x24U) + ':' + hex32(value) + ';';
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::action_unit_identity_update_dependencies() = {
      &read_selector,
      &mode_is_three,
      &find_unit_by_action,
      &store_unit_field,
  };
  const auto result =
      caocao::native::update_unit_identity_from_action(stream.data());
  const auto trace = context().trace;
  caocao::native::reset_action_unit_identity_update_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" + trace;
}

}  // namespace action_unit_identity_update_test_support
