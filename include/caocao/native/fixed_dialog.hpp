#pragma once

#include <cstdint>

namespace caocao::native {

// Native function 0x00474B78. Initialize a 24-byte stack receiver, then open
// dialog resource 0x0153 with the caller's two value fields and final field.
// The native call leaves the second value argument in EDX when dispatching.
void __cdecl show_fixed_dialog_474b78(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;

}  // namespace caocao::native
