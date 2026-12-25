#include <caocao/native/character_output.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>

#include <cstdarg>

namespace caocao::native {

std::int32_t repeat_character(CharacterSink sink, std::int32_t count,
                                    std::uint8_t value) noexcept {
  const auto result = count;
  while (count > 0) {
    sink(value);
    --count;
  }
  return result;
}

std::int32_t write_padded_string(CharacterSink sink, const char* text,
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

std::uint8_t write_sign_prefix(CharacterSink sink,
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

std::int32_t format_number(CharacterSink sink, std::uint32_t value,
                                  std::uint32_t flags, std::int32_t width,
                                  std::int32_t precision, std::uint32_t radix,
                                  std::int32_t hex_alpha_base) noexcept {
  std::uint8_t prefix = 0;
  if ((flags & 2U) != 0) prefix = '+';
  if ((flags & 8U) != 0) prefix = ' ';
  if ((flags & 0x10U) != 0) prefix = '0';
  if ((flags & 0x40U) != 0) prefix = '-';

  std::uint8_t digits[12]{};
  format_radix(value, digits, radix);
  if (digits[0] >= 'a' && digits[0] <= 'f' && hex_alpha_base == 0) {
    digits[0] = static_cast<std::uint8_t>(digits[0] - 0x20U);
  }

  const auto digits_length = static_cast<std::int32_t>(
      string_length(reinterpret_cast<const char*>(digits)));
  const auto field_length = digits_length > precision ? digits_length : precision;
  const auto reserved = static_cast<std::uint32_t>(
      ((flags & 0x20U) >> 5) + (prefix != 0 ? 1U : 0U) +
      static_cast<std::uint32_t>(field_length));
  auto padding = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(width) - reserved);

  std::uint32_t emitted = 0;
  const auto add = [&emitted](std::int32_t count) {
    emitted += static_cast<std::uint32_t>(count);
  };
  const std::uint8_t sign_flags = static_cast<std::uint8_t>(flags);

  if ((flags & 1U) == 0) {
    const bool zero_padded = (flags & 4U) != 0;
    if (zero_padded) {
      add(write_sign_prefix(sink, prefix, sign_flags,
                                   hex_alpha_base));
    }
    const bool centered = (flags & 0x80U) != 0;
    const std::int32_t leading_padding = centered ? padding / 2 : padding;
    add(repeat_character(sink, leading_padding,
                                zero_padded ? '0' : ' '));
    if (!zero_padded) {
      add(write_sign_prefix(sink, prefix, sign_flags,
                                   hex_alpha_base));
    }
    add(write_padded_string(
        sink, reinterpret_cast<const char*>(digits), precision - digits_length));
    if (!centered) return static_cast<std::int32_t>(emitted);
    padding = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(padding) -
        static_cast<std::uint32_t>(leading_padding));
  } else {
    add(write_sign_prefix(sink, prefix, sign_flags, hex_alpha_base));
    add(write_padded_string(
        sink, reinterpret_cast<const char*>(digits), precision - digits_length));
  }
  add(repeat_character(sink, padding, ' '));
  return static_cast<std::int32_t>(emitted);
}

std::uint32_t write_string_field(CharacterSink sink, const char* text,
                                        std::uint32_t flags,
                                        std::int32_t width,
                                        std::uint32_t precision) noexcept {
  const auto length = string_length(text);
  if (precision == 0 || length < precision) precision = length;

  width = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(width) - precision);
  if (width < 0) width = 0;

  if ((flags & 1U) != 0) {
    auto emitted = precision;
    for (std::uint32_t index = 0; index < precision; ++index) {
      sink(static_cast<std::uint8_t>(*text++));
    }
    return emitted + static_cast<std::uint32_t>(
        repeat_character(sink, width, ' '));
  }

  const bool centered = (flags & 0x80U) != 0;
  const std::int32_t leading_padding = centered ? width / 2 : width;
  auto emitted = static_cast<std::uint32_t>(repeat_character(
      sink, leading_padding, (flags & 4U) != 0 ? '0' : ' '));
  emitted += precision;
  for (std::uint32_t index = 0; index < precision; ++index) {
    sink(static_cast<std::uint8_t>(*text++));
  }
  if (!centered) return emitted;
  width = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(width) -
      static_cast<std::uint32_t>(leading_padding));
  return emitted + static_cast<std::uint32_t>(
      repeat_character(sink, width, ' '));
}

std::int32_t format_message(CharacterSink sink, const char* format,
                                   const std::uint32_t* arguments) noexcept {
  std::uint32_t emitted = 0;
  const auto add = [&emitted](std::uint32_t count) { emitted += count; };
  const char* cursor = format;
  const std::uint32_t* next_argument = arguments;

  while (*cursor != '\0') {
    if (*cursor != '%') {
      sink(static_cast<std::uint8_t>(*cursor++));
      ++emitted;
      continue;
    }
    ++cursor;
    if (*cursor == '%') {
      sink('%');
      ++cursor;
      ++emitted;
      continue;
    }

    const auto flags = scan_option_flags(&cursor);
    auto width = scan_decimal_or_star(&cursor);
    if (width == -1) width = static_cast<std::int32_t>(*next_argument++);
    auto precision = scan_optional_dot_decimal(&cursor);
    if (precision == -1) {
      precision = static_cast<std::int32_t>(*next_argument++);
    }
    scan_single_suffix(&cursor);
    const auto conversion = static_cast<std::uint8_t>(*cursor);
    if (conversion == 0) break;
    ++cursor;

    switch (conversion) {
      case 'c':
        sink(static_cast<std::uint8_t>(*next_argument++));
        ++emitted;
        break;
      case 'd':
      case 'i': {
        auto value = *next_argument++;
        auto numeric_flags = flags & ~0x10U;
        if (static_cast<std::int32_t>(value) < 0) {
          value = 0U - value;
          numeric_flags = (numeric_flags & ~0x12U) | 0x40U;
        }
        add(static_cast<std::uint32_t>(format_number(
            sink, value, numeric_flags, width, precision, 10, 0)));
        break;
      }
      case 'o':
        add(static_cast<std::uint32_t>(format_number(
            sink, *next_argument++, flags & ~0x0aU, width, precision, 8, 0)));
        break;
      case 's':
        add(write_string_field(
            sink, reinterpret_cast<const char*>(
                      static_cast<std::uintptr_t>(*next_argument++)),
            flags, width, static_cast<std::uint32_t>(precision)));
        break;
      case 'u':
        add(static_cast<std::uint32_t>(format_number(
            sink, *next_argument++, flags & ~0x10U, width, precision, 10, 0)));
        break;
      case 'x':
      case 'X': {
        auto numeric_flags = flags & ~0x0aU;
        if ((flags & 0x10U) != 0) numeric_flags |= 0x20U;
        const auto value = *next_argument++;
        add(static_cast<std::uint32_t>(format_number(
            sink, value, numeric_flags, width, precision, 16,
            conversion == 'x' ? 0x20 : 0)));
        break;
      }
      default:
        break;
    }
  }
  return static_cast<std::int32_t>(emitted);
}

namespace {

constexpr std::uintptr_t kNativeFormatOutputCursor = 0x004BCBB8U;

std::uint8_t* format_output_cursor = nullptr;

std::uint8_t*& format_output_cursor_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t**>(kNativeFormatOutputCursor);
  }
  return format_output_cursor;
}

void write_format_output(std::uint8_t value) noexcept {
  *format_output_cursor_storage()++ = value;
}

}  // namespace

void format_into_buffer(
    char* output, const char* format, ...) noexcept {
  format_output_cursor_storage() =
      reinterpret_cast<std::uint8_t*>(output);
  va_list arguments;
  va_start(arguments, format);
  (void)format_message(
      &write_format_output,
      format,
      reinterpret_cast<const std::uint32_t*>(arguments));
  va_end(arguments);
  *format_output_cursor_storage() = 0;
}

}  // namespace caocao::native
