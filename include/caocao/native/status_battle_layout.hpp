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
  StatusBattleFillEntry fill_bytes_426a3c;
  StatusBattleRandomReadEntry read_map_word_426bb6;
  StatusBattleMapValueEntry map_tile_value_4270d3;
  StatusBattleCreateRecordEntry create_record_426db2;
  StatusBattleRecordAtEntry record_at_426aa8;
  StatusBattleInitializeRecordEntry initialize_record_428c1e;
  StatusBattleTransformEntry transform_coordinates_4272c5;
  StatusBattleSetBitsEntry set_word_bits_42a9b0;
  StatusBattleStoreWordEntry store_42ac50;
  StatusBattleStoreWordEntry store_42ad90;
  StatusBattleStoreWordEntry store_42adb0;
  StatusBattleStoreWordEntry store_42aa40;
  StatusBattleStoreWordEntry store_42acd0;
  StatusBattleStoreWordEntry store_42aa60;
  StatusBattleReadWordEntry read_word_42a990;
};

StatusBattleLayoutDependencies& status_battle_layout_dependencies() noexcept;
void reset_status_battle_layout_dependencies() noexcept;

// Native function 0x0042739B. Clear and rebuild the eight 14-byte selector
// entries, scan the native map containers in layer/row/column order, create
// units for mode one, and assign F100..F800 tile candidates to their slot.
void __cdecl switch_status_mode_42739b(std::uint16_t mode) noexcept;

}  // namespace caocao::native
