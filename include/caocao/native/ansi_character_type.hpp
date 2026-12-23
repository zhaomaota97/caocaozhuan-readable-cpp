#pragma once

#include <cstdint>

namespace caocao::native {

using CharacterTypeWideLookup = std::int32_t(__stdcall*)(
    std::uint32_t character_type, const wchar_t* input,
    std::int32_t input_length, std::uint16_t* output) noexcept;
using CharacterTypeAnsiLookup = std::int32_t(__stdcall*)(
    std::uint32_t locale, std::uint32_t character_type,
    const char* input, std::int32_t input_length,
    std::uint16_t* output) noexcept;
using MultiByteToWideCharEntry = std::int32_t(__stdcall*)(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept;
using CharacterTypeBufferAllocator = void*(__cdecl*)(
    std::int32_t element_size, std::int32_t element_count) noexcept;
using CharacterTypeBufferRelease = void(__cdecl*)(void*) noexcept;

struct AnsiCharacterTypeDependencies {
  CharacterTypeWideLookup lookup_wide;
  CharacterTypeAnsiLookup lookup_ansi;
  MultiByteToWideCharEntry multi_byte_to_wide;
  CharacterTypeBufferAllocator allocate_buffer;
  CharacterTypeBufferRelease release_buffer;
};

AnsiCharacterTypeDependencies& ansi_character_type_dependencies() noexcept;
void reset_ansi_character_type_dependencies() noexcept;

// Select the cached wide or ANSI classifier on the first call. The wide path
// converts through the requested or default code page, classifies the resulting
// UTF-16 text and releases its temporary buffer on every exit. The ANSI path
// substitutes the global locale when the caller passes null.
std::int32_t __cdecl map_ansi_character_type(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept;

}  // namespace caocao::native
