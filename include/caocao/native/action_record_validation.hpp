#pragma once

#include <cstdint>

namespace caocao::native {

using ActionRecordValidationSoundEntry = void (__cdecl*)() noexcept;
using ActionRecordValidationMeasureEntry =
    std::uint32_t (__fastcall*)(const void* entry, void* unused_edx) noexcept;
using ActionRecordValidationFieldEntry =
    std::uint32_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionRecordValidationBandEntry =
    std::uint8_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionRecordValidationLookupEntry = std::uint8_t (__fastcall*)(
    const void* controller, void* unused_edx, std::uint32_t action) noexcept;
using ActionRecordValidationCountEntry =
    std::int32_t (__fastcall*)(void* receiver, void* unused_edx) noexcept;
using ActionRecordValidationSelectEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionRecordValidationIdentityEntry =
    std::uintptr_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionRecordValidationSubtractEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t value) noexcept;
using ActionRecordValidationDisplayEntry = std::uint32_t (__cdecl*)(
    void* window, std::uint32_t object, const char* text,
    std::int32_t mode) noexcept;
using ActionRecordValidationFormatEntry = void (__cdecl*)(
    char* output, std::uintptr_t identity, std::uint32_t value) noexcept;
using ActionRecordValidationSetIntEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionRecordValidationSendEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionRecordValidationRedrawEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using ActionRecordValidationReleaseEntry =
    void (__fastcall*)(void* receiver, void* unused_edx) noexcept;

struct ActionRecordValidationDependencies {
  ActionRecordValidationSoundEntry sound_465392;
  ActionRecordValidationMeasureEntry measure_40e070;
  ActionRecordValidationFieldEntry current_40e1d0;
  ActionRecordValidationBandEntry band_40c6ea;
  ActionRecordValidationFieldEntry controller_20_472f30;
  ActionRecordValidationLookupEntry lookup_4065f0;
  ActionRecordValidationFieldEntry count_40d6e0;
  ActionRecordValidationFieldEntry secondary_identity_45f670;
  ActionRecordValidationCountEntry count_41c3c0;
  ActionRecordValidationSelectEntry select_463f9c;
  ActionRecordValidationIdentityEntry identity_45f710;
  ActionRecordValidationFieldEntry class_index_40d28f;
  ActionRecordValidationFieldEntry field_41a170;
  ActionRecordValidationSubtractEntry subtract_40dc23;
  ActionRecordValidationDisplayEntry display_46d9a4;
  ActionRecordValidationFormatEntry format;
  ActionRecordValidationSetIntEntry set_dialog_int;
  ActionRecordValidationSendEntry send_message;
  ActionRecordValidationRedrawEntry redraw_464060;
  ActionRecordValidationReleaseEntry release_capture_463e95;
};

ActionRecordValidationDependencies&
action_record_validation_dependencies() noexcept;
void reset_action_record_validation_dependencies() noexcept;

// Native function 0x004684CC. Require a nonzero dword at record +0x04, then
// play the fixed click sound, measure the selected action, and test whether its
// controller lookup is missing or the shared allocation table is full. A full
// table opens the fixed failure text in mode zero. Otherwise the routine asks
// for confirmation, subtracts the selected cost after acceptance, updates total
// control 0x475, selects every row crossing from affordable to unaffordable,
// redraws the submitted row, and releases the action-panel capture depth.
std::uint32_t __fastcall validate_action_record_4684cc(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;

}  // namespace caocao::native
