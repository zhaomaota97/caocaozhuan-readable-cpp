#include <caocao/native/startup_title_text.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_scanning.hpp>
#include <caocao/native/trivial_calls.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeTitleTextBuffer = 0x004B1A18U;

std::array<char, kTitleTextBufferSize> title_buffer_title_text_buffer{};

const char* native_text(std::uint32_t value) noexcept {
  return reinterpret_cast<const char*>(
      static_cast<std::uintptr_t>(value));
}

void append_padding(char*& output, std::uint32_t count) noexcept {
  for (std::uint32_t index = 0; index < count; ++index) {
    *output++ = ' ';
  }
}

void* __fastcall construct_zero_title_record(void* object) noexcept {
  initialize_zero_rectangle(object, nullptr);
  return object;
}

void __fastcall destroy_empty_title_record(void*) noexcept {}

void __cdecl construct_title_records(void* object) noexcept {
  construct_object_range_forward(
      static_cast<std::uint8_t*>(object) + 8U, 0x18U, 0xc,
      &construct_zero_title_record, &destroy_empty_title_record);
}

constexpr TitleStringListDependencies kDefaultListDependencies = {
    &construct_title_records,
};

TitleStringListDependencies list_dependencies = kDefaultListDependencies;

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

TitleStringListDependencies& title_string_list_dependencies() noexcept {
  return list_dependencies;
}

void reset_title_string_list_dependencies() noexcept {
  list_dependencies = kDefaultListDependencies;
}

char* title_text_buffer() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<char*>(kNativeTitleTextBuffer);
  }
  return title_buffer_title_text_buffer.data();
}

void __cdecl format_fullwidth_decimal(
    char* output, std::uint32_t value) noexcept {
  char decimal[12]{};
  append_decimal(decimal, value);

  for (std::uint8_t index = 0; decimal[index] != '\0'; ++index) {
    *output++ = static_cast<char>(0xA2);
    *output++ = static_cast<char>(
        static_cast<std::uint8_t>(decimal[index]) + 0x7FU);
  }
  *output = '\0';
}

void __cdecl format_title_text(
    const std::uint32_t* arguments) noexcept {
  auto* output = title_text_buffer();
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
          append_zero_string_append(output, native_text(*values));
          const auto length = static_cast<std::uint8_t>(
              string_length(native_text(*values)));
          output += length;
          if (length < width) append_padding(output, width - length);
          ++values;
        } else if (*format == 'u' || *format == 'w') {
          std::array<char, 20> formatted{};
          if (*format == 'u') {
            append_decimal(formatted.data(), *values);
          } else {
            width <<= 1U;
            format_fullwidth_decimal(formatted.data(), *values);
          }

          const auto length = static_cast<std::uint8_t>(
              string_length(formatted.data()));
          if (length < width) append_padding(output, width - length);
          *output = '\0';
          string_copy(output, formatted.data());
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

void __cdecl forward_title_format(
    std::uint32_t first_argument, ...) noexcept {
  format_title_text(&first_argument);
}

void* __fastcall initialize_title_string_list(
    void* object, void*, const char* const* strings,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint32_t maximum_rows) noexcept {
  auto& access = title_string_list_dependencies();
  auto* bytes = static_cast<std::uint8_t*>(object);
  struct local {
    static std::uint8_t byte_length(const char* text) noexcept {
      std::uint8_t length = 0;
      while (text[length] != '\0') {
        length = static_cast<std::uint8_t>(length + 1U);
      }
      return length;
    }
  };

  access.construct_records(object);
  store_u32(object, 4U, static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(strings)));

  std::uint8_t count = 0;
  std::uint8_t width = static_cast<std::uint8_t>(minimum_width);
  while (strings[count] != nullptr) {
    const auto length = local::byte_length(strings[count]);
    width = length < width ? width : length;
    count = static_cast<std::uint8_t>(count + 1U);
  }
  const auto row_limit = static_cast<std::uint8_t>(maximum_rows);
  bytes[0] = count < row_limit ? count : row_limit;
  bytes[1] = width < 9U ? static_cast<std::uint8_t>(8U) : width;

  for (std::uint8_t index = 0; index < 0x0CU;
       index = static_cast<std::uint8_t>(index + 1U)) {
    bytes[0x128U + index] =
        fixed_data == nullptr ? 0U : fixed_data[index];
  }
  return object;
}

}  // namespace caocao::native
