#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogFinalizeAttachListEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* parent) noexcept;
using ActionDialogFinalizeGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionDialogFinalizeAttachItemEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* item) noexcept;
using ActionDialogFinalizePrimaryEntry = void(__fastcall*)(
    void* this_field, void* object) noexcept;
using ActionDialogFinalizeSecondaryEntry = void(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogFinalizeSecondaryAttachEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, void* parent) noexcept;
using ActionDialogFinalizeAttachWindowsEntry = void(__cdecl*)(
    void* first, void* second) noexcept;

struct ActionDialogListFinalizeDependencies {
  ActionDialogFinalizeAttachListEntry attach_list_472880;
  ActionDialogFinalizeGetItemEntry get_dialog_item;
  ActionDialogFinalizeAttachItemEntry attach_item_4728a0;
  ActionDialogFinalizePrimaryEntry invoke_primary_update;
  ActionDialogFinalizeSecondaryAttachEntry prepare_secondary_44f960;
  ActionDialogFinalizeSecondaryEntry finish_secondary_469c60;
  ActionDialogFinalizeAttachWindowsEntry attach_windows_4623a6;
};

ActionDialogListFinalizeDependencies&
action_dialog_list_finalize_dependencies() noexcept;
void reset_action_dialog_list_finalize_dependencies() noexcept;

// Native function 0x0046C43A. Attach parent/secondary windows, bind control
// 0x5B1 to primary subobject +8, invoke primary vtable slot +0x28, prepare and
// finish secondary subobject +0x6A0, then reattach receiver windows +0/+4.
void __fastcall finalize_action_dialog_list_46c43a(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
