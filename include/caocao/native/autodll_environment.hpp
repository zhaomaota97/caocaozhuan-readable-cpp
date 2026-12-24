#pragma once

#include <cstdint>

namespace caocao::native {

using AutoDllEnvironmentInitializeEntry = std::uint32_t(__cdecl*)() noexcept;
using AutoDllEnvironmentMeasureEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using AutoDllEnvironmentAllocateEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;
using AutoDllEnvironmentReleaseEntry = void(__cdecl*)(void* block) noexcept;
using AutoDllEnvironmentCopyEntry = char*(__cdecl*)(
    char* destination, const char* source) noexcept;

struct AutoDllEnvironmentState {
  std::uint32_t* character_state_initialized;
  char** environment_block;
  char*** environment_vector;
  std::uint32_t* environment_initialized;
  std::uint32_t* api_mode;
};

struct AutoDllProcessEnvironmentDependencies {
  AutoDllEnvironmentInitializeEntry initialize_character_state;
  AutoDllEnvironmentMeasureEntry measure;
  AutoDllEnvironmentAllocateEntry allocate;
  AutoDllEnvironmentReleaseEntry release;
  AutoDllEnvironmentCopyEntry copy;
  AutoDllEnvironmentState state;
};

AutoDllProcessEnvironmentDependencies&
autodll_process_environment_dependencies() noexcept;
void reset_autodll_process_environment_dependencies() noexcept;

// Native entry 0x10001E0F. Initialize the character tables on first use, then
// replace the double-NUL environment block with a null-terminated vector of
// independently allocated entries whose first byte is not '='. Allocation
// failure retains the source block and returns minus one. Success releases the
// source block, clears its global, appends the vector terminator, records the
// initialized flag and returns zero.
int __cdecl initialize_autodll_process_environment() noexcept;

using AutoDllEnvironmentGetWideEntry = wchar_t*(__stdcall*)() noexcept;
using AutoDllEnvironmentGetAnsiEntry = char*(__stdcall*)() noexcept;
using AutoDllEnvironmentFreeWideEntry = std::int32_t(__stdcall*)(
    wchar_t* strings) noexcept;
using AutoDllEnvironmentFreeAnsiEntry = std::int32_t(__stdcall*)(
    char* strings) noexcept;
using AutoDllEnvironmentConvertEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* wide_string, std::int32_t wide_count,
    char* output, std::int32_t output_count,
    const char* default_character, std::int32_t* used_default) noexcept;
using AutoDllEnvironmentLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;

struct AutoDllEnvironmentStringsDependencies {
  AutoDllEnvironmentGetWideEntry get_wide;
  AutoDllEnvironmentGetAnsiEntry get_ansi;
  AutoDllEnvironmentFreeWideEntry free_wide;
  AutoDllEnvironmentFreeAnsiEntry free_ansi;
  AutoDllEnvironmentConvertEntry convert;
  AutoDllEnvironmentLastErrorEntry get_last_error;
  AutoDllEnvironmentAllocateEntry allocate;
  AutoDllEnvironmentReleaseEntry release;
  AutoDllEnvironmentState state;
};

AutoDllEnvironmentStringsDependencies&
autodll_environment_strings_dependencies() noexcept;
void reset_autodll_environment_strings_dependencies() noexcept;

// Native entry 0x100020E4. Cache Wide environment mode after a successful
// query and ANSI mode only when a failed Wide query reports 0x78. Convert the
// complete double-NUL Wide block through the process ANSI code page, or copy
// the complete ANSI block in modes zero and two. Release every platform block,
// and release a conversion allocation whose second conversion call fails.
char* __cdecl convert_autodll_environment_strings() noexcept;

}  // namespace caocao::native
