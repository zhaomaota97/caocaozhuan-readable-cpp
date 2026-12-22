#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogConstructorInitializeEntry = void*(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogConstructorStoreEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t value) noexcept;

struct ActionDialogConstructorDependencies {
  ActionDialogConstructorInitializeEntry initialize_4730b0;
  ActionDialogConstructorInitializeEntry initialize_4730d0;
  ActionDialogConstructorStoreEntry store_472a30;
  ActionDialogConstructorStoreEntry store_472fd0;
};

ActionDialogConstructorDependencies&
action_dialog_constructor_dependencies() noexcept;
void reset_action_dialog_constructor_dependencies() noexcept;

// Native function 0x0046BFA5. Construct primary subobject +8 and secondary
// subobject +0x6A0, clear receiver dword zero, then cross-link primary+0x50 to
// secondary and secondary+0x24 to primary. Return the receiver.
void* __fastcall construct_action_dialog_46bfa5(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
