#pragma once

#include <cstdint>

namespace caocao::native {

struct ExceptionContextCapture {
  std::uint32_t accumulator;
  std::uint32_t selected_value;
  std::uint32_t frame_pointer;
};

// Preserve the selected ECX value, current accumulator and caller frame in
// the native exception-context block.
void capture_exception_context_from_selected_register(
    std::uint32_t selected_value, std::uint32_t accumulator,
    std::uint32_t frame_pointer) noexcept;

// Read the selected value from caller_frame[2], then preserve it together
// with the accumulator and caller frame.
void capture_exception_context_from_caller_frame(
    const std::uint32_t* caller_frame, std::uint32_t accumulator) noexcept;

ExceptionContextCapture exception_context_capture_snapshot() noexcept;

}  // namespace caocao::native
