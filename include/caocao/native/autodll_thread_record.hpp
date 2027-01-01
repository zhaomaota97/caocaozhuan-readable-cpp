#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

// AutoDLL stores one 0x8C-byte CRT record in a dynamically selected thread
// local slot. Only the fields touched by the record constructor are named.
struct AutoDllLocaleTimeData {
  std::array<void*, 43> values;
  std::array<std::uint8_t, 8> reserved;
  std::uint32_t reference_marker;
};

static_assert(offsetof(AutoDllLocaleTimeData, reference_marker) == 0xB4U);

struct AutoDllLocaleInfo {
  std::uint32_t reference_count;
  std::array<std::uint8_t, 0x28> reserved_04;
  std::uint32_t* marker;
  std::uint32_t* numeric_marker;
  std::uint32_t* monetary_marker;
  std::uint32_t reserved_38;
  void* shared;
  std::uint32_t* category_marker;
  std::uintptr_t category_tail;
  void* classification_table;
  AutoDllLocaleTimeData* time_reference;
  void* time;
};

static_assert(offsetof(AutoDllLocaleInfo, reference_count) == 0x00U);
static_assert(offsetof(AutoDllLocaleInfo, marker) == 0x2CU);
static_assert(offsetof(AutoDllLocaleInfo, numeric_marker) == 0x30U);
static_assert(offsetof(AutoDllLocaleInfo, monetary_marker) == 0x34U);
static_assert(offsetof(AutoDllLocaleInfo, category_marker) == 0x40U);
static_assert(offsetof(AutoDllLocaleInfo, classification_table) == 0x48U);
static_assert(offsetof(AutoDllLocaleInfo, time_reference) == 0x4CU);

struct AutoDllThreadRecord {
  std::uint32_t thread_id;
  std::uint32_t thread_handle;
  std::array<std::uint8_t, 0x0C> opaque_08;
  std::uint32_t random_seed;
  std::array<std::uint8_t, 0x0C> opaque_18;
  void* owned_24;
  std::array<std::uint8_t, 4> reserved_28;
  void* owned_2c;
  std::array<std::uint8_t, 4> reserved_30;
  void* owned_34;
  std::array<std::uint8_t, 4> reserved_38;
  void* owned_3c;
  std::array<std::uint8_t, 4> reserved_40;
  void* owned_44;
  void* owned_48;
  std::array<std::uint8_t, 8> reserved_4c;
  void* exception_records;
  std::array<std::uint8_t, 8> reserved_58;
  std::uint32_t* temporary_reference;
  AutoDllLocaleInfo* locale_information;
  std::array<std::uint8_t, 0x24> opaque_68;
};

static_assert(offsetof(AutoDllThreadRecord, thread_id) == 0x00U);
static_assert(offsetof(AutoDllThreadRecord, thread_handle) == 0x04U);
static_assert(offsetof(AutoDllThreadRecord, random_seed) == 0x14U);
static_assert(offsetof(AutoDllThreadRecord, owned_24) == 0x24U);
static_assert(offsetof(AutoDllThreadRecord, owned_2c) == 0x2CU);
static_assert(offsetof(AutoDllThreadRecord, owned_34) == 0x34U);
static_assert(offsetof(AutoDllThreadRecord, owned_3c) == 0x3CU);
static_assert(offsetof(AutoDllThreadRecord, owned_44) == 0x44U);
static_assert(offsetof(AutoDllThreadRecord, owned_48) == 0x48U);
static_assert(offsetof(AutoDllThreadRecord, exception_records) == 0x54U);
static_assert(offsetof(AutoDllThreadRecord, temporary_reference) == 0x60U);
static_assert(offsetof(AutoDllThreadRecord, locale_information) == 0x64U);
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
AutoDllLocaleInfo*& autodll_default_locale_information_fallback() noexcept;
AutoDllLocaleInfo* autodll_static_locale_information_fallback() noexcept;

// Native entry 0x100017C3. Preserve the caller's LastError, return the current
// TLS record when present, or allocate and install a 0x8C-byte record. Record
// installation failures enter runtime error 0x10 before LastError is restored.
AutoDllThreadRecord* __cdecl get_or_create_autodll_thread_record() noexcept;

using AutoDllThreadRecordReleaseFreeEntry = void(__cdecl*)(void*) noexcept;
using AutoDllThreadRecordReleaseLockEntry = void(__cdecl*)(int) noexcept;
using AutoDllThreadRecordReleaseLocaleEntry = void(__cdecl*)(AutoDllLocaleInfo*) noexcept;

struct AutoDllThreadRecordReleaseDependencies {
  AutoDllThreadRecordReleaseFreeEntry free_memory;
  AutoDllThreadRecordReleaseLockEntry lock;
  AutoDllThreadRecordReleaseLockEntry unlock;
  AutoDllThreadRecordReleaseLocaleEntry release_locale_information;
  void* default_initializer_address;
  std::uint32_t* static_temporary_reference;
  AutoDllLocaleInfo* default_locale_information;
  AutoDllLocaleInfo* static_locale_information;
};

AutoDllThreadRecordReleaseDependencies&
autodll_thread_record_release_dependencies() noexcept;
void reset_autodll_thread_record_release_dependencies() noexcept;

// Native entry 0x10001834 and FLS release callback. Release six optional
// thread-owned blocks, the non-default exception table, references held under
// locks 13 and 12, then the 0x8C-byte record itself.
void __stdcall release_autodll_thread_record(AutoDllThreadRecord* record) noexcept;

}  // namespace caocao::native
