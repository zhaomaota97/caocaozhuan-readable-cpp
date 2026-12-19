#pragma once

#include <cstdint>

namespace caocao::native {

using SessionGetDialogItemEntry = void* (__stdcall*)(
    void* window, std::int32_t item) noexcept;
using SessionEnableWindowEntry = int (__stdcall*)(
    void* window, int enable) noexcept;
using SessionSendMessageEntry = std::uintptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
using SessionPointInRectangleEntry = int (__stdcall*)(
    const void* rectangle, std::int32_t x, std::int32_t y) noexcept;
using SessionFormatStatusTextEntry = int (__cdecl*)(
    char* buffer, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept;
using SessionSendDialogItemMessageEntry = std::uintptr_t (__stdcall*)(
    void* window, std::int32_t item, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;
using SessionSetCaptureEntry = void* (__stdcall*)(void* window) noexcept;
using SessionGetCaptureEntry = void* (__stdcall*)() noexcept;
using SessionNotifyHoverOwnerEntry = void (__cdecl*)(
    void* owner, std::uint32_t argument) noexcept;
using SessionRefreshHoverEntry = void (*)(void* object) noexcept;
using SessionActivateUnitEntry = void (__cdecl*)(std::uint32_t value) noexcept;
using SessionSetActiveWindowEntry = void* (__stdcall*)(void* window) noexcept;
using SessionBeginRenderEntry = void (__cdecl*)() noexcept;
using SessionEndRenderEntry = void (__cdecl*)() noexcept;
using SessionSelectSurfaceEntry = void (__cdecl*)(
    std::uint32_t surface) noexcept;
using SessionRenderSessionItemEntry = void (*)(
    void* object, std::uint32_t index) noexcept;
using SessionConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using SessionDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using SessionCaptureBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using SessionShadePaletteEntry = void (__cdecl*)(
    std::uint32_t width, std::int32_t height,
    const std::uint8_t* mask, const std::uint8_t* source,
    std::uint8_t* destination, std::uint8_t blend_amount,
    std::int32_t mode, const std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept;
using SessionMoveTextEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using SessionSetTextValueEntry = void (__cdecl*)(
    std::uint32_t value) noexcept;
using SessionDrawLevelEntry = void (__cdecl*)(
    const char* format, std::uint32_t level) noexcept;
using SessionDrawUnitNameEntry = void (__cdecl*)(
    const char* name) noexcept;

struct SessionDialogUiDependencies {
  SessionGetDialogItemEntry get_dialog_item;
  SessionEnableWindowEntry enable_window;
  SessionSendMessageEntry send_message;
  SessionPointInRectangleEntry point_in_rectangle;
  SessionFormatStatusTextEntry format_status_text;
  SessionSendDialogItemMessageEntry send_dialog_item_message;
  SessionSetCaptureEntry set_capture;
  SessionGetCaptureEntry get_capture;
  SessionNotifyHoverOwnerEntry notify_hover_owner;
  SessionRefreshHoverEntry refresh_hover;
  SessionActivateUnitEntry activate_unit;
  SessionSetActiveWindowEntry set_active_window;
  SessionBeginRenderEntry begin_render;
  SessionEndRenderEntry end_render;
  SessionSelectSurfaceEntry select_surface;
  SessionRenderSessionItemEntry render_session_item;
  SessionRenderSessionItemEntry refresh_session_unit;
  SessionConfigureSurfaceEntry configure_surface;
  SessionDrawBitmapEntry draw_bitmap;
  SessionCaptureBitmapEntry capture_bitmap;
  SessionShadePaletteEntry shade_palette;
  SessionMoveTextEntry move_text;
  SessionSetTextValueEntry set_text_surface_state;
  SessionSetTextValueEntry set_text_shadow_enabled;
  SessionSetTextValueEntry set_text_shadow_index;
  SessionSetTextValueEntry set_text_color;
  SessionSetTextValueEntry set_text_tail_color;
  SessionDrawLevelEntry draw_level;
  SessionDrawUnitNameEntry draw_unit_name;
  void* hover_window;
  void* active_window;
  const std::uint8_t* point_rectangles;
};

SessionDialogUiDependencies& session_dialog_ui_dependencies() noexcept;
void reset_session_dialog_ui_dependencies() noexcept;

void set_session_selection_45c085(
    void* object, std::uint8_t selection) noexcept;
void attach_session_dialog_window_45c528(
    void* object, void* window) noexcept;
void send_session_previous_command_45d275(void* object) noexcept;
void send_session_next_command_45d299(void* object) noexcept;
std::uint8_t session_hover_region_45df3c(const void* point) noexcept;
void update_session_status_text_45daa5(void* object) noexcept;
std::uint8_t enter_session_hover_45dfa6(
    void* object, const void* point) noexcept;
std::uint8_t track_session_hover_45e002(
    void* object, const void* point) noexcept;
void finalize_session_selection_45d7af(void* object) noexcept;
void render_session_items_45d217(void* object) noexcept;
void refresh_session_units_45ce20(void* object) noexcept;
void draw_session_unit_45cca0(void* object, std::uint32_t index) noexcept;
void draw_session_unit_with_overlay_45cd34(
    void* object, std::uint32_t index) noexcept;
void render_session_item_45ce6d(void* object, std::uint32_t item) noexcept;
void render_shaded_bitmap_43030e(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    std::uint8_t* source, std::uint8_t* destination,
    std::uint32_t ignored_mode, std::uint8_t blend_amount,
    std::int32_t mode, std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept;

}  // namespace caocao::native
