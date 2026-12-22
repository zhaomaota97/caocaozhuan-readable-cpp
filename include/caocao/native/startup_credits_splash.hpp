#pragma once

#include <cstdint>

namespace caocao::native {

using StartupCreditsNoArgEntry = void (__cdecl*)() noexcept;
using StartupCreditsContainerEntry = std::uintptr_t (__cdecl*)(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using StartupCreditsDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using StartupCreditsOffsetTextEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;
using StartupCreditsConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StartupCreditsDrawTextEntry = void (__cdecl*)(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text, std::uint32_t center_horizontal,
    std::uint32_t top_left, std::uint32_t length) noexcept;
using StartupCreditsDeadlineEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t amount) noexcept;

struct StartupCreditsSplashDependencies {
  StartupCreditsNoArgEntry retain_frame;
  StartupCreditsContainerEntry container;
  StartupCreditsDrawBitmapEntry draw_bitmap_draw_map_viewport_border;
  StartupCreditsOffsetTextEntry render_offset_text;
  StartupCreditsConfigureSurfaceEntry configure_surface_render_campaign_transition;
  StartupCreditsDrawTextEntry draw_text_render_campaign_transition;
  StartupCreditsNoArgEntry release_frame;
  StartupCreditsNoArgEntry restore_palette;
  StartupCreditsDeadlineEntry set_deadline;
  StartupCreditsNoArgEntry wait_for_deadline;
};

StartupCreditsSplashDependencies&
startup_credits_splash_dependencies() noexcept;
void reset_startup_credits_splash_dependencies() noexcept;

// Native function 0x00432385. Draw the fixed logo title, fade back in and
// render the centered production-group title through three shadow offsets.
void __cdecl render_startup_title() noexcept;

// Native function 0x00432546. Draw the simplified-Chinese edition label, wait
// twenty ticks, then draw the two centered company-name lines and wait eighty.
void __cdecl render_startup_credits() noexcept;

}  // namespace caocao::native
