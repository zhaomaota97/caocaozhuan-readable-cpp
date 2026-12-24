#pragma once

#include <cstdint>

namespace caocao::native {

using GetEnvironmentStringsWideEntry = wchar_t*(__stdcall*)() noexcept;
using GetEnvironmentStringsAnsiEntry = char*(__stdcall*)() noexcept;
using FreeEnvironmentStringsWideEntry = std::int32_t(__stdcall*)(
    wchar_t* strings) noexcept;
using FreeEnvironmentStringsAnsiEntry = std::int32_t(__stdcall*)(
    char* strings) noexcept;
using WideCharToMultiByteEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* wide_string, std::int32_t wide_count,
    char* output, std::int32_t output_count,
    const char* default_character, std::int32_t* used_default) noexcept;
using StartupEnvironmentAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using StartupEnvironmentReleaseEntry = void(__cdecl*)(
    std::uint32_t block) noexcept;

struct StartupEnvironmentStringsDependencies {
  GetEnvironmentStringsWideEntry get_wide;
  GetEnvironmentStringsAnsiEntry get_ansi;
  FreeEnvironmentStringsWideEntry free_wide;
  FreeEnvironmentStringsAnsiEntry free_ansi;
  WideCharToMultiByteEntry wide_to_ansi;
  StartupEnvironmentAllocateEntry allocate;
  StartupEnvironmentReleaseEntry release;
  std::uint32_t* api_mode;
};

StartupEnvironmentStringsDependencies&
startup_environment_strings_dependencies() noexcept;
void reset_startup_environment_strings_dependencies() noexcept;

// Prefer the Wide environment block and convert its complete double-NUL block
// to the process ANSI code page. If the Wide API is unavailable, fall back to
// the ANSI API and copy its complete block. Cache the successful API mode,
// release every platform block, and return null on unavailable, empty or failed
// conversion. If a conversion allocation succeeds but conversion fails, return
// the allocation through the startup heap before reporting null.
char* __cdecl convert_startup_environment_strings() noexcept;

}  // namespace caocao::native
