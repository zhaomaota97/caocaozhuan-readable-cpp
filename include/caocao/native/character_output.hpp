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

}  // namespace caocao::native
