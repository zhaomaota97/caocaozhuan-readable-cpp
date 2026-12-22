#pragma once

#include <cstdint>

namespace caocao::native {

using MicroMethodEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using MicroMethod1Entry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using MicroMethod2Entry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx,
    std::uint32_t first, std::uint32_t second) noexcept;
using MicroEndDialogEntry = std::uint32_t(__stdcall*)(
    void* window, std::uint32_t result) noexcept;
using MicroNoArgEntry = std::uint32_t(__stdcall*)() noexcept;
using MicroUnwindEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using MicroRegisterEntry = std::uint32_t(__cdecl*)(
    void* object, std::uint32_t size, std::uint32_t flags,
    void* destructor) noexcept;

struct MicroWrapperDependencies {
  MicroMethodEntry call_micro_wrapper_dependencies_slot_1;
  MicroMethod2Entry call_micro_wrapper_dependencies_slot_2;
  MicroMethod2Entry call_micro_wrapper_dependencies_slot_3;
  MicroMethod1Entry call_micro_wrapper_dependencies_slot_4;
  MicroEndDialogEntry end_dialog;
  MicroRegisterEntry register_entry;
  MicroMethod2Entry call_micro_wrapper_dependencies_slot_5;
  MicroUnwindEntry local_unwind_micro_wrapper_dependencies;
  MicroMethod1Entry call_micro_wrapper_dependencies_slot_6;
  MicroMethodEntry call_micro_wrapper_dependencies_slot_7;
  MicroNoArgEntry terminate_cd_audio;
};

MicroWrapperDependencies& micro_wrapper_dependencies() noexcept;
void reset_micro_wrapper_dependencies() noexcept;

// Run initialize_cursor_position and return one.
std::uint32_t __fastcall initialize_cursor_and_return_one(
    void* receiver, void* unused_edx) noexcept;

// Forward receiver, 8 and string 0x004865F0.
std::uint32_t __fastcall forward_run_slot_1(
    void* receiver, void* unused_edx) noexcept;

// Forward receiver, 8 and string 0x004865F0.
std::uint32_t __fastcall forward_run_slot_2(
    void* receiver, void* unused_edx) noexcept;

// Load receiver + 4 and forward it as the one
// stack argument to bind_settings_window_controls.
std::uint32_t __fastcall forward_run_slot_3(
    void* receiver, void* unused_edx) noexcept;

// Read receiver + 4 and end the dialog with two.
std::uint32_t __fastcall end_dialog_two(
    void* receiver, void* unused_edx) noexcept;

// Register fixed object 0x004B66A8, size 0x10C,
// flags two and destructor cleanup_bitmap_surface through destroy_object_range_reverse.
std::uint32_t __cdecl register_fixed_object() noexcept;

// Forward receiver and one stack argument, with
// trailing flag one, to 0x004745B1 and clean four stack bytes.
std::uint32_t __fastcall forward_default_forward_audio(
    void* receiver, void* unused_edx, std::uint32_t argument) noexcept;

// Forward fields +0x18 and +0x1C from the supplied
// frame descriptor to the local-unwind routine.
std::uint32_t __cdecl local_unwind_run(void* descriptor) noexcept;

// Forward receiver + 0x24 and 0xFF to close_forwarded_dialog.
std::uint32_t __fastcall forward_run_slot_4(
    void* receiver, void* unused_edx) noexcept;

// Run stop_cd_audio with the receiver, terminate CD
// audio and preserve the final callee result.
std::uint32_t __fastcall terminate_cd_audio(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
