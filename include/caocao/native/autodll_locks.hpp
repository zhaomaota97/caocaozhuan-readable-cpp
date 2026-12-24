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
};

using AutoDllAcquireCriticalSectionEntry = void(__cdecl*)(
    std::uint32_t index) noexcept;
using AutoDllLeaveCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllInitializeCriticalSectionEntry = std::uint32_t(__cdecl*)(
    void* section, std::uint32_t spin_count) noexcept;
using AutoDllDeleteCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllFreeLockStorageEntry = void(__cdecl*)(void* allocation) noexcept;
using AutoDllRtlUnwindEntry = void(__stdcall*)(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

struct AutoDllLockDependencies {
  AutoDllLockState* state;
  AutoDllAcquireCriticalSectionEntry acquire_critical_section;
  AutoDllLeaveCriticalSectionEntry leave_critical_section;
  AutoDllInitializeCriticalSectionEntry initialize_critical_section;
  AutoDllDeleteCriticalSectionEntry delete_critical_section;
  AutoDllFreeLockStorageEntry free_lock_storage;
  AutoDllRtlUnwindEntry rtl_unwind;
};

AutoDllLockDependencies& autodll_lock_dependencies() noexcept;
void reset_autodll_lock_dependencies() noexcept;

void __cdecl acquire_autodll_lock(std::uint32_t index) noexcept;
void acquire_autodll_lock_8() noexcept;

// Native entry 0x100028DF: invoke LeaveCriticalSection with the fixed-table
// pointer selected by the caller-supplied index.
void __cdecl release_autodll_lock(std::uint32_t index) noexcept;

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
