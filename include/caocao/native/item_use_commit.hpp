#pragma once

#include <cstdint>

namespace caocao::native {

using ItemUseIdentityEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemUseConfigurationEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemUseAvailableEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemUseHighTargetEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ItemUseActionEventEntry = void (__cdecl*)(
    std::uint32_t identity, std::uint32_t event_code,
    std::uint32_t start_delay, std::uint32_t finish_delay) noexcept;
using ItemUseActionIndexEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* action_record, void* unused_edx) noexcept;
using ItemUseCoordinatesEntry = std::uintptr_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ItemUseTileOriginEntry = std::uint64_t (__cdecl*)(
    std::uint16_t coordinates) noexcept;
using ItemUseContainerEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ItemUseCaptureEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* pixels) noexcept;
using ItemUseConstructEntry = void* (__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ItemUseOpenEntry = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path) noexcept;
using ItemUseDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    void* output) noexcept;
using ItemUseCloseEntry = std::uint32_t (__fastcall*)(
    void* resource) noexcept;
using ItemUseDestroyEntry = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx) noexcept;
using ItemUseSoundEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using ItemUseFrameEntry = void (__cdecl*)() noexcept;
using ItemUseDrawEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept;
using ItemUseDeadlineEntry = void (__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t ticks) noexcept;
using ItemUseRecordEntry = std::uint32_t (__cdecl*)(
    std::uint32_t index) noexcept;
using ItemUseTitleEntry = std::uint32_t (__cdecl*)(
    std::uint32_t mode, const void* text,
    std::uint32_t record_entry_value) noexcept;
using ItemUseClassEntry = std::uint8_t (__fastcall*)(
    const void* item_record, void* unused_edx) noexcept;
using ItemUseEarlyFlagEntry = std::uint32_t (__fastcall*)(
    const void* item_record, void* unused_edx) noexcept;
using ItemUseAddEntry = std::uint8_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t item_index) noexcept;
using ItemUseInsertEntry = std::uint8_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t item_index,
    std::uint8_t amount, std::uint8_t flag) noexcept;
using ItemUseRefreshEntry = void (__fastcall*)(
    void* unit_record, void* unused_edx) noexcept;

struct ItemUseCommitDependencies {
  ItemUseIdentityEntry unit_identity;
  ItemUseConfigurationEntry unit_configuration;
  ItemUseAvailableEntry unit_available;
  ItemUseHighTargetEntry resolve_second_field;
  ItemUseHighTargetEntry resolve_first_field;
  ItemUseActionEventEntry play_action_event;
  ItemUseActionIndexEntry unit_index_by_action;
  ItemUseCoordinatesEntry record_coordinates;
  ItemUseTileOriginEntry tile_origin;
  ItemUseContainerEntry lookup_container;
  ItemUseCaptureEntry capture_surface;
  ItemUseConstructEntry construct_resource;
  ItemUseOpenEntry open_resource;
  ItemUseDecodeEntry decode_resource;
  ItemUseCloseEntry close_resource;
  ItemUseDestroyEntry destroy_resource;
  ItemUseSoundEntry play_sound;
  ItemUseFrameEntry retain_frame;
  ItemUseDrawEntry draw_bitmap;
  ItemUseDeadlineEntry set_deadline;
  ItemUseFrameEntry wait;
  ItemUseFrameEntry release_frame;
  ItemUseRecordEntry record_entry;
  ItemUseTitleEntry title_action;
  ItemUseClassEntry item_class;
  ItemUseEarlyFlagEntry item_early_flag;
  ItemUseAddEntry add_key_or_condition;
  ItemUseInsertEntry insert_request;
  ItemUseRefreshEntry refresh_action_map;
  const char* item_path;
};

ItemUseCommitDependencies& item_use_commit_dependencies() noexcept;
void reset_item_use_commit_dependencies() noexcept;

// Commit one item application. The optional display resolves the selected
// unit, runs the native action event and eight-frame ITEM.E5 overlay, then the
// common inventory path inserts a three-byte request or increments the mapped
// key/condition value. The secondary flag removes the item entry and dispatches
// title mode two. A resolved displayed unit refreshes its action map last.
void __fastcall commit_item_use(
    void* receiver, void* unused_edx, std::uint32_t item_index,
    std::uint8_t amount, std::int32_t show_item,
    std::uint32_t target_identity, std::int32_t play_secondary) noexcept;

}  // namespace caocao::native
