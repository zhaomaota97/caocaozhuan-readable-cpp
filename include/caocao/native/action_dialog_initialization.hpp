#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogInitCenterEntry = void(__cdecl*)(void* window, void* anchor) noexcept;
using ActionDialogInitQueryEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionDialogInitSetIntEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionDialogInitGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionDialogInitAttachEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* window) noexcept;
using ActionDialogInitConfigureEntry = void(__cdecl*)(
    void* window, const void* table, const void** handles) noexcept;
using ActionDialogInitSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionDialogInitializationDependencies {
  ActionDialogInitCenterEntry center;
  ActionDialogInitQueryEntry query_action_dialog_initialization_dependencies;
  ActionDialogInitSetIntEntry set_dialog_item_int;
  ActionDialogInitGetItemEntry get_dialog_item;
  ActionDialogInitAttachEntry attach_action_dialog_initialization_dependencies;
  ActionDialogInitConfigureEntry configure_action_dialog_initialization_dependencies;
  ActionDialogInitSendEntry send_message;
};

ActionDialogInitializationDependencies&
action_dialog_initialization_dependencies() noexcept;
void reset_action_dialog_initialization_dependencies() noexcept;

// Native function 0x0046AEB8. Center the owner over its anchor, publish the
// fixed gameplay setting to control 0x475, attach control 0x56D to subobject
// +0x27C, configure its column header from controls 0x5B1 and 0x3EB, then send
// 0x130C to the attached list.
void __fastcall initialize_action_dialog_default_initialize(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
