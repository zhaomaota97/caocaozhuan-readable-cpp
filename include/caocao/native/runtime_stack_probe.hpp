#pragma once

#include <cstdint>

namespace caocao::native {

// Run the recovered MSVC 16-byte stack-probe helper at 0x00481160. The
// original helper receives its allocation size in EAX rather than from the
// stack, probes each previously uncommitted page, installs the original return
// address at the new stack top, and returns there with EAX still containing the
// return address. This wrapper reports the resulting stack displacement.
std::uint32_t __stdcall run_runtime_stack_probe_16(
    std::uint32_t allocation_size) noexcept;

}  // namespace caocao::native
