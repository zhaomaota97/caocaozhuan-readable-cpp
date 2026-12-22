#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignInitializationLookupEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using CampaignInitializationRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignInitializationQueryEntry = std::uint32_t (__cdecl*)(
    std::uint32_t identifier) noexcept;
using CampaignInitializationCoordinatesEntry =
    const std::uint8_t* (__fastcall*)(
        const void* record, void* unused_edx) noexcept;
using CampaignInitializationCopyEntry = void* (__fastcall*)(
    void* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;

struct CampaignTransitionInitializationDependencies {
  CampaignInitializationLookupEntry find_unit;
  CampaignInitializationCoordinatesEntry coordinates_render_campaign_transition_second_page;
  CampaignInitializationCopyEntry copy_coordinates;
  CampaignInitializationQueryEntry query_resource;
  CampaignInitializationRecordByteEntry record_byte_18;
  std::uint16_t* coordinate_render_campaign_transition_fourth_page;
  std::uint32_t* object_campaign_transition_first_page_dependencies;
  std::uint32_t* object_render_campaign_transition_second_page;
  std::uint32_t* record;
  std::uint8_t* flag_run_campaign_transition_followup;
  std::uint32_t* flag_initialize_campaign_transition;
};

CampaignTransitionInitializationDependencies&
campaign_transition_initialization_dependencies() noexcept;
void reset_campaign_transition_initialization_dependencies() noexcept;

// Native function 0x00434F84. Resolve the three action-unit pointers, copy the
// record coordinate to the transition marker, count three resource probes and
// scan 0x68 five-byte records to decide whether the follow-up branch is active.
void __cdecl initialize_campaign_transition() noexcept;

}  // namespace caocao::native
