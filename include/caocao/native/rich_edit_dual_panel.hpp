#pragma once

#include <cstdint>

namespace caocao::native {

using DualPanelCenterEntry = void (__cdecl*)(void* window, void* anchor) noexcept;
using DualPanelGetDlgItemEntry = void* (__stdcall*)(void* window,
                                                    std::int32_t id) noexcept;
using DualPanelTrackerEntry = void (__fastcall*)(void* holder, void* unused_edx,
                                                std::uint32_t window) noexcept;
using DualPanelFormatEntry = std::int32_t (__cdecl*)(char* output,
                                                    std::uint32_t index) noexcept;
using DualPanelSendMessageEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using DualPanelModeSwitchEntry = void (__fastcall*)(void* receiver,
                                                   void* unused_edx,
                                                   std::uint32_t mode) noexcept;

struct DualPanelDependencies {
  DualPanelCenterEntry center_window;
  DualPanelGetDlgItemEntry get_dlg_item;
  DualPanelTrackerEntry install_tracker;
  DualPanelFormatEntry format_item;
  DualPanelSendMessageEntry send_message;
  DualPanelModeSwitchEntry switch_mode;
};

DualPanelDependencies& dual_panel_dependencies() noexcept;
void reset_dual_panel_dependencies() noexcept;

// Native function 0x0046EC96. Center the dialog, bind editor controls 0x402 and
// 0x403 through their WM_INITDIALOG messages, attach control 0x405 to the
// receiver tracker at +0x0C, send two formatted list entries followed by
// message 0x130C, then switch the rich-edit mode to low byte zero.
void __fastcall initialize_dual_panel_dialog_46ec96(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
