#pragma once

#include <cstdint>

namespace caocao::native {

using QuantityDialogInputSetTextEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t control, const char* text) noexcept;
using QuantityDialogInputSetIntEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using QuantityDialogInputGetIntEntry = std::uint32_t(__stdcall*)(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept;
using QuantityDialogInputGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using QuantityDialogInputEnableEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t enabled) noexcept;
using QuantityDialogInputSendItemEntry = std::intptr_t(__stdcall*)(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept;
using QuantityDialogInputConditionEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* entry, void*, std::uint32_t modifier) noexcept;
using QuantityDialogInputScaledEntry = std::uint32_t(__fastcall*)(
    const std::uint8_t* entry, void*) noexcept;
using QuantityDialogInputIdentityEntry = std::uintptr_t(__fastcall*)(
    const std::uint8_t* entry, void*) noexcept;
using QuantityDialogInputFormatEntry = void(__cdecl*)(
    void* receiver, const char* format, std::uint32_t value) noexcept;
using QuantityDialogInputRenderMessageEntry = void(__fastcall*)(
    void* receiver, void*) noexcept;

struct QuantityDialogValueUpdateDependencies {
  QuantityDialogInputSetTextEntry set_dialog_text;
  QuantityDialogInputSetIntEntry set_dialog_int;
  QuantityDialogInputGetItemEntry get_dialog_item;
  QuantityDialogInputEnableEntry enable_window;
  QuantityDialogInputSendItemEntry send_dialog_item;
  QuantityDialogInputConditionEntry condition_value;
  QuantityDialogInputScaledEntry scaled_byte;
  QuantityDialogInputIdentityEntry identity;
  QuantityDialogInputFormatEntry format_fragment;
  QuantityDialogInputRenderMessageEntry render_purchase_message;
};

QuantityDialogValueUpdateDependencies&
quantity_dialog_value_update_dependencies() noexcept;
void reset_quantity_dialog_value_update_dependencies() noexcept;

// Native function 0x0046E1AC. Divide the requested value by the runtime decimal
// multiplier, reject a zero/failed or non-positive result to the cleared state,
// otherwise reduce it below the factor byte, publish the low quantity byte,
// update the edit control and purchase/sale message, and enable the accept
// control. The rejected state disables accept and renders the applicable fixed
// price message.
void __fastcall update_quantity_dialog_value_46e1ac(
    void* object, void*, std::uint32_t value, std::int32_t translated) noexcept;

using QuantityDialogInputHideCaretEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using QuantityDialogInputUpdateEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t value, std::int32_t translated) noexcept;
using QuantityDialogInputDispatchEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept;

struct QuantityDialogWindowMessageDependencies {
  QuantityDialogInputGetIntEntry get_dialog_int;
  QuantityDialogInputHideCaretEntry hide_caret;
  QuantityDialogInputUpdateEntry update_value;
  QuantityDialogInputDispatchEntry dispatch_virtual;
};

QuantityDialogWindowMessageDependencies&
quantity_dialog_window_message_dependencies() noexcept;
void reset_quantity_dialog_window_message_dependencies() noexcept;

// Native function 0x0046DE9C. Handle WM_NOTIFY caret hiding, the 0x59D edit
// control's 0x300 command notification and WM_VSCROLL by reading the dialog
// integer and updating the quantity, then dispatch every message through
// virtual slot +4 and preserve that slot's EAX result.
std::uint32_t __fastcall handle_quantity_dialog_message_46de9c(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
