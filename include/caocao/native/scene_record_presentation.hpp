#pragma once

#include <caocao/native/scene_layer_presentation.hpp>

#include <cstdint>

namespace caocao::native {

using SceneBlendedBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* pixels, void* target,
    std::uint32_t state, std::uint8_t selector, std::int32_t mode,
    void* overlay, std::uint8_t variant) noexcept;
using SceneCombinedBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* image, void* second_image, void* pixels,
    void* target, std::uint32_t state, void* overlay,
    std::uint8_t variant) noexcept;

struct SceneRecordPresentationDependencies {
  SceneFrameEntry begin_frame;
  SceneFrameEntry end_frame;
  SceneSurfaceStateEntry select_surface_state;
  SceneBitmapEntry draw_bitmap;
  SceneBlendedBitmapEntry draw_blended_bitmap;
  SceneCombinedBitmapEntry draw_combined_bitmap;
};

// Native function 0x0040227F. Render one translated scene record from the
// selected layer descriptor, choosing the layered, blended or plain two-pass
// path while preserving all byte masks and pointer-table indexes.
void render_scene_record_40227f(
    const void* scene, std::uint32_t layer, std::uint32_t record,
    const SceneRecordPresentationDependencies& dependencies) noexcept;

}  // namespace caocao::native
