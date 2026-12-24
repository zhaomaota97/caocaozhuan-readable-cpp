#pragma once

#include <caocao/native/koeicda_runtime.hpp>

#include <cstdint>

namespace caocao::native {

using KoeicdaGetCodePageInfo = std::uint32_t(__stdcall*)(
    std::uint32_t code_page, KoeicdaCodePageInfo* information) noexcept;
using KoeicdaMultiByteToWideChar = int(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept;
using KoeicdaWideCharToMultiByte = int(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags, const wchar_t* source,
    int source_length, char* destination, int destination_length,
    const char* default_character, int* used_default_character) noexcept;
using KoeicdaConvertCalloc = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using KoeicdaConvertFree = void(__cdecl*)(void* memory) noexcept;

struct KoeicdaConvertCodePageDependencies {
  KoeicdaGetCodePageInfo get_code_page_info;
  KoeicdaMultiByteToWideChar multi_byte_to_wide_char;
  KoeicdaWideCharToMultiByte wide_char_to_multi_byte;
  KoeicdaConvertCalloc calloc_memory;
  KoeicdaConvertFree free_memory;
};

KoeicdaConvertCodePageDependencies&
koeicda_convert_code_page_dependencies() noexcept;
void reset_koeicda_convert_code_page_dependencies() noexcept;

// Native entry 0x10005A7C. Return null immediately for equal source and
// destination code pages. Otherwise test both code pages, taking the direct
// single-byte path only when both report a maximum character size of one.
// Resolve an input length of all ones through the source string terminator and
// count other source bytes with the caller's length. Convert through a zeroed
// word-aligned temporary wide buffer. With no destination, derive the required
// output extent, allocate zero-filled storage, convert, free it on failure and
// update the caller length only when the original length was not all ones.
// With a destination, return it only after conversion succeeds. All failed
// conversions return null and preserve the caller length.
char* __cdecl convert_koeicda_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept;

}  // namespace caocao::native
