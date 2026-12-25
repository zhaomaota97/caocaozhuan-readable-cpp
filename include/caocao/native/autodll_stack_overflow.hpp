#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct AutoDllMemoryBasicInformation {
  void* base_address;
  void* allocation_base;
  std::uint32_t allocation_protect;
  std::uint32_t region_size;
  std::uint32_t state;
  std::uint32_t protect;
  std::uint32_t type;
};

static_assert(sizeof(AutoDllMemoryBasicInformation) == 0x1C);

using AutoDllVirtualQueryEntry = std::size_t(__stdcall*)(
    const void* address, AutoDllMemoryBasicInformation* information,
    std::size_t length) noexcept;
using AutoDllSystemInfoEntry = void(__stdcall*)(void* information) noexcept;
using AutoDllVirtualAllocateEntry = void*(__stdcall*)(
    void* address, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept;
using AutoDllVirtualProtectEntry = int(__stdcall*)(
    void* address, std::size_t size, std::uint32_t protection,
    std::uint32_t* old_protection) noexcept;

struct AutoDllStackOverflowDependencies {
  AutoDllVirtualQueryEntry query;
  AutoDllSystemInfoEntry get_system_info;
  AutoDllVirtualAllocateEntry allocate;
  AutoDllVirtualProtectEntry protect;
  std::uint32_t* platform_type;
};

AutoDllStackOverflowDependencies&
autodll_stack_overflow_dependencies() noexcept;
void reset_autodll_stack_overflow_dependencies() noexcept;

// Native entry 0x10005A8E. Restore the stack guard page from the current stack
// page, the selected platform's reserved extent and the first committed region,
// then apply the native PAGE_GUARD/PAGE_NOACCESS transition.
int __cdecl reset_autodll_stack_overflow_guard() noexcept;

}  // namespace caocao::native
