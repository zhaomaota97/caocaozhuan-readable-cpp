#include <caocao/native/text_scanning.hpp>

#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {

std::uint8_t* copy_text_until_line_marker_4179a5(
    const void* object, std::uint8_t* output,
    const std::uint8_t* source) noexcept {
  (void)object;
  auto* const result = output;
  while (*source != 0) {
    if (*source < 0x20U) {
      if (*source == 0x0aU && source[1] == 0x26U) break;
      *output++ = *source++;
    } else {
      *output++ = *source++;
      *output++ = *source++;
    }
  }
  *output = 0;
  return result;
}

std::uint8_t* format_radix_47fbf4(std::uint32_t value, std::uint8_t* output,
                                  std::uint32_t radix) noexcept {
  if (radix <= value) {
    output = format_radix_47fbf4(value / radix, output, radix);
  }
  const auto digit = static_cast<std::uint8_t>(value % radix);
  auto encoded = static_cast<std::uint8_t>(digit + 0x30U);
  if (encoded > 0x39U) encoded = static_cast<std::uint8_t>(digit + 0x57U);
  *output = encoded;
  output[1] = 0;
  return output + 1;
}

std::uint8_t* format_signed_radix_47fbc3(std::uint32_t value,
                                        std::uint8_t* output,
                                        std::uint32_t radix) noexcept {
  auto* result = output;
  if (static_cast<std::int32_t>(value) < 0 && radix == 10) {
    *output++ = '-';
    value = 0U - value;
  }
  format_radix_47fbf4(value, output, radix);
  return result;
}

std::uint8_t* format_signed_radix_4758d0(std::uint32_t value,
                                         std::uint8_t* output,
                                         std::uint32_t radix) noexcept {
  return format_signed_radix_47fbc3(value, output, radix);
}

char* append_zero_string_47fca0(char* output, const char* source) noexcept {
  const auto length = string_length_47fc5a(output);
  string_copy_47fc7d(output + length, source);
  return output;
}

std::uint32_t scan_option_flags_47fd40(const char** text) noexcept {
  std::uint32_t flags = 0;
  while (true) {
    const auto character = **text;
    if (character == ' ') {
      flags |= 8U;
    } else if (character == '#') {
      flags |= 0x10U;
    } else if (character == '+') {
      flags |= 2U;
    } else if (character == '-') {
      flags |= 1U;
    } else if (character == '0') {
      flags |= 4U;
    } else if (character == '=') {
      flags |= 0x80U;
    } else {
      break;
    }
    ++*text;
  }
  if ((flags & 0x81U) != 0) flags &= ~4U;
  if ((flags & 2U) != 0) flags &= ~8U;
  return flags;
}

std::int32_t scan_decimal_or_star_47fda3(const char** text) noexcept {
  if (**text == '*') {
    ++*text;
    return -1;
  }
  std::uint32_t value = 0;
  while (**text >= '0' && **text <= '9') {
    value = static_cast<std::uint32_t>(**text - '0') + value * 10U;
    ++*text;
  }
  return static_cast<std::int32_t>(value);
}

std::int32_t scan_optional_dot_decimal_47fde2(const char** text) noexcept {
  if (**text != '.') return 0;
  ++*text;
  return scan_decimal_or_star_47fda3(text);
}

std::uint32_t scan_single_suffix_47fdff(const char** text) noexcept {
  std::uint32_t result = 0;
  switch (**text) {
    case 'F': result = 2; break;
    case 'N': result = 3; break;
    case 'h': result = 0; break;
    case 'l': result = 1; break;
    default: return 0;
  }
  ++*text;
  return result;
}

}  // namespace caocao::native
