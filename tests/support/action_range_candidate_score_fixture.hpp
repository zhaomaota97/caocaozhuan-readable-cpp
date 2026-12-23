#pragma once

#include <caocao/native/action_range_candidate_score.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_range_candidate_score_test_support {

struct Vector {
  std::string name;
  std::uint8_t candidate{0};
  std::uint32_t packed_coordinate{0};
  std::uint32_t action_index{0};
  std::uint8_t candidate_group{0};
  std::uint8_t object_group{0};
  std::uint32_t combat{0};
  std::uint32_t capacity{0};
  std::uint32_t limit{0};
  std::uint8_t branch{0};
  std::uint8_t bit_8{0};
  std::uint16_t fixed_word{0};
  std::uint8_t range_branch{0};
  std::uint32_t selected_index{0};
  std::uint8_t selected_special{0};
  std::int32_t candidate_bonus{0};
  std::uint8_t seed_head{0};
  std::uint8_t x{0};
  std::uint8_t y{0};
  std::uint8_t width{0};
  std::uint8_t block_value{0};
  std::uint8_t variant{0};
  std::uint8_t object_byte_4{0};
};

struct State {
  std::array<std::uint8_t, 0x640> block{};
  std::array<std::uint8_t, 0x40> object{};
  std::array<std::uint8_t, 0x40> candidate_record{};
  std::array<std::uint8_t, 0x240> action_records{};
  std::array<std::uint8_t, 4> seed{};
  std::array<std::uint8_t, 2> coordinates{};
  std::string events;
};

inline State* current_state = nullptr;
inline Vector* current_vector = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex8(std::uint32_t value) {
  constexpr char digits[] = {48, 49, 50, 51, 52, 53, 54, 55,
                             56, 57, 97, 98, 99, 100, 101, 102};
  std::string result(8, '0');
  for (std::size_t index = 0; index < result.size(); ++index) {
    result[result.size() - 1U - index] = digits[value & 0x0FU];
    value >>= 4U;
  }
  return result;
}

inline void record_event(int code) {
  if (!current_state->events.empty()) current_state->events.push_back('/');
  current_state->events += std::to_string(code);
}

inline std::vector<Vector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error(path);
  std::vector<Vector> result;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 23> fields{};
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
    vector.candidate = static_cast<std::uint8_t>(parse_hex(fields[1]));
    vector.packed_coordinate = parse_hex(fields[2]);
    vector.action_index = parse_hex(fields[3]);
    vector.candidate_group = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.object_group = static_cast<std::uint8_t>(parse_hex(fields[5]));
    vector.combat = parse_hex(fields[6]);
    vector.capacity = parse_hex(fields[7]);
    vector.limit = parse_hex(fields[8]);
    vector.branch = static_cast<std::uint8_t>(parse_hex(fields[9]));
    vector.bit_8 = static_cast<std::uint8_t>(parse_hex(fields[10]));
    vector.fixed_word = static_cast<std::uint16_t>(parse_hex(fields[11]));
    vector.range_branch = static_cast<std::uint8_t>(parse_hex(fields[12]));
    vector.selected_index = parse_hex(fields[13]);
    vector.selected_special =
        static_cast<std::uint8_t>(parse_hex(fields[14]));
    vector.candidate_bonus =
        static_cast<std::int32_t>(parse_hex(fields[15]));
    vector.seed_head = static_cast<std::uint8_t>(parse_hex(fields[16]));
    vector.x = static_cast<std::uint8_t>(parse_hex(fields[17]));
    vector.y = static_cast<std::uint8_t>(parse_hex(fields[18]));
    vector.width = static_cast<std::uint8_t>(parse_hex(fields[19]));
    vector.block_value = static_cast<std::uint8_t>(parse_hex(fields[20]));
    vector.variant = static_cast<std::uint8_t>(parse_hex(fields[21]));
    vector.object_byte_4 =
        static_cast<std::uint8_t>(parse_hex(fields[22]));
    result.push_back(std::move(vector));
  }
  return result;
}

inline const void* __cdecl unit_record(std::uint32_t) noexcept {
  return current_state->candidate_record.data();
}

inline std::uint32_t __fastcall action_index(
    const void*, void*) noexcept {
  record_event(1);
  return current_vector->action_index;
}

inline bool __cdecl group(const void* record) noexcept {
  if (record == current_state->candidate_record.data()) {
    record_event(2);
    return current_vector->candidate_group != 0U;
  }
  record_event(3);
  return current_vector->object_group != 0U;
}

inline std::uint32_t __fastcall combat(
    const void*, void*, const void*, std::int32_t,
    std::int32_t) noexcept {
  record_event(4);
  return current_vector->combat;
}

inline std::uint32_t __fastcall capacity(
    const void*, void*) noexcept {
  record_event(5);
  return current_vector->capacity;
}

inline std::uint32_t __fastcall limit(
    const void*, void*) noexcept {
  record_event(6);
  return current_vector->limit;
}

inline std::uint32_t __fastcall branch(
    const void*, void*) noexcept {
  record_event(7);
  return current_vector->branch;
}

inline std::uint8_t __cdecl bits(
    const void*, std::uint32_t mask) noexcept {
  record_event(8);
  return mask == 8U ? current_vector->bit_8 : 0U;
}

inline std::uint16_t __cdecl fixed_word() noexcept {
  record_event(9);
  return current_vector->fixed_word;
}

inline std::uint32_t __fastcall range_branch(
    const void*, void*) noexcept {
  record_event(10);
  return current_vector->range_branch;
}

inline std::uint8_t __fastcall special(
    const void*, void*) noexcept {
  record_event(11);
  return current_vector->selected_special;
}

inline std::uint8_t* __fastcall seed_candidates(
    const void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t* output, std::uint8_t, std::uint8_t) noexcept {
  record_event(12);
  output[0] = current_vector->seed_head;
  output[1] = 0xFFU;
  return output;
}

inline std::int32_t __cdecl candidate_bonus(
    const std::uint8_t*, std::int32_t, std::uint8_t, std::uint8_t,
    std::uint8_t) noexcept {
  record_event(13);
  return current_vector->candidate_bonus;
}

inline const std::uint8_t* __fastcall coordinates(
    const void*, void*) noexcept {
  record_event(14);
  return current_state->coordinates.data();
}

inline std::uint8_t __fastcall variant(
    const std::uint32_t*, void*) noexcept {
  record_event(15);
  return current_vector->variant;
}

inline std::uint8_t* __cdecl block_buffer() noexcept {
  record_event(16);
  return current_state->block.data();
}

inline void __cdecl fill(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept {
  record_event(17);
  for (std::uint32_t index = 0; index < count; ++index) {
    output[index] = static_cast<std::uint8_t>(value);
  }
}

inline std::uint8_t __fastcall expand(
    const void*, void*, const std::uint8_t*, std::uint32_t,
    std::uint8_t, std::uint8_t) noexcept {
  record_event(18);
  return 1U;
}

inline std::uint8_t map_width() noexcept {
  return current_vector->width;
}

inline void install(State& state) {
  current_state = &state;
  caocao::native::reset_action_range_candidate_score_dependencies();
  auto& hooks = caocao::native::action_range_candidate_score_dependencies();
  hooks.unit_record = &unit_record;
  hooks.unit_action_index = &action_index;
  hooks.group = &group;
  hooks.combat_score = &combat;
  hooks.unit_capacity = &capacity;
  hooks.action_limit = &limit;
  hooks.branch = &branch;
  hooks.test_bits_1e = &bits;
  hooks.fixed_scene_word = &fixed_word;
  hooks.range_branch = &range_branch;
  hooks.special_class = &special;
  hooks.seed_candidates = &seed_candidates;
  hooks.candidate_bonus = &candidate_bonus;
  hooks.unit_coordinates = &coordinates;
  hooks.action_variant = &variant;
  hooks.block_buffer = &block_buffer;
  hooks.fill = &fill;
  hooks.expand = &expand;
  hooks.map_width = &map_width;
  hooks.action_records = state.action_records.data();
  hooks.action_states = state.seed.data();
}

inline std::string run(Vector vector) {
  State state;
  state.block.fill(0xA5U);
  state.object.fill(0x5AU);
  state.candidate_record.fill(0x5AU);
  state.action_records.fill(0x5AU);
  const auto index = static_cast<std::uint32_t>(vector.x) +
      static_cast<std::uint32_t>(vector.y) * vector.width;
  state.block[index] = vector.block_value;
  state.object[0] = static_cast<std::uint8_t>(vector.selected_index);
  state.object[1] = static_cast<std::uint8_t>(vector.selected_index >> 8U);
  state.object[2] = static_cast<std::uint8_t>(vector.selected_index >> 16U);
  state.object[3] = static_cast<std::uint8_t>(vector.selected_index >> 24U);
  state.object[4] = vector.object_byte_4;
  state.coordinates[0] = vector.x;
  state.coordinates[1] = vector.y;
  current_vector = &vector;
  install(state);
  const auto result = caocao::native::action_range_candidate_score(
      state.object.data(), nullptr, vector.candidate,
      vector.packed_coordinate);
  auto output = vector.name + hex8(result) + '|' + state.events;
  caocao::native::reset_action_range_candidate_score_dependencies();
  current_state = nullptr;
  current_vector = nullptr;
  return output;
}

}  // namespace action_range_candidate_score_test_support
