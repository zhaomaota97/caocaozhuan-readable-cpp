#pragma once

#include <cstdint>

namespace caocao::native {

using SmallPassthroughMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using SmallPassthroughNoArgEntry = std::uint32_t(__cdecl*)() noexcept;
using SmallPassthroughPointerEntry =
    std::uint32_t(__cdecl*)(void* argument) noexcept;
using SmallPassthroughExitEntry = std::uint32_t(__cdecl*)(
    std::uint32_t code, std::uint32_t second, std::uint32_t third) noexcept;

struct SmallPassthroughWrapperDependencies {
  SmallPassthroughNoArgEntry call_small_passthrough_wrapper_dependencies_slot_1;
  SmallPassthroughPointerEntry call_small_passthrough_wrapper_dependencies_slot_2;
  SmallPassthroughPointerEntry call_small_passthrough_wrapper_dependencies_slot_3;
  SmallPassthroughExitEntry call_exit_dispatch;
  SmallPassthroughMethodEntry call_run_slot_1;
  SmallPassthroughMethodEntry call_small_passthrough_wrapper_dependencies_slot_4;
  SmallPassthroughMethodEntry call_small_passthrough_wrapper_dependencies_slot_5;
  SmallPassthroughMethodEntry call_small_passthrough_wrapper_dependencies_slot_6;
  SmallPassthroughMethodEntry call_small_passthrough_wrapper_dependencies_slot_7;
  SmallPassthroughMethodEntry call_micro_wrapper_dependencies_slot_7;
};

SmallPassthroughWrapperDependencies&
small_passthrough_wrapper_dependencies() noexcept;
void reset_small_passthrough_wrapper_dependencies() noexcept;

// Invoke render_campaign_transition_flow and return one.
std::uint32_t __cdecl render_campaign_transition_flow_and_return_one() noexcept;

// Forward 0x004B7514 to render_action_window_text.
std::uint32_t __cdecl invoke_fixed_default_compact_text() noexcept;

// Forward 0x004B7518 to render_notice_window_text.
std::uint32_t __cdecl invoke_fixed_default_wait() noexcept;

// Dispatch an exit with flags zero and zero.
std::uint32_t __cdecl exit_dispatch_run_slot_1(std::uint32_t code) noexcept;

// Dispatch an exit with flags one and zero.
std::uint32_t __cdecl exit_dispatch_run_slot_2(std::uint32_t code) noexcept;

// Forward the thiscall receiver to 0x0040E460.
std::uint32_t __fastcall destroy_destroy_lambda_members(
    void* receiver, void* unused_edx) noexcept;

// Forward the thiscall receiver to 0x00418B40.
std::uint32_t __fastcall destroy_run_slot_1(
    void* receiver, void* unused_edx) noexcept;

// Forward the thiscall receiver to destroy_windows_object.
std::uint32_t __fastcall destroy_run_slot_2(
    void* receiver, void* unused_edx) noexcept;

// Forward the thiscall receiver to destroy_window_image_range.
std::uint32_t __fastcall destroy_run_slot_3(
    void* receiver, void* unused_edx) noexcept;

// Forward the thiscall receiver to 0x0047443F.
std::uint32_t __fastcall initialize_test_terminate_default_chain(
    void* receiver, void* unused_edx) noexcept;

// Forward the thiscall receiver to stop_cd_audio.
std::uint32_t __fastcall destroy_system_close_audio(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
