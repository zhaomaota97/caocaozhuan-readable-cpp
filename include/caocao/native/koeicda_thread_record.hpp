#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct KoeicdaLocaleInfo;

struct KoeicdaThreadRecord {
  std::uint32_t thread_id;
  std::uint32_t thread_handle;
  std::uint8_t reserved_08[0x0C];
  std::uint32_t random_seed;
  std::uint8_t reserved_18[0x0C];
  void* owned_24;
  std::uint8_t reserved_28[4];
  void* owned_2c;
  std::uint8_t reserved_30[4];
  void* owned_34;
  std::uint8_t reserved_38[4];
  void* owned_3c;
  std::uint8_t reserved_40[4];
  void* owned_44;
  void* owned_48;
  std::uint8_t reserved_4c[8];
  void* initializer_address;
  std::uint8_t reserved_58[8];
  std::uint32_t* temporary_reference;
  KoeicdaLocaleInfo* locale_information;
};

static_assert(offsetof(KoeicdaThreadRecord, owned_24) == 0x24);
static_assert(offsetof(KoeicdaThreadRecord, thread_id) == 0x00);
static_assert(offsetof(KoeicdaThreadRecord, thread_handle) == 0x04);
static_assert(offsetof(KoeicdaThreadRecord, random_seed) == 0x14);
static_assert(offsetof(KoeicdaThreadRecord, owned_2c) == 0x2C);
static_assert(offsetof(KoeicdaThreadRecord, owned_34) == 0x34);
static_assert(offsetof(KoeicdaThreadRecord, owned_3c) == 0x3C);
static_assert(offsetof(KoeicdaThreadRecord, owned_44) == 0x44);
static_assert(offsetof(KoeicdaThreadRecord, owned_48) == 0x48);
static_assert(offsetof(KoeicdaThreadRecord, initializer_address) == 0x54);
static_assert(offsetof(KoeicdaThreadRecord, temporary_reference) == 0x60);
static_assert(offsetof(KoeicdaThreadRecord, locale_information) == 0x64);

using KoeicdaThreadRecordFreeEntry = void(__cdecl*)(void*) noexcept;
using KoeicdaThreadRecordLockEntry = void(__cdecl*)(int) noexcept;
using KoeicdaThreadRecordLocaleReleaseEntry = void(__cdecl*)(
    KoeicdaLocaleInfo*) noexcept;

struct KoeicdaThreadRecordDependencies {
  KoeicdaThreadRecordFreeEntry free_memory;
  KoeicdaThreadRecordLockEntry lock;
  KoeicdaThreadRecordLockEntry unlock;
  KoeicdaThreadRecordLocaleReleaseEntry release_locale_information;
  void* default_initializer_address;
  void* static_temporary_reference;
  KoeicdaLocaleInfo* default_locale_information;
  KoeicdaLocaleInfo* static_locale_information;
};

KoeicdaThreadRecordDependencies&
koeicda_thread_record_dependencies() noexcept;
void reset_koeicda_thread_record_dependencies() noexcept;

// Native entry 0x1000166F: release the six owned thread blocks, the optional
// initializer allocation, the temporary-buffer reference, the locale reference
// tree and finally the thread record itself.
void __stdcall release_thread_record(KoeicdaThreadRecord* record) noexcept;

}  // namespace caocao::native
