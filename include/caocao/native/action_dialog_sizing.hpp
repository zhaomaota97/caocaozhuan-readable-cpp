#pragma once

#include <cstdint>

namespace caocao::native {

struct ActionDialogNativeRect {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using ActionDialogSizingGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionDialogSizingClientRectEntry = std::int32_t(__stdcall*)(
    void* window, ActionDialogNativeRect* rectangle) noexcept;
using ActionDialogSizingGetDcEntry = void*(__stdcall*)(void* window) noexcept;
using ActionDialogSizingDeviceCapsEntry = std::int32_t(__stdcall*)(
    void* dc, std::int32_t index) noexcept;
using ActionDialogSizingMulDivEntry = std::int32_t(__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ActionDialogSizingReleaseDcEntry = std::int32_t(__stdcall*)(
    void* window, void* dc) noexcept;

struct ActionDialogSizingDependencies {
  ActionDialogSizingGetItemEntry get_dialog_item;
  ActionDialogSizingClientRectEntry get_client_rect;
  ActionDialogSizingGetDcEntry get_dc;
  ActionDialogSizingDeviceCapsEntry get_device_caps;
  ActionDialogSizingMulDivEntry mul_div;
  ActionDialogSizingReleaseDcEntry release_dc;
};

ActionDialogSizingDependencies& action_dialog_sizing_dependencies() noexcept;
void reset_action_dialog_sizing_dependencies() noexcept;

// Native function 0x0046A118. For selector 0x44A, store the list client width
// at output+0xC, query device pixels per inch and store MulDiv(9,pixels,0x48)+2
// at output+0x10. Every other selector returns zero without touching output.
std::uint32_t __fastcall size_action_dialog_list_46a118(
    void* receiver, void* unused_edx, std::uint32_t selector,
    std::uint32_t output) noexcept;

}  // namespace caocao::native
