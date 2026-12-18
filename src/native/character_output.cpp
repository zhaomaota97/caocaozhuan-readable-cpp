#include <caocao/native/character_output.hpp>

namespace caocao::native {

std::int32_t repeat_character_47feb5(CharacterSink sink, std::int32_t count,
                                    std::uint8_t value) noexcept {
  const auto result = count;
  while (count > 0) {
    sink(value);
    --count;
  }
  return result;
}

std::int32_t write_padded_string_47fe3c(CharacterSink sink, const char* text,
                                       std::int32_t padding) noexcept {
  auto written = padding;
  while (padding > 0) {
    sink(0x30);
    --padding;
  }
  while (*text != '\0') {
    sink(static_cast<std::uint8_t>(*text++));
    ++written;
  }
  return written;
}

std::uint8_t write_sign_prefix_47fe77(CharacterSink sink,
                                     std::uint8_t prefix,
                                     std::uint8_t flags,
                                     std::int32_t leading_digit) noexcept {
  std::uint8_t written = 0;
  if (prefix != 0) {
    sink(prefix);
    ++written;
  }
  if ((flags & 0x20U) != 0) {
    sink(static_cast<std::uint8_t>(leading_digit + 0x58));
    ++written;
  }
  return written;
}

}  // namespace caocao::native
