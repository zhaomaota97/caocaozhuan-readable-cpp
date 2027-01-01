#include <caocao/native/action_range_scoring.hpp>

#include <caocao/native/action_candidate_aggregate.hpp>
#include <caocao/native/action_range_candidate_score.hpp>
#include <caocao/native/action_record_variant.hpp>
#include <caocao/native/action_tile_bonus.hpp>
#include <caocao/native/action_tile_walk.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCandidateList = 0x004AC748U;
constexpr std::uintptr_t kBlockContainer = 0x004AAB68U;
constexpr std::uintptr_t kNativeSelectionState = 0x004B2C20U;
constexpr std::uint32_t kBlockOffset = 0x0640U;
constexpr std::uint8_t kEmpty = 0xFFU;

std::uint8_t __fastcall default_variant(
    const std::uint32_t* object, void*) noexcept {
  return action_record_variant(object, nullptr);
}

std::uint8_t __fastcall default_expand(
    const void* object, void*, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags,
    std::uint8_t blocked) noexcept {
  return action_expand_range_shape(
      object, nullptr, coordinates, mode, flags, blocked);
}

const std::uint8_t* __cdecl default_candidates() noexcept {
  return reinterpret_cast<const std::uint8_t*>(kCandidateList);
}

std::uint32_t __fastcall default_candidate_score(
    void* object, void*, std::uint8_t candidate,
    std::uint32_t packed_coordinate) noexcept {
  return action_range_candidate_score(
      object, nullptr, candidate, packed_coordinate);
}

std::uint8_t* __cdecl default_block_buffer() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kBlockContainer), kBlockOffset, 0, 4)));
}

std::uint8_t* __cdecl default_action_map_buffer() noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer(
          reinterpret_cast<void*>(kBlockContainer), 0U, 0, 4)));
}

std::uint8_t default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __fastcall default_branch(
    const void* object, void*) noexcept {
  return field_u8_default_branch(object);
}

std::uint32_t __fastcall default_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(object, mask);
}

std::uint8_t __cdecl default_test_bits(
    const void* object, std::uint32_t mask) noexcept {
  return test_record_bits_1e(
      static_cast<const std::uint8_t*>(object), mask);
}

ActionRangeSelectionState selection_state{};
static_assert(sizeof(ActionRangeSelectionState) == 0x2DU);

const ActionRangeExtensionDependencies kExtensionDefaults = {
    &default_variant,
    &default_expand,
    &default_candidates,
    &default_candidate_score,
    nullptr,
};

const ActionRangeBonusDependencies kBonusDefaults = {
    &default_block_buffer,
    &default_action_map_buffer,
    &default_map_width,
    // The action-tile bonus reads the action-layer occupant map (container
    // offset 0xC80) through action_occupant_at_tile, not the terrain lookup
    // (container offset 0x640) through action_code_at_tile. Using the terrain
    // lookup skipped every non-origin scoring tile and left chosen_action at
    // 0xFF.
    &action_occupant_at_tile,
    &equal_first_two_bytes,
    &default_mask,
    &default_branch,
    &action_range_extension_score,
    &default_test_bits,
    &action_candidate_aggregate,
    &action_tile_bonus,
    nullptr,
};

ActionRangeExtensionDependencies extension_dependencies =
    kExtensionDefaults;
ActionRangeBonusDependencies bonus_dependencies = kBonusDefaults;

}  // namespace

ActionRangeSelectionState& action_range_selection_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<ActionRangeSelectionState*>(
        kNativeSelectionState);
  }
  return selection_state;
}

void reset_action_range_selection_state() noexcept {
  if (!native_image_is_mapped()) selection_state = {};
}

ActionRangeExtensionDependencies&
action_range_extension_dependencies() noexcept {
  return extension_dependencies;
}

void reset_action_range_extension_dependencies() noexcept {
  extension_dependencies = kExtensionDefaults;
}

std::uint8_t __fastcall action_range_extension_score(
    void* object, void*, const std::uint8_t* coordinates) noexcept {
  auto& hooks = action_range_extension_dependencies();
  auto* const state = hooks.state != nullptr
                          ? hooks.state : &action_range_selection_state();
  const auto variant = hooks.variant(
      static_cast<const std::uint32_t*>(object), nullptr);
  state->extension_candidate = kEmpty;
  const auto expanded = hooks.expand(
      object, nullptr, coordinates, variant, 0x80U, 0U);
  if (expanded == kEmpty) return 0;

  std::uint32_t best = 0;
  const auto packed_coordinate = static_cast<std::uint32_t>(coordinates[0]) |
      (static_cast<std::uint32_t>(coordinates[1]) << 8U);
  for (const std::uint8_t* cursor = hooks.candidates();
       *cursor != kEmpty; ++cursor) {
    if (*cursor > 0x72U) break;
    const auto score = hooks.score(
        object, nullptr, *cursor, packed_coordinate) & 0xFFU;
    if (best < score) {
      best = score;
      state->extension_candidate = *cursor;
    }
  }
  return static_cast<std::uint8_t>(best);
}

ActionRangeBonusDependencies& action_range_bonus_dependencies() noexcept {
  return bonus_dependencies;
}

void reset_action_range_bonus_dependencies() noexcept {
  bonus_dependencies = kBonusDefaults;
}

void __fastcall apply_action_range_tile_bonus(
    void* object, void*,
    const std::uint8_t* coordinates) noexcept {
  auto& hooks = action_range_bonus_dependencies();
  auto* const state = hooks.state != nullptr
                          ? hooks.state : &action_range_selection_state();
  const auto linear_index =
      static_cast<std::uint32_t>(coordinates[0]) +
      static_cast<std::uint32_t>(coordinates[1]) * hooks.map_width();
  auto* const cell = hooks.block_buffer() + linear_index;
  const auto action_unit = hooks.action_map_buffer()[linear_index];
  std::uint32_t extension_score = 0;
  std::uint32_t aggregate_score = 0;

  const auto tile_code = hooks.tile_code(coordinates);
  if (tile_code != kEmpty &&
      hooks.equal(coordinates,
                  static_cast<const std::uint8_t*>(object) + 6) == 0U) {
    return;
  }

  if (hooks.mask(object, nullptr, 0x80U) == 0U) {
    if (hooks.branch(object, nullptr) != 4U) {
      if (action_unit != kEmpty ||
          hooks.equal(coordinates,
                      static_cast<const std::uint8_t*>(object) + 6) != 0U) {
        extension_score = hooks.extension_score(
            object, nullptr, coordinates) & 0xFFU;
      }
      if (hooks.test_bits(object, 4U) == 0U) {
        aggregate_score = hooks.aggregate(
            object, nullptr, coordinates) & 0xFFU;
      }
      *cell = static_cast<std::uint8_t>(
          *cell + (aggregate_score < extension_score
                       ? extension_score
                       : aggregate_score));
    }

    auto bonus = hooks.tile_bonus(object, nullptr, coordinates);
    const auto remaining = 0xFFU - *cell;
    if (static_cast<std::int32_t>(remaining) <= bonus) {
      bonus = static_cast<std::int32_t>(remaining);
    }
    *cell = static_cast<std::uint8_t>(*cell + bonus);

    if (hooks.equal(coordinates,
                    static_cast<const std::uint8_t*>(object) + 6) != 0U &&
        extension_score == 0U) {
      const auto post_bonus_remaining = 0xFFU - *cell;
      const auto adjustment = post_bonus_remaining < 2U
          ? static_cast<std::uint8_t>(0xFFU - *cell)
          : static_cast<std::uint8_t>(1U);
      *cell = static_cast<std::uint8_t>(*cell + adjustment);
    }
  }

  if (state->boundary_coordinate[0] != kEmpty &&
      hooks.equal(coordinates, state->boundary_coordinate.data()) != 0U) {
    *cell = 0;
  }

  if (state->max_score < *cell) {
    if (extension_score < aggregate_score) {
      state->chosen_action = state->aggregate_action;
      state->matched_candidate = state->aggregate_candidate;
    } else {
      state->chosen_action = kEmpty;
      state->matched_candidate = state->extension_candidate;
    }
    state->max_score = *cell;
    state->selected_coordinate[0] = coordinates[0];
    state->selected_coordinate[1] = coordinates[1];
  }
}

}  // namespace caocao::native
