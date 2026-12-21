#pragma once

#include <cstdint>

namespace caocao::native {

using CampaignFirstPagePairEntry = std::uintptr_t (__fastcall*)(
    void* pair, void* unused_edx) noexcept;
using CampaignFirstPageRestoreEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uintptr_t text,
    std::uint32_t mode) noexcept;
using CampaignFirstPageTileEntry = void (__cdecl*)(
    std::uint32_t packed_coordinates) noexcept;
using CampaignFirstPageSelectionEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::int32_t target, std::uint8_t state, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using CampaignFirstPageDeadlineEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t amount) noexcept;
using CampaignFirstPageMethodEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using CampaignFirstPageEventEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t value, std::uint32_t first,
    std::uint32_t second) noexcept;

struct CampaignTransitionFirstPageDependencies {
  CampaignFirstPagePairEntry initialize_pair_45f710;
  CampaignFirstPageRestoreEntry restore_45965d;
  CampaignFirstPageTileEntry mark_tile_433726;
  CampaignFirstPageTileEntry clear_tile_43378d;
  CampaignFirstPageSelectionEntry select_457428;
  CampaignFirstPageDeadlineEntry set_deadline_403340;
  void (__cdecl* wait_42c4e0)() noexcept;
  CampaignFirstPageMethodEntry reset_44049e;
  CampaignFirstPageEventEntry event_45778f;
  CampaignFirstPageMethodEntry refresh_map_453e32;
  std::uint16_t* coordinate_4b2c18;
  std::uint32_t* object_4b2c0c;
};

CampaignTransitionFirstPageDependencies&
campaign_transition_first_page_dependencies() noexcept;
void reset_campaign_transition_first_page_dependencies() noexcept;

// Native function 0x0043353C. Show the basic interface explanation, advance
// the marked map cell six rows with four-tick waits, display the three status
// windows, reset the fixed action record, refresh the map and clear the marker.
void __cdecl render_campaign_transition_first_page_43353c() noexcept;

}  // namespace caocao::native
