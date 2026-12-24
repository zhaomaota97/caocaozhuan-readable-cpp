#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct KoeicdaThreadData {
  std::array<std::uint32_t, 5> reserved_before_random_seed;
  std::uint32_t random_seed;
  std::array<std::uint8_t, 0x3c> reserved_before_initializer;
  std::uint32_t initializer_address;
};

static_assert(offsetof(KoeicdaThreadData, random_seed) == 0x14);
static_assert(offsetof(KoeicdaThreadData, initializer_address) == 0x54);
static_assert(sizeof(KoeicdaThreadData) == 0x58);

using KoeicdaCrtLockEntry = void(__cdecl*)(int lock_number) noexcept;
using KoeicdaCrtExitEntry = void(__cdecl*)(
    int code, int terminate_quickly, int retain_caller) noexcept;
using KoeicdaCrtThreadDataEntry = KoeicdaThreadData*(__cdecl*)() noexcept;
using KoeicdaCriticalSectionEntry = void(__stdcall*)(void* section) noexcept;
using KoeicdaCrtTerminator = void(__cdecl*)() noexcept;

struct KoeicdaCrtDependencies {
  KoeicdaCrtLockEntry lock;
  KoeicdaCrtLockEntry unlock;
  KoeicdaCrtExitEntry exit;
  KoeicdaCrtThreadDataEntry get_thread_data;
  KoeicdaCriticalSectionEntry leave_critical_section;
  std::array<void*, 36> critical_sections;
};

KoeicdaCrtDependencies& koeicda_crt_dependencies() noexcept;
void reset_koeicda_crt_dependencies() noexcept;

// Native entries 0x1000144E and 0x10001457.
void __cdecl acquire_file_io_lock() noexcept;
void __cdecl release_file_io_lock() noexcept;

// Native entries 0x100015A5 and 0x100015B6.
void __cdecl exit_with_code(int code) noexcept;
void __cdecl close_runtime_and_exit() noexcept;

// Native entry 0x100015EB.
void __cdecl initialize_thread_data(KoeicdaThreadData* data) noexcept;

// Native entries 0x100017A1, 0x100017AD, 0x10001927, 0x100019EF,
// 0x10003C5D, 0x10004864, and 0x10004916.
void __cdecl release_crt_lock_13() noexcept;
void __cdecl release_crt_lock_12() noexcept;
void __cdecl release_heap_lock_after_free() noexcept;
void __cdecl release_heap_lock_after_calloc() noexcept;
void __cdecl release_heap_lock_after_malloc() noexcept;
void __cdecl release_heap_lock_after_reallocation() noexcept;
void __cdecl release_heap_lock_after_reallocation_commit() noexcept;

// Native entry 0x100046F3: return the address of the CRT errno field.
std::uint32_t* __cdecl thread_error_number() noexcept;

// Native entry 0x100027CB: release CRT lock 10.
void __cdecl release_crt_lock_10_alias() noexcept;

// Native entry 0x1000271F: release paired critical-section slot index*2.
void __cdecl release_indexed_critical_section(int index) noexcept;

// Native entry 0x10001460: invoke every non-null terminator before end.
void __cdecl call_crt_terminators(
    KoeicdaCrtTerminator* begin, KoeicdaCrtTerminator* end) noexcept;

// Native entry 0x10002AC3: map the four supported code pages to LCIDs.
std::uint32_t __cdecl code_page_to_locale_id(std::uint32_t code_page) noexcept;

}  // namespace caocao::native
