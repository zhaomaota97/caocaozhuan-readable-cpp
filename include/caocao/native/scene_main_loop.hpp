#pragma once

#include <cstdint>

namespace caocao::native {

using SceneLoopEntry = void(__cdecl*)() noexcept;
using SceneInputReadEntry = std::uint8_t(__fastcall*)(void*, void*) noexcept;
using SceneInputSubmitEntry =
    void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using SceneLoopPrepareEntry = void(__fastcall*)(void*, void*) noexcept;
using SceneLoopQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using SceneLoopUpdateEntry = std::uint32_t(__cdecl*)() noexcept;
using SceneLoopWindowEntry = void(__cdecl*)(std::uint32_t, std::uint32_t) noexcept;

struct SceneMainLoopDependencies {
  SceneLoopEntry initialize;
  SceneInputReadEntry read_input;
  SceneInputSubmitEntry submit_input;
  SceneLoopPrepareEntry prepare_scene;
  SceneLoopQueryEntry query_mode;
  SceneLoopEntry maintain_status_records;
  SceneLoopEntry refresh_resource;
  SceneLoopUpdateEntry update_scene;
  SceneLoopEntry update_status;
  SceneLoopEntry render_front;
  SceneLoopEntry retain_frame;
  SceneLoopEntry render_back;
  SceneLoopEntry release_frame;
  SceneLoopWindowEntry set_window_state;
  SceneLoopEntry update_environment;
  volatile std::uint32_t* scene_mode;
  volatile std::uint32_t* transition_state;
};

SceneMainLoopDependencies& scene_main_loop_dependencies() noexcept;
void reset_scene_main_loop_dependencies() noexcept;

// Production bridges from the recovered callback ABI to the readable helper
// implementations used by the native scene loop.
std::uint8_t __fastcall read_native_scene_input(void* object,
                                                void* unused_edx) noexcept;
void __fastcall submit_native_scene_input(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
void __fastcall prepare_native_scene_frame(
    void* tracker, void* unused_edx) noexcept;
std::uint32_t __cdecl update_native_scene_frame() noexcept;
void __cdecl apply_native_scene_window_transition(
    std::uint32_t mode, std::uint32_t value) noexcept;

// Run the native scene loop. Each pass consumes one low input byte, clears the
// transition dword, prepares and refreshes the scene, runs the update callback,
// and stops before rendering when transition bits 0x6E are set. A full pass
// updates status, renders between frame retention, submits window arguments
// zero and 0xFF, updates the environment and re-tests bits 0x6E. The final
// return combines the update callback's high word with the current transition
// low word on the early exit; the frame-tail exit returns only that low word.
std::uint32_t __cdecl run_scene_main_loop() noexcept;

}  // namespace caocao::native
