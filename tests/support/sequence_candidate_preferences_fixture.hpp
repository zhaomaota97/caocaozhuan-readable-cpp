#pragma once

#include <caocao/native/sequence_candidate_selection.hpp>
#include <caocao/native/sequence_candidate_tables.hpp>

#include <array>
#include <cstdint>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace sequence_candidate_preferences_test_support {

struct Vector {
  std::string name;
  std::uint32_t gate{0};
  std::uint32_t limit{0};
  std::array<std::uint32_t, 5> preferred{};
  std::array<std::uint32_t, 5> excluded{};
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
    std::string gate;
    std::string limit;
    row >> vector.name >> gate >> limit;
    vector.gate = parse_u32(gate);
    vector.limit = parse_u32(limit);
    for (auto& value : vector.preferred) {
      std::string word;
      row >> word;
      value = parse_u32(word);
    }
    for (auto& value : vector.excluded) {
      std::string word;
      row >> word;
      value = parse_u32(word);
    }
    if (!row) throw std::runtime_error("invalid vector row: " + line);
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline std::uint32_t __fastcall read_command_word(
    const void* stream, void*, std::uint32_t selector) noexcept {
  auto& state = context();
  const auto index = state.read_index++;
  std::uint32_t value = 0;
  if (index == 0U) value = state.vector->gate;
  else if (index == 1U) value = state.vector->limit;
  else if (index <= 6U) value = state.vector->preferred[index - 2U];
  else if (index <= 11U) value = state.vector->excluded[index - 7U];
  state.trace += "read=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline void __fastcall close_status_windows(void* windows, void*) noexcept {
  auto& state = context();
  state.trace += "close=receiver:" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          windows))) + ';';
}

inline void __fastcall initialize_status_windows(
    void* windows, void*, std::int32_t wait_after_each) noexcept {
  auto& state = context();
  state.trace += "initialize=receiver:" +
      hex32(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          windows))) + ":wait:" + hex32(
              static_cast<std::uint32_t>(wait_after_each)) + ';';
}

inline std::string values_hex(
    const std::array<std::uint32_t, 5>& values) {
  std::string output;
  for (const auto value : values) {
    if (!output.empty()) output += ',';
    output += hex32(value);
  }
  return output;
}

inline std::string run(const Vector& vector) {
  context() = {};
  context().vector = &vector;
  std::array<std::uint8_t, 8> stream{};
  context().stream = stream.data();
  caocao::native::sequence_preferred_candidates_4b09f0().fill(0U);
  caocao::native::sequence_excluded_candidates_4b0a04().fill(0U);
  caocao::native::sequence_candidate_limit_4b09ec() = 0U;
  caocao::native::sequence_candidate_preference_dependencies() = {
      &read_command_word,
      &close_status_windows,
      &initialize_status_windows,
  };
  const auto result = caocao::native::load_sequence_candidate_preferences(
      stream.data());
  const auto preferred = values_hex(
      caocao::native::sequence_preferred_candidates_4b09f0());
  const auto excluded = values_hex(
      caocao::native::sequence_excluded_candidates_4b0a04());
  const auto limit = caocao::native::sequence_candidate_limit_4b09ec();
  const auto trace = context().trace;
  caocao::native::sequence_preferred_candidates_4b09f0().fill(0U);
  caocao::native::sequence_excluded_candidates_4b0a04().fill(0U);
  caocao::native::sequence_candidate_limit_4b09ec() = 0U;
  caocao::native::reset_sequence_candidate_preference_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      trace + " preferred=" + preferred + " excluded=" + excluded +
      " limit=" + hex32(limit);
}

}  // namespace sequence_candidate_preferences_test_support
