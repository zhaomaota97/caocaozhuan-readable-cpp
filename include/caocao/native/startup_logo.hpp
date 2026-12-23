#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using StartupLogoNoArgEntry = void(__cdecl*)() noexcept;
using StartupLogoValueEntry = void(__cdecl*)(std::uint32_t) noexcept;
using StartupLogoByteValueEntry = void(__cdecl*)(std::uint8_t) noexcept;
using StartupLogoTwoValueEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using StartupLogoDeadlineEntry = void(__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StartupLogoRecordLoadEntry = void(__cdecl*)(
    void*, std::uint32_t) noexcept;
using StartupLogoRecordWidthEntry = std::int32_t(__fastcall*)(
    const void*, void*) noexcept;
using StartupLogoRecordConfigurationEntry = bool(__cdecl*)(
    std::uint32_t) noexcept;
using StartupLogoCStringEntry = std::uint8_t*(__cdecl*)(void*) noexcept;
using StartupLogoContainerEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StartupLogoResourceOpenEntry = bool(__fastcall*)(
    void*, void*, const char*) noexcept;
using StartupLogoResourceDecodeEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::int32_t, void*) noexcept;
using StartupLogoHandleEntry = std::uint32_t(__fastcall*)(
    std::uint32_t*) noexcept;
using StartupLogoDrawBitmapEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept;
using StartupLogoCaptureBitmapEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*) noexcept;
using StartupLogoConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StartupLogoTextLayoutValueEntry = void(__cdecl*)(std::uint32_t) noexcept;
using StartupLogoTextLayoutPositionEntry = void(__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using StartupLogoTextLengthEntry = std::uint32_t(__cdecl*)(
    const char*) noexcept;
using StartupLogoTextDrawEntry = void(__cdecl*)(
    const std::int32_t*, std::int32_t, std::int32_t, const char*,
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using StartupLogoFormattedEntry = void(__cdecl*)(
    const char*, const std::uint32_t*, std::uint32_t) noexcept;
using StartupLogoFillPixelsEntry = void(__cdecl*)(
    std::uint8_t*, std::uint32_t, std::uint32_t) noexcept;
using StartupLogoGrayPixelsEntry = void(__cdecl*)(
    std::uint8_t*, std::int32_t, std::int32_t) noexcept;
using StartupLogoCopyPixelsEntry = void*(__cdecl*)(
    const void*, void*, std::uint32_t) noexcept;
using StartupLogoBlendPixelsEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, const std::uint8_t*,
    const std::uint8_t*, std::uint8_t*, std::uint8_t, std::int32_t,
    const std::uint8_t*, std::uint8_t) noexcept;
using StartupLogoClassNameEntry = const char*(__cdecl*)(
    std::uint8_t) noexcept;
using StartupLogoStopCdEntry = std::uint32_t(__fastcall*)(
    void*) noexcept;
using StartupLogoSelectTrackEntry = void(__fastcall*)(
    void*, std::uint32_t) noexcept;
using StartupLogoStopSoundEntry = void(__fastcall*)(
    void*) noexcept;
using StartupLogoHolderEntry = void(__fastcall*)(void*) noexcept;

struct StartupLogoDependencies {
  StartupLogoRecordLoadEntry load_record;
  StartupLogoRecordWidthEntry record_width;
  StartupLogoRecordConfigurationEntry action_record_configuration_is_clear;
  StartupLogoCStringEntry copy_nondigits;
  StartupLogoContainerEntry container;
  StartupLogoResourceOpenEntry open_resource;
  StartupLogoResourceDecodeEntry decode_resource;
  StartupLogoHandleEntry close_owned_handle;
  StartupLogoHandleEntry release_owned_handle;
  StartupLogoValueEntry select_surface;
  StartupLogoNoArgEntry refresh_surface;
  StartupLogoConfigureSurfaceEntry configure_primary;
  StartupLogoConfigureSurfaceEntry configure_secondary;
  StartupLogoTextLayoutValueEntry set_text_state;
  StartupLogoTextLayoutValueEntry set_text_shadow;
  StartupLogoTextLayoutValueEntry set_text_color;
  StartupLogoTextLayoutValueEntry set_text_shadow_color;
  StartupLogoTextLayoutValueEntry set_text_tail_color;
  StartupLogoTextLayoutPositionEntry move_text;
  StartupLogoDrawBitmapEntry draw_bitmap;
  StartupLogoCaptureBitmapEntry capture_bitmap;
  StartupLogoTextLengthEntry string_length;
  StartupLogoTextDrawEntry draw_oriented_text;
  StartupLogoFormattedEntry draw_formatted;
  StartupLogoFillPixelsEntry fill_pixels;
  StartupLogoGrayPixelsEntry gray_pixels;
  StartupLogoCopyPixelsEntry copy_pixels;
  StartupLogoBlendPixelsEntry blend_pixels;
  StartupLogoClassNameEntry class_name;
  StartupLogoNoArgEntry retain_frame;
  StartupLogoNoArgEntry release_frame;
  StartupLogoDeadlineEntry set_deadline;
  StartupLogoNoArgEntry wait_for_deadline;
  StartupLogoNoArgEntry animate_palette;
  StartupLogoNoArgEntry restore_palette;
  StartupLogoNoArgEntry release_and_fade_palette;
  StartupLogoNoArgEntry sort_action_records;
  StartupLogoTwoValueEntry load_palette;
  StartupLogoNoArgEntry render_title;
  StartupLogoNoArgEntry render_credits;
  StartupLogoStopCdEntry stop_cd_audio;
  StartupLogoSelectTrackEntry select_cd_track;
  StartupLogoStopSoundEntry stop_sound;
  StartupLogoValueEntry run_cursor_hold;
  StartupLogoHolderEntry construct_resource_holder;
  StartupLogoHolderEntry initialize_audio_holder;
  StartupLogoHolderEntry destroy_audio_holder;
  StartupLogoHolderEntry destroy_resource_holder;
  StartupLogoNoArgEntry render_logo_text;
  StartupLogoValueEntry render_logo_page;
  StartupLogoByteValueEntry render_logo_frame;
};

StartupLogoDependencies& startup_logo_dependencies() noexcept;
void reset_startup_logo_dependencies() noexcept;

// Mutable native cursor at 0x004B2B28. It advances past each semicolon-
// terminated text block consumed by 0x00431504.
std::uint32_t& startup_logo_text_record_index() noexcept;

// Render the fixed-width, centred startup text block selected by the mutable
// record cursor.
void __cdecl render_startup_logo_text() noexcept;

// Present one of the twenty-six native portrait/statistics pages.
void __cdecl render_startup_logo_page(std::uint32_t page) noexcept;

// Present the final startup title page and optionally decode LOGO pages one
// through three.
void __cdecl render_startup_logo_frame(std::uint8_t page) noexcept;

// Run the complete twenty-four-page LOGO sequence, the final frame, the title
// image, and the final audio/input cleanup in the original order.
void __cdecl initialize_startup_logo_layout(std::uint8_t page) noexcept;

}  // namespace caocao::native
