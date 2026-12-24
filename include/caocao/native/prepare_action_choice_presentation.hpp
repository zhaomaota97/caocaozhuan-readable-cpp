#pragma once

#include <cstdint>

namespace caocao::native {

using ActionChoiceMethodEntry = void(__fastcall*)(void* object, void*) noexcept;
using ActionChoiceIndexEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t value) noexcept;
using ActionChoiceTwoIndexEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionChoiceByteQueryEntry = std::uint8_t(__fastcall*)(
    const void* object, void*) noexcept;
using ActionChoiceFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void*) noexcept;
using ActionChoiceIndicatorEntry = void(__cdecl*)(
    std::uint32_t indicator, std::uint8_t action) noexcept;
using ActionChoiceImageHandleEntry = std::uint32_t(__fastcall*)(
    void* container, void*, std::uint32_t offset,
    std::uint32_t second, std::uint32_t kind) noexcept;
using ActionChoiceImageLoadEntry = void(__fastcall*)(
    void* image, void*, const char* resource, std::uint32_t index,
    std::uint32_t handle, std::uint32_t limit) noexcept;
using ActionChoiceImageAvailableEntry = std::uint32_t(__fastcall*)(
    const void* image, void*, std::uint8_t action) noexcept;
using ActionChoiceRenderLoopEntry = void(__fastcall*)(
    void* image, void*, std::uint32_t render_context,
    std::uint32_t finalize_presentation) noexcept;
using ActionChoiceCoordinateEntry = std::uint16_t*(__fastcall*)(
    const void* record, void*) noexcept;
using ActionChoiceTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates) noexcept;
using ActionChoiceCameraCoordinateEntry = void(__cdecl*)(
    std::uint16_t* output, std::uint16_t coordinates) noexcept;
using ActionChoiceNoArgEntry = void(__cdecl*)() noexcept;
using ActionChoiceTileDrawEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using ActionChoiceUnitDrawEntry = void(__cdecl*)(
    std::uint32_t pixels_low, std::uint32_t pixels_high,
    std::uint32_t action) noexcept;
using ActionChoiceUnitCardEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack,
    std::int32_t movement, std::uint32_t fifth,
    std::uint32_t sixth, std::uint32_t score,
    std::int32_t restore_source) noexcept;
using ActionChoiceMarkerEntry = std::uint32_t(__fastcall*)(
    const void* record, void*, std::uint32_t marker) noexcept;
using ActionChoiceBindingEntry = std::uint8_t(__fastcall*)(
    const void* record, void*, std::uint32_t value) noexcept;
using ActionChoiceSoundEntry = std::uint32_t(__fastcall*)(
    void* state, void*, std::uint8_t sound, std::uint8_t action,
    std::int32_t zero, std::int32_t restart) noexcept;
using ActionChoiceScoreEntry = void(__fastcall*)(
    void* record, void*, std::uint32_t mode,
    std::int32_t score) noexcept;
using ActionChoiceOrderEntry = void(__cdecl*)(
    std::uint32_t action) noexcept;

struct ActionChoicePresentationDependencies {
  ActionChoiceMethodEntry sort_unit_order;
  ActionChoiceByteQueryEntry scene_frame_counter;
  ActionChoiceMethodEntry advance_scene_frame;
  ActionChoiceMethodEntry refresh_action_region;
  ActionChoiceTwoIndexEntry select_action;
  ActionChoiceIndicatorEntry add_direction_indicator;
  ActionChoiceIndicatorEntry add_property_indicator;
  ActionChoiceFieldEntry action_metric;
  ActionChoiceIndexEntry clear_action_status;
  ActionChoiceImageHandleEntry acquire_image_handle;
  ActionChoiceImageLoadEntry load_action_image;
  ActionChoiceImageAvailableEntry image_available;
  ActionChoiceRenderLoopEntry render_image;
  ActionChoiceMethodEntry finalize_image;
  ActionChoiceCoordinateEntry action_coordinates;
  ActionChoiceTileOriginEntry tile_origin;
  ActionChoiceCameraCoordinateEntry camera_relative_coordinate;
  ActionChoiceNoArgEntry retain_frame;
  ActionChoiceTileDrawEntry draw_action_tile;
  ActionChoiceUnitDrawEntry draw_unit_image;
  ActionChoiceNoArgEntry release_frame;
  ActionChoiceIndexEntry set_timing_deadline;
  ActionChoiceNoArgEntry wait_for_timing;
  ActionChoiceUnitCardEntry draw_unit_card;
  ActionChoiceIndexEntry cap_attack;
  ActionChoiceFieldEntry movement_value;
  ActionChoiceIndexEntry cap_movement;
  ActionChoiceFieldEntry action_class;
  ActionChoiceMarkerEntry has_marker;
  ActionChoiceFieldEntry unit_byte_5_is_zero;
  ActionChoiceBindingEntry configuration_binding;
  ActionChoiceSoundEntry dispatch_sound;
  ActionChoiceScoreEntry set_action_score;
  ActionChoiceOrderEntry toggle_action_selection;
};

ActionChoicePresentationDependencies&
action_choice_presentation_dependencies() noexcept;
void reset_action_choice_presentation_dependencies() noexcept;

// Sort the acting side, normalise the fixed scene frame counter, align the
// action region and publish every candidate. For each candidate, select the
// native action icon, draw its unit image when available, populate the unit
// card and attack/movement caps, issue the eligible target sound, then update
// its score and selection order. A byte 0xFF terminates the candidate list.
void __fastcall prepare_action_choice_presentation(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
