#include <caocao/native/autodll_runtime_allocator.hpp>

#include <caocao/native/autodll_runtime_support.hpp>

namespace caocao::native {
namespace {

AutoDllRuntimeAllocatorState default_state{};
AutoDllRuntimeAllocatorDependencies dependencies{&default_state, nullptr,
                                                  nullptr, nullptr, nullptr};

}  // namespace

AutoDllRuntimeAllocatorDependencies&
autodll_runtime_allocator_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_allocator_dependencies() noexcept {
  default_state = {};
  dependencies = {&default_state, nullptr, nullptr, nullptr, nullptr};
}

void* __cdecl allocate_autodll_runtime_block(std::uint32_t size) noexcept {
  auto& state = *dependencies.state;
  if (state.startup_mode == 3 && size <= state.small_allocation_limit) {
    dependencies.enter_lock(4);
    void* allocation = dependencies.special_allocate(size);
    dependencies.release_lock(4);
    if (allocation != nullptr) return allocation;
  }
  if (size == 0) size = 1;
  if (state.startup_mode != 1) size = (size + 0x0FU) & 0xFFFFFFF0U;
  return dependencies.heap_allocate(state.heap, 0, size);
}

void* __cdecl allocate_autodll_block_with_retry(
    std::uint32_t size, std::uint32_t retry_enabled) noexcept {
  if (size > 0xFFFFFFE0U) return nullptr;
  for (;;) {
    void* allocation = allocate_autodll_runtime_block(size);
    if (allocation != nullptr || retry_enabled == 0) return allocation;
    if (call_autodll_new_handler(size) == 0) return nullptr;
  }
}

}  // namespace caocao::native
