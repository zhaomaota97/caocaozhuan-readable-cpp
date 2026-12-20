#include <caocao/native/startup_title_text.hpp>

#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::array<char, kTitleTextBufferSize> title_buffer_4b1a18{};

const char* native_text(std::uint32_t value) noexcept {
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(value));
}

void append_padding(char*& output, std::uint32_t count) noexcept {
  for (std::uint32_t index = 0; index < count; ++index) {
    *output++ = ' ';
  }
}

}  // namespace

char* title_text_buffer_4b1a18() noexcept {
  return title_buffer_4b1a18.data();
}

void __cdecl format_fullwidth_decimal_42f114(
    char* output, std::uint32_t value) noexcept {
  char decimal[12]{};
  append_decimal_42f090(decimal, value);

  for (std::uint8_t index = 0; decimal[index] != '\0'; ++index) {
    *output++ = static_cast<char>(0xA2);
    *output++ = static_cast<char>(
        static_cast<std::uint8_t>(decimal[index]) + 0x7FU);
  }
  *output = '\0';
}

void __cdecl format_title_text_42f190(
    const std::uint32_t* arguments) noexcept {
  auto* output = title_text_buffer_4b1a18();
  auto* format = native_text(arguments[0]);
  auto* values = arguments + 1;

  while (*format != '\0') {
    if (static_cast<std::uint8_t>(*format) < 0x80U) {
      if (*format == '%') {
        auto* conversion = format + 1;
        std::uint32_t width = 0;
        if (static_cast<std::uint8_t>(*conversion) < 0x31U ||
            static_cast<std::uint8_t>(*conversion) > 0x38U) {
          format = conversion;
        } else {
          width = static_cast<std::uint8_t>(*conversion) - 0x30U;
          format += 2;
        }

        if (*format == 's') {
          *output = '\0';
          append_zero_string_47fca0(output, native_text(*values));
          const auto length = static_cast<std::uint8_t>(
              string_length_47fc5a(native_text(*values)));
          output += length;
          if (length < width) append_padding(output, width - length);
          ++values;
        } else if (*format == 'u' || *format == 'w') {
          std::array<char, 20> formatted{};
          if (*format == 'u') {
            append_decimal_42f090(formatted.data(), *values);
          } else {
            width <<= 1U;
            format_fullwidth_decimal_42f114(formatted.data(), *values);
          }

          const auto length = static_cast<std::uint8_t>(
              string_length_47fc5a(formatted.data()));
          if (length < width) append_padding(output, width - length);
          *output = '\0';
          string_copy_47fc7d(output, formatted.data());
          output += length;
          ++values;
        }
      } else {
        *output++ = *format;
      }
      ++format;
    } else {
      *output++ = *format;
      *output++ = format[1];
      format += 2;
    }
  }

  *output = '\0';
}

void __cdecl forward_title_format_42f422(
    std::uint32_t first_argument, ...) noexcept {
  format_title_text_42f190(&first_argument);
}

}  // namespace caocao::native
