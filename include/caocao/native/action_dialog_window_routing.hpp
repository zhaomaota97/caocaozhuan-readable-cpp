#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogRoutingInitializerEntry = void (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogRoutingChildEntry = std::int32_t (__fastcall*)(
    void* subobject, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, void* lparam) noexcept;
using ActionDialogRoutingStoreEntry = void (__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t value) noexcept;
using ActionDialogRoutingToggleEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept;
using ActionDialogRoutingSendEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionDialogRoutingEndEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t result) noexcept;

struct ActionDialogWindowRoutingDependencies {
  ActionDialogRoutingInitializerEntry initialize_action_dialog_window_routing_dependencies;
  ActionDialogRoutingChildEntry dispatch_primary;
  ActionDialogRoutingChildEntry dispatch_secondary;
  ActionDialogRoutingStoreEntry store_action_dialog_constructor_dependencies_slot_1;
  ActionDialogRoutingToggleEntry toggle_route_action_dialog_window_message;
  ActionDialogRoutingSendEntry send_message;
  ActionDialogRoutingEndEntry end_dialog;
};

ActionDialogWindowRoutingDependencies&
action_dialog_window_routing_dependencies() noexcept;
void reset_action_dialog_window_routing_dependencies() noexcept;

// Native function 0x0046B7CE. Handle initialization by linking the two primary
// subobjects and selecting mode zero, otherwise dispatch both child message
// procedures in order. Handle the device-change notification only for marker
// 0xFFFFFDD9 and close on WM_COMMAND id 2 using the low word of wParam.
std::uint32_t __fastcall route_action_dialog_window_message(
    void* receiver, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, void* lparam) noexcept;

}  // namespace caocao::native
