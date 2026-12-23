#pragma once

#include <cstdint>

namespace caocao::native {

using SessionCleanupStateEntry = void (__fastcall*)(void* state, void* unused_edx) noexcept;
using SessionCleanupQueryEntry = std::uint32_t (__fastcall*)(
    void* state, void* unused_edx) noexcept;
using SessionCleanupSequenceEntry = std::uint32_t (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t selector) noexcept;
using SessionCleanupVoidEntry = void (__cdecl*)() noexcept;
using SessionCleanupWordReadEntry = std::uint16_t (__fastcall*)(
    const void* state, void* unused_edx) noexcept;
using SessionCleanupShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using SessionCleanupFinalEntry = std::uint8_t (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t saved_mode) noexcept;
using SessionCleanupGlobalReadEntry = std::uint32_t (__stdcall*)() noexcept;
using SessionCleanupGlobalWriteEntry = void (__stdcall*)(
    std::uint32_t value) noexcept;
using SessionCleanupFlagWriteEntry = void (__stdcall*)() noexcept;
using SessionCleanupWindowReadEntry = void* (__stdcall*)() noexcept;

struct SessionLifecycleCleanupDependencies {
  SessionCleanupStateEntry resume_active_session;
  SessionCleanupStateEntry reset_session;
  SessionCleanupGlobalReadEntry read_saved_mode;
  SessionCleanupGlobalWriteEntry write_saved_mode;
  SessionCleanupFlagWriteEntry clear_dismissed_flag;
  SessionCleanupStateEntry enable_map_overlay;
  SessionCleanupStateEntry initialize_map_window;
  SessionCleanupQueryEntry query_pending_work;
  SessionCleanupSequenceEntry service_sequence;
  SessionCleanupVoidEntry pump_message;
  SessionCleanupStateEntry load_weather;
  SessionCleanupStateEntry draw_overlay;
  SessionCleanupStateEntry forward_receiver_pair;
  SessionCleanupStateEntry render_notice;
  SessionCleanupSequenceEntry activate_title_content;
  SessionCleanupWordReadEntry read_status_word;
  SessionCleanupStateEntry initialize_map_render;
  SessionCleanupShowEntry show_window;
  SessionCleanupStateEntry refresh_map_viewport;
  SessionCleanupFinalEntry finish_cleanup;
  SessionCleanupWindowReadEntry fixed_window;
};

SessionLifecycleCleanupDependencies&
session_lifecycle_cleanup_dependencies() noexcept;
void reset_session_lifecycle_cleanup_dependencies() noexcept;

// Run the native session teardown chain exactly once. The saved mode selects
// resume versus reset before being cleared; the pending-work loop runs only
// for a zero saved mode and a zero post-initialization state byte. Status bit
// 0x8000 preserves the separate camera refresh path, and the returned state
// byte is read again after the final lifecycle step.
std::uint8_t __fastcall run_session_lifecycle_cleanup(
    void* state, void* unused_edx) noexcept;

}  // namespace caocao::native
