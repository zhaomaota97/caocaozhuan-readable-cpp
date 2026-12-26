#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

// The native fixed-scene object spans 0x00492F90 through 0x00496C9F.
// The following fixed text buffer starts at 0x00496CA0.
inline constexpr std::size_t kFixedSceneStateSize = 0x3D10U;

using StartupNoticeCopyEntry = char* (__cdecl*)(
    char* destination, const char* source) noexcept;
using StartupNoticeTextEntry = void (__cdecl*)(char* text) noexcept;
using StartupNoticeDispatchEntry = std::uint32_t (__cdecl*)(
    std::uint32_t mode, std::uint32_t text) noexcept;
using StartupTransitionWaitEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t argument) noexcept;
using StartupNoticePumpEntry = void (__cdecl*)() noexcept;

struct StartupNoticeControlDependencies {
  StartupNoticeCopyEntry copy_action_delta_format_dependencies;
  StartupNoticeTextEntry show_action_text;
  StartupNoticeTextEntry show_notice_text;
  StartupNoticeDispatchEntry dispatch_title_action;
  StartupTransitionWaitEntry wait_transition_event;
  StartupNoticePumpEntry pump_message;
};

StartupNoticeControlDependencies&
startup_notice_control_dependencies() noexcept;
void reset_startup_notice_control_dependencies() noexcept;

// Fixed native byte buffers at 0x004A1128 and 0x004B0758. Native callers copy
// at most the 0x16 bytes reserved by the surrounding action-text format.
std::array<char, 0x16>& action_text_buffer() noexcept;
std::array<char, 0x16>& notice_text_buffer() noexcept;

// Native fixed scene state at 0x00492F90. Only the fields directly observed by
// the reconstructed routines are represented; callers that need another
// recovered field use its dedicated accessor at the call site.
std::array<std::uint8_t, kFixedSceneStateSize>& fixed_scene_state() noexcept;

// Copy an action line into the fixed 0x004A1128
// buffer, show it through render_action_window_text and dispatch title action mode two.
void __cdecl route_action_text(const char* text) noexcept;

// Copy a notice line into the fixed 0x004B0758
// buffer, show it through render_notice_window_text and dispatch title action mode two.
void __cdecl route_notice_text(const char* text) noexcept;

// Wait until the fixed transition flags contain
// one of 0x6E and service the fixed scene at 0x00492F90 on every iteration
// whose complete state is not exactly two.
void __cdecl wait_for_startup_transition() noexcept;

// Snapshot the signed iteration count from fixed
// scene field +0x24, then per iteration service 0x004180C1 with one pushed zero,
// pump window messages, and stop as soon as fixed scene field +0x08 is zero.
void __fastcall poll_fixed_scene_count(void* receiver,
                                              void* unused_edx) noexcept;

}  // namespace caocao::native
