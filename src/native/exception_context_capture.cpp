#include <caocao/native/exception_context_capture.hpp>

namespace caocao::native {
namespace {

ExceptionContextCapture capture{};

void store_capture(
    std::uint32_t selected_value, std::uint32_t accumulator,
    std::uint32_t frame_pointer) noexcept {
  capture.accumulator = accumulator;
  capture.selected_value = selected_value;
  capture.frame_pointer = frame_pointer;
}

}  // namespace

void capture_exception_context_from_selected_register(
    std::uint32_t selected_value, std::uint32_t accumulator,
    std::uint32_t frame_pointer) noexcept {
  store_capture(selected_value, accumulator, frame_pointer);
}

void capture_exception_context_from_caller_frame(
    const std::uint32_t* caller_frame, std::uint32_t accumulator) noexcept {
  store_capture(caller_frame[2], accumulator,
                static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(caller_frame)));
}

ExceptionContextCapture exception_context_capture_snapshot() noexcept {
  return capture;
}

}  // namespace caocao::native
