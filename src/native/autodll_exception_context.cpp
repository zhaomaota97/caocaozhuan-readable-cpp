#include <caocao/native/autodll_exception_context.hpp>

namespace caocao::native {
namespace {

AutoDllExceptionContextCapture capture{};

}  // namespace

void capture_autodll_exception_context(
    std::uint32_t accumulator, std::uint32_t frame_pointer,
    std::uint32_t selected_value) noexcept {
  capture.accumulator = accumulator;
  capture.selected_value = selected_value;
  capture.frame_pointer = frame_pointer;
}

AutoDllExceptionContextCapture autodll_exception_context_snapshot() noexcept {
  return capture;
}

}  // namespace caocao::native
