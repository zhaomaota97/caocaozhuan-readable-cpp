#pragma once

#include <caocao/native/action_candidate_update.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/startup_notice_control.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_candidate_update_test_support {

struct Vector {
  std::string name;
  std::uint32_t index{0};
  std::uint32_t identity{0};
  std::uint32_t flags{0};
  std::array<std::uint32_t, 5> selectors{};
};

struct Context {
  const Vector* vector{nullptr};
  void* stream{nullptr};
  std::size_t selector_index{0};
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
    std::string index;
    std::string identity;
    std::string flags;
    row >> vector.name >> index >> identity >> flags;
    vector.index = parse_u32(index);
    vector.identity = parse_u32(identity);
    vector.flags = parse_u32(flags);
    for (auto& value : vector.selectors) {
      std::string word;
      row >> word;
      value = parse_u32(word);
    }
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_selector(
    void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.selector_index++;
  const auto value = index < state.vector->selectors.size()
      ? state.vector->selectors[index] : 0U;
  state.trace += "select=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline std::uint8_t* resolve_record(
    std::uint8_t* state, std::uint32_t index) noexcept {
  context().trace += "record=" + hex32(index) + ';';
  return state + 0x2044U + index * 0x40U;
}

inline std::uint32_t __cdecl kind_flag(std::uint8_t kind) noexcept {
  context().trace += "kind=" + hex32(kind) + ';';
  return caocao::native::kind_flag_449b27(kind);
}

inline std::uint32_t load_u32(const std::uint8_t* bytes) {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes, sizeof(value));
  return value;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();

  auto& state = caocao::native::fixed_scene_state_492f90();
  state.fill(0x5AU);
  auto* const record = state.data() + 0x2044U + vector.index * 0x40U;
  std::memcpy(record, &vector.identity, sizeof(vector.identity));
  record[4] = 0x11U;
  record[5] = 0x22U;
  record[6] = 0x33U;
  record[7] = 0x44U;
  std::memcpy(record + 8U, &vector.flags, sizeof(vector.flags));

  caocao::native::action_candidate_update_dependencies() = {
      &read_selector,
      &resolve_record,
      &kind_flag,
  };
  const auto result =
      caocao::native::update_action_candidate_record(stream.data());
  const auto trace = context().trace;
  const auto snapshot = hex32(load_u32(record)) + ':' +
      hex32(load_u32(record + 4U)) + ':' + hex32(load_u32(record + 8U));
  state.fill(0U);
  caocao::native::reset_action_candidate_update_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      trace + " record=" + snapshot;
}

}  // namespace action_candidate_update_test_support
