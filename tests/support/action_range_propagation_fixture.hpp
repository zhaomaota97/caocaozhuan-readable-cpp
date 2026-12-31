#pragma once

#include <caocao/native/action_range_propagation.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace action_range_propagation_test_support {

constexpr std::size_t kGridSize = 16U;
constexpr std::size_t kActionCount = 0x44U;
constexpr std::size_t kActionRecordStride = 0x48U;
constexpr std::size_t kActionStateStride = 0x46U;
constexpr std::size_t kUnitStride = 0x24U;
constexpr std::uint8_t kEmpty = 0xFFU;

struct Vector {
  std::string name;
  std::uint32_t width{0};
  std::uint32_t height{0};
  std::uint8_t start_x{0};
  std::uint8_t start_y{0};
  std::uint32_t budget{0};
  std::uint32_t flags{0};
  std::uint8_t reference_x{kEmpty};
  std::uint8_t reference_y{kEmpty};
  std::int32_t adjacency_mode{0};
  std::uint8_t self_group{1};
  std::uint8_t can_leave_zone{0};
  std::array<std::uint8_t, kGridSize> occupants{};
  std::array<std::uint8_t, kGridSize> tile_codes{};
  std::array<std::uint8_t, 8> movement_costs{};
  std::array<std::uint8_t, kGridSize> adjacent_opponent{};
  std::array<std::uint8_t, kGridSize> unit_groups{};
  std::array<std::uint8_t, kGridSize> unit_classes{};
  std::vector<std::uint8_t> enabled_actions;
  std::uint8_t state_available{1};
  std::uint8_t record_limit{1};
  std::uint8_t movement_limit{9};
  std::uint8_t initial_status{0};
};

struct State {
  std::array<std::uint8_t, kGridSize> range{};
  std::array<std::uint8_t, kGridSize> occupants{};
  std::array<std::uint8_t, kGridSize> action_units{};
  std::array<std::uint8_t, kGridSize> tile_codes{};
  std::array<std::uint8_t, kGridSize> adjacent{};
  std::array<std::uint8_t, 8> movement_costs{};
  std::array<std::uint8_t, kActionCount> action_list{};
  std::array<std::uint8_t, kActionCount> enabled_actions{};
  std::array<std::uint8_t, kActionCount * kActionRecordStride> action_records{};
  std::array<std::uint8_t, kActionCount * kActionStateStride> action_states{};
  std::array<std::uint8_t, 0x74U * kUnitStride> unit_records{};
  std::array<std::uint8_t, 64> object{};
  std::array<std::uint8_t, 128> bonus_calls{};
  std::uint32_t bonus_count{0};
  std::uint8_t origin_marker{0xAAU};
  caocao::native::ActionRangeSelectionState selection{};
};

inline State* current_state = nullptr;

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline void parse_bytes(
    const std::string& text, std::uint8_t* output, std::size_t count) {
  if (text.size() != count * 2U) throw std::runtime_error(text);
  for (std::size_t index = 0; index < count; ++index) {
    output[index] = static_cast<std::uint8_t>(
        parse_hex(text.substr(index * 2U, 2U)));
  }
}

inline std::vector<std::uint8_t> parse_action_list(const std::string& text) {
  std::vector<std::uint8_t> result;
  if (text == "-") return result;
  std::size_t begin = 0;
  while (begin < text.size()) {
    const auto end = text.find(',', begin);
    result.push_back(static_cast<std::uint8_t>(parse_hex(
        text.substr(begin, end == std::string::npos ? end : end - begin))));
    if (end == std::string::npos) break;
    begin = end + 1U;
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
    std::array<std::string, 22> fields{};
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
    vector.width = parse_hex(fields[1]);
    vector.height = parse_hex(fields[2]);
    vector.start_x = static_cast<std::uint8_t>(parse_hex(fields[3]));
    vector.start_y = static_cast<std::uint8_t>(parse_hex(fields[4]));
    vector.budget = parse_hex(fields[5]);
    vector.flags = parse_hex(fields[6]);
    vector.reference_x = static_cast<std::uint8_t>(parse_hex(fields[7]));
    vector.reference_y = static_cast<std::uint8_t>(parse_hex(fields[8]));
    vector.adjacency_mode = static_cast<std::int32_t>(parse_hex(fields[9]));
    vector.self_group = static_cast<std::uint8_t>(parse_hex(fields[10]));
    vector.can_leave_zone = static_cast<std::uint8_t>(parse_hex(fields[11]));
    parse_bytes(fields[12], vector.occupants.data(), kGridSize);
    parse_bytes(fields[13], vector.tile_codes.data(), kGridSize);
    parse_bytes(fields[14], vector.movement_costs.data(), 8U);
    parse_bytes(fields[15], vector.adjacent_opponent.data(), kGridSize);
    parse_bytes(fields[16], vector.unit_groups.data(), kGridSize);
    parse_bytes(fields[17], vector.unit_classes.data(), kGridSize);
    vector.enabled_actions = parse_action_list(fields[18]);
    vector.state_available = static_cast<std::uint8_t>(parse_hex(fields[19]));
    vector.record_limit = static_cast<std::uint8_t>(parse_hex(fields[20]));
    vector.movement_limit = static_cast<std::uint8_t>(parse_hex(fields[21]));
    result.push_back(std::move(vector));
  }
  if (result.empty()) throw std::runtime_error(path);
  return result;
}

inline std::string hex_bytes(const std::uint8_t* bytes, std::size_t count) {
  constexpr char digits[] = "0123456789abcdef";
  std::string result;
  result.reserve(count * 2U);
  for (std::size_t index = 0; index < count; ++index) {
    result.push_back(digits[bytes[index] >> 4U]);
    result.push_back(digits[bytes[index] & 0x0FU]);
  }
  return result;
}

inline std::uint32_t index_from(
    const void* pointer, const std::uint8_t* base, std::size_t stride,
    std::size_t count) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(pointer);
  const auto first = reinterpret_cast<std::uintptr_t>(base);
  if (address < first || address >= first + stride * count) return 0xFFFFFFFFU;
  return static_cast<std::uint32_t>((address - first) / stride);
}

inline std::uint8_t* range_buffer() noexcept {
  return current_state->range.data();
}

inline std::uint8_t* range_origin_marker() noexcept {
  return &current_state->origin_marker;
}

inline std::uint8_t* occupant_buffer() noexcept {
  return current_state->occupants.data();
}

inline std::uint8_t* action_map_buffer() noexcept {
  return current_state->action_units.data();
}

inline std::uint8_t map_width() noexcept { return 4U; }
inline std::uint8_t map_height() noexcept { return 4U; }

inline bool group(const void* record) noexcept {
  if (record == current_state->object.data()) {
    return current_state->object[4] < 0x23U;
  }
  const auto index = index_from(
      record, current_state->unit_records.data(), kUnitStride, 0x74U);
  return index < 0x74U &&
      current_state->unit_records[index * kUnitStride + 4U] < 0x23U;
}

inline std::uint32_t __fastcall mask(
    const void*, void*, std::uint32_t value) noexcept {
  return (value & 0x80U) != 0U &&
      (current_state->object[0x0D] & 0x80U) != 0U ? 1U : 0U;
}

inline std::uint32_t equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

inline void fill(
    std::uint8_t* output, std::uint32_t count, std::uint32_t value) noexcept {
  std::memset(output, static_cast<std::uint8_t>(value), count);
}

inline void* unit_record(std::uint32_t index) noexcept {
  return current_state->unit_records.data() + index * kUnitStride;
}

inline void* action_record(std::uint32_t index) noexcept {
  return current_state->action_records.data() + index * kActionRecordStride;
}

inline void* action_state(std::uint32_t index) noexcept {
  return current_state->action_states.data() + index * kActionStateStride;
}

inline std::uint8_t __fastcall record_byte_2b(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2B];
}

inline std::uint8_t __fastcall state_indexed_byte(
    const void* state, void*, std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(state)[0x11U + index];
}

inline std::uint8_t __fastcall record_byte_2c(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2C];
}

inline std::uint8_t __fastcall initial_status(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0E];
}

inline std::uint32_t __fastcall movement_limit(
    const void* object, void*) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + 0x14U, 4U);
  return value;
}

inline std::uint8_t* primary_actions() noexcept {
  return current_state->action_list.data();
}

inline std::uint8_t tile_code(const std::uint8_t* coordinates) noexcept {
  if (coordinates[0] >= 4U || coordinates[1] >= 4U) return kEmpty;
  return current_state->tile_codes[coordinates[0] + coordinates[1] * 4U];
}

inline std::uint8_t __fastcall movement_cost(
    const void*, void*, std::uint32_t action) noexcept {
  return current_state->movement_costs[action & 7U];
}

inline const std::uint8_t* neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  static std::array<std::uint8_t, 2> result{};
  result = {coordinates[0], coordinates[1]};
  switch (direction & 0xFFU) {
    case 0U: if (result[1] != 0U) --result[1]; break;
    case 1U: ++result[0]; break;
    case 2U: ++result[1]; break;
    case 3U: if (result[0] != 0U) --result[0]; break;
    default: result[0] = kEmpty; break;
  }
  if (result[0] >= 4U || result[1] >= 4U) result[0] = kEmpty;
  return result.data();
}

inline std::uint8_t __fastcall configuration_class(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0C];
}

inline std::uint32_t __fastcall adjacent_opponent(
    const void*, void*, const std::uint8_t* coordinates) noexcept {
  if (coordinates[0] >= 4U || coordinates[1] >= 4U) return 0U;
  return current_state->adjacent[coordinates[0] + coordinates[1] * 4U];
}

inline void record_bonus(const std::uint8_t* coordinates) noexcept {
  if (current_state->bonus_count < 64U) {
    const auto offset = current_state->bonus_count * 2U;
    current_state->bonus_calls[offset] = coordinates[0];
    current_state->bonus_calls[offset + 1U] = coordinates[1];
  }
  ++current_state->bonus_count;
}

inline void __fastcall tile_bonus(
    void*, void*, const std::uint8_t* coordinates) noexcept {
  record_bonus(coordinates);
}

inline State make_state(const Vector& vector) {
  State state;
  state.range.fill(0xAAU);
  state.action_list.fill(0x55U);
  std::memset(&state.selection, 0xA5, sizeof(state.selection));
  state.occupants = vector.occupants;
  state.action_units = vector.occupants;
  state.tile_codes = vector.tile_codes;
  state.movement_costs = vector.movement_costs;
  state.adjacent = vector.adjacent_opponent;
  state.object[4] = vector.self_group;
  state.object[0x0D] = vector.can_leave_zone != 0U ? 0x80U : 0U;
  state.object[0x14] = vector.movement_limit;
  for (std::size_t unit = 0; unit < 0x74U; ++unit) {
    state.unit_records[unit * kUnitStride + 4U] =
        unit < kGridSize ? vector.unit_groups[unit] : 1U;
    state.unit_records[unit * kUnitStride + 0x0C] =
        unit < kGridSize ? vector.unit_classes[unit] : 0U;
  }
  for (std::size_t action = 0; action < kActionCount; ++action) {
    auto* const record =
        state.action_records.data() + action * kActionRecordStride;
    record[0x2B] = 2U;
    record[0x2C] = vector.record_limit;
    auto* const action_state =
        state.action_states.data() + action * kActionStateStride;
    action_state[0x0E] = vector.initial_status;
    action_state[0x11U + 2U] = vector.state_available;
  }
  for (const auto action : vector.enabled_actions) {
    if (action < kActionCount) state.enabled_actions[action] = 1U;
    state.action_states[action * kActionStateStride + 0x11U + 2U] = 1U;
  }
  return state;
}

inline void install(State& state) {
  current_state = &state;
  caocao::native::reset_action_range_propagation_dependencies();
  auto& hooks = caocao::native::action_range_propagation_dependencies();
  hooks.range_buffer = &range_buffer;
  hooks.range_origin_marker = &range_origin_marker;
  hooks.occupant_buffer = &occupant_buffer;
  hooks.action_map_buffer = &action_map_buffer;
  hooks.map_width = &map_width;
  hooks.map_height = &map_height;
  hooks.group = &group;
  hooks.mask = &mask;
  hooks.equal = &equal;
  hooks.fill = &fill;
  hooks.unit_record = &unit_record;
  hooks.action_record = &action_record;
  hooks.action_state = &action_state;
  hooks.record_byte_2b = &record_byte_2b;
  hooks.state_indexed_byte = &state_indexed_byte;
  hooks.record_byte_2c = &record_byte_2c;
  hooks.initial_status = &initial_status;
  hooks.movement_limit = &movement_limit;
  hooks.primary_actions = &primary_actions;
  hooks.tile_code = &tile_code;
  hooks.movement_cost = &movement_cost;
  hooks.neighbor = &neighbor;
  hooks.configuration_class = &configuration_class;
  hooks.adjacent_opponent = &adjacent_opponent;
  hooks.tile_bonus = &tile_bonus;
  hooks.state = &state.selection;
}

inline std::string run(const Vector& vector) {
  auto state = make_state(vector);
  install(state);
  const std::uint8_t start[2] = {vector.start_x, vector.start_y};
  const auto result = caocao::native::propagate_action_range(
      state.object.data(), nullptr, start, vector.budget, vector.flags,
      vector.reference_x, vector.reference_y, vector.adjacency_mode);
  const auto bonus_count = state.bonus_count < 64U ? state.bonus_count : 64U;
  const auto snapshot =
      "name=" + vector.name +
      " ret=" + hex_bytes(&result, 1U) +
      " range=" + hex_bytes(state.range.data(), state.range.size()) +
      " marker=" + hex_bytes(&state.origin_marker, 1U) +
      " actions=" + hex_bytes(
          state.action_list.data(), state.action_list.size()) +
      " bonuses=" + std::to_string(bonus_count) + ":" +
      hex_bytes(state.bonus_calls.data(), bonus_count * 2U) +
      " selection=" + hex_bytes(
          reinterpret_cast<const std::uint8_t*>(&state.selection),
          sizeof(state.selection));
  caocao::native::reset_action_range_propagation_dependencies();
  current_state = nullptr;
  return snapshot;
}

}  // namespace action_range_propagation_test_support
