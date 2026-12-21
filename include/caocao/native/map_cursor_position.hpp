#pragma once

#include <cstdint>

namespace caocao::native {

using MapCursorPositionInitializeEntry = std::uintptr_t(__fastcall*)(
    void* object) noexcept;
using MapCursorPositionExitEntry = std::int32_t(__cdecl*)(
    std::uint32_t callback) noexcept;
using MapCursorPositionClientRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using MapCursorPositionActiveWindowEntry = void*(__stdcall*)() noexcept;
using MapCursorPositionEqualEntry = std::uint32_t(__cdecl*)(
    const void* left, const void* right) noexcept;
using MapCursorPositionPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapCursorPositionCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using MapCursorPositionFrameEntry = void(__cdecl*)() noexcept;
using MapCursorPositionResolveEntry = void(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* position) noexcept;

struct MapCursorPositionDependencies {
  MapCursorPositionInitializeEntry initialize_pair_45f710;
  MapCursorPositionExitEntry register_exit_481100;
  MapCursorPositionClientRectangleEntry get_client_rectangle;
  MapCursorPositionActiveWindowEntry get_active_window;
  MapCursorPositionEqualEntry equal_coordinates_43b420;
  MapCursorPositionPrepareEntry prepare_origin_45461c;
  MapCursorPositionCopyEntry copy_coordinates_4065a0;
  MapCursorPositionFrameEntry retain_frame_41e5db;
  MapCursorPositionResolveEntry resolve_cursor_4544d3;
  MapCursorPositionFrameEntry release_frame_41e5f6;
};

MapCursorPositionDependencies& map_cursor_position_dependencies() noexcept;
void reset_map_cursor_position_dependencies() noexcept;

// Native function 0x00454003. Convert the current client cursor to a signed,
// byte-narrowed map cell, reject positions outside the map or active game
// window, apply the +0x54 forced-invalid-x rule, and only when the two-byte
// cursor pair changes run the native invalidation, camera preparation, copy,
// resolve and render-frame sequence.
const std::uint8_t* __fastcall update_map_cursor_position_454003(
    void* object) noexcept;

// Native static state shared by every call to 0x00454003.
const std::uint8_t* map_cursor_position_454003() noexcept;
void reset_map_cursor_position_state_454003(
    std::uint8_t initialization_flags, std::uint8_t x,
    std::uint8_t y) noexcept;

}  // namespace caocao::native
