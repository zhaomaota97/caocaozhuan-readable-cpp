#pragma once

#include <cstdint>

namespace caocao::native {

using SceneSurfaceConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using SceneSurfaceFrameEntry = bool(__cdecl*)(std::int32_t operation) noexcept;
using SceneSurfaceDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using SceneSurfaceCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using SceneSurfaceAdvanceEntry = std::uint32_t(__fastcall*)(
    void* object, std::uint32_t amount) noexcept;
using SceneSurfaceShadeEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    std::uint8_t* source, std::uint8_t* destination,
    std::uint32_t ignored_mode, std::uint8_t blend_amount,
    std::int32_t mode, std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept;
using SceneSurfaceLayerEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* blend_mask, const std::uint8_t* source,
    std::uint8_t* destination, std::uint32_t ignored_mode,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;
using SceneSurfaceBlendEntry = void(__cdecl*)(
    std::int32_t width, std::int32_t height,
    const std::uint8_t* mask, const std::uint8_t* blend_mask,
    const std::uint8_t* source, std::uint8_t* destination,
    const std::uint8_t* optional_palette, std::uint8_t factor) noexcept;

struct SceneSurfaceCompositionDependencies {
  SceneSurfaceConfigureEntry configure_surface;
  SceneSurfaceFrameEntry advance_frame;
  SceneSurfaceDrawEntry draw_bitmap;
  SceneSurfaceCaptureEntry capture_bitmap;
  SceneSurfaceAdvanceEntry advance;
  SceneSurfaceShadeEntry shade_layers;
  SceneSurfaceLayerEntry draw_layers;
  SceneSurfaceBlendEntry blend_layers;
};

SceneSurfaceCompositionDependencies&
scene_surface_composition_dependencies() noexcept;
void reset_scene_surface_composition_dependencies() noexcept;

// Native function 0x004300C8. Blend one indexed source through a mask and an
// optional second mask, using the native fixed palette and reverse lookup.
void blend_layered_bitmaps_4300c8(
    std::int32_t width, std::int32_t height,
    const std::uint8_t* mask, const std::uint8_t* blend_mask,
    const std::uint8_t* source, std::uint8_t* destination,
    const std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept;

// Native function 0x00430369. Compose the two optional layers into the
// destination buffer, configure surface state zero and draw the result.
void draw_layered_bitmap_430369(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* blend_mask, const std::uint8_t* source,
    std::uint8_t* destination, std::uint32_t ignored_mode,
    const std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept;

// Native function 0x00402CB5. Center the requested camera rectangle, retain
// the prior capture only when it moved, allocate the composite destination on
// demand, and dispatch to the no-layer, shaded or two-layer native renderer.
void __fastcall render_scene_surface_402cb5(
    void* object, void* unused_edx, std::int32_t center_x, std::int32_t center_y,
    std::uint32_t force_redraw) noexcept;

}  // namespace caocao::native
