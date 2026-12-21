#pragma once

#include <cstdint>

namespace caocao::native {

using ActionCandidateExpansionEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using ActionCandidateCursorEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, std::uint16_t position,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;
using ActionCandidateUnitCoordinatesEntry = const std::uint8_t* (*)(
    std::uint32_t unit) noexcept;
using ActionCandidateNeighborCoordinatesEntry = const std::uint8_t* (__cdecl*)(
    const std::uint8_t* position, std::uint32_t direction) noexcept;
using ActionCandidateTileOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* position) noexcept;
using ActionCandidateRecordGroupEntry = bool (__cdecl*)(
    const void* record) noexcept;
using ActionCandidateDirectionEntry = std::uint8_t* (__fastcall*)(
    const void* object, void* unused_edx, std::uint8_t first,
    std::uint8_t second, std::uint8_t* output, std::uint8_t filter) noexcept;
using ActionCandidateMapDimensionEntry = std::uint8_t (*)() noexcept;
using ActionCandidateCleanupRegistrationEntry =
    std::int32_t (*)(std::uint32_t) noexcept;
using ActionCandidateBoundsEntry = std::uint32_t (__cdecl*)(
    const std::uint8_t* position) noexcept;

struct ActionCandidateDependencies {
  ActionCandidateExpansionEntry expand_neighbors;
  ActionCandidateCursorEntry expand_from_position;
  ActionCandidateUnitCoordinatesEntry unit_coordinates;
  ActionCandidateNeighborCoordinatesEntry neighbor_coordinates;
  ActionCandidateTileOccupantEntry tile_occupant;
  ActionCandidateRecordGroupEntry record_is_first_group;
  ActionCandidateDirectionEntry add_direction_candidate;
  ActionCandidateMapDimensionEntry map_width;
  ActionCandidateMapDimensionEntry map_height;
  ActionCandidateBoundsEntry within_bounds;
  ActionCandidateCleanupRegistrationEntry register_cleanup;
};

ActionCandidateDependencies& action_candidate_dependencies() noexcept;
void reset_action_candidate_dependencies() noexcept;

std::uint8_t* __fastcall action_expand_candidates_43652e(
    const void* object, void* unused_edx, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

std::uint8_t* __fastcall action_expand_candidates_435d06(
    const void* object, void* unused_edx, std::uint16_t position,
    std::uint8_t shape, std::uint8_t* output, std::uint8_t filter,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

std::uint8_t* __fastcall action_candidate_dispatch_435b3e(
    const void* object, void* unused_edx, std::uint16_t position,
    std::uint32_t mode, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

std::uint8_t* __cdecl action_neighbor_coordinates_4359f5(
    const std::uint8_t* position, std::uint32_t direction) noexcept;
void reset_neighbor_coordinate_scratch_4359f5() noexcept;
const std::uint8_t* neighbor_coordinate_scratch_4359f5() noexcept;

std::uint8_t* __fastcall action_add_direction_candidate_435bf2(
    const void* object, void* unused_edx, std::uint8_t first,
    std::uint8_t second, std::uint8_t* output,
    std::uint8_t filter) noexcept;

std::uint8_t* __fastcall action_seed_candidates_435aad(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

}  // namespace caocao::native
