#pragma once

namespace caocao::native {

// Forward the receiver to destroy_lambda_members.
void __fastcall destroy_lambda(
    void* object, void* unused_edx) noexcept;

// Destroy the subobject at receiver +0xC through
// 0x0040DF90.
void __fastcall destroy_lambda_members(
    void* object, void* unused_edx) noexcept;

// Destroy the ATL window-module subobject at
// receiver +0x20 through destroy_subobject.
void __fastcall destroy_atl_window_module(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
