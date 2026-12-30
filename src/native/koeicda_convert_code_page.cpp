#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_crt.hpp>

#include <cstdlib>
#include <cstring>
#include <limits>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <malloc.h>
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __stdcall default_get_code_page_info(
    std::uint32_t code_page, KoeicdaCodePageInfo* information) noexcept {
  return ::GetCPInfo(code_page, reinterpret_cast<CPINFO*>(information));
}

int __stdcall default_multi_byte_to_wide_char(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  return ::MultiByteToWideChar(
      code_page, flags, source, source_length, destination,
      destination_length);
}

int __stdcall default_wide_char_to_multi_byte(
    std::uint32_t code_page, std::uint32_t flags, const wchar_t* source,
    int source_length, char* destination, int destination_length,
    const char* default_character, int* used_default_character) noexcept {
  return ::WideCharToMultiByte(
      code_page, flags, source, source_length, destination,
      destination_length, default_character, used_default_character);
}

void* __cdecl default_calloc(std::uint32_t count, std::uint32_t size) noexcept {
  return koeicda_calloc(count, size);
}

void __cdecl default_free(void* memory) noexcept {
  koeicda_free(memory);
}

const KoeicdaConvertCodePageDependencies kDefaultDependencies = {
    &default_get_code_page_info,
    &default_multi_byte_to_wide_char,
    &default_wide_char_to_multi_byte,
    &default_calloc,
    &default_free,
};

KoeicdaConvertCodePageDependencies dependencies = kDefaultDependencies;

bool is_single_byte_code_page(
    std::uint32_t code_page) noexcept {
  KoeicdaCodePageInfo information{};
  return dependencies.get_code_page_info(code_page, &information) != 0U &&
      information.maximum_character_size == 1U;
}

}  // namespace

KoeicdaConvertCodePageDependencies&
koeicda_convert_code_page_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_convert_code_page_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

char* __cdecl convert_koeicda_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  if (source_code_page == destination_code_page) return nullptr;

  auto& hooks = dependencies;
  const bool single_byte =
      is_single_byte_code_page(source_code_page) &&
      is_single_byte_code_page(destination_code_page);
  const auto original_length = *source_length;
  std::uint32_t wide_length = original_length;
  if (single_byte && original_length == std::numeric_limits<std::uint32_t>::max()) {
    wide_length = static_cast<std::uint32_t>(std::strlen(source)) + 1U;
  } else if (!single_byte) {
    wide_length = static_cast<std::uint32_t>(hooks.multi_byte_to_wide_char(
        source_code_page, 1U, source, static_cast<int>(original_length),
        nullptr, 0));
    if (wide_length == 0U) return nullptr;
  }

  const auto wide_input_length = wide_length;
  const auto wide_bytes =
      (static_cast<std::size_t>(wide_length) * 2U + 3U) & ~std::size_t{3U};
  auto* const wide = static_cast<wchar_t*>(_alloca(wide_bytes));
  std::memset(wide, 0, static_cast<std::size_t>(wide_length) * 2U);
  if (hooks.multi_byte_to_wide_char(
          source_code_page, 1U, source, static_cast<int>(original_length),
          wide, static_cast<int>(wide_length)) == 0) {
    return nullptr;
  }

  if (destination == nullptr) {
    std::uint32_t output_length = wide_length;
    const wchar_t* converted_wide = wide;
    if (!single_byte) {
      output_length = static_cast<std::uint32_t>(
          hooks.wide_char_to_multi_byte(
              destination_code_page, 0U, wide,
              static_cast<int>(wide_length), nullptr, 0, nullptr, nullptr));
      if (output_length == 0U) return nullptr;
      // The shipped CRT reuses this slot as the byte extent on the output
      // call, even though the source pointer addresses wide characters. The
      // original can therefore over-read its stack object. Preserve the
      // historical count while supplying deterministic zero-filled storage
      // for bytes beyond the zero-initialized source extent.
      wide_length = output_length;
      if (wide_length > wide_input_length) {
        auto* const extended = static_cast<wchar_t*>(_alloca(
            static_cast<std::size_t>(wide_length) * 2U));
        std::memset(
            extended, 0, static_cast<std::size_t>(wide_length) * 2U);
        std::memcpy(
            extended, wide,
            static_cast<std::size_t>(wide_input_length) * 2U);
        converted_wide = extended;
      }
    }
    auto* const output = static_cast<char*>(
        hooks.calloc_memory(1U, output_length));
    if (output == nullptr) return nullptr;
    const auto written = static_cast<std::uint32_t>(
        hooks.wide_char_to_multi_byte(
            destination_code_page, 0U, converted_wide,
            static_cast<int>(wide_length), output,
            static_cast<int>(output_length), nullptr, nullptr));
    if (written == 0U) {
      hooks.free_memory(output);
      return nullptr;
    }
    if (original_length != std::numeric_limits<std::uint32_t>::max()) {
      *source_length = written;
    }
    return output;
  }

  return hooks.wide_char_to_multi_byte(
      destination_code_page, 0U, wide, static_cast<int>(wide_length),
      destination, destination_capacity, nullptr, nullptr) == 0
      ? nullptr : destination;
}

}  // namespace caocao::native
