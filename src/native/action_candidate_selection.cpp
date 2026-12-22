#include <caocao/native/action_candidate_selection.hpp>

#include <caocao/native/action_candidate_bonus.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_eligibility.hpp>
#include <caocao/native/action_priority.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_scores.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/action_selection.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <algorithm>
#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kUnitRecordBase = 0x004B2C50U;
constexpr std::uint32_t kUnitRecordStride = 0x24U;
constexpr std::uint32_t kActionRecordBase = 0x004A1B68U;
constexpr std::uint32_t kActionRecordStride = 0x48U;
constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uint8_t kEmptyTile = 0xFFU;
constexpr std::size_t kCandidateCapacity = 0x74U;

const void* address_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(address));
}

const void* unit_record(std::uint8_t index) noexcept {
  return address_pointer(
      kUnitRecordBase + static_cast<std::uint32_t>(index) *
                            kUnitRecordStride);
}

const void* action_record(std::uint32_t index) noexcept {
  return address_pointer(kActionRecordBase + index * kActionRecordStride);
}

const void* action_state(std::uint8_t action) noexcept {
  return address_pointer(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride);
}

std::uint32_t __fastcall default_unit_action_index(
    const void* record, void*) noexcept {
  return field_u32_add_available_actions(record);
}

std::uintptr_t __fastcall default_unit_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint8_t __cdecl default_tile_at_coordinates(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile(coordinates);
}

std::uint8_t __fastcall default_action_field_0c(
    const void* object, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(object));
}

std::uint8_t __fastcall default_action_field_0d(
    const void* object, void*) noexcept {
  return field_u8_default_branch(object);
}

std::uint8_t __cdecl default_initial_branch(
    std::uint8_t action) noexcept {
  return action_initial_branch(action);
}

std::uint32_t __fastcall default_unit_capacity(
    const void* record, void*) noexcept {
  return field_u32_default_attack_value(record);
}

std::uint32_t __fastcall default_action_limit_500(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint8_t* __fastcall default_seed_candidates(
    const void* object, void*, std::uint8_t unit, std::uint8_t branch,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t first_limit,
    std::uint8_t second_limit) noexcept {
  return action_seed_candidates(
      object, nullptr, unit, branch, flag, output,
      first_limit, second_limit);
}

std::uint32_t __cdecl default_can_execute(
    std::uint8_t unit, std::uint8_t target,
    std::uint8_t action) noexcept {
  return can_execute_action(unit, target, action);
}

std::uint32_t __fastcall default_action_priority(
    const void* source_record, void*, const void* target_record,
    const void* target_action_record, std::uint8_t action,
    std::int32_t deterministic) noexcept {
  return action_priority(
      source_record, nullptr, target_record, target_action_record,
      action, deterministic);
}

std::uint32_t __fastcall default_unit_value_14(
    const void* record, void*) noexcept {
  return field_u32_default_movement_value(record);
}

std::uint32_t __fastcall default_action_limit_250(
    const void* record, void*) noexcept {
  return action_score_limit_250(record, nullptr);
}

std::uint32_t __cdecl default_action_search(
    std::uint32_t first, std::uint32_t second,
    std::int32_t direct) noexcept {
  return find_action_target_relation(first, second, direct);
}

std::int32_t __cdecl default_candidate_bonus(
    const std::uint8_t* candidates, std::int32_t base_score,
    std::uint8_t mode, std::uint8_t source_unit_index,
    std::uint8_t action) noexcept {
  return action_candidate_bonus(
      candidates, base_score, mode, source_unit_index, action);
}

std::uint32_t __fastcall default_action_class(
    const void* record, void*) noexcept {
  return action_class_default_action_class(record, nullptr);
}

std::uint8_t __fastcall default_is_affordable(
    const std::uint32_t* record, void*) noexcept {
  return action_is_affordable(record, nullptr);
}

std::uint32_t __fastcall default_class_from_state(
    const void* record, void*) noexcept {
  return class_from_state(record);
}

std::uint32_t __fastcall default_action_score(
    const void* source_record, void*, std::int32_t swapped,
    const void* target_record, std::uint8_t action) noexcept {
  return action_score_default_action_score(
      source_record, nullptr, swapped, target_record, action);
}

std::uint32_t __fastcall default_range_branch(
    const void* record, void*) noexcept {
  return range_branch(record, nullptr);
}

std::uint32_t __fastcall default_has_marker(
    const void* record, void*, std::uint8_t marker) noexcept {
  return record_has_marker(
      const_cast<void*>(record), nullptr, marker);
}

std::uint8_t __fastcall default_action_field_0e(
    const void* object, void*) noexcept {
  return field_u8_default_unit_status(object);
}

std::uint8_t __fastcall default_unit_field_1e(
    const void* record, void*) noexcept {
  return field_u8_default_field_1e(record);
}

std::uint32_t __cdecl default_random_below(
    std::uint32_t limit) noexcept {
  return random_modulo(limit);
}

constexpr ActionCandidateSelectionDependencies kDefaultDependencies = {
    &default_unit_action_index,
    &default_unit_coordinates,
    &default_tile_at_coordinates,
    &default_action_field_0c,
    &default_action_field_0d,
    &default_initial_branch,
    &default_unit_capacity,
    &default_action_limit_500,
    &default_seed_candidates,
    &default_can_execute,
    &default_action_priority,
    &default_unit_value_14,
    &default_action_limit_250,
    &default_action_search,
    &default_candidate_bonus,
    &default_action_class,
    &default_is_affordable,
    &default_class_from_state,
    &default_action_score,
    &default_range_branch,
    &default_has_marker,
    &default_action_field_0e,
    &default_unit_field_1e,
    &default_random_below,
};

ActionCandidateSelectionDependencies dependencies = kDefaultDependencies;

struct SelectionState {
  ActionCandidateSelectionDependencies& hooks;
  const std::uint32_t* source_record;
  std::uint8_t source_unit_index;
  std::uint8_t target_unit_index;
  std::uint8_t action;
  const void* target_record;
  const void* target_action_record;
  const std::uint8_t* candidates;
  std::uint8_t density;
  std::uint8_t candidate_bonus_enabled;
};

std::uint32_t maybe_apply_bonus(
    const SelectionState& state, std::uint32_t score,
    std::uint8_t mode) noexcept {
  if (state.candidate_bonus_enabled == 0U) return score;
  return static_cast<std::uint32_t>(state.hooks.candidate_bonus(
      state.candidates, static_cast<std::int32_t>(score), mode,
      state.source_unit_index, state.action));
}

bool action_in_first_group(std::uint8_t action) noexcept {
  if (action <= 8U) return true;
  if (action >= 0x0AU && action <= 0x0DU) return true;
  if (action >= 0x0FU && action <= 0x14U) return true;
  return action >= 0x21U && action <= 0x24U;
}

std::uint32_t score_first_group(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }

  std::uint32_t score = 0;
  const auto priority = hooks.action_priority(
      state.source_record, nullptr, state.target_record,
      state.target_action_record, state.action, 0);
  const auto capacity = hooks.unit_capacity(
      unit_record(state.target_unit_index), nullptr);
  if (priority >= capacity) {
    score = 0x4CU;
  } else {
    const auto numerator = priority * 10U;
    const auto first_limit = hooks.action_limit_500(
        state.target_action_record, nullptr);
    if (numerator / first_limit >= 3U) {
      score = 0x1EU;
    } else {
      const auto second_limit = hooks.action_limit_500(
          state.target_action_record, nullptr);
      score = numerator / second_limit == 0U ? 1U : 10U;
    }

    switch (state.action) {
      case 0x14:
        {
        const auto source_capacity = hooks.unit_capacity(
            state.source_record, nullptr);
        const auto source_limit = hooks.action_limit_500(
            action_record(state.source_record[0]), nullptr);
        if (source_capacity < source_limit) {
          score += 5U;
        }
        }
        if (hooks.is_affordable(state.source_record, nullptr) != 0U) {
          score += 10U;
        }
        break;
      case 0x21:
      case 0x22:
        if (state.density >= 0x28U) score += 8U;
        break;
      case 0x23:
      case 0x24: {
        const auto target_action = hooks.unit_action_index(
            state.target_record, nullptr);
        const auto source_action = hooks.unit_action_index(
            state.source_record, nullptr);
        if (hooks.action_search(source_action, target_action, 1) == 0U) {
          score += 10U;
        }
        break;
      }
      default:
        break;
    }
  }
  return maybe_apply_bonus(state, score, 0U);
}

std::uint32_t score_case_16(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }
  const auto source_value = hooks.unit_value_14(
      unit_record(state.source_unit_index), nullptr);
  const auto limit = hooks.action_limit_250(
      action_record(state.source_record[0]), nullptr) / 5U;
  if (source_value > limit) return 0U;
  if (hooks.unit_value_14(state.target_record, nullptr) < 0x1EU) return 0U;
  return 0x14U;
}

std::uint32_t score_cases_1f_20(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }
  const auto score = hooks.action_score(
      unit_record(state.source_unit_index), nullptr, 0,
      state.target_record, state.action);
  if (score < 0x23U) return 0U;
  auto result = state.density >= 0x50U ? 0x1EU : 0x0FU;
  return maybe_apply_bonus(state, result, 0U);
}

bool action_25_class(std::uint32_t action_class) noexcept {
  switch (action_class & 0xFFU) {
    case 8:
    case 9:
    case 0x0A:
    case 0x0B:
    case 0x12:
    case 0x13:
    case 0x14:
      return true;
    default:
      return false;
  }
}

std::uint32_t score_case_25(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }
  if (!action_25_class(hooks.class_from_state(
          state.target_action_record, nullptr))) {
    return 0U;
  }
  const auto score = hooks.action_score(
      unit_record(state.source_unit_index), nullptr, 0,
      state.target_record, state.action);
  if (score < 0x3CU) return 0U;
  return state.density >= 0x50U ? 0x16U : 0x0FU;
}

std::uint32_t score_cases_27_28_2b(
    const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }
  if (hooks.is_affordable(
          static_cast<const std::uint32_t*>(state.target_record),
          nullptr) == 0U) {
    return 0U;
  }
  if (state.action == 0x28U) return 0x37U;
  if (state.action == 0x2BU) return 0x3CU;
  return 0x32U;
}

std::uint32_t score_cases_29_2a(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }
  const auto score = hooks.is_affordable(
      static_cast<const std::uint32_t*>(state.target_record),
      nullptr) != 0U ? 0x32U : 0U;
  return maybe_apply_bonus(state, score, 1U);
}

std::uint32_t score_cases_2c_2d(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }

  const auto target_value = hooks.unit_value_14(
      state.target_record, nullptr);
  const auto target_limit = hooks.action_limit_250(
      state.target_action_record, nullptr) / 5U;
  if (target_value > target_limit) return 0U;

  const auto source_value = hooks.unit_value_14(
      unit_record(state.source_unit_index), nullptr);
  const auto state_value = hooks.action_field_0e(
      action_state(state.action), nullptr);
  if (source_value < static_cast<std::uint32_t>(state_value) + 6U) {
    return 0U;
  }

  const auto* const candidate_record = state.target_record;
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 9U) {
    return 1U;
  }
  if (hooks.range_branch(candidate_record, nullptr) != 0U ||
      hooks.record_has_marker(
          state.target_action_record, nullptr, 0x3CU) != 0U) {
    return 0x0CU;
  }
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 0U) {
    return 6U;
  }
  return 0U;
}

std::uint32_t score_cases_2e_2f(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }

  auto score = 5U;
  const auto unit_class = hooks.unit_field_1e(
      state.target_record, nullptr);
  if (unit_class == 2U) {
    if (hooks.action_field_0e(
            state.target_record, nullptr) != 3U &&
        hooks.action_field_0e(
            state.target_record, nullptr) != 2U) {
      score += 0x19U;
    }
  } else if (unit_class == 4U) {
    if (hooks.range_branch(
            state.target_record, nullptr) != 0U) {
      score += 0x1EU;
    }
  } else if (unit_class == 8U) {
    score += 0x23U;
  }
  return maybe_apply_bonus(state, score, 5U);
}

std::uint32_t score_case_39(const SelectionState& state) noexcept {
  auto& hooks = state.hooks;
  if (hooks.can_execute(
          state.source_unit_index, state.target_unit_index,
          state.action) == 0U) {
    return 0U;
  }

  if (hooks.action_field_0e(
          state.target_record, nullptr) == 3U ||
      hooks.action_field_0e(
          state.target_record, nullptr) == 2U) {
    return 0U;
  }

  const auto* const candidate_record = state.target_record;
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 9U) {
    return 0U;
  }
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 0U) {
    return 0x0FU;
  }
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 0x13U) {
    return 0x0FU;
  }
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 5U) {
    return hooks.random_below(4U) + 10U;
  }
  if ((hooks.action_class(candidate_record, nullptr) & 0xFFU) == 8U) {
    return 10U;
  }
  return hooks.random_below(5U);
}

std::uint32_t dispatch_score(const SelectionState& state) noexcept {
  if (action_in_first_group(state.action)) {
    return score_first_group(state);
  }
  switch (state.action) {
    case 0x16:
      return score_case_16(state);
    case 0x1F:
    case 0x20:
      return score_cases_1f_20(state);
    case 0x25:
      return score_case_25(state);
    case 0x27:
    case 0x28:
    case 0x2B:
      return score_cases_27_28_2b(state);
    case 0x29:
    case 0x2A:
      return score_cases_29_2a(state);
    case 0x2C:
    case 0x2D:
      return score_cases_2c_2d(state);
    case 0x2E:
    case 0x2F:
      return score_cases_2e_2f(state);
    case 0x39:
      return score_case_39(state);
    default:
      return 0U;
  }
}

}  // namespace

ActionCandidateSelectionDependencies&
action_candidate_selection_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall action_candidate_selection(
    const std::uint32_t* source_record, void*,
    std::uint8_t target_unit_index, std::uint8_t action,
    std::uint32_t, std::uint32_t) noexcept {
  auto& hooks = action_candidate_selection_dependencies();
  const auto* const source_bytes =
      reinterpret_cast<const std::uint8_t*>(source_record);
  const auto source_unit_index = source_bytes[4];
  const auto* const target_record = unit_record(target_unit_index);
  const auto* const target_action_record = action_record(
      hooks.unit_action_index(target_record, nullptr));

  const auto* const coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.unit_coordinates(target_record, nullptr));
  const std::uint8_t tile_coordinates[2] = {
      coordinates[0], coordinates[1]};
  (void)hooks.tile_at_coordinates(tile_coordinates);

  const auto* const action_state_record = action_state(action);
  const auto state_field_0c = hooks.action_field_0c(
      action_state_record, nullptr);
  const auto state_field_0d = hooks.action_field_0d(
      action_state_record, nullptr);
  const auto initial_branch = hooks.initial_branch(action);

  std::array<std::uint8_t, kCandidateCapacity> candidate_storage{};
  candidate_storage.fill(kEmptyTile);
  const auto target_capacity = hooks.unit_capacity(
      target_record, nullptr);
  const auto target_limit = hooks.action_limit_500(
      target_action_record, nullptr);
  const auto density = static_cast<std::uint8_t>(
      (target_capacity * 100U) / target_limit);

  SelectionState state{
      hooks, source_record, source_unit_index, target_unit_index, action,
      target_record, target_action_record, candidate_storage.data(), density,
      static_cast<std::uint8_t>(state_field_0d != 0U)};

  if (state_field_0c != kEmptyTile && initial_branch != 0U) {
    state.candidates = hooks.seed_candidates(
        source_record, nullptr, target_unit_index, initial_branch,
        state_field_0d, candidate_storage.data(), kEmptyTile, kEmptyTile);
  }

  if (state_field_0c != kEmptyTile &&
      hooks.can_execute(
          source_unit_index, target_unit_index, action) == 0U) {
    return 0U;
  }
  return dispatch_score(state);
}

}  // namespace caocao::native


