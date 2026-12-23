#pragma once

#include <cstdint>

namespace caocao::native {

// Refresh the selected unit's portrait and numeric detail controls from the
// native session object. This is the readable implementation of the native
// detail-refresh routine called during session-dialog initialization.
void __fastcall refresh_session_unit_details(void* object, void*) noexcept;

// Invalidate and paint every fixed unit-detail child control in the same
// order as the native dialog implementation.
void __fastcall invalidate_session_detail_controls(
    void* object, void*) noexcept;

// Lay out and bind the fixed session windows and controls to their dialog.
void __cdecl initialize_session_dialog_layout(void* window) noexcept;

// Native dialog procedure for the unit-session window.
std::intptr_t __stdcall session_dialog_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

}  // namespace caocao::native
