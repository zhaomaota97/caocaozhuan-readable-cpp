#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogDetailsLookupEntry = std::uint8_t(__fastcall*)(
    void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogDetailsByteEntry = std::uint8_t(__fastcall*)(
    const void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionDialogDetailsGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogDetailsSetTextEntry = std::int32_t(__stdcall*)(
    void* window, const char* text) noexcept;
using ActionDialogDetailsFormatEntry = void(__cdecl*)(
    void* window, const char* format, std::uintptr_t argument) noexcept;
using ActionDialogDetailsInitializeThreeEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using ActionDialogDetailsRectangleEntry = std::int32_t(__cdecl*)(
    void* window, void* rectangle) noexcept;
using ActionDialogDetailsInvalidateEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase) noexcept;
using ActionDialogDetailsUpdateEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogDetailsLabelEntry = void(__cdecl*)(
    char* output, std::int32_t unit) noexcept;
using ActionDialogDetailsShowEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogDetailsImageEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t image) noexcept;
using ActionDialogDetailsConditionImageEntry = std::uint8_t(__fastcall*)(
    const void* condition, void* unused_edx) noexcept;
using ActionDialogDetailsIdentityEntry = std::uintptr_t(__fastcall*)(
    const void* pointer, void* unused_edx) noexcept;
using ActionDialogDetailsFormatDetailEntry = void(__cdecl*)(
    char* output, std::uint32_t unit, std::uint8_t field) noexcept;

struct ActionDialogUnitDetailsDependencies {
  ActionDialogDetailsLookupEntry lookup_commit_action_dialog_action_selection;
  ActionDialogDetailsByteEntry first;
  ActionDialogDetailsByteEntry second;
  ActionDialogDetailsGetItemEntry get_dialog_item;
  ActionDialogDetailsSetTextEntry set_window_text;
  ActionDialogDetailsFormatEntry format_window_text;
  ActionDialogDetailsInitializeThreeEntry initialize_three_default_configure_block;
  ActionDialogDetailsRectangleEntry get_rectangle;
  ActionDialogDetailsInvalidateEntry invalidate_rectangle;
  ActionDialogDetailsUpdateEntry update_window;
  ActionDialogDetailsLabelEntry format_unit_label;
  ActionDialogDetailsShowEntry show_window;
  ActionDialogDetailsImageEntry set_window_image;
  ActionDialogDetailsConditionImageEntry condition_image;
  ActionDialogDetailsIdentityEntry identity_apply_action_dialog_affordability;
  ActionDialogDetailsFormatDetailEntry format_detail;
};

ActionDialogUnitDetailsDependencies&
action_dialog_unit_details_dependencies() noexcept;
void reset_action_dialog_unit_details_dependencies() noexcept;

// Native function 0x0046942A. Refresh the two action slots from the controller
// lookup, including their text, progress subobject, image rectangle, visibility
// and generated unit label. The common section updates the slot image, formats
// the unit identity, and writes the generated detail label.
void __fastcall update_action_dialog_unit_details(
    void* receiver, void* unused_edx, std::uint32_t action) noexcept;

}  // namespace caocao::native
