#pragma once

#include <cstdint>

namespace caocao::native {

// Native entry 0x1000253C: install AutoDLL's structured-exception frame and
// return directly into the enclosing function's saved EBP frame.
void __cdecl seh_prolog_autodll(
    std::uint32_t handler, std::uint32_t frame_size) noexcept;

// Native entry 0x10002577: restore the registration installed by
// seh_prolog_autodll and unwind its EBP frame after all pops.
void __cdecl seh_epilog_autodll() noexcept;

}  // namespace caocao::native
