#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct AutoDllLockTableEntry {
  void* section;
  std::uint32_t flags;
};

static_assert(sizeof(AutoDllLockTableEntry) == 8);

struct AutoDllLockState {
  // The native initializer and teardown loops walk exactly 36 fixed entries
  // from the lock-table base through its exclusive end.
  std::array<AutoDllLockTableEntry, 36> entries{};
  std::array<std::array<std::uint8_t, 0x18>, 36> section_storage{};
  std::uint32_t heap_type = 0;
  std::uintptr_t resolved_initialize_critical_section = 0;
};

using AutoDllEnterCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllLeaveCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllInitializeCriticalSectionEntry = std::uint32_t(__cdecl*)(
    void* section, std::uint32_t spin_count) noexcept;
using AutoDllDeleteCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllFreeLockStorageEntry = void(__cdecl*)(void* allocation) noexcept;
using AutoDllAllocateLockStorageEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using AutoDllCrtLastErrorEntry = std::uint32_t*(__cdecl*)() noexcept;
using AutoDllInvalidParameterEntry = void(__cdecl*)(
    std::uint32_t parameter) noexcept;
using AutoDllUnwindLockInitializationEntry = void(__cdecl*)(
    std::int32_t disposition, void* frame) noexcept;
using AutoDllFlsFreeEntry = void(__stdcall*)(std::uint32_t index) noexcept;
using AutoDllRtlUnwindEntry = void(__stdcall*)(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;
using AutoDllGetModuleHandleEntry = std::uintptr_t(__stdcall*)(
    const char* module_name) noexcept;
using AutoDllGetProcAddressEntry = std::uintptr_t(__stdcall*)(
    std::uintptr_t module, const char* procedure_name) noexcept;
using AutoDllSetLastErrorEntry = void(__stdcall*)(
    std::uint32_t error) noexcept;
using AutoDllInitializeCriticalSectionAndSpinEntry =
    std::uint32_t(__stdcall*)(void* section,
                              std::uint32_t spin_count) noexcept;

struct AutoDllLockDependencies {
  AutoDllLockState* state;
  AutoDllEnterCriticalSectionEntry enter_critical_section;
  AutoDllLeaveCriticalSectionEntry leave_critical_section;
  AutoDllInitializeCriticalSectionEntry initialize_critical_section;
  AutoDllDeleteCriticalSectionEntry delete_critical_section;
  AutoDllFreeLockStorageEntry free_lock_storage;
  AutoDllAllocateLockStorageEntry allocate_lock_storage;
  AutoDllCrtLastErrorEntry get_last_error;
  AutoDllInvalidParameterEntry invalid_parameter;
  AutoDllUnwindLockInitializationEntry unwind_lock_initialization;
  AutoDllFlsFreeEntry free_fls;
  AutoDllRtlUnwindEntry rtl_unwind;
  std::int32_t* fls_index;
  void* local_unwind_continuation;
  AutoDllGetModuleHandleEntry get_module_handle;
  AutoDllGetProcAddressEntry get_proc_address;
  AutoDllSetLastErrorEntry set_last_error;
  AutoDllInitializeCriticalSectionAndSpinEntry
      initialize_critical_section_without_spin;
};

AutoDllLockDependencies& autodll_lock_dependencies() noexcept;
void reset_autodll_lock_dependencies() noexcept;
std::int32_t* autodll_fls_index_fallback_storage() noexcept;
std::int32_t& resolve_autodll_lock_fls_index(
    std::int32_t* configured) noexcept;

// Native entry 0x10001793: release the cached FLS slot when valid, mark the
// slot unavailable, then tail-call the complete two-pass lock-table teardown.
void terminate_autodll_thread_state() noexcept;

// Native entry 0x10004340: request a local unwind to the native continuation
// address with null exception-record and return-value arguments.
void unwind_autodll_local_frame(void* target_frame) noexcept;

void __cdecl acquire_autodll_lock(std::uint32_t index) noexcept;
void acquire_autodll_lock_8() noexcept;

// Native entry 0x100028F4: lazily allocate and initialize one dynamic lock
// entry while holding fixed lock slot 10.
std::uint32_t __cdecl initialize_autodll_lock_slot(
    std::uint32_t index) noexcept;

// Native entry 0x100028DF: invoke LeaveCriticalSection with the fixed-table
// pointer selected by the caller-supplied index.
void __cdecl release_autodll_lock(std::uint32_t index) noexcept;

// Native entry 0x10003D20: resolve
// InitializeCriticalSectionAndSpinCount once through AutoDLL's own cache and
// heap-type policy, fall back to InitializeCriticalSection, and translate the
// native out-of-memory structured exception into last-error value 8.
std::uint32_t __stdcall
initialize_autodll_critical_section_and_spin_count(
    void* section, std::uint32_t spin_count) noexcept;

// Native entry 0x10003D10: initialize a critical section through the
// one-argument import, return one and consume the caller's unused spin count.
std::uint32_t __stdcall
initialize_autodll_critical_section_without_spin(
    void* section, std::uint32_t spin_count) noexcept;

std::uint32_t initialize_autodll_lock_table() noexcept;
void destroy_autodll_lock_table() noexcept;

// Fixed-index wrappers in the shipped AutoDLL. Several independent native
// addresses intentionally share the same observable lock operation.
void release_autodll_lock_8() noexcept;
void release_autodll_lock_13() noexcept;
void release_autodll_lock_12() noexcept;
void release_autodll_lock_4_variant_a() noexcept;
void release_autodll_lock_4_variant_b() noexcept;
void release_autodll_lock_10() noexcept;
void release_autodll_lock_8_variant_b() noexcept;
void release_autodll_lock_12_variant_b() noexcept;
void release_autodll_lock_13_variant_b() noexcept;
void release_autodll_lock_4_variant_c() noexcept;
void release_autodll_lock_4_variant_d() noexcept;
void release_autodll_lock_4_variant_e() noexcept;

// Native entry 0x100012A0: the exported no-op placeholder.
void __cdecl autodll_dummy_export() noexcept;

// Native entry 0x1000609E: import-table tail jump for RtlUnwind.
void __stdcall autodll_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

}  // namespace caocao::native
