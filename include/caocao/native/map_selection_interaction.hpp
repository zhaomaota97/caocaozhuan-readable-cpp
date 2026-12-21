#pragma once

#include <cstdint>

namespace caocao::native {

using MapSelectionInitializeEntry = std::uintptr_t(__fastcall*)(
    void* object) noexcept;
using MapSelectionExitEntry = std::int32_t(__cdecl*)(
    std::uint32_t callback) noexcept;
using MapSelectionSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using MapSelectionReceiverEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapSelectionCursorUpdateEntry = const std::uint8_t*(__fastcall*)(
    void* object) noexcept;
using MapSelectionCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using MapSelectionOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinate) noexcept;
using MapSelectionQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using MapSelectionNoArgEntry = void(__cdecl*)() noexcept;
using MapSelectionMapStateEntry = std::int32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapSelectionTimingEntry = std::uint32_t(__fastcall*)(
    const void* timing, void* unused_edx) noexcept;
using MapSelectionIncrementEntry = void(__fastcall*)(
    std::uint8_t* record) noexcept;
using MapSelectionDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;
using MapSelectionUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using MapSelectionContainerEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapSelectionPanelEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t mode,
    std::uint8_t unit_index, std::uint8_t selected_index) noexcept;
using MapSelectionPredicateEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using MapSelectionVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using MapSelectionIdentityEntry = std::uint32_t(__fastcall*)(
    const void* record) noexcept;
using MapSelectionSelectEntry = void(__cdecl*)(std::uint32_t identity) noexcept;

struct MapSelectionInteractionDependencies {
  MapSelectionInitializeEntry initialize_pair_45f710;
  MapSelectionExitEntry register_exit_481100;
  MapSelectionSendMessageEntry send_message;
  MapSelectionReceiverEntry refresh_map_state_453e32;
  MapSelectionReceiverEntry refresh_cursor_453ea8;
  MapSelectionCursorUpdateEntry update_cursor_454003;
  MapSelectionCopyEntry copy_coordinates_4065a0;
  MapSelectionOccupantEntry occupant_435884;
  MapSelectionQueryEntry interaction_code_42c56b;
  MapSelectionNoArgEntry pump_message_47eac4;
  MapSelectionMapStateEntry map_interaction_state_454709;
  MapSelectionTimingEntry timing_ready_42f7f0;
  MapSelectionIncrementEntry increment_record_05_406730;
  MapSelectionReceiverEntry refresh_map_region_453b13;
  MapSelectionDelayEntry start_delay_42c4cb;
  MapSelectionUnitByteEntry unit_configuration_418c90;
  MapSelectionContainerEntry lookup_container_47fa40;
  MapSelectionReceiverEntry reset_panel_44049e;
  MapSelectionPanelEntry render_panel_4404bd;
  MapSelectionPredicateEntry unit_flag_406710;
  MapSelectionVisibleEntry is_window_visible;
  MapSelectionIdentityEntry action_identity_45f670;
  MapSelectionSelectEntry select_action_identity_479795;
};

MapSelectionInteractionDependencies&
map_selection_interaction_dependencies() noexcept;
void reset_map_selection_interaction_dependencies() noexcept;

// Native function 0x004541A9. Initialize the selection cursor's independent
// static pair, refresh the map and cursor, then pump the modal grid-selection
// loop. A changed occupied cell of unit kind two shows, resets, or retains the
// native action panel according to the caller mode and selected-unit identity.
// Edge scrolling advances the fixed map record on each ready four-tick delay.
// A completed loop invalidates the first coordinate byte; an immediate
// interaction-one exit preserves it.
const std::uint8_t* __fastcall select_map_interaction_4541a9(
    void* object, void* unused_edx, std::uint8_t mode,
    std::uint8_t selected_index) noexcept;

// Native statics used by 0x004541A9: initialization byte 0x004B4240, cursor
// pair 0x004B4244, map edge state 0x004B4234 and selected unit 0x004B5DD8.
std::uint8_t map_selection_initialization_flags_4b4240() noexcept;
const std::uint8_t* map_selection_coordinate_4b4244() noexcept;
std::uint8_t map_selection_edge_state_4b4234() noexcept;
std::uint8_t map_selection_unit_index_4b5dd8() noexcept;
void set_map_selection_unit_index_4b5dd8(std::uint8_t value) noexcept;
void set_map_selection_state_4541a9(
    std::uint8_t initialization_flags, std::uint8_t coordinate_x,
    std::uint8_t coordinate_y, std::uint8_t edge_state,
    std::uint8_t unit_index) noexcept;
void set_map_selection_edge_state_4b4234(std::uint8_t value) noexcept;

}  // namespace caocao::native
