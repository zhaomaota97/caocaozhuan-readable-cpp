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
  CampaignInitializationLookupEntry find_unit_477adc;
  CampaignInitializationCoordinatesEntry coordinates_403360;
  CampaignInitializationCopyEntry copy_coordinates_4065a0;
  CampaignInitializationQueryEntry query_resource_41a284;
  CampaignInitializationRecordByteEntry record_byte_18_409600;
  std::uint16_t* coordinate_4b2c18;
  std::uint32_t* object_4b2c0c;
  std::uint32_t* object_4b2c04;
  std::uint32_t* record_4b2c14;
  std::uint8_t* flag_4b2c10;
  std::uint32_t* flag_4b2c08;
};

CampaignTransitionInitializationDependencies&
campaign_transition_initialization_dependencies() noexcept;
void reset_campaign_transition_initialization_dependencies() noexcept;

// Native function 0x00434F84. Resolve the three action-unit pointers, copy the
// record coordinate to the transition marker, count three resource probes and
// scan 0x68 five-byte records to decide whether the follow-up branch is active.
void __cdecl initialize_campaign_transition_434f84() noexcept;

}  // namespace caocao::native
