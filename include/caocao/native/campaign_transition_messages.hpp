#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignTransitionRestoreEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uintptr_t text,
    std::uint32_t mode) noexcept;
using CampaignTransitionQueryEntry = std::uint32_t(__cdecl*)(
    const void* text, std::int32_t mode) noexcept;
using CampaignTransitionSelectionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::int32_t target, std::uint8_t state, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;

struct CampaignTransitionMessageDependencies {
  CampaignTransitionRestoreEntry restore_45965d;
  CampaignTransitionQueryEntry query_42de12;
  CampaignTransitionSelectionEntry select_457428;
  std::uint8_t* flag_4b2c10;
};

CampaignTransitionMessageDependencies&
campaign_transition_message_dependencies() noexcept;
void reset_campaign_transition_message_dependencies() noexcept;

// Native function 0x004333D2. Restore one fixed transition string, query the
// next transition choice and return one exactly when the query low byte is
// zero.
std::uint32_t __cdecl query_campaign_transition_4333d2() noexcept;

// Native function 0x00433404. Restore the transition header, selection and
// branch-specific descriptions, query the transition choice, restore the
// matching footer and return one exactly when the query low byte is zero.
std::uint32_t __cdecl prepare_campaign_transition_433404() noexcept;

}  // namespace caocao::native
