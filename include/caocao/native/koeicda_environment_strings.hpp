#pragma once

#include <cstdint>

namespace caocao::native {

using KoeicdaEnvironmentGetWideEntry = wchar_t*(__stdcall*)() noexcept;
using KoeicdaEnvironmentGetAnsiEntry = char*(__stdcall*)() noexcept;
using KoeicdaEnvironmentFreeWideEntry = std::int32_t(__stdcall*)(
    wchar_t* strings) noexcept;
using KoeicdaEnvironmentFreeAnsiEntry = std::int32_t(__stdcall*)(
    char* strings) noexcept;
using KoeicdaEnvironmentConvertEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* wide_string, std::int32_t wide_count,
    char* output, std::int32_t output_count,
    const char* default_character, std::int32_t* used_default) noexcept;
using KoeicdaEnvironmentLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaEnvironmentAllocateEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using KoeicdaEnvironmentReleaseEntry = void(__cdecl*)(void* block) noexcept;

struct KoeicdaEnvironmentStringDependencies {
  KoeicdaEnvironmentGetWideEntry get_wide;
  KoeicdaEnvironmentGetAnsiEntry get_ansi;
  KoeicdaEnvironmentFreeWideEntry free_wide;
  KoeicdaEnvironmentFreeAnsiEntry free_ansi;
  KoeicdaEnvironmentConvertEntry convert;
  KoeicdaEnvironmentLastErrorEntry get_last_error;
  KoeicdaEnvironmentAllocateEntry allocate;
  KoeicdaEnvironmentReleaseEntry release;
  std::uint32_t* api_mode;
};

KoeicdaEnvironmentStringDependencies&
koeicda_environment_string_dependencies() noexcept;
void reset_koeicda_environment_string_dependencies() noexcept;

// Prefer the Wide environment block and convert the complete double-NUL block
// to the process ANSI code page. Cache Wide mode on success and ANSI mode when
// a failed Wide query reports ERROR_CALL_NOT_IMPLEMENTED. Fall back to a block
// copy for ANSI mode and the native zero-mode non-implemented path. Release
// every platform block, and release a converted allocation whose second
// conversion call fails.
char* __cdecl convert_koeicda_environment_strings() noexcept;

}  // namespace caocao::native
