#pragma once

#include <cstdint>

namespace caocao::native {

using SplashFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using SplashNoArgEntry = void(__cdecl*)() noexcept;
using SplashMethodValueEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using SplashClientRectEntry = std::int32_t(__stdcall*)(
    void* window, std::int32_t* rectangle) noexcept;
using SplashConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using SplashDrawTextEntry = void(__cdecl*)(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t width, const char* text, std::uint32_t first_flag,
    std::uint32_t second_flag, std::uint32_t length) noexcept;
using SplashDeadlineEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t amount) noexcept;
using SplashDelayEntry = void(__cdecl*)(std::uint32_t iterations) noexcept;
using SplashRenderOffsetEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;

struct OffsetTextRenderDependencies {
  SplashConfigureSurfaceEntry configure_surface_47d239;
  SplashDrawTextEntry draw_text_41e9b4;
};

OffsetTextRenderDependencies& offset_text_render_dependencies() noexcept;
void reset_offset_text_render_dependencies() noexcept;

struct StartupSplashDependencies {
  SplashFieldEntry fixed_surface_field_40be40;
  SplashNoArgEntry compact_text_476870;
  SplashNoArgEntry compact_notice_476882;
  SplashMethodValueEntry set_surface_state_40ed36;
  SplashMethodValueEntry set_shadow_40ed0a;
  SplashMethodValueEntry set_tail_color_40ecbc;
  SplashMethodValueEntry set_color_40ec84;
  SplashClientRectEntry get_client_rect;
  SplashNoArgEntry refresh_rectangle_47d340;
  SplashRenderOffsetEntry render_offset_41ecf8;
  SplashDrawTextEntry draw_text_41e9b4;
  SplashNoArgEntry restore_palette_41e405;
  SplashDeadlineEntry set_deadline_403340;
  SplashDelayEntry delay_42c646;
  SplashNoArgEntry fade_41e5c2;
};

StartupSplashDependencies& startup_splash_dependencies() noexcept;
void reset_startup_splash_dependencies() noexcept;

// Native function 0x0041ECF8. Offset all four rectangle edges, configure the
// four-pixel secondary surface border and render the half-width text block.
void __cdecl render_offset_text_41ecf8(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept;

// Native function 0x0040B940. Show one of five fixed startup splash title
// images, followed by the supplied title, through two shadow and delay phases.
void __cdecl show_startup_splash_40b940(
    std::uint32_t selector, const char* text) noexcept;

}  // namespace caocao::native
