#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllDllMainCallback = std::int32_t(__stdcall*)(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

struct AutoDllDllEntryDependencies {
  std::int32_t* startup_reference_count;
  AutoDllDllMainCallback* registered_callback;
  AutoDllDllMainCallback process_notification;
  AutoDllDllMainCallback initialize_runtime;
};

AutoDllDllEntryDependencies& autodll_dll_entry_dependencies() noexcept;
void reset_autodll_dll_entry_dependencies() noexcept;

// Native entry 0x100014CC. Run the optional registered DLL-main callback and
// AutoDLL's own process notification with the native CRT attach, detach and
// rollback ordering.
std::int32_t __stdcall run_autodll_dll_entry(
    void* instance, std::uint32_t reason, void* reserved) noexcept;

}  // namespace caocao::native
