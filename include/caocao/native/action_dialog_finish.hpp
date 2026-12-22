#pragma once

#include <caocao/native/window_client_rectangle.hpp>

#include <cstdint>

namespace caocao::native {

using ActionDialogFinishGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogFinishAttachEntry = void(__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t window) noexcept;
using ActionDialogFinishStateEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionDialogFinishImageListEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t image_list) noexcept;
using ActionDialogFinishGlobalEntry = std::uint32_t(__cdecl*)(
    std::uint32_t address) noexcept;
using ActionDialogFinishSetParentEntry = void*(__stdcall*)(
    void* child, void* parent) noexcept;
using ActionDialogFinishRectangleEntry = std::int32_t(__cdecl*)(
    void* window, NativeClientRectangle* rectangle) noexcept;
using ActionDialogFinishSetWindowPosEntry = std::int32_t(__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using ActionDialogFinishMoveWindowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;
using ActionDialogFinishShowWindowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogFinishRecordEntry = std::uint8_t(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionDialogFinishMessageEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept;
using ActionDialogFinishNotifyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t code,
    void* window) noexcept;
using ActionDialogFinishGetDcEntry = void*(__stdcall*)(void* window) noexcept;
using ActionDialogFinishDeviceCapsEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using ActionDialogFinishMulDivEntry = std::int32_t(__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ActionDialogFinishReleaseDcEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context) noexcept;

struct ActionDialogFinishDependencies {
  ActionDialogFinishGetItemEntry get_dialog_item;
  ActionDialogFinishAttachEntry attach_window_46280a;
  ActionDialogFinishStateEntry action_state_45f670;
  ActionDialogFinishImageListEntry set_image_list_46337d;
  ActionDialogFinishGlobalEntry read_global_u32;
  ActionDialogFinishSetParentEntry set_parent;
  ActionDialogFinishRectangleEntry client_rectangle_461b6a;
  ActionDialogFinishSetWindowPosEntry set_window_position;
  ActionDialogFinishMoveWindowEntry move_window;
  ActionDialogFinishShowWindowEntry show_window;
  ActionDialogFinishRecordEntry action_record_is_clear_41a190;
  ActionDialogFinishMessageEntry send_message;
  ActionDialogFinishNotifyEntry notify_selection_469ecb;
  ActionDialogFinishGetDcEntry get_device_context;
  ActionDialogFinishDeviceCapsEntry get_device_caps;
  ActionDialogFinishMulDivEntry multiply_divide;
  ActionDialogFinishReleaseDcEntry release_device_context;
};

ActionDialogFinishDependencies& action_dialog_finish_dependencies() noexcept;
void reset_action_dialog_finish_dependencies() noexcept;

// Native function 0x00469C60. Attach the three action-detail windows, place
// and show the fixed overlay, rebuild the 0xAE-record list, notify selection
// code nine, then install the native icon-derived list row height.
void __fastcall finish_action_dialog_469c60(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
