#include <caocao/native/autodll_onexit.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_realloc.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>

namespace caocao::native {
namespace {

AutoDllOnexitState default_state{};

constexpr std::uintptr_t kNativeCursorPreferredAddress = 0x1000A944U;
constexpr std::uintptr_t kNativeAllocationPreferredAddress = 0x1000A948U;
void*& cursor_value(AutoDllOnexitState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<void**>(autodll_native_address(kNativeCursorPreferredAddress));
  }
  return state->cursor;
}

void*& allocation_value(AutoDllOnexitState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<void**>(autodll_native_address(kNativeAllocationPreferredAddress));
  }
  return state->allocation;
}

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
  if (!native_image_is_mapped()) default_state = {};
  dependencies = make_default_dependencies();
}

void*& autodll_onexit_cursor_fallback() noexcept {
  return default_state.cursor;
}

void*& autodll_onexit_allocation_fallback() noexcept {
  return default_state.allocation;
}

std::uint32_t __cdecl initialize_autodll_onexit_table() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  void* allocation = allocate_autodll_with_new_handler(0x80U);
  if (allocation == nullptr) return 0x18U;
  *static_cast<std::uint32_t*>(allocation) = 0U;
  allocation_value(&state) = allocation;
  cursor_value(&state) = allocation;
  return 0U;
}

std::uint32_t __cdecl append_autodll_onexit_handler(
    std::uint32_t handler) noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto& allocation = allocation_value(&state);
  auto& cursor = cursor_value(&state);
  const std::uint32_t size = hooks.memory_size(allocation);
  const std::uint32_t allocation_address = address_of(allocation);
  const std::uint32_t cursor_address = address_of(cursor);
  const std::uint32_t required = cursor_address - allocation_address + 4U;

  if (size < required) {
    const std::uint32_t growth = std::min(size, 0x800U);
    void* replacement = hooks.reallocate(allocation, size + growth);
    if (replacement == nullptr) {
      replacement = hooks.reallocate(allocation, size + 0x10U);
      if (replacement == nullptr) return 0U;
    }
    const auto cursor_index = static_cast<std::int32_t>(
        cursor_address - allocation_address) >> 2;
    allocation = replacement;
    cursor = static_cast<std::uint8_t*>(replacement) +
        static_cast<std::uint32_t>(cursor_index) * 4U;
  }

  *static_cast<std::uint32_t*>(cursor) = handler;
  cursor = static_cast<std::uint8_t*>(cursor) + 4U;
  return handler;
}

}  // namespace caocao::native
