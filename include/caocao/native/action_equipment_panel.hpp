#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using ActionEquipmentGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionEquipmentRefreshFixedEntry = void (__cdecl*)() noexcept;
using ActionEquipmentInitializeListEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t count,
    const std::uint32_t* values) noexcept;
using ActionEquipmentObjectEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionEquipmentAddSlotEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t row, std::uint32_t slot) noexcept;
using ActionEquipmentSelectEntry = void (__fastcall*)(
    void* object, void*, std::uint32_t row, std::uint32_t enabled) noexcept;
using ActionEquipmentSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionEquipmentSlotByteEntry = std::uint32_t (__fastcall*)(
    const void* entry, void*, std::uint32_t class_index) noexcept;
using ActionEquipmentSelectedEntry = std::uint32_t (__cdecl*)() noexcept;
using ActionEquipmentTableEntry = std::uint32_t (__cdecl*)(
    std::uint32_t index) noexcept;
using ActionEquipmentActionRecordEntry = void* (__cdecl*)(
    std::uint32_t index) noexcept;

struct ActionEquipmentPanelDependencies {
  ActionEquipmentGetDlgItemEntry get_dlg_item;
  ActionEquipmentRefreshFixedEntry refresh_fixed_object;
};

struct ActionEquipmentObjectDependencies {
  ActionEquipmentInitializeListEntry initialize_list;
  ActionEquipmentObjectEntry populate_list;
  ActionEquipmentAddSlotEntry add_slot;
  ActionEquipmentObjectEntry refresh_layout;
  ActionEquipmentSelectEntry select_row;
  ActionEquipmentSendMessageEntry send_message;
  ActionEquipmentSlotByteEntry slot_byte;
  ActionEquipmentSelectedEntry selected_action;
  ActionEquipmentTableEntry action_table_entry;
  ActionEquipmentActionRecordEntry action_record;
};

ActionEquipmentPanelDependencies&
action_equipment_panel_dependencies() noexcept;
void reset_action_equipment_panel_dependencies() noexcept;
ActionEquipmentObjectDependencies&
action_equipment_object_dependencies() noexcept;
void reset_action_equipment_object_dependencies() noexcept;

// Native helper 0x00409580. Read the class-indexed byte from one fixed
// 0x46-byte equipment-slot record at entry + 0x11 + class_index.
std::uint32_t __fastcall action_equipment_slot_byte_409580(
    const void* entry, void*, std::uint32_t class_index) noexcept;

std::uint8_t* differential_action_equipment_table_4af4c0(
    std::size_t& byte_count) noexcept;

// Native function 0x004658C0. Initialize or notify the fixed equipment-list
// object, then filter all 68 equipment slots through the selected action
// record's class byte and level. Matching slots are appended to row zero,
// followed by a layout refresh and the native row-zero selection call.
void __fastcall refresh_action_equipment_object_4658c0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00478615. Refresh control 0x521's fixed 0x004B6C78
// equipment object only when that child window exists.
void __cdecl refresh_action_equipment_panel_478615(void* dialog) noexcept;

}  // namespace caocao::native
