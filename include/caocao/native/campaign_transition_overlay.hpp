#pragma once

#include <caocao/native/item_card_overlay.hpp>

#include <cstdint>

namespace caocao::native {

using CampaignFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using CampaignMethodValueEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using CampaignMethodEntry = void(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using CampaignNoArgEntry = void(__cdecl*)() noexcept;
using CampaignScrollEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept;
using CampaignClientRectEntry = std::int32_t(__stdcall*)(
    void* window, void* rectangle) noexcept;
using CampaignOffsetTextEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;
using CampaignConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using CampaignDrawTextEntry = void(__cdecl*)(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept;
using CampaignFormatEntry = std::int32_t(__cdecl*)(
    char* output, const char* format, std::uint32_t value) noexcept;
using CampaignItemCardEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, ItemCardRectangle* rectangle,
    std::int32_t width, const std::uint8_t* slots) noexcept;
using CampaignDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;

struct CampaignTransitionDependencies {
  CampaignFieldEntry width_455e44;
  CampaignFieldEntry height_455e6b;
  CampaignMethodValueEntry initialize_checkerboard_451cea;
  CampaignNoArgEntry pump_messages_47eac4;
  CampaignScrollEntry refresh_map_region_453b48;
  CampaignMethodValueEntry forward_4745fe;
  CampaignClientRectEntry get_client_rectangle;
  CampaignNoArgEntry retain_frame_41e5db;
  CampaignOffsetTextEntry render_offset_text_41ecf8;
  CampaignConfigureSurfaceEntry configure_surface_47d239;
  CampaignDrawTextEntry draw_text_41e9b4;
  CampaignNoArgEntry release_frame_41e5f6;
  CampaignMethodValueEntry set_deadline_403340;
  CampaignNoArgEntry wait_for_deadline_42c4e0;
  CampaignFormatEntry format_reward;
  CampaignMethodEntry restore_camera_451dab;
  CampaignMethodEntry refresh_map_453b13;
  CampaignItemCardEntry render_item_card_44b046;
  CampaignDelayEntry delay_42c646;
};

CampaignTransitionDependencies&
campaign_transition_dependencies() noexcept;
void reset_campaign_transition_dependencies() noexcept;

// Native function 0x0044B5A8. Animate the campaign-end checkerboard from both
// edges toward the center, select the full-campaign or single-battle labels,
// render the 48/64-pixel title and result panels, format the full-campaign
// reward and optional item cards, then reveal the map from bottom to top.
void __fastcall render_campaign_transition_44b5a8(
    void* receiver, void* unused_edx, std::uint32_t reward,
    const std::uint8_t* slots, std::int32_t alternate_path) noexcept;

// Native function 0x0044BAC2. Animate the checkerboard inward around the fixed
// GBK "battle begins" label, wait twenty ticks, then restore the camera and
// reveal the map one row at a time from top to bottom.
void __fastcall render_battle_begin_overlay_44bac2(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0044BD27. Fill the checkerboard from top to bottom, draw
// the fixed "victory conditions" heading, wrap the supplied condition text at
// thirty bytes per line, append the native turn-limit line, then restore the
// camera and reveal the map from top to bottom.
void __fastcall render_victory_condition_overlay_44bd27(
    void* receiver, void* unused_edx, const char* condition) noexcept;

}  // namespace caocao::native
