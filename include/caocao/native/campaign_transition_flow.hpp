#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignFlowNoArgEntry = void (__cdecl*)() noexcept;
using CampaignFlowPredicateEntry = std::uint32_t (__cdecl*)() noexcept;
using CampaignFlowRestoreEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uintptr_t text,
    std::uint32_t mode) noexcept;

struct CampaignTransitionFlowDependencies {
  CampaignFlowNoArgEntry initialize_434f84;
  CampaignFlowPredicateEntry prepare_433404;
  CampaignFlowNoArgEntry render_first_page_43353c;
  CampaignFlowPredicateEntry query_4333d2;
  CampaignFlowNoArgEntry render_second_page_4337f4;
  CampaignFlowNoArgEntry render_third_page_433bc8;
  CampaignFlowNoArgEntry render_fourth_page_43419f;
  CampaignFlowNoArgEntry finish_common_433512;
  CampaignFlowNoArgEntry conditional_4347ff;
  CampaignFlowNoArgEntry conditional_434d33;
  CampaignFlowRestoreEntry restore_45965d;
  std::uint8_t* flag_4b2c10;
  std::uint32_t* value_4b2c08;
};

CampaignTransitionFlowDependencies&
campaign_transition_flow_dependencies() noexcept;
void reset_campaign_transition_flow_dependencies() noexcept;

// Native function 0x00433359. Run the transition-page sequence with each next
// page gated by 0x004333D2, finish the first branch through 0x00433512, run the
// two global-state follow-ups and restore the fixed closing text.
void __cdecl render_campaign_transition_flow_433359() noexcept;

}  // namespace caocao::native
