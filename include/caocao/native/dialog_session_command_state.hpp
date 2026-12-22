#pragma once

#include <cstdint>

namespace caocao::native {

// Clear the thirty 32-bit command fields at +0x8C, mark the fifteen command
// availability bytes at +0x28 as unavailable, and clear the command count at
// +0x108. Bytes outside those ranges are preserved.
void __fastcall reset_dialog_session_command_state(
    void* session, void* unused_edx) noexcept;

}  // namespace caocao::native
