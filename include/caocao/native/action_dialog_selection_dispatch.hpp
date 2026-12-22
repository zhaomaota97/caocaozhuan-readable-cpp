#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogSelectionSelectEntry = void*(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionDialogSelectionGateEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;
using ActionDialogSelectionSoundEntry = void(__cdecl*)() noexcept;
using ActionDialogSelectionApplyEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* selected) noexcept;

struct ActionDialogSelectionDependencies {
  ActionDialogSelectionSelectEntry select_463f9c;
  ActionDialogSelectionGateEntry gate_vtable_20;
  ActionDialogSelectionSoundEntry sound_465392;
  ActionDialogSelectionApplyEntry apply_affordability_46b043;
  ActionDialogSelectionApplyEntry apply_quantity_46b479;
};

ActionDialogSelectionDependencies&
action_dialog_selection_dependencies() noexcept;
void reset_action_dialog_selection_dependencies() noexcept;

// Native function 0x0046B3DA. Always resolve the selected record and query the
// receiver virtual slot at vtable + 0x20. Only a nonzero gate plays the native
// sound and forwards that exact selected record to the affordability path.
void __fastcall dispatch_action_dialog_selection_46b3da(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

// Native function 0x0046B671. Resolve the selected record and query the same
// virtual gate. Only a nonzero gate plays the native sound and forwards that
// exact record to the quantity path.
void __fastcall dispatch_action_dialog_quantity_46b671(
    void* receiver, void* unused_edx, std::int32_t index) noexcept;

}  // namespace caocao::native
