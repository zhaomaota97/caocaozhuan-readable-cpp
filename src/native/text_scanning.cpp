#include <caocao/native/text_scanning.hpp>

#include <caocao/native/scalar_fields.hpp>

namespace caocao::native {

std::uint8_t* copy_text_until_line_marker(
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

std::uint8_t* format_radix(std::uint32_t value, std::uint8_t* output,
                                  std::uint32_t radix) noexcept {
  if (radix <= value) {
    output = format_radix(value / radix, output, radix);
  }
  const auto digit = static_cast<std::uint8_t>(value % radix);
  auto encoded = static_cast<std::uint8_t>(digit + 0x30U);
  if (encoded > 0x39U) encoded = static_cast<std::uint8_t>(digit + 0x57U);
  *output = encoded;
  output[1] = 0;
  return output + 1;
}

std::uint8_t* format_signed_radix_main(std::uint32_t value,
                                        std::uint8_t* output,
                                        std::uint32_t radix) noexcept {
  auto* result = output;
  if (static_cast<std::int32_t>(value) < 0 && radix == 10) {
    *output++ = '-';
    value = 0U - value;
  }
  format_radix(value, output, radix);
  return result;
}

std::uint8_t* format_signed_radix_refresh_action_panel(std::uint32_t value,
                                         std::uint8_t* output,
                                         std::uint32_t radix) noexcept {
  return format_signed_radix_main(value, output, radix);
}

char* append_zero_string_append(char* output, const char* source) noexcept {
  const auto length = string_length(output);
  string_copy(output + length, source);
  return output;
}

std::uint32_t scan_option_flags(const char** text) noexcept {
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

std::int32_t scan_decimal_or_star(const char** text) noexcept {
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

std::int32_t scan_optional_dot_decimal(const char** text) noexcept {
  if (**text != '.') return 0;
  ++*text;
  return scan_decimal_or_star(text);
}

std::uint32_t scan_single_suffix(const char** text) noexcept {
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
