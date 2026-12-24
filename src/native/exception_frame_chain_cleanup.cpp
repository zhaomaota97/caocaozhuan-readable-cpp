#include <caocao/native/exception_frame_chain_cleanup.hpp>

#include <caocao/native/runtime_call_setting_frame.hpp>
#include <caocao/native/runtime_registered_termination.hpp>

#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kFrameIndexOffset = 8U;

std::int32_t& frame_index(void* frame_object) noexcept {
  return *reinterpret_cast<std::int32_t*>(
      static_cast<std::uint8_t*>(frame_object) + kFrameIndexOffset);
}

[[noreturn]] void invalid_frame_index() noexcept {
  (void)run_registered_runtime_termination();
  for (;;) {
  }
}

}  // namespace

void __cdecl cleanup_exception_frame_chain(
    void* frame_object, void*, const ExceptionFrameChainTable* table,
    std::int32_t stop_index) {
  auto current = frame_index(frame_object);
  try {
    while (current != stop_index) {
      if (current < 0 || table->count <= current) invalid_frame_index();
      const auto& entry = table->entries[current];
      if (entry.callback != 0U) {
        (void)call_setting_frame_recovered(
            reinterpret_cast<void*>(static_cast<std::uintptr_t>(entry.callback)),
            frame_object, 0x103);
      }
      current = entry.next;
    }
  } catch (...) {
    frame_index(frame_object) = current;
    throw;
  }
  frame_index(frame_object) = current;
}

}  // namespace caocao::native
