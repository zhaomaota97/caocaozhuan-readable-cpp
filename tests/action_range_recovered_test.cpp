#include <caocao/native/action_range_candidate_score.hpp>
#include <caocao/native/action_range_propagation.hpp>
#include <caocao/native/action_range_scoring.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

namespace {

using namespace caocao::native;

constexpr std::uint8_t kEmpty = 0xFFU;
constexpr std::size_t kWidth = 3U;
constexpr std::size_t kHeight = 3U;

struct PropagationState {
  std::array<std::uint8_t, kWidth * kHeight> range{};
  std::array<std::uint8_t, kWidth * kHeight> occupants{};
  std::array<std::uint8_t, kWidth * kHeight> action_units{};
  std::array<std::uint8_t, kWidth * kHeight> tile_codes{};
  std::array<std::uint8_t, kWidth * kHeight> adjacent{};
  std::array<std::uint8_t, 0x100> movement_costs{};
  std::array<std::uint8_t, 0x44> action_list{};
  std::array<std::uint8_t, 0x44 * 0x48> action_records{};
  std::array<std::uint8_t, 0x44 * 0x46> action_states{};
  std::array<std::uint8_t, 0x74 * 0x24> unit_records{};
  std::array<std::uint8_t, 64> object{};
  std::array<std::uint8_t, 2> bonus_calls{};
  std::uint8_t bonus_count = 0;
  std::uint8_t origin_marker = 0xAAU;
  ActionRangeSelectionState selection{};
};

PropagationState* propagation = nullptr;

std::uint8_t* range_buffer() noexcept {
  return propagation->range.data();
}

std::uint8_t* range_origin_marker() noexcept {
  return &propagation->origin_marker;
}

std::uint8_t* occupant_buffer() noexcept {
  return propagation->occupants.data();
}

std::uint8_t* action_map_buffer() noexcept {
  return propagation->action_units.data();
}

std::uint8_t map_width() noexcept { return kWidth; }
std::uint8_t map_height() noexcept { return kHeight; }

bool group(const void* record) noexcept {
  return static_cast<const std::uint8_t*>(record)[4] < 0x23U;
}

std::uint32_t __fastcall mask(
    const void* object, void*, std::uint32_t value) noexcept {
  const auto byte = static_cast<std::uint8_t>(value);
  return (static_cast<const std::uint8_t*>(object)[0x0d] & byte) == byte
      ? 1U : 0U;
}

std::uint32_t equal(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return left[0] == right[0] && left[1] == right[1] ? 1U : 0U;
}

void fill(std::uint8_t* output, std::uint32_t count,
          std::uint32_t value) noexcept {
  std::memset(output, static_cast<std::uint8_t>(value), count);
}

void* unit_record(std::uint32_t index) noexcept {
  return propagation->unit_records.data() + index * 0x24U;
}

void* action_record(std::uint32_t index) noexcept {
  return propagation->action_records.data() + index * 0x48U;
}

void* action_state(std::uint32_t index) noexcept {
  return propagation->action_states.data() + index * 0x46U;
}

std::uint8_t __fastcall byte_2b(const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2b];
}

std::uint8_t __fastcall state_indexed(
    const void* record, void*, std::uint32_t index) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x11U + index];
}

std::uint8_t __fastcall byte_2c(const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x2c];
}

std::uint8_t __fastcall initial_status(const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0e];
}

std::uint32_t __fastcall movement_limit(const void* object, void*) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + 0x14, 4);
  return value;
}

std::uint8_t* primary_actions() noexcept {
  return propagation->action_list.data();
}

std::uint8_t tile_code(const std::uint8_t* coordinates) noexcept {
  if (coordinates[0] >= kWidth || coordinates[1] >= kHeight) return kEmpty;
  return propagation->tile_codes[coordinates[0] + coordinates[1] * kWidth];
}

std::uint8_t __fastcall movement_cost(
    const void*, void*, std::uint32_t action) noexcept {
  return propagation->movement_costs[action & 0xFFU];
}

const std::uint8_t* neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  static std::array<std::uint8_t, 2> result{};
  result = {coordinates[0], coordinates[1]};
  switch (direction & 0xFFU) {
    case 0: if (result[1] != 0U) --result[1]; break;
    case 1: ++result[0]; break;
    case 2: ++result[1]; break;
    case 3: if (result[0] != 0U) --result[0]; break;
    default: result[0] = kEmpty; break;
  }
  if (result[0] >= kWidth || result[1] >= kHeight) {
    result[0] = kEmpty;
  }
  return result.data();
}

std::uint8_t __fastcall configuration_class(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x0c];
}

std::uint32_t __fastcall adjacent_opponent(
    const void*, void*, const std::uint8_t* coordinates) noexcept {
  if (coordinates[0] >= kWidth || coordinates[1] >= kHeight) return 0U;
  return propagation->adjacent[coordinates[0] + coordinates[1] * kWidth];
}

void __fastcall tile_bonus(
    void*, void*, const std::uint8_t* coordinates) noexcept {
  if (propagation->bonus_count < propagation->bonus_calls.size() / 2U) {
    const auto offset = propagation->bonus_count * 2U;
    propagation->bonus_calls[offset] = coordinates[0];
    propagation->bonus_calls[offset + 1U] = coordinates[1];
  }
  ++propagation->bonus_count;
}

void install(PropagationState& state) {
  propagation = &state;
  reset_action_range_propagation_dependencies();
  auto& hooks = action_range_propagation_dependencies();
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
  hooks.record_byte_2b = &byte_2b;
  hooks.state_indexed_byte = &state_indexed;
  hooks.record_byte_2c = &byte_2c;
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

PropagationState make_propagation() {
  PropagationState state;
  state.range.fill(0xAAU);
  state.occupants.fill(kEmpty);
  state.action_units.fill(kEmpty);
  state.movement_costs.fill(1U);
  state.action_list.fill(kEmpty);
  state.object[4] = 1U;
  state.object[0x0d] = 0x80U;
  state.object[0x14] = 9U;
  state.selection.max_score = 0U;
  for (std::size_t unit = 0; unit < 0x74U; ++unit) {
    state.unit_records[unit * 0x24U + 4U] = 1U;
  }
  return state;
}

std::uint8_t run_propagation(
    PropagationState& state, std::uint8_t start_x,
    std::uint8_t start_y, std::uint32_t budget,
    std::uint32_t flags, std::uint8_t reference_x = kEmpty,
    std::uint8_t reference_y = kEmpty,
    std::int32_t adjacency_mode = 0) {
  install(state);
  const std::uint8_t start[2] = {start_x, start_y};
  return propagate_action_range(
      state.object.data(), nullptr, start, budget, flags,
      reference_x, reference_y, adjacency_mode);
}

struct ScoreState {
  std::array<std::uint8_t, 0x640> block{};
  std::array<std::uint8_t, 0x640> action_map{};
  ActionRangeSelectionState selection{};
  std::array<std::uint8_t, 0x100> candidates{};
  std::array<std::uint8_t, 0x48> record{};
  std::array<std::uint8_t, 0x74 * 0x24> candidate_unit{};
  std::array<std::uint8_t, 0x24> object_unit{};
  std::array<std::uint8_t, 2> object{};
};

ScoreState* score_state = nullptr;

std::uint32_t __fastcall candidate_unit_field(
    const void* record, void*) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, record, 4);
  return value;
}

const void* candidate_unit_record(std::uint32_t index) noexcept {
  return score_state->candidate_unit.data() + index * 0x24U;
}

std::uint32_t __fastcall candidate_capacity(
    const void*, void*) noexcept { return 10U; }

std::uint32_t __fastcall candidate_limit(
    const void*, void*) noexcept { return 100U; }

std::uint32_t __fastcall candidate_branch_field(
    const void*, void*) noexcept { return 0U; }

std::uint32_t __fastcall candidate_combat(
    const void*, void*, const void*, std::int32_t,
    std::int32_t) noexcept {
  return 5U;
}

std::uint8_t __cdecl candidate_bits(
    const void* record, std::uint32_t value) noexcept {
  return static_cast<const std::uint8_t*>(record)[0x1e] &
      static_cast<std::uint8_t>(value);
}

std::uint16_t fixed_word() noexcept { return 1U; }

std::uint32_t __fastcall zero_range(const void*, void*) noexcept { return 0U; }

std::uint8_t __fastcall zero_special(const void*, void*) noexcept {
  return 0U;
}

std::uint8_t* __fastcall no_seed(
    const void*, void*, std::uint8_t, std::uint8_t, std::uint8_t,
    std::uint8_t* output, std::uint8_t, std::uint8_t) noexcept {
  output[0] = kEmpty;
  return output;
}

std::int32_t __cdecl no_bonus(
    const std::uint8_t*, std::int32_t value, std::uint8_t,
    std::uint8_t, std::uint8_t) noexcept {
  return value;
}

const std::uint8_t* __fastcall candidate_coordinates(
    const void* record, void*) noexcept {
  return static_cast<const std::uint8_t*>(record) + 6U;
}

std::uint8_t __fastcall candidate_variant(const std::uint32_t*, void*) noexcept {
  return 0U;
}

std::uint8_t* score_block() noexcept { return score_state->block.data(); }

std::uint8_t* score_action_map() noexcept {
  return score_state->action_map.data();
}

std::uint8_t candidate_width() noexcept { return 3U; }

std::uint8_t __fastcall expand_block(
    const void*, void*, const std::uint8_t* coordinates,
    std::uint32_t, std::uint8_t, std::uint8_t) noexcept {
  score_state->block[coordinates[0] + coordinates[1] * 3U] = 1U;
  return 0U;
}

void install_candidate_score(ScoreState& state) {
  score_state = &state;
  reset_action_range_candidate_score_dependencies();
  auto& hooks = action_range_candidate_score_dependencies();
  hooks.unit_record = &candidate_unit_record;
  hooks.unit_action_index = &candidate_unit_field;
  hooks.group = &group;
  hooks.combat_score = &candidate_combat;
  hooks.unit_capacity = &candidate_capacity;
  hooks.action_limit = &candidate_limit;
  hooks.branch = &candidate_branch_field;
  hooks.test_bits_1e = &candidate_bits;
  hooks.fixed_scene_word = &fixed_word;
  hooks.range_branch = &zero_range;
  hooks.special_class = &zero_special;
  hooks.seed_candidates = &no_seed;
  hooks.candidate_bonus = &no_bonus;
  hooks.unit_coordinates = &candidate_coordinates;
  hooks.action_variant = &candidate_variant;
  hooks.block_buffer = &score_block;
  hooks.fill = &fill;
  hooks.expand = &expand_block;
  hooks.map_width = &candidate_width;
  hooks.action_records = state.record.data();
  hooks.action_states = state.candidates.data();
}

std::uint8_t __fastcall extension_variant(
    const std::uint32_t*, void*) noexcept { return 1U; }

std::uint8_t __fastcall extension_expand(
    const void*, void*, const std::uint8_t*, std::uint32_t,
    std::uint8_t, std::uint8_t) noexcept { return 1U; }

const std::uint8_t* extension_candidates() noexcept {
  return score_state->candidates.data();
}

std::uint32_t __fastcall extension_score(
    void*, void*, std::uint8_t candidate,
    std::uint32_t) noexcept {
  return candidate == 5U ? 0x20U : candidate == 6U ? 0x40U : 0U;
}

std::uint8_t __cdecl bonus_tile_code(
    const std::uint8_t*) noexcept { return kEmpty; }

std::uint32_t __fastcall bonus_mask(
    const void*, void*, std::uint32_t) noexcept { return 0U; }

std::uint8_t __fastcall bonus_branch(const void*, void*) noexcept { return 1U; }

std::uint8_t __fastcall bonus_extension(
    void*, void*, const std::uint8_t*) noexcept { return 10U; }

std::uint8_t __cdecl bonus_bits(const void*, std::uint32_t) noexcept {
  return 0U;
}

std::uint8_t __fastcall bonus_aggregate(
    void*, void*, const std::uint8_t*) noexcept { return 20U; }

std::uint8_t __fastcall bonus_aggregate_low(
    void*, void*, const std::uint8_t*) noexcept { return 5U; }

std::int32_t __fastcall bonus_amount(
    const void*, void*, const std::uint8_t*) noexcept { return 3; }

int fail(const char* message, int code) {
  std::cerr << message << '\n';
  return code;
}

}  // namespace

int main() {
  reset_action_range_bonus_dependencies();
  if (action_range_bonus_dependencies().tile_code !=
      &action_occupant_at_tile) {
    return fail(__func__, 0);
  }

  auto propagation_state = make_propagation();
  if (run_propagation(propagation_state, 0U, 0U, 4U, 0U, 0U, 0U) != kEmpty ||
      propagation_state.range[0] != 0xAAU ||
      propagation_state.origin_marker != 0xAAU) {
    return fail("same-origin shortcut failed", 1);
  }

  propagation_state = make_propagation();
  propagation_state.occupants[5] = 5U;
  propagation_state.action_units[5] = 5U;
  propagation_state.unit_records[5U * 0x24U + 4U] = 2U;
  propagation_state.unit_records[5U * 0x24U + 0x0cU] = 2U;
  const auto occupant_result =
      run_propagation(propagation_state, 2U, 2U, 4U, 8U);
  if (occupant_result != 5U ||
      propagation_state.origin_marker != kEmpty ||
      propagation_state.range[8] != 0U ||
      propagation_state.range[5] != 1U) {
    std::cerr << "occupant=" << static_cast<unsigned>(occupant_result)
              << " marker=" << static_cast<unsigned>(propagation_state.origin_marker)
              << " start=" << static_cast<unsigned>(propagation_state.range[8])
              << " north=" << static_cast<unsigned>(propagation_state.range[5])
              << " class=" << static_cast<unsigned>(propagation_state.unit_records[5U * 0x24U + 0x0cU])
              << '\n';
    return fail("configured occupant return failed", 2);
  }

  propagation_state = make_propagation();
  propagation_state.occupants[5] = kEmpty;
  propagation_state.action_units[5] = 5U;
  propagation_state.unit_records[5U * 0x24U + 4U] = 2U;
  propagation_state.unit_records[5U * 0x24U + 0x0cU] = 2U;
  if (run_propagation(
          propagation_state, 2U, 2U, 4U, 8U) != 5U) {
    return fail("action-layer occupant return failed", 2);
  }

  propagation_state = make_propagation();
  const auto destination_result =
      run_propagation(propagation_state, 2U, 2U, 4U, 2U, 2U, 1U);
  if (destination_result != 1U ||
      propagation_state.range[5] != 1U ||
      propagation_state.range[8] != 0U) {
    std::cerr << "reference-result=" << static_cast<unsigned>(destination_result)
              << " north=" << static_cast<unsigned>(propagation_state.range[5])
              << " start=" << static_cast<unsigned>(propagation_state.range[8])
              << '\n';
    return fail("destination detection failed", 3);
  }

  propagation_state = make_propagation();
  if (run_propagation(propagation_state, 2U, 2U, 1U, 0U) != kEmpty ||
      propagation_state.range[7] != 1U ||
      propagation_state.range[5] != 1U ||
      propagation_state.range[4] != kEmpty ||
      propagation_state.range[8] != 0U) {
    std::cerr << "west=" << static_cast<unsigned>(propagation_state.range[7])
              << " north=" << static_cast<unsigned>(propagation_state.range[5])
              << " center=" << static_cast<unsigned>(propagation_state.range[4])
              << " start=" << static_cast<unsigned>(propagation_state.range[8])
              << '\n';
    return fail("budget-limited frontier failed", 4);
  }

  propagation_state = make_propagation();
  propagation_state.action_records[0x2b] = 2U;
  propagation_state.action_states[0x11U + 2U] = 1U;
  propagation_state.action_records[0x2c] = 1U;
  (void)run_propagation(propagation_state, 2U, 2U, 1U, 4U);
  if (propagation_state.action_list[0] != 0U ||
      propagation_state.action_list[1] != kEmpty ||
      propagation_state.selection.selected_coordinate[0] != kEmpty ||
      propagation_state.selection.chosen_action != kEmpty) {
    return fail("candidate action preparation failed", 5);
  }

  ScoreState score;
  score.record[0x2b] = 0U;
  score.record[0x2c] = 0U;
  score.candidate_unit[0] = 0U;
  score.candidate_unit[0x24U + 4U] = 0x24U;
  score.candidate_unit[0x24U + 6U] = 1U;
  score.candidate_unit[0x24U + 7U] = 1U;
  score.object_unit[4] = 1U;
  install_candidate_score(score);
  const auto candidate_result = action_range_candidate_score(
      score.object_unit.data(), nullptr, 1U, 0x0101U);
  if (candidate_result != 0x13U) {
    return fail("candidate score branches failed", 6);
  }

  score.selection = {};
  score.candidates[0] = 5U;
  score.candidates[1] = 6U;
  score.candidates[2] = kEmpty;
  reset_action_range_extension_dependencies();
  auto& extension = action_range_extension_dependencies();
  extension.variant = &extension_variant;
  extension.expand = &extension_expand;
  extension.candidates = &extension_candidates;
  extension.score = &extension_score;
  extension.state = &score.selection;
  const std::uint8_t coordinates[2] = {1U, 1U};
  if (action_range_extension_score(
          score.object.data(), nullptr, coordinates) != 0x40U ||
      score.selection.extension_candidate != 6U) {
    return fail("extension candidate selection failed", 7);
  }

  score.block.fill(0U);
  score.selection = {};
  score.selection.aggregate_action = 7U;
  score.selection.aggregate_candidate = 4U;
  score.selection.boundary_coordinate = {kEmpty, kEmpty};
  reset_action_range_bonus_dependencies();
  auto& bonus = action_range_bonus_dependencies();
  bonus.block_buffer = &score_block;
  bonus.action_map_buffer = &score_action_map;
  bonus.map_width = &candidate_width;
  bonus.tile_code = &bonus_tile_code;
  bonus.equal = &equal;
  bonus.mask = &bonus_mask;
  bonus.branch = &bonus_branch;
  bonus.extension_score = &bonus_extension;
  bonus.test_bits = &bonus_bits;
  bonus.aggregate = &bonus_aggregate;
  bonus.tile_bonus = &bonus_amount;
  bonus.state = &score.selection;
  std::array<std::uint8_t, 16> object{};
  object[6] = 9U;
  object[7] = 9U;
  apply_action_range_tile_bonus(object.data(), nullptr, coordinates);
  if (score.block[4] != 23U || score.selection.max_score != 23U ||
      score.selection.chosen_action != 7U ||
      score.selection.matched_candidate != 4U ||
      score.selection.selected_coordinate[0] != 1U ||
      score.selection.selected_coordinate[1] != 1U) {
    return fail("tile bonus and best action update failed", 8);
  }

  score.block.fill(0U);
  score.action_map.fill(kEmpty);
  score.action_map[4] = 5U;
  score.selection = {};
  bonus.aggregate = &bonus_aggregate_low;
  apply_action_range_tile_bonus(object.data(), nullptr, coordinates);
  if (score.block[4] != 13U) {
    return fail("action-layer cell gating failed", 9);
  }

  return 0;
}
