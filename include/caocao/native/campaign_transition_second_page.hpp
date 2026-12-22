#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignSecondPagePairEntry = std::uintptr_t (__fastcall*)(
    void* pair, void* unused_edx) noexcept;
using CampaignSecondPageRestoreEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uintptr_t text,
    std::uint32_t mode) noexcept;
using CampaignSecondPageTileEntry = void (__cdecl*)(
    std::uint32_t packed_coordinates) noexcept;
using CampaignSecondPageActionRestoreEntry = std::int32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t x, std::uint32_t y, std::uint32_t target) noexcept;
using CampaignSecondPageSelectionEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::int32_t target, std::uint8_t state, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using CampaignSecondPageDeadlineEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t amount) noexcept;
using CampaignSecondPageMethodEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using CampaignSecondPageEventEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t value, std::uint32_t first,
    std::uint32_t second) noexcept;
using CampaignSecondPageSoundEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart) noexcept;
using CampaignSecondPageScoreEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignSecondPageCoordinatesEntry = const std::uint8_t* (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignSecondPageCopyEntry = void* (__fastcall*)(
    void* pair, void* unused_edx, const std::uint8_t* source) noexcept;
using CampaignSecondPageRenderEntry = std::uint8_t (__fastcall*)(
    void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t score, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::int32_t variant) noexcept;
using CampaignSecondPageStoreEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using CampaignSecondPageVariantEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using CampaignSecondPageOutlineEntry = void (__fastcall*)(
    void* map, void* unused_edx, std::uint32_t packed_coordinate,
    std::uint32_t pattern, std::uint32_t include_center) noexcept;

struct CampaignTransitionSecondPageDependencies {
  CampaignSecondPagePairEntry initialize_pair;
  CampaignSecondPageRestoreEntry restore;
  CampaignSecondPageTileEntry mark_tile;
  CampaignSecondPageTileEntry clear_tile;
  CampaignSecondPageActionRestoreEntry action_restore;
  CampaignSecondPageSelectionEntry select_campaign_transition_first_page_dependencies;
  CampaignSecondPageDeadlineEntry set_deadline;
  void (__cdecl* wait_animate_action_unit_frames)() noexcept;
  CampaignSecondPageMethodEntry reset_campaign_transition_first_page;
  CampaignSecondPageEventEntry event;
  CampaignSecondPageSoundEntry sound_render_campaign_transition_third_page;
  CampaignSecondPageScoreEntry score_campaign_transition_second_page_dependencies;
  CampaignSecondPageCoordinatesEntry coordinates_render_campaign_transition_second_page;
  CampaignSecondPageCopyEntry copy_coordinates;
  CampaignSecondPageRenderEntry render_campaign_transition_second_page_dependencies;
  CampaignSecondPageStoreEntry store_update_action_panel;
  CampaignSecondPageVariantEntry variant;
  CampaignSecondPageOutlineEntry outline;
  CampaignSecondPageMethodEntry refresh_state;
  CampaignSecondPageMethodEntry refresh_region;
  std::uint16_t* coordinate_render_campaign_transition_fourth_page;
  std::uint32_t* object_render_campaign_transition_second_page;
  std::uint32_t* record;
};

CampaignTransitionSecondPageDependencies&
campaign_transition_second_page_dependencies() noexcept;
void reset_campaign_transition_second_page_dependencies() noexcept;

// Native function 0x004337F4. Show the second interface explanation, move the
// marked row, restore the fixed action record, render its object and both map
// selections, and then run the remaining text and event sequence.
void __cdecl render_campaign_transition_second_page() noexcept;

}  // namespace caocao::native
