#pragma once

#include <cstdint>

namespace caocao::native {

struct BattleStatusWindowRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct BattleStatusWindowPoint {
  std::int32_t x;
  std::int32_t y;
};

using BattleStatusWindowSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using BattleStatusWindowShowScrollBarEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t bar, std::int32_t show) noexcept;
using BattleStatusWindowGetRectangleEntry = std::int32_t(__stdcall*)(
    void* window, BattleStatusWindowRectangle* rectangle) noexcept;
using BattleStatusWindowSetPositionEntry = std::int32_t(__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using BattleStatusWindowGetDialogItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t item) noexcept;
using BattleStatusWindowPointEntry = std::int32_t(__stdcall*)(
    void* window, BattleStatusWindowPoint* point) noexcept;
using BattleStatusWindowParentEntry = void*(__stdcall*)(void* window) noexcept;
using BattleStatusWindowCoordinatesEntry = void*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleStatusWindowFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct BattleStatusWindowLayoutDependencies {
  BattleStatusWindowSendMessageEntry send_message;
  BattleStatusWindowShowScrollBarEntry show_scroll_bar;
  BattleStatusWindowGetRectangleEntry get_client_rectangle;
  BattleStatusWindowGetRectangleEntry get_window_rectangle;
  BattleStatusWindowSetPositionEntry set_window_position;
  BattleStatusWindowGetDialogItemEntry get_dialog_item;
  BattleStatusWindowPointEntry screen_to_client;
  BattleStatusWindowPointEntry client_to_screen;
  BattleStatusWindowParentEntry get_parent;
  BattleStatusWindowCoordinatesEntry unit_coordinates;
  BattleStatusWindowFieldEntry map_origin_x;
  BattleStatusWindowFieldEntry map_grid_x;
  BattleStatusWindowFieldEntry map_origin_y;
  BattleStatusWindowFieldEntry map_grid_y;
  BattleStatusWindowFieldEntry screen_width;
  BattleStatusWindowFieldEntry screen_height;
};

BattleStatusWindowLayoutDependencies&
battle_status_window_layout_dependencies() noexcept;
void reset_battle_status_window_layout_dependencies() noexcept;

// Resize the native battle-status dialog and control from the item rectangle,
// row count and row height, then position the dialog around the selected unit
// was mapped screen cell. The returned 64-bit value contains the width delta in
// the low dword and height delta in the high dword, matching cdecl EDX:EAX.
std::uint64_t __cdecl layout_battle_status_window(
    void* unit_record, void* main_window, void* list_window) noexcept;

}  // namespace caocao::native
