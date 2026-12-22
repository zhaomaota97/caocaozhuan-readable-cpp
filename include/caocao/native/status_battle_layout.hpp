#pragma once

#include <cstdint>

namespace caocao::native {

using StatusBattleFillEntry = void(__cdecl*)(
    std::uint8_t*, std::uint32_t, std::uint8_t) noexcept;
using StatusBattleRandomReadEntry = std::uint16_t(__cdecl*)(
    std::uint32_t) noexcept;
using StatusBattleMapValueEntry = std::uint16_t(__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t) noexcept;
using StatusBattleCreateRecordEntry = void*(__cdecl*)(
    std::uint16_t, std::uint16_t) noexcept;
using StatusBattleRecordAtEntry = void*(__cdecl*)(std::uint16_t) noexcept;
using StatusBattleInitializeRecordEntry = std::uint32_t(__cdecl*)(
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t, std::uint16_t, std::uint16_t, std::uint16_t,
    std::uint16_t, void*) noexcept;
using StatusBattleTransformEntry = void(__cdecl*)(
    std::uint16_t*, std::uint16_t*, std::uint16_t) noexcept;
using StatusBattleSetBitsEntry = void(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t) noexcept;
using StatusBattleStoreWordEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StatusBattleReadWordEntry = std::uint16_t(__fastcall*)(
    void*, void*) noexcept;

struct StatusBattleLayoutDependencies {
  StatusBattleFillEntry fill_bytes_status_battle_layout_dependencies;
  StatusBattleRandomReadEntry read_map_word;
  StatusBattleMapValueEntry map_tile_value;
  StatusBattleCreateRecordEntry create_record;
  StatusBattleRecordAtEntry record_at;
  StatusBattleInitializeRecordEntry initialize_record;
  StatusBattleTransformEntry transform_coordinates;
  StatusBattleSetBitsEntry set_word_bits;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_1;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_2;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_3;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_4;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_5;
  StatusBattleStoreWordEntry store_status_battle_layout_dependencies_slot_6;
  StatusBattleReadWordEntry read_word_status_battle_layout_dependencies;
};

StatusBattleLayoutDependencies& status_battle_layout_dependencies() noexcept;
void reset_status_battle_layout_dependencies() noexcept;

// Native function 0x0042739B. Clear and rebuild the eight 14-byte selector
// entries, scan the native map containers in layer/row/column order, create
// units for mode one, and assign F100..F800 tile candidates to their slot.
void __cdecl switch_status_mode(std::uint16_t mode) noexcept;

}  // namespace caocao::native
