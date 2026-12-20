#pragma once

#include <cstdint>

namespace caocao::native {

using CharacterSink = void (*)(std::uint8_t value);

std::int32_t repeat_character_47feb5(CharacterSink sink, std::int32_t count,
                                    std::uint8_t value) noexcept;
std::int32_t write_padded_string_47fe3c(CharacterSink sink, const char* text,
                                       std::int32_t padding) noexcept;
std::uint8_t write_sign_prefix_47fe77(CharacterSink sink,
                                     std::uint8_t prefix,
                                     std::uint8_t flags,
                                     std::int32_t leading_digit) noexcept;
std::int32_t format_number_47fee2(CharacterSink sink, std::uint32_t value,
                                  std::uint32_t flags, std::int32_t width,
                                  std::int32_t precision, std::uint32_t radix,
                                  std::int32_t hex_alpha_base) noexcept;
std::uint32_t write_string_field_480061(CharacterSink sink, const char* text,
                                        std::uint32_t flags,
                                        std::int32_t width,
                                        std::uint32_t precision) noexcept;
std::int32_t format_message_480138(CharacterSink sink, const char* format,
                                   const std::uint32_t* arguments) noexcept;

// Native function 0x00480422. Format 32-bit C ABI arguments into the supplied
// byte buffer through the native 0x00480138 formatter, leave the internal write
// cursor after the produced bytes and terminate the result with a zero byte.
void format_into_buffer_480422(
    char* output, const char* format, ...) noexcept;

}  // namespace caocao::native
