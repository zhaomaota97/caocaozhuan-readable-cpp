#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignActionRestoreFindUnitEntry = std::uint8_t* (__cdecl*)(
    std::uint32_t identity) noexcept;
using CampaignActionRestoreUnitByteEntry = std::uint8_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using CampaignActionRestorePlaceEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept;
using CampaignActionRestorePositionEntry = std::uint32_t (__fastcall*)(
    void* unit, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state, std::uint32_t skip_state_update) noexcept;
using CampaignActionRestoreWordCopyEntry = std::uint16_t* (__cdecl*)(
    const void* unit, std::uint16_t* output) noexcept;
using CampaignActionRestoreMaskEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t mask) noexcept;
using CampaignActionRestoreStoreEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t value) noexcept;
using CampaignActionRestoreOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinate) noexcept;
using CampaignActionRestoreActionClassEntry = std::uint32_t (__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using CampaignActionRestoreCandidateEntry = std::uint16_t* (__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t action_class) noexcept;
using CampaignActionRestorePairCopyEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using CampaignActionRestoreMethodEntry = void (__fastcall*)(
    void* unit, void* unused_edx) noexcept;
using CampaignActionRestoreForwardEntry = std::uint32_t (__fastcall*)(
    void* unit, void* unused_edx, const std::uint8_t* coordinate) noexcept;
using CampaignActionRestoreSelectEntry = void (__cdecl*)(
    std::uint8_t unit, std::uint8_t mode) noexcept;
using CampaignActionRestoreMapDimensionEntry = std::uint8_t (__cdecl*)() noexcept;

struct CampaignTransitionActionRestoreDependencies {
  CampaignActionRestoreFindUnitEntry find_unit;
  CampaignActionRestoreUnitByteEntry configuration_type;
  CampaignActionRestorePlaceEntry place_coordinate;
  CampaignActionRestorePositionEntry apply_position;
  CampaignActionRestoreUnitByteEntry read_status;
  CampaignActionRestoreUnitByteEntry read_branch;
  CampaignActionRestoreWordCopyEntry copy_coordinate_word;
  CampaignActionRestoreMaskEntry clear_branch_bits;
  CampaignActionRestoreMaskEntry set_branch_bits;
  CampaignActionRestoreStoreEntry store_status;
  CampaignActionRestoreMapDimensionEntry map_width;
  CampaignActionRestoreMapDimensionEntry map_height;
  CampaignActionRestoreOccupantEntry tile_occupant;
  CampaignActionRestoreActionClassEntry action_class;
  CampaignActionRestoreCandidateEntry nearest_candidate;
  CampaignActionRestorePairCopyEntry copy_pair;
  CampaignActionRestoreMethodEntry complete_unit_update;
  CampaignActionRestoreForwardEntry forward_saved_coordinate;
  CampaignActionRestoreStoreEntry store_target;
  CampaignActionRestoreUnitByteEntry read_unit_byte_04;
  CampaignActionRestoreSelectEntry select_action_image;
  CampaignActionRestoreMethodEntry refresh_action_map;
};

CampaignTransitionActionRestoreDependencies&
campaign_transition_action_restore_dependencies() noexcept;
void reset_campaign_transition_action_restore_dependencies() noexcept;

// Restore one campaign action unit at a requested byte coordinate. The routine
// preserves the unit's coordinate word, status byte and branch bits while it
// probes placement, optionally moves to the nearest compatible cell and runs the
// complete action-state update. A target below four is then stored after the
// action image and map cell are refreshed.
std::int32_t __fastcall restore_campaign_transition_action_unit(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t x, std::uint32_t y, std::uint32_t target) noexcept;

}  // namespace caocao::native
