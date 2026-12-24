#pragma once

#include <caocao/native/battle_side_round.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace battle_side_round_test_support {

constexpr std::uintptr_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitStride = 0x24U;
constexpr std::uint32_t kUnitCount = 0x73U;
constexpr std::uint32_t kStateSize = 0x524U;

struct Vector {
  std::string name;
  std::uint32_t state_flag = 0;
  std::uint32_t state_stage = 0;
  std::uint32_t map_flags = 0;
  std::uint32_t game_window = 0x11111111U;
  std::uint32_t interrupt_after_pumps = 0;
  std::uint32_t reset_after_cleanup = 0;
  std::uint32_t phase0_index = 0xFFU;
  std::uint32_t phase0_action_state = 0;
  std::uint32_t phase0_status = 6;
  std::uint32_t phase0_mask4 = 0;
  std::uint32_t phase0_mask2 = 0;
  std::uint32_t phase1_index = 0xFFU;
  std::uint32_t phase1_action_state = 0;
  std::uint32_t phase1_status = 6;
  std::uint32_t phase1_mask4 = 0;
  std::uint32_t phase1_mask2 = 0;
  std::uint32_t complete_sets_candidate = 0;
  std::string expected;
};

struct Context {
  const Vector* vector = nullptr;
  std::array<std::array<std::uint8_t, kUnitStride>, kUnitCount> records{};
  std::uint8_t* state = nullptr;
  std::uint32_t pump_count = 0;
  std::uint32_t cleanup_count = 0;
  std::string events;
};

inline Context& context() {
  static Context value{};
  return value;
}

inline std::uint32_t parse_hex(const std::string& text) {
  return static_cast<std::uint32_t>(std::stoul(text, nullptr, 16));
}

inline std::string hex32(std::uint32_t value) {
  std::ostringstream stream;
  stream << std::hex << std::nouppercase << std::setfill('0')
         << std::setw(8) << value;
  return stream.str();
}

inline void event(const std::string& text) {
  context().events += text;
  context().events.push_back(';');
}

inline std::uint32_t record_index(const void* record) {
  const auto address = reinterpret_cast<std::uintptr_t>(record);
  const auto base = static_cast<std::uintptr_t>(kUnitRecordBase);
  if (address < base || address >= base + kUnitCount * kUnitStride ||
      (address - base) % kUnitStride != 0) {
    return 0xFFU;
  }
  return static_cast<std::uint32_t>((address - base) / kUnitStride);
}

inline std::uint8_t* record_bytes(std::uint32_t index) {
  return context().records[static_cast<std::size_t>(index)].data();
}

inline std::vector<Vector> load_vectors(const char* path) {
  std::ifstream stream(path);
  std::string header;
  std::getline(stream, header);
  std::vector<Vector> vectors;
  std::string line;
  while (std::getline(stream, line)) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.empty()) continue;
    std::istringstream fields(line);
    Vector vector;
    std::string state_flag;
    std::string state_stage;
    std::string map_flags;
    std::string game_window;
    std::string interrupt_after_pumps;
    std::string reset_after_cleanup;
    std::string phase0_index;
    std::string phase0_action_state;
    std::string phase0_status;
    std::string phase0_mask4;
    std::string phase0_mask2;
    std::string phase1_index;
    std::string phase1_action_state;
    std::string phase1_status;
    std::string phase1_mask4;
    std::string phase1_mask2;
    std::string complete_sets_candidate;
    fields >> vector.name >> state_flag >> state_stage >> map_flags >>
        game_window >> interrupt_after_pumps >> reset_after_cleanup >>
        phase0_index >> phase0_action_state >> phase0_status >> phase0_mask4 >>
        phase0_mask2 >> phase1_index >> phase1_action_state >> phase1_status >>
        phase1_mask4 >> phase1_mask2 >> complete_sets_candidate;
    vector.state_flag = parse_hex(state_flag);
    vector.state_stage = parse_hex(state_stage);
    vector.map_flags = parse_hex(map_flags);
    vector.game_window = parse_hex(game_window);
    vector.interrupt_after_pumps = parse_hex(interrupt_after_pumps);
    vector.reset_after_cleanup = parse_hex(reset_after_cleanup);
    vector.phase0_index = parse_hex(phase0_index);
    vector.phase0_action_state = parse_hex(phase0_action_state);
    vector.phase0_status = parse_hex(phase0_status);
    vector.phase0_mask4 = parse_hex(phase0_mask4);
    vector.phase0_mask2 = parse_hex(phase0_mask2);
    vector.phase1_index = parse_hex(phase1_index);
    vector.phase1_action_state = parse_hex(phase1_action_state);
    vector.phase1_status = parse_hex(phase1_status);
    vector.phase1_mask4 = parse_hex(phase1_mask4);
    vector.phase1_mask2 = parse_hex(phase1_mask2);
    vector.complete_sets_candidate = parse_hex(complete_sets_candidate);
    std::getline(fields, vector.expected);
    const auto first = vector.expected.find_first_not_of(" \t");
    if (first != std::string::npos) vector.expected.erase(0, first);
    else vector.expected.clear();
    vectors.push_back(std::move(vector));
  }
  return vectors;
}

inline void configure_record(
    std::uint32_t index, std::uint32_t action_state, std::uint32_t status,
    std::uint32_t mask4, std::uint32_t mask2) {
  if (index >= kUnitCount) return;
  auto* record = record_bytes(index);
  record[0x0CU] = 2U;
  record[0x0BU] = static_cast<std::uint8_t>(action_state);
  record[0x0EU] = static_cast<std::uint8_t>(status);
  if (mask4 != 0U) record[0x0DU] |= 0x04U;
  if (mask2 != 0U) record[0x0DU] |= 0x02U;
}

inline void __cdecl pump_window_message() {
  event("pump:" + hex32(context().pump_count));
  ++context().pump_count;
  if (context().vector->interrupt_after_pumps == context().pump_count) {
    context().state[1] = 1U;
    event("interrupt");
  }
}

inline void __fastcall render_phase_transition(
    void* state, void*, std::uint8_t stage, std::int32_t enemy_phase,
    std::int32_t preserve_units) {
  event("transition:" + hex32(state ? 1U : 0U) + ":" + hex32(stage) + ":" +
        hex32(static_cast<std::uint32_t>(enemy_phase)) + ":" +
        hex32(static_cast<std::uint32_t>(preserve_units)));
}

inline void __fastcall poll_fixed_scene_count(void*, void*) {
  event("poll");
}

inline void __fastcall add_available_actions(void* record, void*) {
  event("add:" + hex32(record_index(record)));
}

inline void __fastcall cycle_unit_action_slots(void* record, void*) {
  event("cycle:" + hex32(record_index(record)));
}

inline void __fastcall apply_side_unit_damage_records(
    void*, void*, std::uint32_t side) {
  event("damage:" + hex32(side));
}

inline void __fastcall apply_action_unit_outcome_delta(void* record, void*) {
  event("outcome:" + hex32(record_index(record)));
}

inline void __fastcall assign_battle_action_order(
    void*, void*, std::uint32_t side) {
  event("assign:" + hex32(side));
}

inline std::uint8_t __fastcall read_configuration(const void* record, void*) {
  const auto index = record_index(record);
  event("config:" + hex32(index));
  return index < kUnitCount ? record_bytes(index)[0x0CU] : 0U;
}

inline std::uint8_t __fastcall read_default_action_state(
    const void* record, void*) {
  const auto index = record_index(record);
  event("action-state:" + hex32(index));
  return index < kUnitCount ? record_bytes(index)[0x0BU] : 0U;
}

inline std::uint8_t __fastcall read_unit_status(const void* record, void*) {
  const auto index = record_index(record);
  event("status:" + hex32(index));
  return index < kUnitCount ? record_bytes(index)[0x0EU] : 0U;
}

inline std::uint32_t __fastcall test_unit_mask(
    const void* record, void*, std::uint32_t mask) {
  const auto index = record_index(record);
  event("mask:" + hex32(index) + ":" + hex32(mask));
  return index < kUnitCount && (record_bytes(index)[0x0DU] & mask) == mask;
}

inline std::uint32_t __cdecl read_map_flags() {
  return context().vector->map_flags;
}

inline void __cdecl update_game_window_cursor(std::uint32_t value) {
  event("cursor:" + hex32(value));
}

inline void __fastcall complete_action_unit_update(void* record, void*) {
  const auto index = record_index(record);
  event("complete:" + hex32(index));
  if (context().vector->complete_sets_candidate != 0U && index < kUnitCount) {
    record_bytes(index)[0x0DU] |= 0x02U;
  }
}

inline std::uint32_t __cdecl read_game_window() {
  return context().vector->game_window;
}

inline std::uint32_t __stdcall send_window_message(
    std::uint32_t window, std::uint32_t message, std::uint32_t first,
    std::uint32_t second) {
  event("send:" + hex32(window) + ":" + hex32(message) + ":" + hex32(first) +
        ":" + hex32(second));
  return 0U;
}

inline void __fastcall execute_selected_unit_action(
    void* object, void*, std::uint32_t index) {
  event("execute:" + hex32(reinterpret_cast<std::uintptr_t>(object)) + ":" +
        hex32(index));
}

inline void __fastcall cleanup_inactive_units(void*, void*) {
  event("cleanup");
  ++context().cleanup_count;
  if (context().vector->reset_after_cleanup == context().cleanup_count) {
    std::uint32_t one = 1U;
    std::memcpy(context().state + 0x504U, &one, sizeof(one));
    event("request-dispatch");
  }
}

inline void __fastcall refresh_action_map(void* record, void*) {
  event("refresh-map:" + hex32(record_index(record)));
}

inline caocao::native::BattleSideRoundDependencies dependencies() {
  return {
      &pump_window_message,
      &render_phase_transition,
      &poll_fixed_scene_count,
      &add_available_actions,
      &cycle_unit_action_slots,
      &apply_side_unit_damage_records,
      &apply_action_unit_outcome_delta,
      &assign_battle_action_order,
      &read_configuration,
      &read_default_action_state,
      &read_unit_status,
      &test_unit_mask,
      &read_map_flags,
      &update_game_window_cursor,
      &complete_action_unit_update,
      &read_game_window,
      &send_window_message,
      &execute_selected_unit_action,
      &cleanup_inactive_units,
      &refresh_action_map,
  };
}

inline std::uint32_t fnv1a(const void* data, std::size_t size) {
  auto hash = 0x811C9DC5U;
  const auto* bytes = static_cast<const std::uint8_t*>(data);
  for (std::size_t index = 0; index < size; ++index) {
    hash ^= bytes[index];
    hash *= 0x01000193U;
  }
  return hash;
}

inline std::string run(const Vector& vector) {
  auto& current = context();
  current = {};
  current.vector = &vector;
  configure_record(vector.phase0_index, vector.phase0_action_state,
                   vector.phase0_status, vector.phase0_mask4,
                   vector.phase0_mask2);
  configure_record(vector.phase1_index, vector.phase1_action_state,
                   vector.phase1_status, vector.phase1_mask4,
                   vector.phase1_mask2);
  std::array<std::uint8_t, kStateSize> state;
  state.fill(0xA5U);
  state[1] = static_cast<std::uint8_t>(vector.state_flag);
  state[2] = static_cast<std::uint8_t>(vector.state_stage);
  current.state = state.data();
  caocao::native::battle_side_round_dependencies() = dependencies();
  caocao::native::execute_battle_side_round(state.data(), nullptr);
  caocao::native::reset_battle_side_round_dependencies();
  const auto unit_bytes = current.records.size() * kUnitStride;
  return "name=" + vector.name + " events=" + hex32(fnv1a(
             current.events.data(), current.events.size())) + " state=" +
         hex32(fnv1a(state.data(), state.size())) + " units=" +
         hex32(fnv1a(current.records.data(), unit_bytes));
}

}  // namespace battle_side_round_test_support
