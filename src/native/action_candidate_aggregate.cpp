#include <caocao/native/action_candidate_aggregate.hpp>

#include <caocao/native/action_candidate_selection.hpp>
#include <caocao/native/action_range_scoring.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_selection.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionStateBase = 0x004AF4C0U;
constexpr std::uint32_t kActionStateStride = 0x46U;
constexpr std::uintptr_t kPrimaryActionList = 0x004AC7ACU;
constexpr std::uintptr_t kSecondaryCandidateList = 0x004AC748U;
constexpr std::uintptr_t kSelectedCandidate = 0x004B2C2CU;
constexpr std::uintptr_t kSelectedAction = 0x004B2C40U;
constexpr std::uint8_t kEmpty = 0xFFU;

const void* state_record(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(static_cast<std::uintptr_t>(
      kActionStateBase + static_cast<std::uint32_t>(action) *
                             kActionStateStride));
}

std::uint8_t __fastcall default_field_0c(
    const void* object, void*) noexcept {
  return configuration_byte_0c(
      static_cast<const std::uint8_t*>(object));
}

std::uint8_t __fastcall default_branch(
    const void* object, void*) noexcept {
  return field_u8_default_branch(object);
}

std::uint8_t __cdecl default_candidate_group(
    std::uint8_t action) noexcept {
  return byte_above_26_outside_40_43(action);
}

std::uint8_t __cdecl default_initial_branch(
    std::uint8_t action) noexcept {
  return action_initial_branch(action);
}

const std::uint8_t* __cdecl default_primary_actions() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kPrimaryActionList);
}

const std::uint8_t* __cdecl default_secondary_candidates() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kSecondaryCandidateList);
}

std::uint8_t* __fastcall default_build_candidates(
    const void* object, void*, std::uint16_t position, std::uint32_t mode,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t first_limit,
    std::uint8_t second_limit) noexcept {
  return action_candidate_dispatch(
      object, nullptr, position, mode, flag, output,
      first_limit, second_limit);
}

std::uint8_t __cdecl default_tile_code(
    const std::uint8_t* coordinates) noexcept {
  return action_code_at_tile(coordinates);
}

std::uint32_t __fastcall default_select_candidate(
    const std::uint32_t* source_record, void*, std::uint8_t candidate,
    std::uint8_t action, std::uint32_t coordinates,
    std::uint32_t tile_code) noexcept {
  return action_candidate_selection(
      source_record, nullptr, candidate, action, coordinates, tile_code);
}

std::uint8_t __fastcall default_expand_ranges(
    void* object, void*, const std::uint8_t* coordinates,
    std::uint32_t first, std::uint8_t second,
    std::uint32_t third) noexcept {
  return action_expand_range_shape(
      object, nullptr, coordinates, first, second,
      static_cast<std::uint8_t>(third));
}

void __cdecl default_store_candidate(std::uint8_t value) noexcept {
  *reinterpret_cast<std::uint8_t*>(kSelectedCandidate) = value;
  action_range_selection_state().aggregate_candidate = value;
}

void __cdecl default_store_action(std::uint8_t value) noexcept {
  *reinterpret_cast<std::uint8_t*>(kSelectedAction) = value;
  action_range_selection_state().aggregate_action = value;
}

constexpr ActionCandidateAggregateDependencies kDefaultDependencies = {
    &default_field_0c,
    &default_branch,
    &default_candidate_group,
    &default_initial_branch,
    &default_primary_actions,
    &default_secondary_candidates,
    &default_build_candidates,
    &default_tile_code,
    &default_select_candidate,
    &default_expand_ranges,
    &default_store_candidate,
    &default_store_action,
};

ActionCandidateAggregateDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionCandidateAggregateDependencies&
action_candidate_aggregate_dependencies() noexcept {
  return dependencies;
}

void reset_action_candidate_aggregate_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall action_candidate_aggregate(
    void* context, void*, const std::uint8_t* coordinates) noexcept {
  auto& hooks = action_candidate_aggregate_dependencies();
  auto* const context_bytes = static_cast<std::uint8_t*>(context);
  std::uint8_t best_score = 0;
  hooks.store_candidate(kEmpty);
  hooks.store_action(kEmpty);

  std::array<std::uint8_t, 0x74> candidate_buffer{};
  candidate_buffer.fill(kEmpty);
  const auto coordinates_word = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(coordinates[0]) |
      (static_cast<std::uint16_t>(coordinates[1]) << 8U));

  for (const std::uint8_t* action_cursor = hooks.primary_actions();
       *action_cursor != kEmpty; ++action_cursor) {
    const auto action = *action_cursor;
    const auto* const state = state_record(action);
    const auto field_0c = hooks.field_0c(state, nullptr);
    const auto candidate_group = hooks.candidate_group(action);
    if (candidate_group == 2U) continue;

    std::uint32_t score = 0;
    if (field_0c == kEmpty) {
      const auto branch = hooks.branch(state, nullptr);
      const auto initial_branch = hooks.initial_branch(action);
      const std::uint8_t* candidate_cursor = hooks.build_candidates(
          context, nullptr, coordinates_word, initial_branch, branch,
          candidate_buffer.data(), kEmpty, kEmpty);
      for (; *candidate_cursor != kEmpty; ++candidate_cursor) {
        const auto candidate = *candidate_cursor;
        const auto tile_code = hooks.tile_code(coordinates);
        score += hooks.select_candidate(
            static_cast<const std::uint32_t*>(context), nullptr, candidate,
            action, coordinates_word, tile_code);
        if (score != 0U && candidate == context_bytes[8]) score += 10U;
      }
      if (best_score < score) {
        best_score = static_cast<std::uint8_t>(score);
        hooks.store_candidate(kEmpty);
        hooks.store_action(action);
      }
      continue;
    }

    hooks.expand_ranges(
        context, nullptr, coordinates,
        static_cast<std::uint32_t>(field_0c) | 0x80U,
        static_cast<std::uint8_t>(candidate_group) | 0x80U, 0U);
    for (const std::uint8_t* candidate_cursor = hooks.secondary_candidates();
         *candidate_cursor != kEmpty; ++candidate_cursor) {
      const auto candidate = *candidate_cursor;
      const auto tile_code = hooks.tile_code(coordinates);
      const auto selected = hooks.select_candidate(
          static_cast<const std::uint32_t*>(context), nullptr, candidate,
          action, coordinates_word, tile_code);
      auto candidate_score = selected;
      if (static_cast<std::int32_t>(selected) > 0xFF) {
        candidate_score = 0xFFU;
      }
      if (candidate_score != 0U && candidate == context_bytes[8]) {
        candidate_score += 10U;
      }
      if (static_cast<std::uint32_t>(best_score) < candidate_score) {
        best_score = static_cast<std::uint8_t>(candidate_score);
        hooks.store_candidate(candidate);
        hooks.store_action(action);
      }
    }
  }
  return best_score;
}

}  // namespace caocao::native
