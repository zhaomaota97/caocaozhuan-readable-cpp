#pragma once

#include <cstdint>

namespace caocao::native {

struct BattleStatusActionRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct BattleStatusActionPoint {
  std::int32_t x;
  std::int32_t y;
};

using BattleStatusActionClassEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using BattleStatusActionIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using BattleStatusActionValidationEntry = std::uint32_t(__fastcall*)(
    void* class_record, void* unused_edx, std::int32_t marker) noexcept;
using BattleStatusActionCoordinatesEntry = const std::uint8_t*(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using BattleStatusActionNeighborEntry = const std::uint8_t*(__cdecl*)(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept;
using BattleStatusActionCopyEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using BattleStatusActionOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using BattleStatusActionSlotByteEntry = std::uint32_t(__fastcall*)(
    const void* slot_record, void* unused_edx,
    std::uint32_t class_index) noexcept;
using BattleStatusActionClassLimitEntry = std::uint8_t(__fastcall*)(
    const void* class_record, void* unused_edx) noexcept;
using BattleStatusActionAppendEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action_index,
    const void* action_record) noexcept;
using BattleStatusActionDispatchEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value,
    std::uint32_t preserve_value) noexcept;
using BattleStatusActionTextEntry = std::uint8_t*(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using BattleStatusActionScoreEntry = std::uint32_t(__fastcall*)(
    const void* class_record, void* unused_edx) noexcept;
using BattleStatusActionStoreEntry = void(__fastcall*)(
    void* destination, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using BattleStatusActionLayoutEntry = std::uint64_t(__cdecl*)(
    void* unit_record, void* main_window, void* list_window) noexcept;
using BattleStatusActionMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using BattleStatusActionLayoutArrayEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t count,
    const std::uint32_t* values) noexcept;
using BattleStatusActionRefreshEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using BattleStatusActionSetTextEntry = std::int32_t(__stdcall*)(
    void* dialog, std::int32_t item, const char* text) noexcept;
using BattleStatusActionGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t item) noexcept;
using BattleStatusActionRectangleEntry = std::int32_t(__stdcall*)(
    void* window, BattleStatusActionRectangle* rectangle) noexcept;
using BattleStatusActionPointEntry = std::int32_t(__stdcall*)(
    void* window, BattleStatusActionPoint* point) noexcept;
using BattleStatusActionSetPositionEntry = std::int32_t(__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;

struct BattleStatusActionListDependencies {
  BattleStatusActionClassEntry action_class;
  BattleStatusActionIndexEntry unit_action_index;
  BattleStatusActionValidationEntry validate_class_record;
  BattleStatusActionCoordinatesEntry unit_coordinates;
  BattleStatusActionNeighborEntry neighbor_coordinates;
  BattleStatusActionCopyEntry copy_coordinates;
  BattleStatusActionOccupantEntry tile_occupant;
  BattleStatusActionSlotByteEntry slot_byte;
  BattleStatusActionClassLimitEntry class_limit;
  BattleStatusActionAppendEntry append_action;
  BattleStatusActionDispatchEntry dispatch_action;
  BattleStatusActionTextEntry selected_action_text;
  BattleStatusActionScoreEntry score_limit;
  BattleStatusActionIndexEntry unit_field_14;
  BattleStatusActionStoreEntry store_three;
  BattleStatusActionLayoutEntry layout;
  BattleStatusActionMessageEntry send_list_message;
  BattleStatusActionLayoutArrayEntry assign_layout;
  BattleStatusActionRefreshEntry refresh_columns;
  BattleStatusActionSetTextEntry set_dialog_text;
  BattleStatusActionGetItemEntry get_dialog_item;
  BattleStatusActionRectangleEntry get_window_rectangle;
  BattleStatusActionPointEntry screen_to_client;
  BattleStatusActionSetPositionEntry set_window_position;
};

BattleStatusActionListDependencies&
battle_status_action_list_dependencies() noexcept;
void reset_battle_status_action_list_dependencies() noexcept;

// Rebuild the selected unit's battle action list from the fixed 68-slot
// equipment table and adjacent occupied units, publish its text and three
// scalar fields, resize the status dialog, then move dialog items 0x5CD and
// 0x564 by the horizontal size delta returned by the native layout routine.
void __fastcall refresh_battle_status_action_list(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
