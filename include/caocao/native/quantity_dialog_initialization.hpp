#pragma once

#include <cstdint>

namespace caocao::native {

using QuantityDialogInitializeEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t command, void* window,
    const std::uint16_t* text, std::uint32_t flag) noexcept;
using QuantityDialogClassHalfEntry = std::uint32_t(__cdecl*)(
    const void* fixed_state) noexcept;
using QuantityDialogFieldEntry = std::uint32_t(__cdecl*)(
    const void* entry) noexcept;
using QuantityDialogCreateEntry = void*(__fastcall*)(
    void* receiver, void* unused_edx, void* parent,
    void* field_24) noexcept;
using QuantityDialogRenderTextEntry = void(__cdecl*)(
    const std::uint8_t* text) noexcept;
using QuantityDialogOpenEntry = std::int32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t resource,
    void* parent) noexcept;
using QuantityDialogPumpEntry = void(__fastcall*)(void* object) noexcept;
using QuantityDialogDestroyEntry = void(__fastcall*)(void* object) noexcept;

struct QuantityDialogInitializationDependencies {
  QuantityDialogInitializeEntry initialize_quantity_dialog_initialization_dependencies;
  QuantityDialogClassHalfEntry class_half;
  QuantityDialogFieldEntry field_resize_help_dialog_slot_1;
  QuantityDialogCreateEntry create;
  QuantityDialogRenderTextEntry render_text_quantity_dialog_initialization_dependencies;
  QuantityDialogOpenEntry open_quantity_dialog_initialization_dependencies;
  QuantityDialogPumpEntry pump_quantity_dialog_initialization_dependencies;
  QuantityDialogDestroyEntry destroy_quantity_dialog_initialization_dependencies;
};

QuantityDialogInitializationDependencies&
quantity_dialog_initialization_dependencies() noexcept;
void reset_quantity_dialog_initialization_dependencies() noexcept;

// Native function 0x0046DD57. Store the action, visibility flag and caller
// flag, choose the first decimal multiplier strictly above the low factor byte,
// then initialize the fixed quantity dialog. The native tail call's EAX value
// is the effective function result even though Ghidra labels this function void.
std::int32_t __fastcall initialize_quantity_dialog_default_calculate(
    void* object, void* unused_edx, void* window, std::uint32_t action,
    std::uint32_t factor, std::uint32_t flag) noexcept;

// Native function 0x0046DC1C. Store the flag, select the fixed class record,
// create the child dialog, render optional text, open the modal resource,
// conditionally pump the child message loop, and destroy the child while
// preserving the modal return value despite Ghidra labeling this function void.
std::int32_t __fastcall initialize_quantity_dialog_default_initialize(
    void* object, void* unused_edx, std::uint32_t resource, void* parent,
    const std::uint8_t* text, std::uint32_t flag) noexcept;

}  // namespace caocao::native
