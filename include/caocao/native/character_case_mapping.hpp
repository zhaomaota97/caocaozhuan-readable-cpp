#pragma once

#include <cstdint>

namespace caocao::native {

struct CharacterCaseMappingState {
  void* locale;
  std::int32_t code_page_version;
  const std::uint16_t* ansi_character_flags;
};

using AnsiCharacterFlagsLookup = std::uint16_t(__cdecl*)(std::uint32_t) noexcept;
using AnsiCharacterClassEntry = std::uint32_t(__cdecl*)(
    std::uint32_t, std::uint32_t) noexcept;
using AnsiCaseMapEntry = std::int32_t(__cdecl*)(
    void* locale, std::uint32_t map_flags, const char* input,
    std::uint32_t input_length, std::uint32_t* output,
    std::uint32_t output_length, std::uint32_t code_page,
    std::uint32_t conversion_flags) noexcept;
using AnsiCharacterTypeEntry = std::int32_t(__cdecl*)(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept;

struct CharacterCaseMappingDependencies {
  AnsiCharacterFlagsLookup lookup_flags;
  AnsiCharacterClassEntry classify_character;
  AnsiCaseMapEntry map_case;
  AnsiCharacterTypeEntry lookup_character_type;
};

CharacterCaseMappingState& character_case_mapping_state() noexcept;
void reset_character_case_mapping_state() noexcept;
void*& character_case_mapping_locale() noexcept;
std::int32_t& character_case_mapping_code_page_version() noexcept;
const std::uint16_t*& character_case_mapping_ansi_flags() noexcept;
CharacterCaseMappingDependencies& character_case_mapping_dependencies() noexcept;
void reset_character_case_mapping_dependencies() noexcept;

// Apply the original C-locale lowercase rule or, when a locale is installed,
// conditionally pass the one- or two-byte ANSI character through LCMapString.
// The map result count selects the low byte alone or the first two output bytes
// assembled little-endian; zero conversion returns the original dword.
std::uint32_t __cdecl lowercase_narrow_character(
    std::uint32_t character) noexcept;

// Read the native ANSI character table directly for a byte value. For wider
// inputs, use the 0x8000 high-byte entry as the lead-byte flag, classify one or
// two narrow bytes, and mask the returned 16-bit character flags.
std::uint32_t __cdecl lookup_ansi_character_flags(
    std::uint32_t character, std::uint32_t flags) noexcept;

}  // namespace caocao::native
