#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllRuntimeModuleEntry = void*(__stdcall*)(
    const char* module_name) noexcept;
using AutoDllRuntimeProcedureEntry = std::uintptr_t(__stdcall*)(
    void* module, const char* procedure_name) noexcept;
using AutoDllRuntimeExitEntry = void(__cdecl*)(std::uint32_t code) noexcept;
using AutoDllManagedExitEntry = void(__stdcall*)(std::uint32_t code) noexcept;

struct AutoDllRuntimeExitDependencies {
  AutoDllRuntimeModuleEntry get_module;
  AutoDllRuntimeProcedureEntry get_procedure;
  AutoDllManagedExitEntry invoke_managed_exit;
  AutoDllRuntimeExitEntry exit_process;
};

AutoDllRuntimeExitDependencies& autodll_runtime_exit_dependencies() noexcept;
void reset_autodll_runtime_exit_dependencies() noexcept;

// Native entry 0x100015E3: resolve mscoree.dll!CorExitProcess and forward the
// status when available, then always transfer to ExitProcess with that status.
void __cdecl exit_autodll_process_through_runtime(
    std::uint32_t code) noexcept;

}  // namespace caocao::native
