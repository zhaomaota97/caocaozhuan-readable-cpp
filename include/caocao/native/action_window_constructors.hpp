#pragma once

#include <cstdint>

namespace caocao::native {

// Construct the text object at receiver +0x0C,
// the layout objects at +0x18 and +0x68, install vtable 0x00487438 and return
// the receiver.
void* __fastcall construct_text_layout_pair(
    void* object, void* unused_edx) noexcept;

// Construct the construct_window_module_table module table at
// receiver +0x0C, install vtable 0x00487460 and return the receiver.
void* __fastcall construct_nested_window_module_table(
    void* object, void* unused_edx) noexcept;

// Construct 0x32 window modules at receiver +0x1C
// with stride 0x34, install vtable 0x00487548 and return the receiver.
void* __fastcall construct_window_module_table(
    void* object, void* unused_edx) noexcept;

// Query the control through notify_window_control_1004, pass the
// low byte of the returned value and the caller's action-record pointer to
// 0x00463D83, then discard the insertion result.
void __fastcall dispatch_window_action(
    void* object, void* unused_edx, std::uint32_t action_record) noexcept;

// Construct the base vtable object, construct the
// nested ATL window-image object at receiver +0x20, install vtable 0x004875E0
// at the receiver and return it.
void* __fastcall initialize_window_module(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
