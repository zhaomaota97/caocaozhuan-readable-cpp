#pragma once

#include <cstdint>

namespace caocao::native {

using SceneCompositionThreadEntry = std::uint32_t(__fastcall*)(void* object,
                                                                void* unused_edx);
using SceneCompositionLayerEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t row);
using SceneCompositionSurfaceEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::int32_t center_x, std::int32_t center_y,
    std::uint32_t force_redraw);
using SceneCompositionNoArgEntry = void(__cdecl*)();
using SceneCompositionStateEntry = std::uint32_t(__fastcall*)(
    const void* object);
using SceneCompositionSoundEntry = void(__fastcall*)(void* object);
using SceneCompositionResetEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t wait_for_thread);
using SceneCompositionDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount);
using SceneCompositionDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap);
using SceneCompositionRaiseEntry = void(__stdcall*)(
    std::uint32_t object, std::uint32_t type_info);

struct SceneCompositionRenderDependencies {
  SceneCompositionThreadEntry wait_for_thread;
  SceneCompositionNoArgEntry retain_frame;
  SceneCompositionLayerEntry load_layer;
  SceneCompositionSurfaceEntry render_surface;
  SceneCompositionNoArgEntry wait_for_timing;
  SceneCompositionStateEntry state_allows_action;
  SceneCompositionSoundEntry restart_sound;
  SceneCompositionNoArgEntry release_frame;
  SceneCompositionDeadlineEntry set_deadline;
  SceneCompositionDrawEntry draw_bitmap;
  SceneCompositionResetEntry reset_scene;
  SceneCompositionRaiseEntry raise_exception;
};

// Native function 0x00403014. Wait for the scene worker, then either reset an
// inactive scene or render every byte-counted layer in native order. Each layer
// retains and releases the frame around the surface composition, timing wait,
// action-state sound restart and deadline update. The final path waits once
// more and presents the cached primary bitmap.
void __fastcall render_scene_composition_403014(
    void* object, void* unused_edx, std::int32_t center_x,
    std::int32_t center_y,
    const SceneCompositionRenderDependencies& dependencies) noexcept;

// Native function 0x0040310A. Exception-arm cleanup resets the scene with
// thread waiting enabled, then raises the native metadata-(0, 0) C++ exception.
std::uintptr_t __cdecl scene_composition_exception_cleanup_40310a(
    void* object,
    const SceneCompositionRenderDependencies& dependencies) noexcept;

// Native function 0x00403123. Common cleanup restores the exception state and
// resets the scene with thread waiting enabled.
void __fastcall finalize_scene_composition_403123(
    void* object, void* unused_edx,
    const SceneCompositionRenderDependencies& dependencies) noexcept;

}  // namespace caocao::native
