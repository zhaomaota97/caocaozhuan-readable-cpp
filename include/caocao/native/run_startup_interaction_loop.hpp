#pragma once

#include <cstdint>

namespace caocao::native {

using StartupInteractionThisEntry = void (__fastcall*)(void*, void*) noexcept;
using StartupInteractionValueEntry = void (__cdecl*)(std::uint32_t) noexcept;
using StartupInteractionCursorEntry = void (__cdecl*)(std::int32_t) noexcept;
using StartupInteractionReadByteEntry = std::uint8_t (__fastcall*)(
    const void*, void*) noexcept;
using StartupInteractionCleanupEntry = std::uint8_t (__fastcall*)(
    void*, void*) noexcept;
using StartupInteractionReadDwordEntry = std::uint32_t (__fastcall*)(
    const void*, void*) noexcept;
using StartupInteractionStoreVisibleEntry = void (__fastcall*)(
    void*, void*, std::int32_t) noexcept;
using StartupInteractionNoArgEntry = std::uint32_t (__cdecl*)() noexcept;
using StartupInteractionNoResultEntry = void (__cdecl*)() noexcept;
using StartupInteractionMethodEntry = std::uint32_t (__fastcall*)(
    void*, void*) noexcept;
using StartupInteractionProgressEntry = void (__cdecl*)(std::uint8_t) noexcept;
using StartupInteractionSeedEntry = std::uint32_t (__cdecl*)(
    std::uint32_t) noexcept;
using StartupInteractionStoreByteEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using StartupInteractionTickEntry = std::uint32_t (__cdecl*)() noexcept;

struct StartupInteractionLoopDependencies {
  StartupInteractionThisEntry clear_overlay_state;
  StartupInteractionCursorEntry update_game_cursor;
  StartupInteractionReadByteEntry read_configuration_mode;
  StartupInteractionValueEntry enable_game_menu;
  StartupInteractionReadDwordEntry query_session_content;
  StartupInteractionStoreVisibleEntry set_window_content_visible;
  StartupInteractionNoArgEntry show_compact_text;
  StartupInteractionReadByteEntry read_loyalty_value;
  StartupInteractionProgressEntry render_alignment_progress_bar;
  StartupInteractionNoArgEntry wait_for_notice;
  StartupInteractionNoArgEntry reset_and_wait_startup_display;
  StartupInteractionMethodEntry refresh_startup_state;
  StartupInteractionNoArgEntry dispatch_scene_state;
  StartupInteractionTickEntry tick_count;
  StartupInteractionSeedEntry store_random_seed;
  StartupInteractionCleanupEntry run_session_cleanup;
  StartupInteractionStoreByteEntry store_condition_byte_one;
  StartupInteractionNoResultEntry reset_window_layout;
  StartupInteractionMethodEntry service_fixed_scene;
  StartupInteractionNoResultEntry wait_for_startup_transition;
  std::uint32_t* attract_transition_state;
  std::uint8_t* startup_wait_flag;
};

StartupInteractionLoopDependencies&
startup_interaction_loop_dependencies() noexcept;
void reset_startup_interaction_loop_dependencies() noexcept;

// Run one native startup interaction loop. Each outer pass resets the menu,
// selects the current configuration mode and dispatches its exact handler.
// Editor mode services the fixed scene until a screen callback reports a
// terminating bit, while the other modes return their native status directly.
// The loop ends only when status mask 0x6C is nonzero and then hides the content.
std::uint32_t __cdecl run_startup_interaction_loop() noexcept;

}  // namespace caocao::native
