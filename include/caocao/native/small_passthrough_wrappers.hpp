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

// Native function 0x0041590D. Invoke 0x00433359 and return one.
std::uint32_t __cdecl call_33359_and_return_one() noexcept;

// Native function 0x00476870. Forward 0x004B7514 to 0x0047650F.
std::uint32_t __cdecl invoke_fixed_default_compact_text() noexcept;

// Native function 0x00476882. Forward 0x004B7518 to 0x00476612.
std::uint32_t __cdecl invoke_fixed_default_wait() noexcept;

// Native function 0x00481630. Dispatch an exit with flags zero and zero.
std::uint32_t __cdecl exit_dispatch_run_slot_1(std::uint32_t code) noexcept;

// Native function 0x00481650. Dispatch an exit with flags one and zero.
std::uint32_t __cdecl exit_dispatch_run_slot_2(std::uint32_t code) noexcept;

// Native function 0x0040DF90. Forward the thiscall receiver to 0x0040E460.
std::uint32_t __fastcall destroy_destroy_lambda_members(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00418A10. Forward the thiscall receiver to 0x00418B40.
std::uint32_t __fastcall destroy_run_slot_1(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00472660. Forward the thiscall receiver to 0x00475790.
std::uint32_t __fastcall destroy_run_slot_2(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00472680. Forward the thiscall receiver to 0x004726A0.
std::uint32_t __fastcall destroy_run_slot_3(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x004743CE. Forward the thiscall receiver to 0x0047443F.
std::uint32_t __fastcall initialize_test_terminate_default_chain(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00474619. Forward the thiscall receiver to 0x004744D4.
std::uint32_t __fastcall destroy_system_close_audio(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
