#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

// AutoDLL stores one 0x8C-byte CRT record in a dynamically selected thread
// local slot. Only the fields touched by the record constructor are named.
struct AutoDllThreadRecord {
  std::uint32_t thread_id;
  std::uint32_t thread_handle;
  std::array<std::uint8_t, 0x0C> opaque_08;
  std::uint32_t random_seed;
  std::array<std::uint8_t, 0x3C> opaque_18;
  void* exception_records;
  std::array<std::uint8_t, 0x34> opaque_58;
};

static_assert(offsetof(AutoDllThreadRecord, thread_id) == 0x00U);
static_assert(offsetof(AutoDllThreadRecord, thread_handle) == 0x04U);
static_assert(offsetof(AutoDllThreadRecord, random_seed) == 0x14U);
static_assert(offsetof(AutoDllThreadRecord, exception_records) == 0x54U);
static_assert(sizeof(AutoDllThreadRecord) == 0x8CU);

using AutoDllGetLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;
using AutoDllThreadTlsGetEntry = void*(__stdcall*)(std::uint32_t) noexcept;
using AutoDllThreadRecordCallocEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using AutoDllRuntimeErrorMessageEntry = void(__cdecl*)(std::uint32_t) noexcept;
using AutoDllThreadTlsSetEntry = std::uint32_t(__stdcall*)(
    std::uint32_t index, void* value) noexcept;
using AutoDllGetCurrentThreadIdEntry = std::uint32_t(__stdcall*)() noexcept;
using AutoDllSetLastErrorEntry = void(__stdcall*)(std::uint32_t) noexcept;

struct AutoDllThreadRecordDependencies {
  std::int32_t* tls_index;
  AutoDllGetLastErrorEntry get_last_error;
  AutoDllThreadTlsGetEntry get_tls_value;
  AutoDllThreadRecordCallocEntry calloc_record;
  AutoDllRuntimeErrorMessageEntry report_runtime_error;
  AutoDllThreadTlsSetEntry set_tls_value;
  AutoDllGetCurrentThreadIdEntry get_current_thread_id;
  AutoDllSetLastErrorEntry set_last_error;
  void* exception_records;
};

AutoDllThreadRecordDependencies&
autodll_thread_record_dependencies() noexcept;
void reset_autodll_thread_record_dependencies() noexcept;

// Native entry 0x100017C3. Preserve the caller's LastError, return the current
// TLS record when present, or allocate and install a 0x8C-byte record. Record
// installation failures enter runtime error 0x10 before LastError is restored.
AutoDllThreadRecord* __cdecl get_or_create_autodll_thread_record() noexcept;

}  // namespace caocao::native
