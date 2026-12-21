#pragma once

#include <cstdint>

namespace caocao::native {

using ModalInitFieldEntry = std::uint32_t (__fastcall*)(void* object,
                                                        void* unused_edx) noexcept;
using ModalInitSetDlgItemIntEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ModalInitGetDlgItemEntry = void* (__stdcall*)(
    void* window, std::int32_t identifier) noexcept;
using ModalInitTrackerEntry = void (__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t window) noexcept;
using ModalInitLayoutEntry = void (__cdecl*)(
    void* window, const char* const* texts,
    const void* const* child_windows) noexcept;
using ModalInitSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ModalInitEnableWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t enable) noexcept;
using ModalInitShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ModalInitInsertActionEntry = bool (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t action_index,
    const void* action_record) noexcept;
using ModalInitGetSystemMenuEntry = void* (__stdcall*)(
    void* window, std::int32_t revert) noexcept;
using ModalInitEnableMenuItemEntry = std::int32_t (__stdcall*)(
    void* menu, std::uint32_t item, std::uint32_t enable) noexcept;
using ModalInitGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using ModalInitCenterEntry = void (__cdecl*)(
    void* window, void* anchor) noexcept;

struct RichEditModalInitializationDependencies {
  ModalInitFieldEntry read_field;
  ModalInitSetDlgItemIntEntry set_dlg_item_int;
  ModalInitGetDlgItemEntry get_dlg_item;
  ModalInitTrackerEntry install_tracker;
  ModalInitLayoutEntry layout_columns;
  ModalInitSendMessageEntry send_message;
  ModalInitEnableWindowEntry enable_window;
  ModalInitShowWindowEntry show_window;
  ModalInitInsertActionEntry insert_action;
  ModalInitGetSystemMenuEntry get_system_menu;
  ModalInitEnableMenuItemEntry enable_menu_item;
  ModalInitGetParentEntry get_parent;
  ModalInitCenterEntry center_window;
};

RichEditModalInitializationDependencies&
rich_edit_modal_initialization_dependencies() noexcept;
void reset_rich_edit_modal_initialization_dependencies() noexcept;

// Native function 0x0046F161. Populate integer control 0x475 from fixed state
// +0x0C, attach control 0x56E to the tracker at receiver +0x6A8, lay out
// controls 0x5B1/0x3EB, disable and hide the former list while showing the
// latter, initialize the embedded editor at receiver +0x14, insert receiver
// +0x0C as action zero, disable control 2, remove the system close command and
// center the dialog over its parent.
void __fastcall initialize_rich_edit_modal_46f161(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
