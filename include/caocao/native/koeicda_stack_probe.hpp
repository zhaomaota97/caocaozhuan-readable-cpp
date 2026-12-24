#pragma once

#include <cstdint>

namespace caocao::native {

// Execute the Koeicda 0x100021C0 stack probe with the requested byte count in
// EAX and return the resulting stack-pointer displacement.
std::uint32_t __stdcall run_koeicda_stack_probe(
    std::uint32_t) noexcept;

}  // namespace caocao::native
