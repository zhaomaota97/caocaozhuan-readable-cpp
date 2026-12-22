#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSearchGlobalEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionSearchFindUnitEntry = std::uint8_t(__cdecl*)(
    std::uint32_t action_index) noexcept;
using ActionSearchUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSearchUnitValueEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSearchUnitClassBelowEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSearchPositionEntry = const std::uint8_t*(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSearchRecordVariantEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* unit_record, void* unused_edx) noexcept;
using ActionSearchActionClassEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSearchMapDimensionsEntry = void(__cdecl*)(
    std::uint8_t* output) noexcept;
using ActionSearchNeighborEntry = const std::uint8_t*(__cdecl*)(
    const std::uint8_t* position, std::uint32_t direction) noexcept;
using ActionSearchOccupantEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* position) noexcept;
using ActionSearchExpandEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx,
    const std::uint8_t* position, std::uint32_t marker,
    std::uint32_t first_flag, std::uint32_t second_flag) noexcept;
using ActionSearchCandidateListEntry = const std::uint8_t*(__cdecl*)() noexcept;
using ActionSearchReachableEntry = std::uint8_t(__cdecl*)(
    std::uint8_t source_unit, std::uint8_t target_unit) noexcept;
using ActionSearchTargetMatchEntry = std::uint8_t(__cdecl*)(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept;

struct ActionSearchDependencies {
  ActionSearchGlobalEntry global_enabled;
  ActionSearchFindUnitEntry find_unit_by_action;
  ActionSearchUnitByteEntry unit_configuration;
  ActionSearchUnitValueEntry unit_value;
  ActionSearchUnitValueEntry unit_identity_45f670;
  ActionSearchUnitClassBelowEntry unit_class_below_23;
  ActionSearchPositionEntry unit_position;
  ActionSearchRecordVariantEntry unit_record_variant;
  ActionSearchActionClassEntry unit_action_class;
  ActionSearchMapDimensionsEntry map_dimensions;
  ActionSearchNeighborEntry neighbor;
  ActionSearchOccupantEntry occupant;
  ActionSearchExpandEntry expand_reachable_ranges;
  ActionSearchCandidateListEntry candidate_list;
  ActionSearchReachableEntry reachable;
  ActionSearchTargetMatchEntry target_match;
};

ActionSearchDependencies& action_search_dependencies() noexcept;
void reset_action_search_dependencies() noexcept;

// Native function 0x00477ADC. In mode 3, scan the fixed 0x73 unit records
// and return the first configured record whose first dword equals the low
// 12 bits of the supplied identifier word.
std::uint8_t __fastcall find_unit_index_by_action_identity(
    const std::uint16_t* identifier, void* unused_edx) noexcept;

// Native function 0x00456079. Scan all 0x73 unit records for an active record
// whose leading identity field equals the supplied value.
std::uint8_t* __cdecl find_configured_unit_by_identity(
    std::uint32_t identity) noexcept;

// Native function 0x0045602B. Resolve the identity held by the receiver,
// require configuration kind 2 and a nonzero value at +0x10, and return the
// original identity or 0x0000FFFF.
std::uint32_t __fastcall validate_unit_identity_in_first_field(
    const void* identity_holder, void*) noexcept;

// Native function 0x004560F0. Resolve the identity dword at holder +4,
// require the matching configured record to have kind 2 and an unsigned
// nonzero value at +0x10, and return that identity or 0x0000FFFF.
std::uint32_t __fastcall validate_unit_identity_in_second_field(
    const void* identity_holder, void*) noexcept;

// Native function 0x0045B2A8. Rebuild the candidate list from one unit's
// action range and report whether the second unit is present in that list.
std::uint8_t candidate_list_contains_reachable_unit(
    std::uint8_t source_unit, std::uint8_t candidate_unit) noexcept;

// Native function 0x0045B371. Test a map coordinate against one of the
// built-in selectors 0x400..0x402 or against a unit action identifier.
std::uint8_t map_tile_matches_action_target(
    std::uint32_t selector, std::uint8_t x, std::uint8_t y) noexcept;

// Native function 0x0045B4A5. Scan an inclusive byte-coordinate rectangle
// with X varying fastest and return one at the first configured, nonzero unit
// matching selectors 0x400..0x402 or an exact action identity.
std::uint32_t __fastcall rectangle_contains_action_target(
    void* receiver, void* unused_edx, std::uint32_t selector,
    std::uint8_t x_begin, std::uint8_t y_begin,
    std::uint8_t x_end, std::uint8_t y_end) noexcept;

// Native function 0x0045AFCA. Find whether two action users can reach one
// another around their eight adjacent positions, or whether a high selector
// reaches a matching target position.
std::uint32_t find_action_target_relation(
    std::uint32_t first_action_index, std::uint32_t second_action_index,
    std::int32_t direct_match) noexcept;

}  // namespace caocao::native
