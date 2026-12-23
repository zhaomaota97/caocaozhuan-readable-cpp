#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTileAdvanceFieldEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using ActionTileAdvanceNeighborEntry = const std::uint8_t*(__cdecl*)(const std::uint8_t*, std::uint32_t) noexcept;
using ActionTileAdvanceOccupantEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using ActionTileAdvancePoseEntry = std::uint32_t(__cdecl*)(std::uint32_t) noexcept;
using ActionTileAdvanceImageEntry = void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ActionTileAdvanceContainerEntry = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ActionTileAdvanceCaptureEntry = void(__cdecl*)(std::int32_t, std::int32_t, std::uint32_t, std::int32_t, std::uint8_t*) noexcept;
using ActionTileAdvanceCameraEntry = void(__fastcall*)(void*, void*, std::int32_t, std::int32_t, std::uint8_t) noexcept;
using ActionTileAdvanceDeadlineEntry = void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ActionTileAdvanceVoidEntry = void(__cdecl*)() noexcept;
using ActionTileAdvanceDrawTileEntry = void(__cdecl*)(std::int32_t, std::int32_t) noexcept;
using ActionTileAdvanceDrawUnitEntry = void(__cdecl*)(std::int32_t, std::int32_t, std::uint32_t) noexcept;
using ActionTileAdvanceDrawTransitionEntry = void(__cdecl*)(std::int32_t, std::int32_t, std::uint32_t, std::int32_t, const std::uint8_t*, std::uint32_t) noexcept;
using ActionTileAdvanceClassEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using ActionTileAdvancePredicateEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using ActionTileAdvanceDimensionEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionTileAdvanceSoundEntry = void(__cdecl*)(std::uint32_t, std::uint32_t) noexcept;

struct ActionUnitTileAdvanceDependencies {
  ActionTileAdvanceFieldEntry camera_x;
  ActionTileAdvanceFieldEntry camera_y;
  ActionTileAdvanceFieldEntry viewport_width;
  ActionTileAdvanceFieldEntry viewport_height;
  ActionTileAdvanceNeighborEntry neighbor;
  ActionTileAdvanceOccupantEntry occupant;
  ActionTileAdvancePoseEntry unit_pose;
  ActionTileAdvanceImageEntry refresh_image;
  ActionTileAdvanceContainerEntry container;
  ActionTileAdvanceCaptureEntry capture;
  ActionTileAdvanceCameraEntry move_camera;
  ActionTileAdvanceDeadlineEntry set_deadline;
  ActionTileAdvanceVoidEntry retain_frame;
  ActionTileAdvanceDrawTileEntry draw_tile;
  ActionTileAdvanceDrawUnitEntry draw_unit;
  ActionTileAdvanceDrawTransitionEntry draw_transition;
  ActionTileAdvanceVoidEntry release_frame;
  ActionTileAdvanceVoidEntry wait;
  ActionTileAdvanceDimensionEntry map_width;
  ActionTileAdvanceDimensionEntry map_height;
  ActionTileAdvanceDimensionEntry frame_step_selector;
  ActionTileAdvancePredicateEntry uses_physical_steps;
  ActionTileAdvanceClassEntry action_class;
  ActionTileAdvanceSoundEntry play_sound;
};

ActionUnitTileAdvanceDependencies& action_unit_tile_advance_dependencies() noexcept;
void reset_action_unit_tile_advance_dependencies() noexcept;

void __fastcall advance_action_unit_tile(void* unit, void* unused_edx, std::uint8_t direction) noexcept;

}  // namespace caocao::native
