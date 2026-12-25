#pragma once

#include <cstdint>

namespace caocao::native {

struct RichEditLinePoint {
  std::int32_t first;
  std::int32_t second;
  std::uint32_t flags;
};

struct RichEditRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct RichEditDrawTextParameters {
  std::uint32_t size;
  std::int32_t tab_length;
  std::int32_t left_margin;
  std::int32_t right_margin;
  std::uint32_t trailing_spaces;
};

using RichEditNavigationSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using RichEditPlayForcedSoundEntry = void(__fastcall*)(
    void* fixed_sound_state, void* unused_edx, std::int32_t sound) noexcept;
using RichEditDrawFrameEntry = void(__cdecl*)(
    void* device_context, void* window, void* rectangle,
    std::uint32_t flags, void* clip) noexcept;
using RichEditAlternateModeEntry = std::uint32_t(__cdecl*)() noexcept;
using RichEditSystemColorEntry = std::uint32_t(__stdcall*)(
    std::int32_t index) noexcept;
using RichEditDrawTextEntry = std::uint32_t(__cdecl*)(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t flags, std::uint32_t color, void* rectangle,
    void* parameters, std::int32_t shadow) noexcept;

struct RichEditNavigationDependencies {
  RichEditNavigationSendMessageEntry send_message;
  RichEditPlayForcedSoundEntry play_forced_sound;
  RichEditDrawFrameEntry draw_frame;
  RichEditAlternateModeEntry alternate_mode;
  RichEditSystemColorEntry get_system_color;
  RichEditDrawTextEntry draw_text;
};

RichEditNavigationDependencies& rich_edit_navigation_dependencies() noexcept;
void reset_rich_edit_navigation_dependencies() noexcept;

// Install the readable rich-edit mouse navigator only when the action dialog is
// about to create its settings pages. The same class also participates in the
// startup sequence, where replacing the slot eagerly changes unrelated setup.
bool install_rich_edit_mouse_navigation_vtable() noexcept;

// Handle draw item id 100 by querying line data,
// mapping its low style bits to the native RichEdit draw flags, painting the
// line frame and then drawing the text with the global-mode shadow selector.
std::int32_t __fastcall draw_rich_edit_control_line(
    void* object, void* unused_edx, const void* draw_item) noexcept;

// For every native line, query its metrics, clear
// bit 0x4000 and set bit 0x8000 in the line flag dword, then submit the changed
// structure through rich-edit message 0x1204.
void __fastcall format_rich_edit_lines(void* object) noexcept;

// Ask the rich-edit control to transform the
// supplied point, then scan its line metrics and replace the first coordinate
// with the centre of the matching line. Return -1 when transformed data is
// marked non-selectable or no line contains the coordinate.
std::int32_t __fastcall select_rich_edit_line(
    void* object, void* unused_edx, RichEditLinePoint* point) noexcept;

// Handle the native move/button message subset,
// remap its packed client coordinates through select_rich_edit_line, play sound zero for
// a left-button hit, and otherwise dispatch through vtable offsets +0x08 or
// +0x04 in the original order.
std::int32_t __fastcall dispatch_rich_edit_mouse_message(
    void* object, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

}  // namespace caocao::native
