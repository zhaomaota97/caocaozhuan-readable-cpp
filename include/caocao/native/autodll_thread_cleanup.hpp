#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllFlsGetValueEntry = void*(__stdcall*)(std::uint32_t index) noexcept;
using AutoDllFlsSetValueEntry = std::uint32_t(__stdcall*)(
    std::uint32_t index, void* value) noexcept;
using AutoDllThreadCleanupEntry = void(__stdcall*)(void* data) noexcept;

struct AutoDllThreadCleanupDependencies {
  std::int32_t* fls_index;
  AutoDllFlsGetValueEntry get_value;
  AutoDllThreadCleanupEntry cleanup;
  AutoDllFlsSetValueEntry set_value;
};

AutoDllThreadCleanupDependencies&
autodll_thread_cleanup_dependencies() noexcept;
void reset_autodll_thread_cleanup_dependencies() noexcept;

// Return the injected index storage unchanged; for the default dependency in
// a mapped native image, return the original 0x10009068 slot.
std::int32_t* autodll_thread_cleanup_fls_index_storage() noexcept;

// Native entry 0x1000197B: clean the supplied thread-data pointer, or the
// current FLS value when the argument is null, then clear the FLS slot. A
// cached index of -1 disables the complete operation.
void __cdecl cleanup_autodll_thread_data(void* data) noexcept;

}  // namespace caocao::native
