#pragma once

#include <cstdint>

namespace caocao::native {

using SideDamageMaskEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using SideDamageScratchEntry = void*(__fastcall*)(void* scratch, void*) noexcept;
using SideDamageIdentityEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SideDamageValueEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SideDamageCoordinatesEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SideDamageCopyEntry = std::uint8_t*(__fastcall*)(
    void* destination, void* unused_edx, const std::uint8_t* source) noexcept;
using SideDamageOriginEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y) noexcept;
using SideDamageCardEntry = void(__cdecl*)(
    std::uint32_t unit_index, std::uint32_t mode,
    std::int32_t attack_delta, std::int32_t movement_delta,
    std::uint32_t secondary_delta, std::uint32_t first_extra,
    std::uint32_t second_extra, std::int32_t delayed) noexcept;
using SideDamageCapEntry = void(__fastcall*)(
    std::uint32_t* action_record, void* unused_edx, std::uint32_t limit) noexcept;
using SideDamageSelectionEntry = void(__cdecl*)(std::uint32_t action) noexcept;

struct SideUnitDamageDependencies {
  SideDamageMaskEntry test_record_bits;
  SideDamageScratchEntry initialize_scratch;
  SideDamageIdentityEntry action_identity;
  SideDamageValueEntry action_score;
  SideDamageValueEntry current_health;
  SideDamageCoordinatesEntry coordinates;
  SideDamageCopyEntry copy_coordinates;
  SideDamageOriginEntry set_map_origin;
  SideDamageCardEntry draw_action_unit_card;
  SideDamageCapEntry cap_health;
  SideDamageSelectionEntry toggle_action_selection;
};

SideUnitDamageDependencies& side_unit_damage_dependencies() noexcept;
void reset_side_unit_damage_dependencies() noexcept;

// Scan one side's records in ascending native order, settle every record whose
// status mask 0x10 is set, and render its damage card before capping health and
// refreshing the selected action. A zero side scans records zero through 0x22;
// a nonzero side scans 0x23 through 0x72.
void __fastcall apply_side_unit_damage_records(
    void* unused_ecx, void* unused_edx, std::uint32_t side) noexcept;

}  // namespace caocao::native
