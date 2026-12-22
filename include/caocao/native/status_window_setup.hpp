#pragma once

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>

#include <cstdint>

namespace caocao::native {

using StatusWindowShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using StatusWindowRedrawEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle, void* region,
    std::uint32_t flags) noexcept;
using StatusWindowDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using StatusWindowWaitEntry = void(__cdecl*)() noexcept;
using StatusWindowRebuildEntry = std::uint32_t(__cdecl*)() noexcept;
using StatusWindowEndDialogEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;
using StatusWindowInitializeSurfaceEntry = void*(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using StatusWindowLoadSurfaceEntry = bool(__fastcall*)(
    void* surface, void* unused_edx, void* module,
    std::uint32_t resource_id) noexcept;
using StatusWindowRefreshSurfaceEntry = void*(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using StatusWindowDetachSurfaceEntry = std::uint32_t(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using StatusWindowDestroySurfaceEntry = void(__fastcall*)(
    void* surface, void* unused_edx) noexcept;
using StatusWindowGetItemEntry = void*(__stdcall*)(void* window,
                                                   int identifier) noexcept;
using StatusWindowDeleteObjectEntry = std::int32_t(__stdcall*)(
    void* object) noexcept;
using StatusWindowSetClassLongEntry = std::int32_t(__stdcall*)(
    void* window, int index, std::int32_t value) noexcept;
using StatusWindowSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
using StatusWindowHandleGetEntry = std::uint32_t(__cdecl*)(
    std::uint32_t slot) noexcept;
using StatusWindowHandleStoreEntry = void(__cdecl*)(
    std::uint32_t slot, std::uint32_t value) noexcept;
using StatusWindowClassStyleEntry = std::uint32_t(__cdecl*)() noexcept;
using StatusWindowFlagEntry = std::uint32_t(__fastcall*)(
    void* status, void* unused_edx, std::uint32_t index) noexcept;
using StatusWindowOwnerDrawEntry = void(__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    void* parameters, std::int32_t* rectangle) noexcept;
using StatusWindowContentEntry = void(__fastcall*)(
    void* content, void* unused_edx, std::uint32_t slot, void* window,
    std::uint32_t command) noexcept;
using StatusWindowBitmapEntry = std::uint32_t(__cdecl*)(
    std::uint32_t resource_id) noexcept;

struct StatusWindowDependencies {
  CreateDialogParamAEntry create_dialog_4862b0;
  PeekWindowMessageEntry peek_message_4862ac;
  MoveWindowEntry move_window_4862bc;
  StatusWindowShowEntry show_window_4862e0;
  StatusWindowRedrawEntry redraw_window_4862b4;
  StatusWindowDeadlineEntry set_deadline_403340;
  StatusWindowWaitEntry wait_42c4e0;
  StatusWindowRebuildEntry rebuild_action_table_4768c0;
  StatusWindowEndDialogEntry end_dialog_4862d4;
  StatusWindowInitializeSurfaceEntry initialize_surface_40b830;
  StatusWindowLoadSurfaceEntry load_surface_40971d;
  StatusWindowRefreshSurfaceEntry refresh_surface_40a51c;
  StatusWindowDetachSurfaceEntry detach_surface_4096f2;
  StatusWindowDestroySurfaceEntry destroy_surface_40b890;
  StatusWindowGetItemEntry get_item;
  StatusWindowDeleteObjectEntry delete_object;
  StatusWindowSetClassLongEntry set_class_long;
  StatusWindowSendMessageEntry send_message;
  StatusWindowHandleGetEntry get_handle;
  StatusWindowHandleStoreEntry store_handle;
  StatusWindowClassStyleEntry class_style;
  StatusWindowFlagEntry status_window_flag_is_clear;
  StatusWindowOwnerDrawEntry status_window_owner_draw_default;
  StatusWindowContentEntry status_window_draw_content;
  StatusWindowBitmapEntry status_window_load_bitmap;
};

StatusWindowDependencies& status_window_dependencies() noexcept;
void reset_status_window_dependencies() noexcept;

// Native function 0x00419EED. Drain one native message range from the fixed
// parent window with PM_REMOVE, continuing while PeekMessageA returns nonzero.
void __cdecl drain_status_window_messages_419eed(
    std::uint32_t first, std::uint32_t last) noexcept;

// Native function 0x00419EC4. Drain message ranges 0x200..0x209 and
// 0x100..0x108 in that order.
void __cdecl drain_status_window_message_classes_419ec4() noexcept;

// Native function 0x00419F22. Place one of four 50x50 status windows at the
// native x/y offsets around the supplied anchor. Selectors above three do
// nothing.
void __cdecl move_status_window_419f22(
    void* object, std::uint32_t unused0, std::uint32_t unused1,
    std::int32_t x, std::int32_t y, std::uint32_t selector) noexcept;

// Native function 0x00419D22. Arm the four status handles, create missing
// dialogs, drain their pending message classes, place/show/redraw all four,
// optionally wait after each child, rebuild the action table and clear the
// object's low status bits.
void __fastcall initialize_status_windows_419d22(
    void* object, void* unused_edx, std::int32_t wait_after_each) noexcept;

// Native function 0x00419FE2. End all four status dialogs in slot order with
// result zero, clearing each handle only after the corresponding EndDialog call.
void __fastcall close_status_dialogs_419fe2(
    void* object, void* unused_edx) noexcept;

// Native function 0x004196CC. Build a temporary bitmap surface, load the
// requested resource through the program instance, rebuild its bitmap, detach
// the resulting GDI handle, destroy the temporary surface and return the
// detached handle.
std::uint32_t __cdecl load_status_window_bitmap_4196cc(
    std::uint32_t resource_id) noexcept;

// Native window procedures 0x00419C05, 0x004195AF, 0x004199CB and 0x00419AE8.
// Handle child placement/destruction, bitmap resource initialization, command
// forwarding, active-status owner drawing, and always return zero.
std::uintptr_t __stdcall status_window_proc_155(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
std::uintptr_t __stdcall status_window_proc_156(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
std::uintptr_t __stdcall status_window_proc_157(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;
std::uintptr_t __stdcall status_window_proc_158(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
