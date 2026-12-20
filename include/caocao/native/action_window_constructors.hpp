#pragma once

#include <cstdint>

namespace caocao::native {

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
