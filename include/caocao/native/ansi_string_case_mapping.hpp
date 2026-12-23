#pragma once

#include <cstdint>

namespace caocao::native {

using LcMapStringEntry = std::int32_t(__stdcall*)(
    std::uint32_t locale, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    char* output, std::int32_t output_length) noexcept;
using LcMapStringWideEntry = std::int32_t(__stdcall*)(
    std::uint32_t locale, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept;
using MultiByteToWideCharCaseEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept;
using WideCharToMultiByteEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    char* output, std::int32_t output_length,
    const char* default_character, int32_t* used_default_character) noexcept;
using CaseBufferAllocator = void*(__cdecl*)(std::int32_t bytes) noexcept;
using CaseBufferRelease = void(__cdecl*)(void* buffer) noexcept;

struct AnsiStringCaseDependencies {
  LcMapStringEntry map_ansi;
  LcMapStringWideEntry map_wide;
  MultiByteToWideCharCaseEntry multi_byte_to_wide;
  WideCharToMultiByteEntry wide_to_multi_byte;
  CaseBufferAllocator allocate_buffer;
  CaseBufferRelease release_buffer;
};

AnsiStringCaseDependencies& ansi_string_case_dependencies() noexcept;
void reset_ansi_string_case_dependencies() noexcept;

// Map a bounded native string with the cached ANSI or wide case API. The wide
// path converts through the requested or global code page, optionally maps into
// a second temporary buffer, converts back with flags 0x220 and preserves the
// original allocation, destination-capacity and return-length behavior.
std::int32_t __cdecl map_ansi_string_case(
    std::uint32_t locale, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    char* output, std::int32_t output_length,
    std::uint32_t code_page, std::uint32_t conversion_flags) noexcept;

}  // namespace caocao::native
