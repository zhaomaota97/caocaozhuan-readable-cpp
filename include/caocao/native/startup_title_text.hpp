#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

inline constexpr std::size_t kTitleTextBufferSize = 0x200;

// Native fixed title-format buffer at 0x004B1A18.
char* title_text_buffer_4b1a18() noexcept;

// Native function 0x0042F114. Convert an unsigned decimal value to the native
// two-byte full-width digit encoding used by title strings.
void __cdecl format_fullwidth_decimal_42f114(
    char* output, std::uint32_t value) noexcept;

// Native function 0x0042F190. Format title text into the fixed native buffer.
// The first argument word is the format pointer; following words are the
// `%s`, `%u` and `%w` values consumed from left to right.
void __cdecl format_title_text_42f190(
    const std::uint32_t* arguments) noexcept;

// Native function 0x0042F422. Forward the address of its first stack argument
// to the title formatter, preserving the native variadic argument block.
void __cdecl forward_title_format_42f422(
    std::uint32_t first_argument, ...) noexcept;

}  // namespace caocao::native
