#pragma once

#include <cstdint>

namespace caocao::native {

using QuantityDialogSetupSendItemEntry = std::intptr_t(__stdcall*)(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept;
using QuantityDialogSetupGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using QuantityDialogSetupSetFocusEntry = void*(__stdcall*)(void* window) noexcept;
using QuantityDialogSetupUpdateEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t value, std::int32_t translated) noexcept;
using QuantityDialogSetupFormatWindowEntry = void(__cdecl*)(
    void* window, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept;
using QuantityDialogSetupConditionEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* record, void*, std::uint32_t value) noexcept;
using QuantityDialogSetupIdentityEntry = std::uintptr_t(__fastcall*)(
    const std::uint8_t* entry, void*) noexcept;
using QuantityDialogSetupFormatFragmentEntry = void(__cdecl*)(
    void* receiver, const char* format, std::uintptr_t value) noexcept;
using QuantityDialogSetupEnableEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t enabled) noexcept;
using QuantityDialogSetupSetTextEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t control, const char* text) noexcept;
using QuantityDialogSetupDispatchEntry = std::uint32_t(__fastcall*)(
    void* object, void*) noexcept;

struct QuantityDialogControlSetupDependencies {
  QuantityDialogSetupSendItemEntry send_dialog_item;
  QuantityDialogSetupGetItemEntry get_dialog_item;
  QuantityDialogSetupSetFocusEntry set_focus;
  QuantityDialogSetupUpdateEntry update_value;
  QuantityDialogSetupFormatWindowEntry format_window_text;
  QuantityDialogSetupConditionEntry condition_value;
  QuantityDialogSetupIdentityEntry identity;
  QuantityDialogSetupFormatFragmentEntry format_fragment;
  QuantityDialogSetupEnableEntry enable_window;
  QuantityDialogSetupSetTextEntry set_dialog_text;
  QuantityDialogSetupDispatchEntry dispatch_vtable_10;
};

QuantityDialogControlSetupDependencies&
quantity_dialog_control_setup_dependencies() noexcept;
void reset_quantity_dialog_control_setup_dependencies() noexcept;

// Native function 0x0046DFA0. Reset fixed combo control 0x59E from factor
// byte +0x41, focus and select the quantity edit control 0x59D, validate its
// value through 0x0046E1AC, and publish the mode-dependent price/action text.
// In mode +0x3C != 0, the fixed action binding at byte +0x44 is queried; a
// binding of 0x63 or above formats the fixed note, disables controls 0x59D and
// 0x59C, clears byte +0x40, and dispatches virtual slot +0x10. Preserve the
// final native EAX result.
std::uint32_t __fastcall initialize_quantity_dialog_controls_46dfa0(
    void* object, void*) noexcept;

}  // namespace caocao::native
