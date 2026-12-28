#pragma once

#include <cstdint>

namespace caocao::native {

using BattleOrderUnitRecordEntry = void*(*)(std::uint32_t slot) noexcept;
using BattleOrderUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using BattleOrderCoordinateEntry = const std::uint8_t*(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using BattleOrderTileActionEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* coordinate) noexcept;
using BattleOrderUnitPredicateEntry = std::uint32_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using BattleOrderClassifyEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using BattleOrderStoreEntry = void(__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t value) noexcept;

struct BattleActionOrderAssignmentDependencies {
  BattleOrderUnitRecordEntry unit_record;
  BattleOrderUnitByteEntry configuration;
  BattleOrderCoordinateEntry coordinates;
  BattleOrderTileActionEntry tile_action;
  BattleOrderUnitByteEntry action_order;
  BattleOrderUnitPredicateEntry affordable;
  BattleOrderUnitPredicateEntry action_range;
  BattleOrderUnitByteEntry action_class;
  BattleOrderClassifyEntry classify;
  BattleOrderUnitPredicateEntry source_class;
  BattleOrderUnitPredicateEntry physical_class;
  BattleOrderStoreEntry store_action_order;
};

BattleActionOrderAssignmentDependencies&
battle_action_order_assignment_dependencies() noexcept;
const BattleActionOrderAssignmentDependencies&
battle_action_order_assignment_default_dependencies() noexcept;
void reset_battle_action_order_assignment_dependencies() noexcept;

// Clear offset 0x0B for one side's unit slots, then rebuild that side's action
// order with the native six-pass classification. A zero side selects slots
// 0x23..0x72; any nonzero side selects slots 0x00..0x22. Every pass only
// considers slots that remain at 0xFF, so an earlier classification wins.
void __fastcall assign_battle_action_order(
    void* receiver, void* unused_edx, std::uint32_t side) noexcept;

}  // namespace caocao::native
