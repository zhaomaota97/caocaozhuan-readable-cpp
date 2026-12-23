#include <caocao/native/exception_frame_bridge.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_dispatch(
    void*, void*, std::uint32_t, std::uint32_t, void*, void*, void*,
    std::uint8_t) noexcept {
  return 0;
}

ExceptionFrameDispatchEntry dispatch_entry = &default_dispatch;

std::uint32_t load_word(const void* object, std::uint32_t offset) noexcept {
  return *reinterpret_cast<const std::uint32_t*>(
      static_cast<const std::uint8_t*>(object) + offset);
}

}  // namespace

ExceptionFrameDispatchEntry&
exception_frame_dispatch_dependencies() noexcept {
  return dispatch_entry;
}

void reset_exception_frame_dispatch_dependencies() noexcept {
  dispatch_entry = &default_dispatch;
}

void __cdecl exception_frame_handler_bridge(
    void* exception_record, void* frame, std::uint32_t context) noexcept {
  auto* const selected = static_cast<const std::uint8_t*>(frame);
  (void)exception_frame_dispatch_dependencies()(
      exception_record,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(selected, 0x0CU))),
      context, 0U,
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(selected, 0x08U))),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_word(selected, 0x10U))),
      frame, 0U);
}

}  // namespace caocao::native
