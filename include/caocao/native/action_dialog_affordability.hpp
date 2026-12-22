#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogAffordabilityConditionEntry =
    std::uint32_t (__fastcall*)(const void* entry, void* unused_edx,
                                std::uint32_t modifier) noexcept;
using ActionDialogAffordabilityFieldEntry =
    std::uint32_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionDialogAffordabilityByteEntry =
    std::uint8_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionDialogAffordabilityIdentityEntry =
    std::uintptr_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionDialogAffordabilityReceiverEntry =
    void (__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionDialogAffordabilityHalfEntry =
    std::uint32_t (__fastcall*)(const void* object, void* unused_edx) noexcept;
using ActionDialogAffordabilityAddEntry =
    void (__fastcall*)(void* object, void* unused_edx,
                       std::uint32_t value) noexcept;
using ActionDialogAffordabilityDeleteEntry =
    bool (__fastcall*)(void* object, void* unused_edx,
                       std::uint32_t value) noexcept;
using ActionDialogAffordabilityIconEntry =
    std::uint8_t (__fastcall*)(void* object, void* unused_edx,
                               std::uint32_t index) noexcept;
using ActionDialogAffordabilityAdjustEntry =
    std::uint8_t (__fastcall*)(void* object, void* unused_edx,
                               std::uint32_t value) noexcept;
using ActionDialogAffordabilityDisplayEntry = std::uint32_t (__cdecl*)(
    void* window, std::uint32_t object, const char* text,
    std::int32_t mode) noexcept;
using ActionDialogAffordabilityPrimaryFormatEntry = void (__cdecl*)(
    char* output, std::uintptr_t identity, std::uint32_t value) noexcept;
using ActionDialogAffordabilitySecondaryFormatEntry = void (__cdecl*)(
    char* output, std::uint32_t modifier, std::uintptr_t identity,
    std::uint32_t value) noexcept;
using ActionDialogAffordabilityConversionFormatEntry = void (__cdecl*)(
    char* output, std::uint32_t modifier, std::uintptr_t source_identity,
    std::uintptr_t target_identity) noexcept;
using ActionDialogAffordabilitySetIntEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionDialogAffordabilityPostEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionDialogAffordabilityDependencies {
  ActionDialogAffordabilityConditionEntry condition;
  ActionDialogAffordabilityFieldEntry current_validate_action_record;
  ActionDialogAffordabilityByteEntry band;
  ActionDialogAffordabilityIdentityEntry identity_apply_action_dialog_affordability;
  ActionDialogAffordabilityReceiverEntry begin_capture;
  ActionDialogAffordabilityHalfEntry class_index;
  ActionDialogAffordabilityFieldEntry field_resize_help_dialog_slot_1;
  ActionDialogAffordabilityDisplayEntry display;
  ActionDialogAffordabilityReceiverEntry begin_update;
  ActionDialogAffordabilityDeleteEntry delete_by_value;
  ActionDialogAffordabilityReceiverEntry layout;
  ActionDialogAffordabilityReceiverEntry end_update;
  ActionDialogAffordabilityAddEntry add_current;
  ActionDialogAffordabilitySetIntEntry set_dialog_int;
  ActionDialogAffordabilityIconEntry action_icon_action_dialog_affordability_dependencies;
  ActionDialogAffordabilityAdjustEntry adjust_action_dialog_affordability_dependencies;
  ActionDialogAffordabilityAddEntry register_command;
  ActionDialogAffordabilityPostEntry post_message;
  ActionDialogAffordabilityReceiverEntry release_capture;
  ActionDialogAffordabilityPrimaryFormatEntry format_primary;
  ActionDialogAffordabilitySecondaryFormatEntry format_secondary;
  ActionDialogAffordabilityConversionFormatEntry format_conversion;
};

ActionDialogAffordabilityDependencies&
action_dialog_affordability_dependencies() noexcept;
void reset_action_dialog_affordability_dependencies() noexcept;

// Native function 0x0046B043. Apply one selected action triplet to the fixed
// action state: derive and append its affordability text, update the selected
// counts, remove the matching list item, register the mapped action command,
// clear the source triple and notify the list through message 0x405.
void __fastcall apply_action_dialog_affordability(
    void* receiver, void* unused_edx, const std::uint8_t* selected) noexcept;

}  // namespace caocao::native
