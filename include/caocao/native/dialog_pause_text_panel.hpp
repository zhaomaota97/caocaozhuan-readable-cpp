#pragma once

#include <cstdint>

namespace caocao::native {

using DialogPauseTextLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using DialogPauseTextDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using DialogPauseTextConfigureEntry = void(__cdecl*)(
    std::uint32_t surface, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using DialogPauseTextFrameEntry = void(__cdecl*)() noexcept;
using DialogPauseTextRectangleEntry = void(__cdecl*)(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::int32_t mode) noexcept;
using DialogPauseTextMessageEntry = std::uint32_t(__cdecl*)() noexcept;
using DialogPauseTextStateEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t value) noexcept;
using DialogPauseTextRenderEntry = std::int32_t(__cdecl*)(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept;
using DialogPauseTextCursorEntry = void(__fastcall*)(void*) noexcept;
using DialogPauseTextDelayEntry = void(__cdecl*)(
    std::int32_t iterations) noexcept;
using DialogPauseTextModeEntry = std::uint8_t(__fastcall*)(
    const void* state, void* unused_edx) noexcept;

struct DialogPauseTextPanelDependencies {
  DialogPauseTextLookupEntry lookup_container;
  DialogPauseTextDrawEntry draw_bitmap;
  DialogPauseTextConfigureEntry configure_surface;
  DialogPauseTextFrameEntry retain_frame;
  DialogPauseTextFrameEntry release_frame;
  DialogPauseTextRectangleEntry draw_rectangle;
  DialogPauseTextMessageEntry send_window_message;
  DialogPauseTextStateEntry set_text_state;
  DialogPauseTextStateEntry set_text_color;
  DialogPauseTextRenderEntry render_text;
  DialogPauseTextCursorEntry show_cursor;
  DialogPauseTextDelayEntry delay;
  DialogPauseTextModeEntry action_mode;
};

DialogPauseTextPanelDependencies&
dialog_pause_text_panel_dependencies() noexcept;
void reset_dialog_pause_text_panel_dependencies() noexcept;

// Native function 0x004431AF. Restore the selected pause strip or draw its
// icon frame and up to three 0x14-spaced text rows per interaction page,
// polling the fixed cursor tracker and applying the native mode delays.
void __fastcall draw_dialog_pause_text_panel(
    void* receiver, void* unused_edx, std::uint32_t side,
    const std::uint16_t* text, std::uint32_t use_action_mode) noexcept;

}  // namespace caocao::native
