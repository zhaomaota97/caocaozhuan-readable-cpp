#pragma once

#include <caocao/native/campaign_transition_second_page.hpp>

#include <cstdint>

namespace caocao::native {

using CampaignFourthPageHoverEntry = void (__fastcall*)(
    void* map, void* unused_edx, const std::uint8_t* coordinates,
    std::int32_t scroll_interaction) noexcept;

struct CampaignTransitionFourthPageDependencies {
  CampaignSecondPagePairEntry initialize_pair_45f710;
  CampaignSecondPageTileEntry mark_tile_433726;
  CampaignSecondPageTileEntry clear_tile_43378d;
  CampaignSecondPageEventEntry event_45778f;
  CampaignSecondPageRestoreEntry restore_45965d;
  CampaignSecondPageSelectionEntry select_457428;
  CampaignSecondPageDeadlineEntry set_deadline_403340;
  void (__cdecl* wait_42c4e0)() noexcept;
  CampaignSecondPageSoundEntry sound_47467a;
  CampaignFourthPageHoverEntry hover_45576d;
  CampaignSecondPageMethodEntry refresh_state_453e32;
  CampaignSecondPageMethodEntry refresh_region_453b13;
  CampaignSecondPageCoordinatesEntry coordinates_403360;
  CampaignSecondPageCopyEntry copy_coordinates_4065a0;
  CampaignSecondPageActionRestoreEntry action_restore_459487;
  CampaignSecondPageMethodEntry reset_44049e;
  std::uint16_t* coordinate_4b2c18;
  std::uint32_t* object_4b2c04;
  std::uint32_t* record_4b2c14;
};

CampaignTransitionFourthPageDependencies&
campaign_transition_fourth_page_dependencies() noexcept;
void reset_campaign_transition_fourth_page_dependencies() noexcept;

// Native function 0x0043419F. Render the final transition explanation, move
// the marker down and right, inspect the hovered unit, restore the fixed action
// target, move the marker back, reset the action object and finish all text,
// selection and event operations in native order.
void __cdecl render_campaign_transition_fourth_page_43419f() noexcept;

}  // namespace caocao::native
