#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaGetStringTypeWEntry = int(__stdcall*)(
    std::uint32_t information_type, const wchar_t* source,
    int source_length, std::uint16_t* character_types) noexcept;
using KoeicdaGetStringTypeAEntry = int(__stdcall*)(
    std::uint32_t locale, std::uint32_t information_type, const char* source,
    int source_length, std::uint16_t* character_types) noexcept;
using KoeicdaGetStringTypeMultiByteEntry = int(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept;
using KoeicdaGetStringTypeLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaGetStringTypeAnsiCodePageEntry = std::int32_t(__cdecl*)(
    std::uint32_t locale) noexcept;
using KoeicdaGetStringTypeConvertCodePageEntry = char*(__cdecl*)(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept;
using KoeicdaGetStringTypeCallocEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using KoeicdaGetStringTypeFreeEntry = void(__cdecl*)(void* memory) noexcept;

struct KoeicdaGetStringTypeDependencies {
  std::uint32_t* mode;
  std::uint32_t* default_locale;
  std::uint32_t* default_code_page;
  KoeicdaGetStringTypeWEntry get_string_type_w;
  KoeicdaGetStringTypeAEntry get_string_type_a;
  KoeicdaGetStringTypeMultiByteEntry multi_byte_to_wide_char;
  KoeicdaGetStringTypeLastErrorEntry get_last_error;
  KoeicdaGetStringTypeAnsiCodePageEntry ansi_code_page;
  KoeicdaGetStringTypeConvertCodePageEntry convert_code_page;
  KoeicdaGetStringTypeCallocEntry calloc_memory;
  KoeicdaGetStringTypeFreeEntry free_memory;
};

KoeicdaGetStringTypeDependencies&
koeicda_get_string_type_dependencies() noexcept;
void reset_koeicda_get_string_type_dependencies() noexcept;
std::uint32_t& koeicda_string_type_locale_fallback() noexcept;

// Native entry 0x10004D88. Probe GetStringTypeW once and select its native
// entry point, its ANSI fallback, or an unresolved mode. The wide path accepts
// ACP flag 8 as MB_ERR_INVALID_CHARS, converts through a zeroed temporary wide
// buffer and passes the converted count to GetStringTypeW. The ANSI path uses
// the supplied locale and code page, or their CRT defaults, resolves the
// locale's ANSI code page, converts the source when the code pages differ, and
// releases the converted allocation after GetStringTypeA.
int __cdecl get_koeicda_string_type_a(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept;

}  // namespace caocao::native
