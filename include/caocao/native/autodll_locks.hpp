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
};

using AutoDllLeaveCriticalSectionEntry = void(__stdcall*)(
    void* section) noexcept;
using AutoDllRtlUnwindEntry = void(__stdcall*)(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

struct AutoDllLockDependencies {
  AutoDllLockState* state;
  AutoDllLeaveCriticalSectionEntry leave_critical_section;
  AutoDllRtlUnwindEntry rtl_unwind;
};

AutoDllLockDependencies& autodll_lock_dependencies() noexcept;
void reset_autodll_lock_dependencies() noexcept;

// Native entry 0x100028DF: invoke LeaveCriticalSection with the fixed-table
// pointer selected by the caller-supplied index.
void __cdecl release_autodll_lock(std::uint32_t index) noexcept;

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
