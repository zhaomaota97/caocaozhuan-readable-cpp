#pragma once

#include <cstdint>

namespace caocao::native {

using UnitItemSelectEntry = std::uint8_t(__fastcall*)(
    void* window, void* unused_edx, std::uint32_t source,
    std::uint32_t range, std::uint32_t interaction,
    std::uint32_t class_index) noexcept;
using UnitItemRecordIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitItemAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_index, std::uint32_t unit_index,
    int suppress_errors) noexcept;
using UnitItemRenderEntry = void(__fastcall*)(
    void* object, void* unused_edx, char effect) noexcept;
using UnitItemByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitItemIndexedByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::int32_t index) noexcept;
using UnitItemIncrementEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t field,
    std::int32_t amount) noexcept;
using UnitItemScoreLimitEntry = std::uint32_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using UnitItemApplyLimitEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx, std::uint32_t limit) noexcept;
using UnitItemWordEntry = std::uint16_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using UnitItemTransitionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value,
    std::uint32_t action, std::uint32_t first,
    std::uint32_t second) noexcept;
using UnitItemResourceOpenEntry = bool(__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using UnitItemContainerEntry = std::uint32_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitItemIconEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    std::uint32_t selected_unit) noexcept;
using UnitItemDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using UnitItemCopyEntry = void(__cdecl*)(
    void* destination, const void* source,
    std::uint32_t size) noexcept;
using UnitItemStoreByteEntry = void(__fastcall*)(
    void* action_record, void* unused_edx,
    std::uint32_t value) noexcept;
using UnitItemResourceEntry = std::uint32_t(__fastcall*)(
    void* resource) noexcept;
using UnitItemCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitItemOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates) noexcept;
using UnitItemRelativeEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept;
using UnitItemSoundEntry = void(__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using UnitItemFrameEntry = void(__cdecl*)() noexcept;
using UnitItemDrawTileEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y) noexcept;
using UnitItemTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width,
    std::int32_t height, std::uint8_t tint) noexcept;
using UnitItemRenderImageEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit,
    const std::uint8_t* pixels) noexcept;
using UnitItemDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using UnitItemStringEntry = const void*(__fastcall*)(
    void* action_record, void* unused_edx) noexcept;
using UnitItemTitleActionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const void* format,
    const void* text, const void* detail) noexcept;
using UnitItemIdentityEntry = std::uintptr_t(__fastcall*)(
    void* object) noexcept;
using UnitItemMovementImageEntry = void(__fastcall*)(
    void* unit_record, void* unused_edx) noexcept;

struct UnitItemActionDependencies {
  UnitItemSelectEntry select_unit;
  UnitItemRecordIndexEntry action_record_index;
  UnitItemAvailabilityEntry check_availability;
  UnitItemRenderEntry render_effect;
  UnitItemByteEntry action_class;
  UnitItemByteEntry unit_action_class;
  UnitItemIndexedByteEntry class_table_byte;
  UnitItemIndexedByteEntry requirement_byte;
  UnitItemByteEntry action_level;
  UnitItemIncrementEntry increment_action_value;
  UnitItemScoreLimitEntry score_limit_500;
  UnitItemScoreLimitEntry score_limit_250;
  UnitItemApplyLimitEntry apply_limit_500;
  UnitItemApplyLimitEntry apply_limit_250;
  UnitItemWordEntry action_word;
  UnitItemTransitionEntry transition;
  UnitItemResourceOpenEntry open_resource;
  UnitItemContainerEntry container_at;
  UnitItemIconEntry action_icon;
  UnitItemDecodeEntry decode_resource;
  UnitItemCopyEntry copy;
  UnitItemStoreByteEntry store_action_progress;
  UnitItemResourceEntry close_resource;
  UnitItemResourceEntry destroy_resource;
  UnitItemCoordinatesEntry unit_coordinates;
  UnitItemOriginEntry tile_origin;
  UnitItemRelativeEntry camera_relative_tile;
  UnitItemSoundEntry play_sound;
  UnitItemFrameEntry retain_frame;
  UnitItemDrawTileEntry draw_tile;
  UnitItemTintEntry tint_image;
  UnitItemRenderImageEntry render_image;
  UnitItemFrameEntry release_frame;
  UnitItemDeadlineEntry set_deadline;
  UnitItemFrameEntry pump;
  UnitItemStringEntry action_name_text;
  UnitItemTitleActionEntry title_action;
  UnitItemIdentityEntry identity;
  UnitItemMovementImageEntry prepare_movement_image;
  UnitItemMovementImageEntry refresh_map;
  const char* unit_special_resource;
  const void* const* action_names;
  const void* requirement_rows;
};

UnitItemActionDependencies& unit_item_action_dependencies() noexcept;
void reset_unit_item_action_dependencies() noexcept;

// Resolve the selected item-action target and action record, apply the class
// table's attack and movement increments and caps, switch the action UI, decode
// UNIT_SPC.E5 image slices, animate both sixteen-frame directions, display the
// action name and fifty-two conditional requirement rows, then prepare the
// movement atlas and refresh the map region.
void __fastcall prepare_unit_item_action(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
