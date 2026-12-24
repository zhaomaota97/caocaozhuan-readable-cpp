#pragma once

#include <cstdint>

namespace caocao::native {

using SceneRenderLoopMethodEntry = void(__fastcall*)(void* object, void* unused_edx);
using SceneRenderLoopSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam);
using SceneRenderLoopNoArgEntry = void(__cdecl*)();
using SceneRenderLoopPresentEntry = std::uint32_t(__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t layer,
    std::uint32_t capture_only);
using SceneRenderLoopRefreshEntry = void(__fastcall*)(
    void* context, void* unused_edx, std::int32_t character, void* frame,
    std::int32_t frame_selector);
using SceneRenderLoopIndexedEntry = void(__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t index);
using SceneRenderLoopRenderEntry = void(__fastcall*)(
    void* scene, void* unused_edx, std::uint32_t layer, std::uint32_t record);
using SceneRenderLoopCursorEntry = std::uint32_t(__cdecl*)();
using SceneRenderLoopAvailableEntry = std::uint32_t(__fastcall*)(
    const void* scene, void* unused_edx, std::uint32_t index);
using SceneRenderLoopDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount);
using SceneRenderLoopRaiseEntry = void(__stdcall*)(
    std::uint32_t object, std::uint32_t type_info);

struct SceneRenderLoopDependencies {
  SceneRenderLoopMethodEntry sort_records;
  SceneRenderLoopMethodEntry mark_collisions;
  SceneRenderLoopSendMessageEntry send_message;
  SceneRenderLoopNoArgEntry retain_frame;
  SceneRenderLoopPresentEntry present_layer;
  SceneRenderLoopRefreshEntry refresh_character;
  SceneRenderLoopIndexedEntry capture_record;
  SceneRenderLoopRenderEntry render_record;
  SceneRenderLoopCursorEntry cursor_interaction_code;
  SceneRenderLoopNoArgEntry wait_for_timing;
  SceneRenderLoopAvailableEntry record_available;
  SceneRenderLoopMethodEntry update_sound;
  SceneRenderLoopNoArgEntry release_frame;
  SceneRenderLoopDeadlineEntry set_deadline;
  SceneRenderLoopMethodEntry destroy_scene_members;
  SceneRenderLoopRaiseEntry raise_cpp_exception;
};

// Exception-arm cleanup: destroy all scene members
// and then raise the native non-continuable C++ exception with metadata (0, 0).
void __cdecl scene_render_exception_cleanup(
    void* scene, const SceneRenderLoopDependencies& dependencies) noexcept;

// Finally-arm cleanup. When enabled is nonzero,
// pump one timing wait and present layer zero with capture_only cleared.
void __cdecl finalize_scene_render_loop(
    void* scene, std::uint32_t enabled,
    const SceneRenderLoopDependencies& dependencies) noexcept;

// Run the ordered scene-frame loop: sort and mark
// collisions, release the pending left-button-up message, then for every byte
// layer retain a frame, present it, refresh an optional character overlay, and
// capture/render every counted record. The cursor interaction result only
// suppresses the per-layer timing wait. A nonzero record-available result
// restarts the fixed scene sound before the frame is released and the deadline
// is reset from the scene's +0x04 amount. The finalizer optionally waits and
// presents layer zero again.
void __fastcall run_scene_render_loop(
    void* scene, void* unused_edx, void* render_context,
    std::uint32_t finalize_presentation,
    const SceneRenderLoopDependencies& dependencies) noexcept;

// Run the recovered scene-frame loop with the native default dependency set.
// This is the readable replacement for direct calls to native entry 0x00401E5C.
void __cdecl present_scene_render_loop(
    void* scene, void* render_context,
    std::uint32_t finalize_presentation) noexcept;

}  // namespace caocao::native
