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
  MicroMethodEntry call_25fe0;
  MicroMethod2Entry call_40fe1f;
  MicroMethod2Entry call_40ff90;
  MicroMethod1Entry call_45badb;
  MicroEndDialogEntry end_dialog;
  MicroRegisterEntry register_4814e0;
  MicroMethod2Entry call_4745b1;
  MicroUnwindEntry local_unwind_480f32;
  MicroMethod1Entry call_45bab4;
  MicroMethodEntry call_744d4;
  MicroNoArgEntry terminate_cd_audio;
};

MicroWrapperDependencies& micro_wrapper_dependencies() noexcept;
void reset_micro_wrapper_dependencies() noexcept;

// Native function 0x00425C48. Run 0x00425FE0 and return one.
std::uint32_t __fastcall call_25fe0_and_return_one_425c48(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00417966. Forward receiver, 8 and string 0x004865F0.
std::uint32_t __fastcall forward_417966(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x00417980. Forward receiver, 8 and string 0x004865F0.
std::uint32_t __fastcall forward_417980(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0045BCD0. Load receiver + 4 and forward it as the one
// stack argument to 0x0045BADB.
std::uint32_t __fastcall forward_45bcd0(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x004758B0. Read receiver + 4 and end the dialog with two.
std::uint32_t __fastcall end_dialog_two_4758b0(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046A693. Register fixed object 0x004B66A8, size 0x10C,
// flags two and destructor 0x0040ACBC through 0x004814E0.
std::uint32_t __cdecl register_fixed_object_46a693() noexcept;

// Native function 0x004745FE. Forward receiver and one stack argument, with
// trailing flag one, to 0x004745B1 and clean four stack bytes.
std::uint32_t __fastcall forward_4745fe(
    void* receiver, void* unused_edx, std::uint32_t argument) noexcept;

// Native function 0x00482CC5. Forward fields +0x18 and +0x1C from the supplied
// frame descriptor to the local-unwind routine.
std::uint32_t __cdecl local_unwind_482cc5(void* descriptor) noexcept;

// Native function 0x0045BCEA. Forward receiver + 0x24 and 0xFF to 0x0045BAB4.
std::uint32_t __fastcall forward_45bcea(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0047443F. Run 0x004744D4 with the receiver, terminate CD
// audio and preserve the final callee result.
std::uint32_t __fastcall terminate_cd_audio_47443f(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
