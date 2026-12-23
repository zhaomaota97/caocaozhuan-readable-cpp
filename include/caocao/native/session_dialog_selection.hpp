#pragma once

#include <cstdint>

namespace caocao::native {

struct SessionDialogPoint {
  std::int32_t x;
  std::int32_t y;
};

struct SessionDialogRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using SessionDialogVoidEntry = void(__fastcall*)(void* object, void*) noexcept;
using SessionDialogIndexedEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t index) noexcept;
using SessionDialogIndexedReadEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::uint32_t index) noexcept;
using SessionDialogIndexedWriteEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t index, std::uint32_t value) noexcept;
using SessionDialogIndexedByteReadEntry = std::uint8_t(__fastcall*)(
    void* object, void*, std::uint32_t value) noexcept;
using SessionDialogDrawableEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::uint32_t index) noexcept;
using SessionDialogPredicateEntry = std::uint32_t(__fastcall*)(
    void* object, void*) noexcept;
using SessionDialogHitEntry = std::uint8_t(__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept;
using SessionDialogRecordTextEntry = const char*(__fastcall*)(
    void* record, void*) noexcept;
using SessionDialogStringLengthEntry = int(__cdecl*)(const char*) noexcept;
using SessionDialogSurfaceEntry = void(__cdecl*)(std::uint32_t surface) noexcept;
using SessionDialogTextValueEntry = void(__fastcall*)(
    void* renderer, void*, std::uint32_t value) noexcept;
using SessionDialogMoveTextEntry = void(__fastcall*)(
    void* renderer, void*, std::int32_t x, std::int32_t y) noexcept;
using SessionDialogDrawTextEntry = void(__cdecl*)(
    void* renderer, const char* text) noexcept;
using SessionDialogSoundEntry = void(__fastcall*)(
    void* receiver, void*, std::uint32_t sound, std::uint32_t reset) noexcept;
using SessionDialogSubtractEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using SessionDialogCursorEntry = int(__stdcall*)(SessionDialogPoint*) noexcept;
using SessionDialogRectangleEntry = int(__stdcall*)(
    void* window, SessionDialogRectangle*) noexcept;
using SessionDialogClientPointEntry = int(__stdcall*)(
    void* window, SessionDialogPoint*) noexcept;
using SessionDialogItemEntry = void*(__stdcall*)(void* window, int item) noexcept;
using SessionDialogEnableEntry = int(__stdcall*)(void* window, int enable) noexcept;

struct SessionDialogSelectionDependencies {
  void* text_renderer;
  void* sound_receiver;
  void* dialog_window;
  void* grid_window;
  SessionDialogIndexedEntry render_item;
  SessionDialogVoidEntry refresh_details;
  SessionDialogDrawableEntry drawable_column;
  SessionDialogDrawableEntry drawable_row;
  SessionDialogRecordTextEntry record_text;
  SessionDialogStringLengthEntry string_length;
  SessionDialogSurfaceEntry select_surface;
  SessionDialogTextValueEntry set_text_surface_state;
  SessionDialogTextValueEntry set_text_shadow_enabled;
  SessionDialogTextValueEntry set_text_surface_color;
  SessionDialogTextValueEntry set_text_shadow_index;
  SessionDialogTextValueEntry set_text_tail_color;
  SessionDialogMoveTextEntry move_text;
  SessionDialogDrawTextEntry draw_text;
  SessionDialogIndexedReadEntry read_indexed_value;
  SessionDialogIndexedWriteEntry write_indexed_value;
  SessionDialogIndexedByteReadEntry find_indexed_byte;
  SessionDialogSubtractEntry subtract_u32;
  SessionDialogSoundEntry play_sound;
  SessionDialogIndexedEntry draw_unit;
  SessionDialogIndexedEntry draw_unit_with_overlay;
  SessionDialogVoidEntry update_status;
  SessionDialogPredicateEntry can_grow;
  SessionDialogHitEntry hit_test;
  SessionDialogHitEntry grid_hit_test;
  SessionDialogIndexedEntry apply_selection;
  SessionDialogCursorEntry get_cursor_position;
  SessionDialogRectangleEntry get_window_rectangle;
  SessionDialogClientPointEntry screen_to_client;
  SessionDialogItemEntry get_dialog_item;
  SessionDialogEnableEntry enable_window;
};

SessionDialogSelectionDependencies&
session_dialog_selection_dependencies() noexcept;
void reset_session_dialog_selection_dependencies() noexcept;

// Apply a dialog selection exactly as 0x0045CAE9: render the departing item,
// handle the 0xFF sentinel, refresh in-range selections, or draw an
// out-of-range action record before publishing the new selection.
void __fastcall apply_session_dialog_selection(
    void* dialog, void*, std::uint32_t selection) noexcept;

// Toggle one selected-list entry and then refresh hover and the confirmation
// control exactly as 0x0045D85D.
void __fastcall toggle_session_dialog_selection(
    void* dialog, void*, std::uint32_t selection) noexcept;

}  // namespace caocao::native
