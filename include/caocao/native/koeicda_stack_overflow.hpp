#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct KoeicdaMemoryBasicInformation {
  void* base_address;
  void* allocation_base;
  std::uint32_t allocation_protect;
  std::uint32_t region_size;
  std::uint32_t state;
  std::uint32_t protect;
  std::uint32_t type;
};

static_assert(sizeof(KoeicdaMemoryBasicInformation) == 0x1C);

using KoeicdaVirtualQueryEntry = std::size_t(__stdcall*)(
    const void* address, KoeicdaMemoryBasicInformation* information,
    std::size_t length) noexcept;
using KoeicdaSystemInfoEntry = void(__stdcall*)(void* information) noexcept;
using KoeicdaVirtualAllocateEntry = void*(__stdcall*)(
    void* address, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept;
using KoeicdaVirtualProtectEntry = int(__stdcall*)(
    void* address, std::size_t size, std::uint32_t protection,
    std::uint32_t* old_protection) noexcept;

struct KoeicdaStackOverflowDependencies {
  KoeicdaVirtualQueryEntry query;
  KoeicdaSystemInfoEntry get_system_info;
  KoeicdaVirtualAllocateEntry allocate;
  KoeicdaVirtualProtectEntry protect;
  std::uint32_t* heap_mode;
};

KoeicdaStackOverflowDependencies&
koeicda_stack_overflow_dependencies() noexcept;
void reset_koeicda_stack_overflow_dependencies() noexcept;

// Native entry 0x100058CE. Restore the stack guard page using the selected
// heap mode's reserved extent, the current stack page, the first committed
// region and the native PAGE_GUARD/PAGE_NOACCESS transitions.
int __cdecl reset_stack_overflow_guard() noexcept;

}  // namespace caocao::native
