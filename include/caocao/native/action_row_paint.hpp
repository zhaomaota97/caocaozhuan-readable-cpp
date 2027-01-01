#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct ActionRowPaintState {
  std::uint32_t initialized = 0;
  alignas(4) std::array<std::uint8_t, 0x10cU * 4U> resources{};
};

using ActionRowPaintInitializeResourceEntry = void (__fastcall*)(
    void* resource, void* unused_edx, std::uint32_t width,
    std::uint32_t height) noexcept;
using ActionRowPaintRegisterCleanupEntry = std::int32_t (__cdecl*)(
    std::uint32_t callback) noexcept;
using ActionRowPaintQueryRectangleEntry = std::intptr_t (__fastcall*)(
    void* object, void* unused_edx, void* rectangle) noexcept;
using ActionRowPaintQueryCountEntry = std::intptr_t (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionRowPaintTiledBackgroundEntry = std::uint32_t (__cdecl*)(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept;
using ActionRowPaintGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, int index) noexcept;
using ActionRowPaintGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using ActionRowPaintCoordinateEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t* point) noexcept;
using ActionRowPaintCreateBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using ActionRowPaintFillRectangleEntry = std::int32_t (__stdcall*)(
    void* device_context, const std::int32_t* rectangle,
    void* brush) noexcept;
using ActionRowPaintDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using ActionRowPaintCreatePenEntry = void* (__stdcall*)(
    std::int32_t style, std::int32_t width, std::uint32_t color) noexcept;
using ActionRowPaintSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using ActionRowPaintMoveToEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    std::int32_t* previous) noexcept;
using ActionRowPaintLineToEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y) noexcept;
using ActionRowPaintSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionRowPaintDependencies {
  ActionRowPaintState* state;
  ActionRowPaintInitializeResourceEntry initialize_resource;
  ActionRowPaintRegisterCleanupEntry register_cleanup;
  ActionRowPaintQueryRectangleEntry query_rectangle;
  ActionRowPaintQueryCountEntry query_item_count;
  ActionRowPaintTiledBackgroundEntry draw_tiled_background;
  ActionRowPaintGetWindowLongEntry get_window_long;
  ActionRowPaintGetParentEntry get_parent;
  ActionRowPaintCoordinateEntry client_to_screen;
  ActionRowPaintCoordinateEntry screen_to_client;
  ActionRowPaintCreateBrushEntry create_solid_brush;
  ActionRowPaintFillRectangleEntry fill_rectangle;
  ActionRowPaintDeleteObjectEntry delete_object;
  ActionRowPaintCreatePenEntry create_pen;
  ActionRowPaintSelectObjectEntry select_object;
  ActionRowPaintMoveToEntry move_to;
  ActionRowPaintLineToEntry line_to;
  ActionRowPaintSendMessageEntry send_message;
};

ActionRowPaintDependencies& action_row_paint_dependencies() noexcept;
void reset_action_row_paint_dependencies() noexcept;
ActionRowPaintState& action_row_paint_state() noexcept;
std::uint32_t& action_row_paint_initialized_storage() noexcept;
std::uint8_t* action_row_paint_resources_storage() noexcept;

// Paint one action-list row beneath an owner-drawn item. Initialize the four
// fixed 2-by-5 tile resources once, convert the control origin into the
// top-level window, select the requested row's resource and rectangle, fill a
// background only when tiling fails, then draw the column separators with the
// white and grey pens while preserving the previous GDI pen.
void __fastcall paint_action_row_background(
    void* object, void* device_context, std::int32_t row_index,
    std::uint32_t row_color) noexcept;

}  // namespace caocao::native
