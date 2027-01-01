#pragma once

#include <caocao/native/koeicda_runtime.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct AutoDllCodePageCache {
  std::uint8_t* block;
  std::uint32_t process_code_page;
};

struct AutoDllCodePageState {
  // 0x1000A600 stores 0x101 classification bytes. Byte zero is unused by the
  // native range loops, which index the table with character + 1.
  std::array<std::uint8_t, 0x101> classification;
  // 0x1000A710, 0x1000A714 and 0x1000A718.
  std::array<std::uint8_t, 10> metadata;
  // 0x1000A720.
  std::array<std::uint8_t, 0x100> upper_lower_map;
  // 0x1000A5E4, 0x1000A704, 0x1000A5EC and 0x1000A3FC.
  std::uint32_t locale;
  std::uint32_t code_page;
  std::uint32_t multibyte;
  std::uint32_t automatic_code_page;
  // 0x1000A5E8 and 0x1000A4B8.
  AutoDllCodePageCache cache;
};

using AutoDllGetCodePageInfoEntry = int(__stdcall*)(
    std::uint32_t, KoeicdaCodePageInfo*) noexcept;
using AutoDllCodePageStringTypeEntry = int(__cdecl*)(
    std::uint32_t, const char*, int, std::uint16_t*, std::uint32_t,
    std::uint32_t, int) noexcept;
using AutoDllCodePageStringMapEntry = int(__cdecl*)(
    std::uint32_t, std::uint32_t, const char*, int, char*, int,
    std::uint32_t, int) noexcept;
using AutoDllCodePageQueryEntry = std::uint32_t(__stdcall*)() noexcept;
using AutoDllCodePageAllocateEntry = void*(__cdecl*)(
    std::uint32_t) noexcept;
using AutoDllCodePageFreeEntry = void(__cdecl*)(void*) noexcept;
using AutoDllCodePageLockEntry = void(__cdecl*)(std::uint32_t) noexcept;

struct AutoDllCodePageDependencies {
  AutoDllCodePageState* state;
  AutoDllGetCodePageInfoEntry get_code_page_info;
  AutoDllCodePageStringTypeEntry get_string_type;
  AutoDllCodePageStringMapEntry map_string;
  AutoDllCodePageQueryEntry get_oem_code_page;
  AutoDllCodePageQueryEntry get_ansi_code_page;
  AutoDllCodePageAllocateEntry allocate_memory;
  AutoDllCodePageFreeEntry free_memory;
  AutoDllCodePageLockEntry acquire_lock;
  AutoDllCodePageLockEntry release_lock;
};

AutoDllCodePageDependencies& autodll_code_page_dependencies() noexcept;
void reset_autodll_code_page_dependencies() noexcept;
std::uint32_t& autodll_code_page_process_code_page_value() noexcept;

// Native entry 0x10002CB2: clear the classification, code-page, multibyte,
// locale and metadata blocks while preserving the case map and cache pointer.
void __cdecl reset_autodll_sbcs_state() noexcept;

// Native entry 0x10002CDB: rebuild character classification and upper/lower
// mappings for the installed code page. GetCPInfo failure selects the native
// ASCII-only fallback table.
void __cdecl set_autodll_sbcs_upper_lower() noexcept;

// Native entry 0x10002E67: install a packaged or GetCPInfo-derived code page.
// Packaged tables take precedence, and the dynamic path marks DBCS lead bytes
// with bit four and bytes 1 through 254 with bit eight.
int __cdecl install_autodll_multibyte_code_page(
    std::uint32_t code_page) noexcept;

// Native entry 0x10002FF7: resolve OEM/ANSI/process defaults under lock 13,
// install the selected page and snapshot the resulting SBCS tables into the
// native 0x220-byte cache block.
int __cdecl set_autodll_multibyte_code_page(int requested_code_page) noexcept;

}  // namespace caocao::native
