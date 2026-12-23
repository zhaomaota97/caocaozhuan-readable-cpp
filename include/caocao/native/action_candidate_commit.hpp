#pragma once

#include <cstdint>

namespace caocao::native {

using CandidateCommitResolveEntry = const void*(__cdecl*)(
    std::uint32_t identity) noexcept;
using CandidateCommitByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CandidateCommitNestedEntry = void*(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t index) noexcept;
using CandidateCommitKindEntry = std::uint32_t(__cdecl*)(
    std::uint32_t kind) noexcept;
using CandidateCommitExtendedEntry = std::uint32_t(__cdecl*)(
    const void* record) noexcept;
using CandidateCommitInitializeEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t identity,
    std::uint32_t flags, std::uint32_t x, std::uint32_t y) noexcept;
using CandidateCommitSoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using CandidateCommitOriginEntry = void(__fastcall*)(
    void* camera, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using CandidateCommitRecordEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using CandidateCommitTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates) noexcept;
using CandidateCommitRelativeEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t coordinates) noexcept;
using CandidateCommitSpriteEntry = std::uintptr_t(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using CandidateCommitInitialContainerEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx) noexcept;
using CandidateCommitFillEntry = void(__cdecl*)(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value) noexcept;
using CandidateCommitContainerEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using CandidateCommitCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t count) noexcept;
using CandidateCommitNoArgEntry = void(__cdecl*)() noexcept;
using CandidateCommitDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using CandidateCommitRenderEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;
using CandidateCommitDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using CandidateCommitMapEntry = void(__fastcall*)(
    void* renderer, void* unused_edx) noexcept;
using CandidateCommitValueEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CandidateCommitToggleEntry = void(__cdecl*)(
    std::uint32_t action) noexcept;

struct ActionCandidateCommitDependencies {
  CandidateCommitResolveEntry resolve_identity;
  CandidateCommitByteEntry configuration_type;
  CandidateCommitNestedEntry lookup_nested;
  CandidateCommitKindEntry kind_flag;
  CandidateCommitExtendedEntry uses_extended_animation;
  CandidateCommitInitializeEntry initialize_action;
  CandidateCommitSoundEntry play_sound;
  CandidateCommitOriginEntry set_origin;
  CandidateCommitRecordEntry refresh_action_map;
  CandidateCommitTileOriginEntry tile_origin;
  CandidateCommitRelativeEntry camera_relative_tile;
  CandidateCommitByteEntry record_class;
  CandidateCommitSpriteEntry select_sprite;
  CandidateCommitInitialContainerEntry image_container;
  CandidateCommitFillEntry fill_image;
  CandidateCommitContainerEntry image_slice;
  CandidateCommitCopyEntry copy_image;
  CandidateCommitNoArgEntry retain_frame;
  CandidateCommitDrawEntry draw_tile;
  CandidateCommitRenderEntry render_image;
  CandidateCommitNoArgEntry release_frame;
  CandidateCommitDeadlineEntry set_deadline;
  CandidateCommitNoArgEntry wait;
  CandidateCommitMapEntry initialize_map;
  CandidateCommitValueEntry action_value;
  CandidateCommitToggleEntry toggle_action;
};

ActionCandidateCommitDependencies&
action_candidate_commit_dependencies() noexcept;
void reset_action_candidate_commit_dependencies() noexcept;

// Commit one selected action identity. Identities at or above 0x200 and
// unresolved records return -1. Non-type-three records finish immediately.
// Type-three records must match one of 115 packed entries; the match updates
// the action-kind bits and either initializes the action directly or runs the
// original twelve-slice extended animation before map initialization and the
// final action-selection toggle.
std::int32_t __stdcall commit_action_candidate(
    std::uint32_t identity, std::uint8_t x, std::uint8_t y,
    std::uint8_t action_kind) noexcept;

}  // namespace caocao::native
