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
  ActionDialogDetailsLookupEntry lookup_4065f0;
  ActionDialogDetailsByteEntry first_4095e0;
  ActionDialogDetailsByteEntry second_409680;
  ActionDialogDetailsGetItemEntry get_dialog_item;
  ActionDialogDetailsSetTextEntry set_window_text;
  ActionDialogDetailsFormatEntry format_window_text_461ddc;
  ActionDialogDetailsInitializeThreeEntry initialize_three_461448;
  ActionDialogDetailsRectangleEntry get_rectangle_461b6a;
  ActionDialogDetailsInvalidateEntry invalidate_rectangle;
  ActionDialogDetailsUpdateEntry update_window;
  ActionDialogDetailsLabelEntry format_unit_label_462174;
  ActionDialogDetailsShowEntry show_window;
  ActionDialogDetailsImageEntry set_window_image_4633cf;
  ActionDialogDetailsConditionImageEntry condition_image_472c70;
  ActionDialogDetailsIdentityEntry identity_45f710;
  ActionDialogDetailsFormatDetailEntry format_detail_462005;
};

ActionDialogUnitDetailsDependencies&
action_dialog_unit_details_dependencies() noexcept;
void reset_action_dialog_unit_details_dependencies() noexcept;

// Native function 0x0046942A. Refresh the two action slots from the controller
// lookup, including their text, progress subobject, image rectangle, visibility
// and generated unit label. The common section updates the slot image, formats
// the unit identity, and writes the generated detail label.
void __fastcall update_action_dialog_unit_details_46942a(
    void* receiver, void* unused_edx, std::uint32_t action) noexcept;

}  // namespace caocao::native
