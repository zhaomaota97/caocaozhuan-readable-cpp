#include <caocao/native/autodll_calloc.hpp>

#include <caocao/native/autodll_crt_memory.hpp>
#include <caocao/native/autodll_runtime_support.hpp>

namespace caocao::native {
namespace {

constexpr auto kMaximumRequest = 0xFFFFFFE0U;
constexpr auto kSmallAllocationLock = 4U;
constexpr auto kZeroMemoryFlag = 8U;

AutoDllCallocDependencies dependencies = {
    &autodll_runtime_allocator_dependencies(),
    &fill_autodll_memory,
    &call_autodll_new_handler,
};

}  // namespace

AutoDllCallocDependencies& autodll_calloc_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_calloc_dependencies() noexcept {
  dependencies = {
      &autodll_runtime_allocator_dependencies(),
      &fill_autodll_memory,
      &call_autodll_new_handler,
  };
}

void* __cdecl allocate_autodll_zeroed_block(
    std::uint32_t count, std::uint32_t size) noexcept {
  auto& hooks = dependencies;
  auto& allocator = *hooks.allocator;
  auto& state = *allocator.state;
  const auto requested_bytes = count * size;
  const auto zeroed_count = requested_bytes == 0U ? 1U : requested_bytes;

  for (;;) {
    auto allocation_size = zeroed_count;
    void* allocation = nullptr;

    if (zeroed_count <= kMaximumRequest && state.startup_mode == 3U) {
      allocation_size = (zeroed_count + 0x0FU) & 0xFFFFFFF0U;
      if (zeroed_count <= state.small_allocation_limit) {
        allocator.enter_lock(kSmallAllocationLock);
        allocation = allocator.special_allocate(zeroed_count);
        allocator.release_lock(kSmallAllocationLock);
        if (allocation != nullptr) {
          hooks.fill_memory(allocation, 0, zeroed_count);
        }
      }
    }

    if (allocation == nullptr && zeroed_count <= kMaximumRequest) {
      allocation = allocator.heap_allocate(
          state.heap, kZeroMemoryFlag, allocation_size);
    }

    if (allocation != nullptr) return allocation;
    if (hooks.call_new_handler(allocation_size) == 0U) return nullptr;
  }
}

}  // namespace caocao::native
