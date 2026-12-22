#pragma once

#include <cstdint>

namespace caocao::native {

struct TextLayoutCursor;

using PauseSelectionFrameEntry = void(__cdecl*)() noexcept;
using PauseSelectionRenderOffsetEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;
using PauseSelectionConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using PauseSelectionDrawTextEntry = void(__cdecl*)(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text,
    std::uint32_t center_horizontal, std::uint32_t top_left,
    std::uint32_t length) noexcept;
using PauseSelectionCopyNondigitsEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using PauseSelectionStringLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using PauseSelectionSurfaceSetterEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using PauseSelectionMoveEntry = void(__fastcall*)(
    TextLayoutCursor* surface, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using PauseSelectionStatusEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t highlighted) noexcept;

struct DialogPauseSelectionDependencies {
  PauseSelectionFrameEntry retain_frame;
  PauseSelectionFrameEntry release_frame;
  PauseSelectionRenderOffsetEntry render_offset;
  PauseSelectionConfigureEntry configure_surface;
  PauseSelectionDrawTextEntry draw_text;
  PauseSelectionCopyNondigitsEntry copy_nondigits;
  PauseSelectionStringLengthEntry string_length;
  PauseSelectionSurfaceSetterEntry set_surface_state;
  PauseSelectionSurfaceSetterEntry set_shadow_enabled;
  PauseSelectionSurfaceSetterEntry set_color;
  PauseSelectionSurfaceSetterEntry set_tail_color;
  PauseSelectionMoveEntry move_text;
  PauseSelectionStatusEntry render_status;
};

DialogPauseSelectionDependencies&
dialog_pause_selection_dependencies() noexcept;
void reset_dialog_pause_selection_dependencies() noexcept;

// Native function 0x00443534. Center the fixed 0x40-square VS marker in the
// receiver's rectangle with unsigned half-extents, draw its three shadow
// passes and selected strip, then draw the marker on the configured surface.
void __fastcall draw_dialog_pause_position_marker(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00443773. Draw a pause side record at its state-zero
// rectangle, or position and draw the selected action status at state time.
void __fastcall draw_dialog_pause_selection(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t state) noexcept;

}  // namespace caocao::native
