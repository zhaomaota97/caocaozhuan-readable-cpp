#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogNavigationGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogNavigationMessageEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept;
using ActionDialogNavigationNotifyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::int16_t code, void* window) noexcept;

struct ActionDialogNavigationDependencies {
  ActionDialogNavigationGetItemEntry get_dialog_item;
  ActionDialogNavigationMessageEntry send_message;
  ActionDialogNavigationNotifyEntry notify_selection_469ecb;
};

ActionDialogNavigationDependencies&
action_dialog_navigation_dependencies() noexcept;
void reset_action_dialog_navigation_dependencies() noexcept;

// Native function 0x00469ADC. Move list control 0x44A from its first visible
// item by the supplied signed delta, clamp below zero and at the list count,
// send LVM_SETITEMSTATE when changed, then notify 0x00469ECB with code 9.
void __fastcall scroll_action_dialog_selection_469adc(
    void* receiver, void* unused_edx, std::int32_t delta) noexcept;

}  // namespace caocao::native
