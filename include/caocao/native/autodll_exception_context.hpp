#pragma once

#include <cstdint>

namespace caocao::native {

struct AutoDllExceptionContextCapture {
  std::uint32_t accumulator;
  std::uint32_t selected_value;
  std::uint32_t frame_pointer;
};

// Store the hidden accumulator, caller-frame dword at offset eight and EBP
// frame in AutoDLL's own exception-context block.
void capture_autodll_exception_context(
    std::uint32_t accumulator, std::uint32_t frame_pointer,
    std::uint32_t selected_value) noexcept;

AutoDllExceptionContextCapture autodll_exception_context_snapshot() noexcept;

}  // namespace caocao::native
