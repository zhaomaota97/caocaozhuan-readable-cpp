#pragma once

namespace caocao::native {

// Native function 0x00472EF0. Forward the receiver to 0x00472F10.
void __fastcall destroy_lambda_472ef0(
    void* object, void* unused_edx) noexcept;

// Native function 0x00472F10. Destroy the subobject at receiver +0xC through
// 0x0040DF90.
void __fastcall destroy_lambda_members_472f10(
    void* object, void* unused_edx) noexcept;

// Native function 0x00475880. Destroy the ATL window-module subobject at
// receiver +0x20 through 0x0040E1F0.
void __fastcall destroy_atl_window_module_475880(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
