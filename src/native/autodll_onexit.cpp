#include <caocao/native/autodll_onexit.hpp>

#include <caocao/native/autodll_realloc.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>

#include <algorithm>

namespace caocao::native {
namespace {

AutoDllOnexitState default_state{};

AutoDllOnexitDependencies make_default_dependencies() noexcept {
  return {
      &default_state,
      &autodll_memory_size,
      &reallocate_autodll_memory,
  };
}

AutoDllOnexitDependencies dependencies = make_default_dependencies();

std::uint32_t address_of(const void* pointer) noexcept {
  return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(pointer));
}

}  // namespace

AutoDllOnexitDependencies& autodll_onexit_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_onexit_dependencies() noexcept {
  default_state = {};
  dependencies = make_default_dependencies();
}

std::uint32_t __cdecl append_autodll_onexit_handler(
    std::uint32_t handler) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  const std::uint32_t size = hooks.memory_size(state.allocation);
  const std::uint32_t allocation_address = address_of(state.allocation);
  const std::uint32_t cursor_address = address_of(state.cursor);
  const std::uint32_t required = cursor_address - allocation_address + 4U;

  if (size < required) {
    const std::uint32_t growth = std::min(size, 0x800U);
    void* replacement = hooks.reallocate(
        state.allocation, size + growth);
    if (replacement == nullptr) {
      replacement = hooks.reallocate(state.allocation, size + 0x10U);
      if (replacement == nullptr) return 0U;
    }
    const auto cursor_index = static_cast<std::int32_t>(
        cursor_address - allocation_address) >> 2;
    state.allocation = replacement;
    state.cursor = static_cast<std::uint8_t*>(replacement) +
        static_cast<std::uint32_t>(cursor_index) * 4U;
  }

  *static_cast<std::uint32_t*>(state.cursor) = handler;
  state.cursor = static_cast<std::uint8_t*>(state.cursor) + 4U;
  return handler;
}

}  // namespace caocao::native
