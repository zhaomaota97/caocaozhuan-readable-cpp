#pragma once

#include <cstdint>

namespace caocao::native {

// Execute the AutoDLL 0x10002380 stack probe with the requested byte count in
// EAX and return the resulting stack-pointer displacement. The Koeicda build
// contains the same instruction sequence, but AutoDLL is verified separately
// against its own loaded module.
std::uint32_t __stdcall run_autodll_stack_probe(
    std::uint32_t allocation_size) noexcept;

}  // namespace caocao::native
