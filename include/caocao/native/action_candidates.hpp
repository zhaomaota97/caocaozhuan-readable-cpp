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

struct ActionCandidateDependencies {
  ActionCandidateExpansionEntry expand_neighbors;
  ActionCandidateCursorEntry expand_from_position;
  ActionCandidateUnitCoordinatesEntry unit_coordinates;
};

ActionCandidateDependencies& action_candidate_dependencies() noexcept;
void reset_action_candidate_dependencies() noexcept;

std::uint8_t* __fastcall action_expand_candidates_43652e(
    const void* object, void* unused_edx, std::uint32_t unit,
    std::uint8_t flag, std::uint8_t* output, std::uint8_t mode,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

std::uint8_t* __fastcall action_seed_candidates_435aad(
    const void* object, void* unused_edx, std::uint8_t unit,
    std::uint8_t branch, std::uint8_t flag, std::uint8_t* output,
    std::uint8_t first_limit, std::uint8_t second_limit) noexcept;

}  // namespace caocao::native
