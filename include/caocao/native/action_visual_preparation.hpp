#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using ActionVisualPrepareEntry = void(__cdecl*)(void*) noexcept;
using ActionVisualRecordCoordinatesEntry =
    std::uint8_t*(__cdecl*)(void*) noexcept;
using ActionVisualCopyCoordinatesEntry =
    std::uint8_t*(__cdecl*)(std::uint8_t*, const std::uint8_t*) noexcept;
using ActionVisualDimensionEntry =
    std::int32_t(__cdecl*)(const void*) noexcept;
using ActionVisualOriginEntry =
    void(__cdecl*)(void*, std::uint32_t, std::uint32_t) noexcept;
using ActionVisualTileOriginEntry =
    std::uint64_t(__cdecl*)(std::uint16_t) noexcept;
using ActionVisualPresentEventEntry =
    void(__cdecl*)(std::int32_t, std::int32_t) noexcept;
using ActionVisualLookupEntry = std::uint32_t(__cdecl*)(
    void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ActionVisualLoadResourceEntry = std::uint32_t(__cdecl*)(
    void*, const char*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using ActionVisualAppendRecordsEntry = std::uint8_t(__cdecl*)(
    void*, std::uint32_t, const std::uint8_t*) noexcept;
using ActionVisualPresentSceneEntry = void(__cdecl*)(
    void*, void*, std::uint32_t) noexcept;
using ActionVisualRefreshRecordEntry = void(__cdecl*)(void*) noexcept;
using ActionVisualDeadlineEntry =
    void(__cdecl*)(void*, std::uint32_t) noexcept;
using ActionVisualNoArgEntry = void(__cdecl*)() noexcept;

struct ActionVisualState {
  std::uint8_t action;
  std::uint8_t source_record;
  std::uint8_t reserved_02[0x0B];
  std::uint8_t related_records[0x74];
  std::uint8_t reserved_81[3];
  std::uint32_t effect_offset;
  std::uint8_t reserved_88[0x254 - 0x88];
  std::uint8_t effect_class;
  std::uint8_t reserved_255[0x2CB - 0x255];
  std::uint8_t coordinate_x;
  std::uint8_t coordinate_y;
  std::uint8_t reserved_2cd[0x4B0 - 0x2CD];
  std::uint32_t presentation_position;
};

static_assert(offsetof(ActionVisualState, related_records) == 0x0D);
static_assert(offsetof(ActionVisualState, effect_offset) == 0x84);
static_assert(offsetof(ActionVisualState, effect_class) == 0x254);
static_assert(offsetof(ActionVisualState, coordinate_x) == 0x2CB);
static_assert(offsetof(ActionVisualState, coordinate_y) == 0x2CC);
static_assert(offsetof(ActionVisualState, presentation_position) == 0x4B0);
static_assert(sizeof(ActionVisualState) == 0x4B4);

struct ActionVisualDependencies {
  ActionVisualPrepareEntry prepare_attack_animation;
  ActionVisualRecordCoordinatesEntry record_coordinates;
  ActionVisualCopyCoordinatesEntry copy_coordinates;
  ActionVisualDimensionEntry camera_width;
  ActionVisualDimensionEntry camera_height;
  ActionVisualOriginEntry set_origin;
  ActionVisualTileOriginEntry tile_origin;
  ActionVisualPresentEventEntry present_event;
  ActionVisualPrepareEntry play_effect_sequence;
  ActionVisualLookupEntry lookup_output;
  ActionVisualLoadResourceEntry load_resource;
  ActionVisualAppendRecordsEntry append_records;
  ActionVisualPresentSceneEntry present_scene;
  ActionVisualPrepareEntry destroy_scene;
  ActionVisualNoArgEntry retain_frame;
  ActionVisualRefreshRecordEntry refresh_record;
  ActionVisualDeadlineEntry set_deadline;
  ActionVisualNoArgEntry wait_for_timing;
  ActionVisualNoArgEntry release_frame;
};

ActionVisualDependencies& action_visual_dependencies() noexcept;
void reset_action_visual_dependencies() noexcept;

// Run the attack-animation preparation, synchronize the selected unit's
// coordinates, center or align a pending presentation position, select the
// exact MEFF.E5 effect class from native table 0x004866C0, append the selected
// related unit IDs, present and reset the resource scene, then refresh every
// live related record before waiting. The four bytes at +0x4B0 are cleared as
// one DWORD, matching the recovered assembly.
void __fastcall prepare_action_visual_state(
    ActionVisualState* state, void* unused_edx) noexcept;

}  // namespace caocao::native
