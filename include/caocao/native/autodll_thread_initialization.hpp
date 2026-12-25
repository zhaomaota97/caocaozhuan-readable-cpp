#pragma once

#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_thread_cleanup.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllThreadInitializationLockTableEntry = std::uint32_t(__cdecl*)();
using AutoDllThreadInitializationTerminateEntry = void(__cdecl*)();
using AutoDllThreadInitializationLoadLibraryEntry = std::uintptr_t(__stdcall*)(
    const char* module_name) noexcept;
using AutoDllThreadInitializationGetProcAddressEntry = std::uintptr_t(__stdcall*)(
    std::uintptr_t module, const char* procedure_name) noexcept;
using AutoDllThreadInitializationAllocateRecordEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using AutoDllThreadInitializationGetCurrentThreadIdEntry =
    std::uint32_t(__stdcall*)() noexcept;
using AutoDllThreadInitializationFlsAllocEntry = std::uint32_t(__stdcall*)(
    AutoDllThreadCleanupEntry callback) noexcept;

struct AutoDllThreadInitializationDependencies {
  std::int32_t* fls_index;
  AutoDllThreadInitializationLockTableEntry initialize_lock_table;
  AutoDllThreadInitializationTerminateEntry terminate_thread_state;
  AutoDllThreadInitializationLoadLibraryEntry load_library;
  AutoDllThreadInitializationGetProcAddressEntry get_proc_address;
  AutoDllThreadInitializationAllocateRecordEntry allocate_record;
  AutoDllThreadInitializationGetCurrentThreadIdEntry get_current_thread_id;
  AutoDllThreadInitializationFlsAllocEntry fls_alloc;
  AutoDllFlsGetValueEntry fls_get_value;
  AutoDllFlsSetValueEntry fls_set_value;
  AutoDllFlsFreeEntry fls_free;
  AutoDllThreadInitializationFlsAllocEntry tls_alloc_fallback;
  AutoDllFlsGetValueEntry tls_get_value_fallback;
  AutoDllFlsSetValueEntry tls_set_value_fallback;
  AutoDllFlsFreeEntry tls_free_fallback;
  AutoDllThreadCleanupEntry record_release_callback;
};

AutoDllThreadInitializationDependencies&
autodll_thread_initialization_dependencies() noexcept;
void reset_autodll_thread_initialization_dependencies() noexcept;

// Native entry 0x100019AA. Initialize the lock table, select FLS or the legacy
// TLS fallback, allocate and install one zeroed 0x8C-byte thread record, then
// initialize the fields required by the CRT thread record. Failure enters the
// shared thread-state termination path and returns zero.
std::uint32_t __cdecl initialize_autodll_thread_runtime() noexcept;

// Native entry 0x1000178A: ignore the supplied FLS callback and return the
// result of the legacy TLS allocation import unchanged.
std::uint32_t __stdcall allocate_autodll_thread_local_storage(
    AutoDllThreadCleanupEntry callback) noexcept;

}  // namespace caocao::native
