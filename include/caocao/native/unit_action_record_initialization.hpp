#pragma once

#include <cstdint>

namespace caocao::native {

using UnitActionStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using UnitActionPackEntry = std::uint32_t(__cdecl*)(
    std::uint32_t value) noexcept;
using UnitActionModeEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t mode) noexcept;
using UnitActionPriorityEntry = std::uint8_t(__cdecl*)(
    std::uint32_t value) noexcept;
using UnitActionPositionEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state, std::uint32_t skip_state_update) noexcept;
using UnitActionScoreEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitActionClearEntry = bool(__cdecl*)(
    std::uint32_t action_index) noexcept;
using UnitActionReadByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitActionSaturatingSumEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept;

struct UnitActionRecordInitializationDependencies {
  UnitActionStoreEntry store_byte_0c;
  UnitActionPackEntry pack_low_bits;
  UnitActionModeEntry choose_mode;
  UnitActionStoreEntry store_byte_0f;
  UnitActionPriorityEntry priority_kind;
  UnitActionPositionEntry apply_position;
  UnitActionScoreEntry score_limit_500;
  UnitActionScoreEntry score_limit_250;
  UnitActionClearEntry configuration_is_clear;
  UnitActionReadByteEntry read_order_byte;
  UnitActionSaturatingSumEntry saturating_byte_sum;
  UnitActionStoreEntry store_order_byte;
  UnitActionStoreEntry store_action_byte;
  UnitActionStoreEntry store_record_byte_29;
};

UnitActionRecordInitializationDependencies&
unit_action_record_initialization_dependencies() noexcept;
void reset_unit_action_record_initialization_dependencies() noexcept;

// Initialize one 0x24-stride action-record source object from the supplied
// forced action index, packed flags, byte coordinates and image state. The
// routine publishes mode, priority, placement, both action scores and six
// bytes fixed to three, then conditionally seeds ordering and action bytes from
// the fixed 0x004A1B68 action table. Every byte write and helper order is part
// of the native contract.
void __fastcall initialize_unit_action_record(
    void* record, void* unused_edx, std::uint32_t action_index,
    std::uint32_t packed_flags, std::uint32_t x, std::uint32_t y) noexcept;

}  // namespace caocao::native
