#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_range_extension_test_support {

constexpr std::uint8_t kEmpty = 0xFFU;

struct Vector {
  std::string name;
  std::uint8_t variant{0};
  std::uint8_t expanded{0};
  std::vector<std::uint8_t> candidates;
  std::vector<std::uint8_t> scores;
  std::uint16_t packed_coordinate{0};
};

struct State {
  std::vector<std::uint8_t> candidates;
  std::array<std::uint8_t, 0x100> scores{};
  std::array<std::uint8_t, 0x40> object{};
  std::array<std::uint8_t, 0x2D> selection{};
};

inline State* current_state = nullptr;
inline Vector* current_vector = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::vector<std::uint8_t> parse_byte_list(const std::string& text) {
  std::vector<std::uint8_t> result;
  if (text.size() == 1U && text[0] == '-') return result;
  std::size_t begin = 0;
  while (begin <= text.size()) {
    const auto end = text.find(',', begin);
    result.push_back(static_cast<std::uint8_t>(parse_hex(
        text.substr(begin, end == std::string::npos ? end : end - begin))));
    if (end == std::string::npos) break;
    begin = end + 1U;
  }
  return result;
}

inline std::string hex_byte(std::uint8_t value) {
  constexpr char digits[] = {'0', '1', '2', '3', '4', '5', '6', '7',
                             '8', '9', 'a', 'b', 'c', 'd', 'e', 'f'};
  std::string result(2, '0');
  result[0] = digits[value >> 4U];
  result[1] = digits[value & 0x0FU];
  return result;
}

inline std::string hex_bytes(const std::uint8_t* data, std::size_t count) {
  std::string result;
  result.reserve(count * 2U);
  for (std::size_t index = 0; index < count; ++index) {
    result += hex_byte(data[index]);
  }
  return result;
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 6> fields{};
    std::size_t begin = 0;
    for (std::size_t index = 0; index < fields.size(); ++index) {
      const auto end = line.find('\t', begin);
      fields[index] = line.substr(
          begin, end == std::string::npos ? end : end - begin);
      if (end == std::string::npos) break;
      begin = end + 1U;
    }
    Vector vector;
    vector.name = fields[0];
    vector.variant = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.expanded = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.candidates = parse_byte_list(fields[3]);
    vector.scores = parse_byte_list(fields[4]);
    vector.packed_coordinate =
        static_cast<std::uint16_t>(parse_hex(fields[5]));
    if (vector.candidates.size() != vector.scores.size()) {
      throw std::runtime_error(vector.name);
    }
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint8_t __fastcall variant(
    const std::uint32_t*, void*) noexcept {
  return current_vector->variant;
}

inline std::uint8_t __fastcall expand(
    const void*, void*, const std::uint8_t*,
    std::uint32_t, std::uint8_t, std::uint8_t) noexcept {
  return current_vector->expanded;
}

inline const std::uint8_t* __cdecl candidates() noexcept {
  return current_state->candidates.data();
}

inline std::uint32_t __fastcall score(
    void*, void*, std::uint8_t candidate,
    std::uint32_t packed_coordinate) noexcept {
  if ((packed_coordinate & 0xFFFFU) != current_vector->packed_coordinate) {
    return 0U;
  }
  return current_state->scores[candidate];
}

inline State make_state(const Vector& vector) {
  State state;
  state.selection.fill(0xA5U);
  state.object.fill(0xA5U);
  state.candidates = vector.candidates;
  state.candidates.push_back(kEmpty);
  for (std::size_t index = 0; index < vector.candidates.size(); ++index) {
    state.scores[vector.candidates[index]] = vector.scores[index];
  }
  return state;
}

inline void install(State& state, Vector& vector) {
  current_state = &state;
  current_vector = &vector;
  caocao::native::reset_action_range_extension_dependencies();
  auto& hooks = caocao::native::action_range_extension_dependencies();
  hooks.variant = &variant;
  hooks.expand = &expand;
  hooks.candidates = &candidates;
  hooks.score = &score;
  hooks.state = reinterpret_cast<caocao::native::ActionRangeSelectionState*>(
      state.selection.data());
}

inline std::string run(Vector vector) {
  auto state = make_state(vector);
  install(state, vector);
  const std::uint8_t coordinates[2] = {
      static_cast<std::uint8_t>(vector.packed_coordinate & 0xFFU),
      static_cast<std::uint8_t>(vector.packed_coordinate >> 8U)};
  const auto result = caocao::native::action_range_extension_score(
      state.object.data(), nullptr, coordinates);
  std::string snapshot = vector.name;
  snapshot += hex_byte(result);
  snapshot += hex_bytes(state.selection.data(), state.selection.size());
  caocao::native::reset_action_range_extension_dependencies();
  current_state = nullptr;
  current_vector = nullptr;
  return snapshot;
}

}  // namespace action_range_extension_test_support
