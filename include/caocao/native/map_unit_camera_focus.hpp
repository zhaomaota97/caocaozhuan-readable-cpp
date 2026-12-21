#pragma once

#include <cstdint>

namespace caocao::native {

using MapUnitFocusInitializeEntry = std::uintptr_t(__fastcall*)(
    void* object) noexcept;
using MapUnitFocusStateEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using MapUnitFocusWaitEntry = void(__cdecl*)() noexcept;
using MapUnitFocusCoordinateEntry = std::uintptr_t(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using MapUnitFocusCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using MapUnitFocusPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapUnitFocusCenterEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using MapUnitFocusCursorEntry = void(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* position) noexcept;
using MapUnitFocusPanelEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;

struct MapUnitCameraFocusDependencies {
  MapUnitFocusInitializeEntry initialize_pair_45f710;
  MapUnitFocusStateEntry record_state_418c90;
  MapUnitFocusWaitEntry release_frame_41e5f6;
  MapUnitFocusCoordinateEntry record_coordinates_403360;
  MapUnitFocusCopyEntry copy_coordinates_4065a0;
  MapUnitFocusPrepareEntry prepare_origin_45461c;
  MapUnitFocusCenterEntry center_origin_45503f;
  MapUnitFocusCursorEntry resolve_cursor_4544d3;
  MapUnitFocusPanelEntry reset_panel_44049e;
};

MapUnitCameraFocusDependencies&
map_unit_camera_focus_dependencies() noexcept;
void reset_map_unit_camera_focus_dependencies() noexcept;

// Native function 0x00455298. For a unit record whose configuration byte is
// two, wait until the global render-frame lock count reaches zero, copy the
// record's native coordinate pair, prepare and center the map origin, resolve
// the occupied cursor cell, then reset the unit panel through 0x0044049E.
void __fastcall focus_map_on_unit_455298(
    void* object, void* unused_edx, std::uint32_t unit_index) noexcept;

}  // namespace caocao::native
