#pragma once

#include <cstdint>

namespace caocao::native {

struct KoeicdaThreadRecord;
using KoeicdaFlsDestructor = void(__stdcall*)(KoeicdaThreadRecord*) noexcept;
using KoeicdaFlsAllocEntry = std::uint32_t(__stdcall*)(
    KoeicdaFlsDestructor) noexcept;
using KoeicdaFlsGetEntry = void*(__stdcall*)(std::uint32_t) noexcept;
using KoeicdaFlsSetEntry = int(__stdcall*)(std::uint32_t, void*) noexcept;
using KoeicdaFlsFreeEntry = void(__stdcall*)(std::uint32_t) noexcept;
using KoeicdaLockTableInitEntry = int(__cdecl*)();
using KoeicdaThreadStateTerminateEntry = void(__cdecl*)();
using KoeicdaModuleLoadEntry = void*(__cdecl*)(const char*);
using KoeicdaProcedureResolveEntry = void*(__cdecl*)(
    void*, const char*);
using KoeicdaThreadRecordAllocEntry = void*(__cdecl*)(
    std::uint32_t, std::uint32_t);
using KoeicdaCurrentThreadIdEntry = std::uint32_t(__stdcall*)();

struct KoeicdaMultithreadingDependencies {
  KoeicdaLockTableInitEntry initialize_locks;
  KoeicdaThreadStateTerminateEntry terminate_thread_state;
  KoeicdaModuleLoadEntry load_module;
  KoeicdaProcedureResolveEntry resolve_procedure;
  KoeicdaThreadRecordAllocEntry allocate_record;
  KoeicdaCurrentThreadIdEntry get_current_thread_id;
  KoeicdaFlsAllocEntry fls_alloc;
  KoeicdaFlsGetEntry fls_get_value;
  KoeicdaFlsSetEntry fls_set_value;
  KoeicdaFlsFreeEntry fls_free;
  KoeicdaFlsAllocEntry tls_alloc_fallback;
  KoeicdaFlsGetEntry tls_get_value_fallback;
  KoeicdaFlsSetEntry tls_set_value_fallback;
  KoeicdaFlsFreeEntry tls_free_fallback;
  std::uint32_t* tls_index;
};

KoeicdaMultithreadingDependencies&
koeicda_multithreading_dependencies() noexcept;
void reset_koeicda_multithreading_dependencies() noexcept;

// Native entry 0x100017E5: initialize the CRT lock table and thread-local
// storage, then allocate and initialize the 0x8C-byte per-thread record.
int __cdecl initialize_multithreading() noexcept;

}  // namespace caocao::native
