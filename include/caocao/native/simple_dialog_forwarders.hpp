#pragma once

#include <cstdint>

namespace caocao::native {

using SimpleResetCallee = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third) noexcept;
using SimpleByteCallee = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;
using SimpleEndDialog = int(__stdcall*)(void* window, int result) noexcept;
using SimpleBytePairCallee = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t fourth) noexcept;
using SimpleWindowPairCallee = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t window,
    const std::uint32_t* values) noexcept;

struct SimpleDialogForwarderDependencies {
  SimpleResetCallee reset_simple_dialog_forwarders;
  SimpleByteCallee update_simple_dialog_forwarder_dependencies;
  SimpleEndDialog end_dialog;
  SimpleBytePairCallee dispatch_simple_dialog_forwarder_dependencies_slot_1;
  SimpleWindowPairCallee dispatch_simple_dialog_forwarder_dependencies_slot_2;
};

SimpleDialogForwarderDependencies&
simple_dialog_forwarder_dependencies() noexcept;
void reset_simple_dialog_forwarder_dependencies() noexcept;

// Native function 0x0044049E. Forward the receiver and 0/0xFF/0xFF to
// 0x004404BD and discard its EAX result.
void __fastcall reset_forwarded_object(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0045BAB4. Forward the low byte argument to 0x0045BA9E,
// then end the dialog at receiver +0 with result zero.
void __fastcall close_forwarded_dialog(
    void* receiver, void* unused_edx, std::uint32_t value) noexcept;

// Native function 0x004350C0. Read the first two bytes of the supplied pair
// and forward them with the two dwords to 0x00442B03.
void __fastcall dispatch_byte_pair(
    void* receiver, void* unused_edx, const std::uint8_t* bytes,
    std::uint32_t first, std::uint32_t second) noexcept;

// Native function 0x00425BE0. Copy both dwords into a two-word stack object,
// then forward the receiver, global window 0x004B6A68 and the copy to
// 0x00426241.
void __fastcall dispatch_main_window_pair(
    void* receiver, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;

}  // namespace caocao::native
