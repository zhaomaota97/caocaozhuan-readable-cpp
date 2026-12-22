#pragma once

#include <cstdint>

namespace caocao::native {

using UnitFacingRecordDwordEntry = std::uint32_t(__fastcall*)( 
    const void* record, void* unused_edx) noexcept;
using UnitFacingRecordByteEntry = std::uint8_t(__fastcall*)( 
    const void* record, void* unused_edx) noexcept;
using UnitFacingCoordinateEntry = std::uintptr_t(__fastcall*)( 
    const void* record, void* unused_edx) noexcept;
using UnitFacingRelativeEntry = std::uint8_t(__cdecl*)( 
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t diagonal_offset, std::int32_t store_first,
    std::int32_t store_second) noexcept;
using UnitFacingSelectionEntry = void(__cdecl*)( 
    std::uint8_t unit, std::uint8_t mode) noexcept;
using UnitFacingStoreEntry = void(__fastcall*)( 
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using UnitFacingMaskEntry = std::uint32_t(__fastcall*)( 
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using UnitFacingMapRefreshEntry = void(__fastcall*)( 
    const void* record, void* unused_edx) noexcept;
using UnitFacingOriginEntry = void(__fastcall*)( 
    void* map, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using UnitFacingDeadlineEntry = void(__fastcall*)( 
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using UnitFacingWaitEntry = void(__cdecl*)() noexcept;
using UnitFacingSoundEntry = void(__fastcall*)( 
    void* sound, void* unused_edx, std::int32_t index,
    std::int32_t restart) noexcept;
using UnitFacingImageEntry = void(__fastcall*)( 
    void* record, void* unused_edx, std::uint32_t state) noexcept;

struct ActionUnitFacingDependencies {
  UnitFacingRecordDwordEntry identity;
  UnitFacingRecordByteEntry state;
  UnitFacingRecordByteEntry direction;
  UnitFacingRecordByteEntry unit;
  UnitFacingCoordinateEntry coordinate_pointer;
  UnitFacingRelativeEntry relative_direction;
  UnitFacingSelectionEntry select_action_image;
  UnitFacingStoreEntry set_direction;
  UnitFacingMaskEntry mask;
  UnitFacingStoreEntry clear_bits;
  UnitFacingStoreEntry set_bits;
  UnitFacingMapRefreshEntry refresh_action_map;
  UnitFacingOriginEntry set_map_origin;
  UnitFacingDeadlineEntry set_deadline;
  UnitFacingWaitEntry wait;
  UnitFacingSoundEntry play_sound;
  UnitFacingImageEntry refresh_image;
};

ActionUnitFacingDependencies& action_unit_facing_dependencies() noexcept;
void reset_action_unit_facing_dependencies() noexcept;

// Find the first active unit by action identity and
// update its facing after an action. A sentinel target applies the requested
// action-image mode directly; otherwise a second active unit determines the
// relative direction. The optional camera wait brackets the direct-sound cue,
// and records carrying mask bits two and four preserve bit six around the map
// refresh. The final optional eight-tick wait occurs after both branches.
void __fastcall update_action_unit_facing(
    void* receiver, void* unused_edx, std::uint32_t action_identity,
    std::int32_t target_identity, std::uint32_t direction,
    std::int32_t rotate_relative, std::int32_t center_map,
    std::int32_t wait_after) noexcept;

}  // namespace caocao::native
