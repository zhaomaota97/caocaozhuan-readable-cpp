#pragma once

#include <cstdint>

namespace caocao::native {

struct MapPhaseRectangle {
  std::int32_t left{0};
  std::int32_t top{0};
  std::int32_t right{0};
  std::int32_t bottom{0};
};

using MapPhaseMethodValueEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using MapPhaseNoArgEntry = void(__cdecl*)() noexcept;
using MapPhaseScrollEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept;
using MapPhaseClientRectEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using MapPhaseOffsetTextEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;
using MapPhaseConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using MapPhaseDrawTextEntry = void(__cdecl*)(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept;
using MapPhaseDeadlineEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t amount) noexcept;
using MapPhaseClearUnitEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mask) noexcept;
using MapPhaseRenderEntry = void(__fastcall*)(
    void* state, void* unused_edx) noexcept;
using MapPhaseCameraEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using MapPhaseFormatEntry = void(__cdecl*)(
    char* output, std::uint32_t stage,
    std::uint8_t maximum_stage) noexcept;

struct MapPhaseTransitionDependencies {
  MapPhaseMethodValueEntry initialize_checkerboard_451cea;
  MapPhaseNoArgEntry pump_messages_47eac4;
  MapPhaseScrollEntry refresh_map_column_453b48;
  MapPhaseClientRectEntry get_client_rectangle;
  MapPhaseNoArgEntry retain_frame_41e5db;
  MapPhaseOffsetTextEntry render_offset_text_41ecf8;
  MapPhaseConfigureSurfaceEntry configure_surface_47d239;
  MapPhaseDrawTextEntry draw_text_41e9b4;
  MapPhaseNoArgEntry release_frame_41e5f6;
  MapPhaseDeadlineEntry set_deadline_403340;
  MapPhaseNoArgEntry wait_for_deadline_42c4e0;
  MapPhaseClearUnitEntry clear_unit_action_406690;
  MapPhaseRenderEntry render_map_44a88a;
  MapPhaseCameraEntry restore_camera_451dab;
  MapPhaseFormatEntry format_stage_title;
};

MapPhaseTransitionDependencies& map_phase_transition_dependencies() noexcept;
void reset_map_phase_transition_dependencies() noexcept;

// Native function 0x0044AC28. Render the friendly/enemy stage transition from
// the camera grid origin, scroll the map in the caller-selected direction, draw
// the stage label and, on the friendly path, the round label, clear unit action
// mask six unless suppressed, rebuild the map, restore the camera and replay
// the same scroll in the same direction through the restored map.
void __fastcall render_map_phase_transition_44ac28(
    void* state, void*, std::uint8_t stage, std::int32_t enemy_phase,
    std::int32_t preserve_units) noexcept;

}  // namespace caocao::native
