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
  ActionRecordValidationSoundEntry sound_action_dialog_mode_dependencies;
  ActionRecordValidationMeasureEntry measure;
  ActionRecordValidationFieldEntry current_validate_action_record;
  ActionRecordValidationBandEntry band;
  ActionRecordValidationFieldEntry controller_20;
  ActionRecordValidationLookupEntry lookup_commit_action_dialog_action_selection;
  ActionRecordValidationFieldEntry count_action_dialog_action_commit_dependencies;
  ActionRecordValidationFieldEntry secondary_identity;
  ActionRecordValidationCountEntry count_action_dialog_selection_commit_dependencies;
  ActionRecordValidationSelectEntry select_action_dialog_entry_dependencies;
  ActionRecordValidationIdentityEntry identity_apply_action_dialog_affordability;
  ActionRecordValidationFieldEntry class_index;
  ActionRecordValidationFieldEntry field_resize_help_dialog_slot_1;
  ActionRecordValidationSubtractEntry subtract_action_record_apply_dependencies;
  ActionRecordValidationDisplayEntry display;
  ActionRecordValidationFormatEntry format;
  ActionRecordValidationSetIntEntry set_dialog_int;
  ActionRecordValidationSendEntry send_message;
  ActionRecordValidationRedrawEntry redraw;
  ActionRecordValidationReleaseEntry release_capture;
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
std::uint32_t __fastcall validate_action_record(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;

}  // namespace caocao::native
