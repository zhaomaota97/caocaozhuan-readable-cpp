#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using StartupNoticeCopyEntry = char* (__cdecl*)(
    char* destination, const char* source) noexcept;
using StartupNoticeTextEntry = void (__cdecl*)(char* text) noexcept;
using StartupNoticeDispatchEntry = std::uint32_t (__cdecl*)(
    std::uint32_t mode) noexcept;
using StartupTransitionWaitEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;

struct StartupNoticeControlDependencies {
  StartupNoticeCopyEntry copy_47fc7d;
  StartupNoticeTextEntry show_action_text_47650f;
  StartupNoticeTextEntry show_notice_text_476612;
  StartupNoticeDispatchEntry dispatch_title_action_42f699;
  StartupTransitionWaitEntry wait_transition_event_4180c1;
};

StartupNoticeControlDependencies&
startup_notice_control_dependencies() noexcept;
void reset_startup_notice_control_dependencies() noexcept;

// Fixed native byte buffers at 0x004A1128 and 0x004B0758. Native callers copy
// at most the 0x16 bytes reserved by the surrounding action-text format.
std::array<char, 0x16>& action_text_buffer_4a1128() noexcept;
std::array<char, 0x16>& notice_text_buffer_4b0758() noexcept;

// Native function 0x0040BB48. Copy an action line into the fixed 0x004A1128
// buffer, show it through 0x0047650F and dispatch title action mode two.
void __cdecl route_action_text_40bb48(const char* text) noexcept;

// Native function 0x0040BB78. Copy a notice line into the fixed 0x004B0758
// buffer, show it through 0x00476612 and dispatch title action mode two.
void __cdecl route_notice_text_40bb78(const char* text) noexcept;

// Native function 0x0040BBA8. Wait until the fixed transition flags contain
// one of 0x6E and service the fixed scene at 0x00492F90 on every iteration
// whose complete state is not exactly two.
void __cdecl wait_for_startup_transition_40bba8() noexcept;

}  // namespace caocao::native
