#pragma once

#include <caocao/native/campaign_transition_second_page.hpp>

#include <cstdint>

namespace caocao::native {

using CampaignFourthPageHoverEntry = void (__fastcall*)(
    void* map, void* unused_edx, const std::uint8_t* coordinates,
    std::int32_t scroll_interaction) noexcept;

struct CampaignTransitionFourthPageDependencies {
  CampaignSecondPagePairEntry initialize_pair;
  CampaignSecondPageTileEntry mark_tile;
  CampaignSecondPageTileEntry clear_tile;
  CampaignSecondPageEventEntry event;
  CampaignSecondPageRestoreEntry restore;
  CampaignSecondPageSelectionEntry select_campaign_transition_first_page_dependencies;
  CampaignSecondPageDeadlineEntry set_deadline;
  void (__cdecl* wait_animate_action_unit_frames)() noexcept;
  CampaignSecondPageSoundEntry sound_render_campaign_transition_third_page;
  CampaignFourthPageHoverEntry hover;
  CampaignSecondPageMethodEntry refresh_state;
  CampaignSecondPageMethodEntry refresh_region;
  CampaignSecondPageCoordinatesEntry coordinates_render_campaign_transition_second_page;
  CampaignSecondPageCopyEntry copy_coordinates;
  CampaignSecondPageActionRestoreEntry action_restore;
  CampaignSecondPageMethodEntry reset_campaign_transition_first_page;
  std::uint16_t* coordinate_render_campaign_transition_fourth_page;
  std::uint32_t* object_render_campaign_transition_second_page;
  std::uint32_t* record;
};

CampaignTransitionFourthPageDependencies&
campaign_transition_fourth_page_dependencies() noexcept;
void reset_campaign_transition_fourth_page_dependencies() noexcept;

// Native function 0x0043419F. Render the final transition explanation, move
// the marker down and right, inspect the hovered unit, restore the fixed action
// target, move the marker back, reset the action object and finish all text,
// selection and event operations in native order.
void __cdecl render_campaign_transition_fourth_page() noexcept;

}  // namespace caocao::native
