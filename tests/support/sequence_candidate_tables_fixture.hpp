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

namespace sequence_candidate_tables_test_support {

struct Vector {
  std::string name;
  std::uint32_t gate{0};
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
    row >> vector.name;
    std::string gate;
    row >> gate;
    vector.gate = parse_u32(gate);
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
  else if (index <= 5U) value = state.vector->preferred[index - 1U];
  else if (index <= 10U) value = state.vector->excluded[index - 6U];
  state.trace += "read=";
  state.trace += stream == state.stream ? "stream" : "other";
  state.trace += ':' + hex32(selector) + ':' + hex32(value) + ';';
  return value;
}

inline bool __fastcall collect_candidates(void*, void*) noexcept {
  context().trace += "collect;";
  return true;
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
  caocao::native::sequence_candidate_table_dependencies() = {
      &read_command_word,
      &collect_candidates,
  };
  const auto result = caocao::native::load_sequence_candidate_tables(
      stream.data());
  const auto preferred = values_hex(
      caocao::native::sequence_preferred_candidates_4b09f0());
  const auto excluded = values_hex(
      caocao::native::sequence_excluded_candidates_4b0a04());
  caocao::native::sequence_preferred_candidates_4b09f0().fill(0U);
  caocao::native::sequence_excluded_candidates_4b0a04().fill(0U);
  caocao::native::reset_sequence_candidate_table_dependencies();
  return "name=" + vector.name + " ret=" + hex32(result) + " trace=" +
      context().trace + " preferred=" + preferred + " excluded=" + excluded;
}

}  // namespace sequence_candidate_tables_test_support
