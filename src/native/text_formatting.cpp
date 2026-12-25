#include <caocao/native/text_formatting.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_text_helpers.hpp>

#include <cstdarg>
#include <cstdint>

namespace caocao::native {
namespace {

std::array<std::uint8_t, 0x100> text_buffer{};
std::uint32_t text_output_mode = 0;

constexpr std::uintptr_t kFormattedTextBuffer = 0x00492E30U;
constexpr std::uintptr_t kFormattedTextOutputMode = 0x00492F30U;

template <typename Value>
Value& mapped_state(std::uintptr_t address, Value& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<Value*>(address);
  }
  return fallback;
}

std::array<std::uint8_t, 0x100>& formatted_text_buffer_storage() noexcept {
  return mapped_state(kFormattedTextBuffer, text_buffer);
}

std::uint32_t& formatted_text_output_mode_storage() noexcept {
  return mapped_state(kFormattedTextOutputMode, text_output_mode);
}

std::uint32_t process_fixed_character(void* object,
                                      std::uint8_t character) noexcept {
  return process_text_character(
      *static_cast<TextLayoutCursor*>(object), character, 0);
}

constexpr FormattedTextDependencies kDefaultDependencies = {
    &process_fixed_character,
};

FormattedTextDependencies dependencies = kDefaultDependencies;

bool signed_positive(std::uint32_t value) noexcept {
  return static_cast<std::int32_t>(value) > 0;
}

struct FormatState {
  std::uint8_t* output = formatted_text_buffer_storage().data();
  std::uint32_t result = 0;

  void emit(std::uint8_t value) noexcept {
    if (formatted_text_output_mode_storage() == 1U) {
      *output++ = value;
      return;
    }
    result = dependencies.process_character(
        &fixed_text_layout_cursor(), value);
  }
};

void emit_padding(FormatState& state, std::uint32_t& width,
                  std::uint8_t padding) noexcept {
  for (;;) {
    const auto previous = width;
    --width;
    if (!signed_positive(previous)) return;
    state.emit(padding);
  }
}

void emit_conversion(FormatState& state, std::uint8_t* temporary,
                     std::uint32_t& width, std::uint32_t& precision,
                     bool precision_set, std::uint8_t padding,
                     bool left_aligned) noexcept {
  if (!left_aligned) emit_padding(state, width, padding);

  while (*temporary != 0U) {
    if (!precision_set || signed_positive(precision)) {
      state.emit(*temporary);
      --precision;
    }
    ++temporary;
  }

  if (left_aligned) emit_padding(state, width, 0x20U);
}

std::uint32_t write_decimal(std::uint8_t** cursor,
                            std::uint32_t value,
                            bool length_modifier) noexcept {
  return length_modifier != 0U
             ? write_signed_decimal_digits(
                   cursor, static_cast<std::int32_t>(value))
             : write_unsigned_decimal_digits(cursor, value);
}

}  // namespace

FormattedTextDependencies& formatted_text_dependencies() noexcept {
  return dependencies;
}

void reset_formatted_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::array<std::uint8_t, 0x100>& formatted_text_buffer() noexcept {
  return formatted_text_buffer_storage();
}

std::uint32_t& formatted_text_output_mode() noexcept {
  return formatted_text_output_mode_storage();
}

std::uint32_t __cdecl format_text_draw_formatted_text(
    const std::uint8_t* format, std::uint32_t* arguments) noexcept {
  FormatState state{};
  auto* input = format;

  for (;;) {
    const std::uint8_t character = *input++;
    if (character == 0U || state.result != 0U) {
      *state.output = 0U;
      return state.result;
    }

    if (character != '%') {
      state.emit(character);
      continue;
    }

    std::array<std::uint8_t, 20> temporary_buffer{};
    auto* temporary = temporary_buffer.data();
    std::uint32_t precision = 6U;
    std::uint32_t width = 0U;
    bool precision_set = false;
    bool length_modifier = false;
    bool left_aligned = false;

    if (*input == '-') {
      ++input;
      left_aligned = true;
    }

    const std::uint8_t padding = *input == '0' ? 0x30U : 0x20U;
    if (ascii_digit(*input) != 0U) {
      width = parse_digits_advancing(&input);
    }

    if (*input == '.') {
      ++input;
      precision = parse_digits_advancing(&input);
      precision_set = true;
    }

    if (*input == 'l') {
      length_modifier = true;
      ++input;
    }

    const std::uint8_t original_type = *input++;
    const std::uint8_t type = uppercase_ascii(original_type);
    switch (type) {
      case 0U:
        return state.result;

      case 'C': {
        const std::uint8_t value = static_cast<std::uint8_t>(*arguments++);
        temporary_buffer[0] = value;
        --width;
        emit_conversion(state, temporary, width, precision, false,
                        padding, left_aligned);
        break;
      }

      case 'D':
      case 'U': {
        std::uint32_t value = *arguments++;
        if (type == 'D' &&
            static_cast<std::int32_t>(value) < 0) {
          value = 0U - value;
          arguments[-1] = value;
          *temporary++ = '-';
          --width;
        }
        const auto count = write_decimal(
            &temporary, value, length_modifier);
        width -= count;
        emit_conversion(state, temporary_buffer.data(), width, precision,
                        precision_set, padding, left_aligned);
        break;
      }

      case 'S': {
        const auto address = *arguments++;
        temporary = address == 0U
                        ? nullptr
                        : reinterpret_cast<std::uint8_t*>(
                              static_cast<std::uintptr_t>(address));
        if (temporary == nullptr) {
          width -= 0U;
          if (!left_aligned) emit_padding(state, width, padding);
          if (left_aligned) emit_padding(state, width, 0x20U);
          break;
        }
        width -= string_length(
            reinterpret_cast<const char*>(temporary));
        emit_conversion(state, temporary, width, precision, precision_set,
                        padding, left_aligned);
        break;
      }

      default:
        state.emit(original_type);
        continue;
    }
  }
}

void __cdecl draw_formatted_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  (void)ignored;
  auto& helpers = tile_text_helper_dependencies();
  (void)helpers.begin();
  va_list arguments;
  va_start(arguments, format);
  (void)format_text_draw_formatted_text(
      format, reinterpret_cast<std::uint32_t*>(arguments));
  va_end(arguments);
  (void)helpers.end();
}

}  // namespace caocao::native
