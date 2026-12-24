#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaLcmapWEntry = int(__stdcall*)(
    std::uint32_t locale, std::uint32_t flags, const wchar_t* source,
    int source_length, wchar_t* destination, int destination_length) noexcept;
using KoeicdaLcmapAEntry = int(__stdcall*)(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length) noexcept;
using KoeicdaLcmapMultiByteEntry = int(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept;
using KoeicdaLcmapWideByteEntry = int(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags, const wchar_t* source,
    int source_length, char* destination, int destination_length,
    const char* default_character, int* used_default_character) noexcept;
using KoeicdaLcmapLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaLcmapAnsiCodePageEntry = std::int32_t(__cdecl*)(
    std::uint32_t locale) noexcept;
using KoeicdaLcmapConvertCodePageEntry = char*(__cdecl*)(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept;
using KoeicdaLcmapAllocateEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using KoeicdaLcmapFreeEntry = void(__cdecl*)(void* memory) noexcept;

struct KoeicdaLcmapStringDependencies {
  std::uint32_t* mode;
  std::uint32_t* default_locale;
  std::uint32_t* default_code_page;
  KoeicdaLcmapWEntry map_string_w;
  KoeicdaLcmapAEntry map_string_a;
  KoeicdaLcmapMultiByteEntry multi_byte_to_wide_char;
  KoeicdaLcmapWideByteEntry wide_char_to_multi_byte;
  KoeicdaLcmapLastErrorEntry get_last_error;
  KoeicdaLcmapAnsiCodePageEntry ansi_code_page;
  KoeicdaLcmapConvertCodePageEntry convert_code_page;
  KoeicdaLcmapAllocateEntry allocate_memory;
  KoeicdaLcmapFreeEntry free_memory;
};

KoeicdaLcmapStringDependencies&
koeicda_lcmap_string_dependencies() noexcept;
void reset_koeicda_lcmap_string_dependencies() noexcept;

// Native entry 0x10004FD0. Probe LCMapStringW once and cache the wide,
// unsupported or unresolved capability mode. A positive source length is
// shortened to an embedded NUL index when one occurs. The wide path converts
// with the requested or default code page, optionally requests a sort key,
// otherwise maps into a second wide buffer and converts back with the requested
// or default code page. The ANSI path resolves the locale code page, maps in
// that page and converts the result back to the requested page. Native failures
// and temporary-allocation paths retain their original return values rather
// than being normalized to zero.
int __cdecl map_koeicda_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, int invalid_character_error) noexcept;

}  // namespace caocao::native
