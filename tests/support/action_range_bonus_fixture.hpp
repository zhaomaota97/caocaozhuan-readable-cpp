#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_range_bonus_test_support {

constexpr std::uint8_t kEmpty = 0xFFU;

struct Vector {
  std::string name;
  std::uint8_t x{0};
  std::uint8_t y{0};
  std::uint8_t width{0};
  std::uint8_t cell{0};
  std::uint8_t tile_code{0};
  std::uint8_t start_x{0};
  std::uint8_t start_y{0};
  std::uint32_t mask{0};
  std::uint8_t branch{0};
  std::uint8_t extension_score{0};
  std::uint8_t test_bits{0};
  std::uint8_t aggregate_score{0};
  std::int32_t bonus{0};
  std::uint8_t boundary_x{kEmpty};
  std::uint8_t boundary_y{kEmpty};
  std::uint8_t aggregate_action{0};
  std::uint8_t aggregate_candidate{0};
  std::uint8_t extension_candidate{0};
  std::uint8_t max_score{0};
};

struct State {
  std::array<std::uint8_t, 0x100> block{};
  std::array<std::uint8_t, 0x100> action_map{};
  std::array<std::uint8_t, 0x40> object{};
  std::array<std::uint8_t, 0x2D> selection{};
};

inline State* current_state = nullptr;
inline Vector* current_vector = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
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
    std::array<std::string, 20> fields{};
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
    vector.x = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.y = static_cast<std::uint8_t>(parse_hex(fields[2]));
    vector.width = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.cell = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.tile_code = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.start_x = static_cast<std::uint8_t>(parse_hex(fields[6]));
    vector.start_y = static_cast<std::uint8_t>(parse_hex(fields[7]));
    vector.mask = parse_hex(fields[8]);
    vector.branch = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.extension_score = static_cast<std::uint8_t>(parse_hex(fields[10]));
    vector.test_bits = static_cast<std::uint8_t>(parse_hex(fields[11]));
    vector.aggregate_score = static_cast<std::uint8_t>(parse_hex(fields[12]));
    vector.bonus = static_cast<std::int32_t>(parse_hex(fields[13]));
    vector.boundary_x = static_cast<std::uint8_t>(parse_hex(fields[14]));
    vector.boundary_y = static_cast<std::uint8_t>(parse_hex(fields[15]));
    vector.aggregate_action = static_cast<std::uint8_t>(parse_hex(fields[16]));
    vector.aggregate_candidate =
        static_cast<std::uint8_t>(parse_hex(fields[17]));
    vector.extension_candidate =
        static_cast<std::uint8_t>(parse_hex(fields[18]));
    vector.max_score = static_cast<std::uint8_t>(parse_hex(fields[19]));
    result.push_back(std::move(vector));
  }
  return result;
}

inline std::uint8_t* __cdecl block_buffer() noexcept {
  return current_state->block.data();
}

inline std::uint8_t* __cdecl action_map_buffer() noexcept {
  return current_state->action_map.data();
}

inline std::uint8_t __cdecl map_width() noexcept {
  return current_vector->width;
}

inline std::uint8_t __cdecl tile_code(const std::uint8_t*) noexcept {
  return current_vector->tile_code;
}

inline std::uint32_t __cdecl equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

inline std::uint32_t __fastcall mask(
    const void*, void*, std::uint32_t) noexcept {
  return current_vector->mask;
}

inline std::uint8_t __fastcall branch(const void*, void*) noexcept {
  return current_vector->branch;
}

inline std::uint8_t __fastcall extension(
    void*, void*, const std::uint8_t*) noexcept {
  return current_vector->extension_score;
}

inline std::uint8_t __cdecl test_bits(
    const void*, std::uint32_t value) noexcept {
  return value == 4U ? current_vector->test_bits : 0U;
}

inline std::uint8_t __fastcall aggregate(
    void*, void*, const std::uint8_t*) noexcept {
  return current_vector->aggregate_score;
}

inline std::int32_t __fastcall tile_bonus(
    const void*, void*, const std::uint8_t*) noexcept {
  return current_vector->bonus;
}

inline void install(State& state) {
  current_state = &state;
  caocao::native::reset_action_range_bonus_dependencies();
  auto& hooks = caocao::native::action_range_bonus_dependencies();
  hooks.block_buffer = &block_buffer;
  hooks.action_map_buffer = &action_map_buffer;
  hooks.map_width = &map_width;
  hooks.tile_code = &tile_code;
  hooks.equal = &equal;
  hooks.mask = &mask;
  hooks.branch = &branch;
  hooks.extension_score = &extension;
  hooks.test_bits = &test_bits;
  hooks.aggregate = &aggregate;
  hooks.tile_bonus = &tile_bonus;
  hooks.state = reinterpret_cast<caocao::native::ActionRangeSelectionState*>(
      state.selection.data());
}

inline std::string run(Vector vector) {
  State state;
  state.block.fill(0xA5U);
  state.action_map.fill(kEmpty);
  state.object.fill(0xA5U);
  state.selection.fill(0xA5U);
  state.block[vector.x + vector.y * vector.width] = vector.cell;
  state.object[6] = vector.start_x;
  state.object[7] = vector.start_y;
  state.selection[0x0C] = vector.aggregate_candidate;
  state.selection[0x10] = vector.extension_candidate;
  state.selection[0x18] = vector.boundary_x;
  state.selection[0x19] = vector.boundary_y;
  state.selection[0x20] = vector.aggregate_action;
  state.selection[0x2C] = vector.max_score;
  current_vector = &vector;
  install(state);
  const std::uint8_t coordinates[2] = {vector.x, vector.y};
  caocao::native::apply_action_range_tile_bonus(
      state.object.data(), nullptr, coordinates);
  auto snapshot = vector.name;
  snapshot += hex_bytes(state.block.data(), state.block.size());
  snapshot += hex_bytes(state.selection.data(), state.selection.size());
  caocao::native::reset_action_range_bonus_dependencies();
  current_state = nullptr;
  current_vector = nullptr;
  return snapshot;
}

}  // namespace action_range_bonus_test_support
