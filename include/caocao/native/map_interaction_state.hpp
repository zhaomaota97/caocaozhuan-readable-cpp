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
  MapInteractionInitializeEntry initialize_pair_45f710;
  MapInteractionCursorUpdateEntry update_cursor_454003;
  MapInteractionCopyEntry copy_coordinates_4065a0;
  MapInteractionClientRectangleEntry get_client_rectangle;
  MapInteractionPredicateEntry cursor_hit_test_47c156;
  MapInteractionStyleEntry update_cursor_style_42b81b;
  MapInteractionActiveWindowEntry get_active_window;
  MapInteractionQueryEntry interaction_code_42c56b;
  MapInteractionDeadlineEntry set_timing_deadline_403340;
  MapInteractionReceiverEntry refresh_map_state_453e32;
  MapInteractionMoveEntry move_map_camera_454b7e;
  MapInteractionWaitEntry wait_for_timing_42c4e0;
};

MapInteractionStateDependencies&
map_interaction_state_dependencies() noexcept;
void reset_map_interaction_state_dependencies() noexcept;

// Native function 0x00454709. Detect the four native viewport edge bands,
// combine simultaneous directions, publish the cursor and global edge state,
// advance the map camera by one or eight cells according to the interaction
// code, and wait two timing ticks after a real edge scroll.
std::int32_t __fastcall update_map_interaction_state_454709(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
