#pragma once

#include <cstdint>

namespace caocao::native {

using PauseTransitionResourceConstructEntry = void*(__fastcall*)(void*, void*) noexcept;
using PauseTransitionResourceDestroyEntry = std::uint32_t(__fastcall*)(void*) noexcept;
using PauseTransitionResourceCloseEntry = std::uint32_t(__fastcall*)(void*) noexcept;
using PauseTransitionFrameEntry = void(__cdecl*)() noexcept;
using PauseTransitionSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using PauseTransitionLineEntry = void(__cdecl*)(
    std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2,
    std::uint32_t pattern_bits) noexcept;
using PauseTransitionBackgroundEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style, std::uint32_t mode) noexcept;
using PauseTransitionRecordEntry = void(__fastcall*)(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t shade) noexcept;
using PauseTransitionPanelEntry = void(__fastcall*)(
    void* receiver, void*, std::uint32_t side,
    std::uint32_t state) noexcept;
using PauseTransitionLabelEntry = void(__fastcall*)(void*, void*) noexcept;
using PauseTransitionAudioEntry = std::uint32_t(__fastcall*)(
    void* receiver, void*, std::uint32_t track) noexcept;
using PauseTransitionDeadlineEntry = void(__fastcall*)(
    void* timing, void*, std::uint32_t amount) noexcept;
using PauseTransitionWaitEntry = void(__cdecl*)() noexcept;
using PauseTransitionResourceLoadEntry = bool(__fastcall*)(
    void* resource, void*, const char* path) noexcept;
using PauseTransitionResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept;
using PauseTransitionContainerEntry = std::uint32_t(__fastcall*)(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using PauseTransitionBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;

struct DialogPauseTransitionDependencies {
  PauseTransitionResourceConstructEntry construct_resource;
  PauseTransitionResourceCloseEntry close_resource;
  PauseTransitionResourceDestroyEntry destroy_resource;
  PauseTransitionFrameEntry retain_frame;
  PauseTransitionFrameEntry release_frame;
  PauseTransitionBackgroundEntry draw_background;
  PauseTransitionSurfaceEntry configure_primary_surface;
  PauseTransitionLineEntry draw_line;
  PauseTransitionAudioEntry forward_audio;
  PauseTransitionDeadlineEntry set_deadline;
  PauseTransitionWaitEntry wait_for_deadline;
  PauseTransitionRecordEntry draw_record;
  PauseTransitionPanelEntry draw_panel;
  PauseTransitionLabelEntry draw_centered_label;
  PauseTransitionResourceLoadEntry load_resource;
  PauseTransitionContainerEntry lookup_container;
  PauseTransitionResourceDecodeEntry decode_resource;
  PauseTransitionBitmapEntry draw_bitmap;
  PauseTransitionBitmapEntry capture_bitmap;
};

DialogPauseTransitionDependencies&
dialog_pause_transition_dependencies() noexcept;
void reset_dialog_pause_transition_dependencies() noexcept;

// Native function 0x004486F4. Render the dialog-pause transition: two border
// passes, background/front card and panel sequence, centered pause label,
// decoded LOGO.E5 backdrop, final unshaded card pair and lower capture strip.
void __fastcall run_dialog_pause_transition(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
