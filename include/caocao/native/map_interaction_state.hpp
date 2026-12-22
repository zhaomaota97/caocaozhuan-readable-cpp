#pragma once

#include <cstdint>

namespace caocao::native {

using MapInteractionInitializeEntry = std::uintptr_t(__fastcall*)(
    void* object) noexcept;
using MapInteractionCursorUpdateEntry = const std::uint8_t*(__fastcall*)(
    void* object) noexcept;
using MapInteractionCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using MapInteractionClientRectangleEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using MapInteractionPredicateEntry = std::int32_t(__cdecl*)() noexcept;
using MapInteractionActiveWindowEntry = void*(__stdcall*)() noexcept;
using MapInteractionStyleEntry = void(__cdecl*)(std::int32_t style) noexcept;
using MapInteractionQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using MapInteractionDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using MapInteractionReceiverEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapInteractionMoveEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept;
using MapInteractionWaitEntry = void(__cdecl*)() noexcept;

struct MapInteractionStateDependencies {
  MapInteractionInitializeEntry initialize_pair;
  MapInteractionCursorUpdateEntry update_cursor_select_map_interaction;
  MapInteractionCopyEntry copy_coordinates;
  MapInteractionClientRectangleEntry get_client_rectangle;
  MapInteractionPredicateEntry cursor_hit_test;
  MapInteractionStyleEntry update_cursor_style;
  MapInteractionActiveWindowEntry get_active_window;
  MapInteractionQueryEntry interaction_code_select_map_interaction;
  MapInteractionDeadlineEntry set_timing_deadline_default_set_deadline;
  MapInteractionReceiverEntry refresh_map_state;
  MapInteractionMoveEntry move_map_camera;
  MapInteractionWaitEntry wait_for_timing;
};

MapInteractionStateDependencies&
map_interaction_state_dependencies() noexcept;
void reset_map_interaction_state_dependencies() noexcept;

// Native function 0x00454709. Detect the four native viewport edge bands,
// combine simultaneous directions, publish the cursor and global edge state,
// advance the map camera by one or eight cells according to the interaction
// code, and wait two timing ticks after a real edge scroll.
std::int32_t __fastcall update_map_interaction_state(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
