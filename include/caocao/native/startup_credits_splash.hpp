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
  StartupCreditsNoArgEntry retain_frame_41e5db;
  StartupCreditsContainerEntry container_47fa40;
  StartupCreditsDrawBitmapEntry draw_bitmap_47e09b;
  StartupCreditsOffsetTextEntry render_offset_text_41ecf8;
  StartupCreditsConfigureSurfaceEntry configure_surface_47d239;
  StartupCreditsDrawTextEntry draw_text_41e9b4;
  StartupCreditsNoArgEntry release_frame_41e5f6;
  StartupCreditsNoArgEntry restore_palette_41e405;
  StartupCreditsDeadlineEntry set_deadline_403340;
  StartupCreditsNoArgEntry wait_for_deadline_42c4e0;
};

StartupCreditsSplashDependencies&
startup_credits_splash_dependencies() noexcept;
void reset_startup_credits_splash_dependencies() noexcept;

// Native function 0x00432385. Draw the fixed logo title, fade back in and
// render the centered production-group title through three shadow offsets.
void __cdecl render_startup_title_432385() noexcept;

// Native function 0x00432546. Draw the simplified-Chinese edition label, wait
// twenty ticks, then draw the two centered company-name lines and wait eighty.
void __cdecl render_startup_credits_432546() noexcept;

}  // namespace caocao::native
