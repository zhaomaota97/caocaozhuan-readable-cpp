#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogConstructorInitializeEntry = void*(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;
using ActionDialogConstructorStoreEntry = void(__fastcall*)(
    void* subobject, void* unused_edx, std::uint32_t value) noexcept;

struct ActionDialogConstructorDependencies {
  ActionDialogConstructorInitializeEntry initialize_action_dialog_constructor_dependencies_slot_1;
  ActionDialogConstructorInitializeEntry initialize_action_dialog_constructor_dependencies_slot_2;
  ActionDialogConstructorStoreEntry store_action_dialog_constructor_dependencies_slot_1;
  ActionDialogConstructorStoreEntry store_action_dialog_constructor_dependencies_slot_2;
};

using ActionDialogContainerInitializeEntry = void*(__fastcall*)(
    void* subobject, void* unused_edx) noexcept;

struct ActionDialogContainerDependencies {
  ActionDialogContainerInitializeEntry initialize_action_dialog_container_dependencies_slot_1;
  ActionDialogContainerInitializeEntry initialize_action_dialog_container_dependencies_slot_2;
  ActionDialogContainerInitializeEntry initialize_action_dialog_container_dependencies_slot_3;
  ActionDialogContainerInitializeEntry initialize_action_dialog_container_dependencies_slot_4;
  ActionDialogConstructorStoreEntry store_action_dialog_constructor_dependencies_slot_1;
  ActionDialogConstructorStoreEntry store_action_dialog_constructor_dependencies_slot_2;
};

ActionDialogConstructorDependencies&
action_dialog_constructor_dependencies() noexcept;
void reset_action_dialog_constructor_dependencies() noexcept;

ActionDialogContainerDependencies&
action_dialog_container_dependencies() noexcept;
void reset_action_dialog_container_dependencies() noexcept;

// Native function 0x0046BFA5. Construct primary subobject +8 and secondary
// subobject +0x6A0, clear receiver dword zero, then cross-link primary+0x50 to
// secondary and secondary+0x24 to primary. Return the receiver.
void* __fastcall construct_action_dialog(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046A917. Construct subobjects +0xC, +0xE0, +0x1B0 and
// +0x27C in that order, clear receiver dword zero and byte +8, then store the
// +0xC subobject pointer at both +0x1B0+0x50 and +0x1B0+0x24.
void* __fastcall construct_action_dialog_container(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
