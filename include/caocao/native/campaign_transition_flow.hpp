#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignFlowNoArgEntry = void (__cdecl*)() noexcept;
using CampaignFlowPredicateEntry = std::uint32_t (__cdecl*)() noexcept;
using CampaignFlowRestoreEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uintptr_t text,
    std::uint32_t mode) noexcept;

struct CampaignTransitionFlowDependencies {
  CampaignFlowNoArgEntry initialize_campaign_transition_flow_dependencies;
  CampaignFlowPredicateEntry prepare_campaign_transition_flow_dependencies;
  CampaignFlowNoArgEntry render_first_page;
  CampaignFlowPredicateEntry query_render_campaign_transition_flow;
  CampaignFlowNoArgEntry render_second_page;
  CampaignFlowNoArgEntry render_third_page;
  CampaignFlowNoArgEntry render_fourth_page;
  CampaignFlowNoArgEntry finish_common;
  CampaignFlowNoArgEntry conditional_campaign_transition_flow_dependencies_slot_1;
  CampaignFlowNoArgEntry conditional_campaign_transition_flow_dependencies_slot_2;
  CampaignFlowRestoreEntry restore;
  std::uint8_t* flag_run_campaign_transition_followup;
  std::uint32_t* value_campaign_transition_flow_dependencies;
};

CampaignTransitionFlowDependencies&
campaign_transition_flow_dependencies() noexcept;
void reset_campaign_transition_flow_dependencies() noexcept;

// Native function 0x00433359. Run the transition-page sequence with each next
// page gated by 0x004333D2, finish the first branch through 0x00433512, run the
// two global-state follow-ups and restore the fixed closing text.
void __cdecl render_campaign_transition_flow() noexcept;

}  // namespace caocao::native
