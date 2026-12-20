#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

using FormattedTextProcessEntry = std::uint32_t(__cdecl*)(
    void* object, std::uint8_t character) noexcept;

struct FormattedTextDependencies {
  FormattedTextProcessEntry process_character_40edc0;
};

FormattedTextDependencies& formatted_text_dependencies() noexcept;
void reset_formatted_text_dependencies() noexcept;

// Mutable native state at 0x00492E30..0x00492F2F. The formatter starts at the
// first byte for every call but does not pre-clear the buffer.
std::array<std::uint8_t, 0x100>& formatted_text_buffer_492e30() noexcept;

// Native text output selector at 0x00492F30. One writes bytes into the fixed
// formatter buffer; every other value sends them through 0x0040EDC0.
std::uint32_t& formatted_text_output_mode_492f30() noexcept;

// Native function 0x0040E56B. Format the byte string with the mutable argument
// words that follow it in the original caller's stack block. The formatter
// supports C, D, S and U conversions, optional '-' alignment, a zero or space
// width pad, '.precision' and the lowercase 'l' length modifier.
std::uint32_t __cdecl format_text_40e56b(
    const std::uint8_t* format, std::uint32_t* arguments) noexcept;

// Native function 0x0040FAA0. The original variadic entry point discards its
// first stack argument, begins a render frame, passes the second stack argument
// and the remaining variadic words to 0x0040E56B, then ends the frame.
// Consequently the format string is the second explicit argument, not the first.
void __cdecl draw_formatted_text_40faa0(
    const void* ignored, const std::uint8_t* format, ...) noexcept;

}  // namespace caocao::native
