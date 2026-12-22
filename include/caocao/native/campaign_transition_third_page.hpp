#pragma once

#include <caocao/native/campaign_transition_second_page.hpp>

#include <cstdint>

namespace caocao::native {

using CampaignThirdPageMapModeEntry = void (__fastcall*)(
    void* map, void* unused_edx, std::uint32_t mode) noexcept;
using CampaignThirdPageMapInitializeEntry = void (__fastcall*)(
    void* state, void* unused_edx) noexcept;
using CampaignThirdPagePairDispatchEntry = void (__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* pair,
    std::uint32_t first, std::uint32_t second) noexcept;
using CampaignThirdPageDialogInitializeEntry = void (__fastcall*)(
    void* dialog, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using CampaignThirdPageNoArgEntry = std::uint32_t (__cdecl*)() noexcept;

struct CampaignTransitionThirdPageDependencies {
  CampaignSecondPagePairEntry initialize_pair;
  CampaignSecondPageRestoreEntry restore;
  CampaignSecondPageTileEntry mark_tile;
  CampaignSecondPageTileEntry clear_tile;
  CampaignSecondPageActionRestoreEntry action_restore;
  CampaignSecondPageSelectionEntry select_457428;
  CampaignSecondPageDeadlineEntry set_deadline;
  void (__cdecl* wait_42c4e0)() noexcept;
  CampaignSecondPageEventEntry event;
  CampaignSecondPageSoundEntry sound_47467a;
  CampaignSecondPageScoreEntry score_43f74f;
  CampaignSecondPageCoordinatesEntry coordinates_403360;
  CampaignSecondPageCopyEntry copy_coordinates;
  CampaignSecondPageRenderEntry render_438308;
  CampaignSecondPageStoreEntry store_4350f0;
  CampaignSecondPageVariantEntry variant;
  CampaignSecondPageOutlineEntry outline;
  CampaignSecondPageMethodEntry refresh_state;
  CampaignSecondPageMethodEntry refresh_region;
  CampaignThirdPageMapModeEntry set_map_mode;
  CampaignThirdPagePairDispatchEntry dispatch_pair;
  CampaignThirdPageMapInitializeEntry initialize_map_44a88a;
  CampaignThirdPageDialogInitializeEntry initialize_dialog;
  CampaignSecondPageStoreEntry store_dialog_435110;
  CampaignSecondPageStoreEntry store_dialog_435130;
  CampaignThirdPageNoArgEntry finalize_dialog;
  std::uint16_t* coordinate_4b2c18;
  std::uint32_t* object_4b2c0c;
  std::uint32_t* record;
};

CampaignTransitionThirdPageDependencies&
campaign_transition_third_page_dependencies() noexcept;
void reset_campaign_transition_third_page_dependencies() noexcept;

// Native function 0x00433BC8. Show the third interface explanation, move the
// marker through the vertical status sequence, render the action twice, run
// the embedded dialog and map initialization, and finish the text/event flow.
void __cdecl render_campaign_transition_third_page() noexcept;

}  // namespace caocao::native
