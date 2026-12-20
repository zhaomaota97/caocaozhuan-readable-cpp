#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x00475620. Construct the text object at receiver +0x0C,
// the layout objects at +0x18 and +0x68, install vtable 0x00487438 and return
// the receiver.
void* __fastcall construct_text_layout_pair_475620(
    void* object, void* unused_edx) noexcept;

// Native function 0x00475700. Construct the 0x004757B0 module table at
// receiver +0x0C, install vtable 0x00487460 and return the receiver.
void* __fastcall construct_nested_window_module_table_475700(
    void* object, void* unused_edx) noexcept;

// Native function 0x004757B0. Construct 0x32 window modules at receiver +0x1C
// with stride 0x34, install vtable 0x00487548 and return the receiver.
void* __fastcall construct_window_module_table_4757b0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00473080. Query the control through 0x0041C3C0, pass the
// low byte of the returned value and the caller's action-record pointer to
// 0x00463D83, then discard the insertion result.
void __fastcall dispatch_window_action_473080(
    void* object, void* unused_edx, std::uint32_t action_record) noexcept;

// Native function 0x00475850. Construct the base vtable object, construct the
// nested ATL window-image object at receiver +0x20, install vtable 0x004875E0
// at the receiver and return it.
void* __fastcall initialize_window_module_475850(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
