#include <caocao/native/koeicda_lcmap_string_a.hpp>
#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_get_string_type_a.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdlib>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <malloc.h>
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeDefaultLocalePreferredAddress = 0x10008C90U;
constexpr std::uintptr_t kNativeModePreferredAddress = 0x10008CD0U;

std::uint32_t default_mode = 0U;

std::uint32_t& state_value(
    std::uint32_t* configured, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *configured;
}

std::uint32_t& mode_value(std::uint32_t* configured) noexcept {
  return state_value(configured, &default_mode,
                     koeicda_native_address(kNativeModePreferredAddress));
}

std::uint32_t& locale_value(std::uint32_t* configured) noexcept {
  return state_value(
      configured, &koeicda_string_type_locale_fallback(),
      koeicda_native_address(kNativeDefaultLocalePreferredAddress));
}

std::uint32_t& code_page_value(std::uint32_t* configured) noexcept {
  if (configured ==
      &koeicda_runtime_dependencies().multibyte_cache.process_code_page) {
    return koeicda_multibyte_process_code_page_value();
  }
  return *configured;
}

int __stdcall default_map_string_w(
    std::uint32_t locale, std::uint32_t flags, const wchar_t* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  return ::LCMapStringW(
      static_cast<LCID>(locale), flags, source, source_length, destination,
      destination_length);
}

int __stdcall default_map_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length) noexcept {
  return ::LCMapStringA(
      static_cast<LCID>(locale), flags, source, source_length, destination,
      destination_length);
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
      code_page, flags, source, source_length, destination, destination_length,
      default_character, used_default_character);
}

std::uint32_t __stdcall default_get_last_error() noexcept {
  return ::GetLastError();
}

std::int32_t __cdecl default_ansi_code_page(std::uint32_t locale) noexcept {
  return koeicda_ansi_code_page(locale);
}

char* __cdecl default_convert_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  return convert_koeicda_code_page(
      source_code_page, destination_code_page, source, source_length,
      destination, destination_capacity);
}

void* __cdecl default_allocate(std::uint32_t size) noexcept {
  return koeicda_heap_alloc(size);
}

void __cdecl default_free(void* memory) noexcept {
  koeicda_free(memory);
}

const KoeicdaLcmapStringDependencies kDefaultDependencies = {
    &default_mode,
    &koeicda_string_type_locale_fallback(),
    &koeicda_runtime_dependencies().multibyte_cache.process_code_page,
    &default_map_string_w,
    &default_map_string_a,
    &default_multi_byte_to_wide_char,
    &default_wide_char_to_multi_byte,
    &default_get_last_error,
    &default_ansi_code_page,
    &default_convert_code_page,
    &default_allocate,
    &default_free,
};

KoeicdaLcmapStringDependencies dependencies = kDefaultDependencies;

}  // namespace

KoeicdaLcmapStringDependencies& koeicda_lcmap_string_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_lcmap_string_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_mode = 0U;
    koeicda_string_type_locale_fallback() = 0U;
    koeicda_multibyte_process_code_page_value() = 0U;
  }
  dependencies = kDefaultDependencies;
}

int __cdecl map_koeicda_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, int invalid_character_error) noexcept {
  auto& hooks = dependencies;
  auto& mode = mode_value(hooks.mode);
  auto& locale_setting = locale_value(hooks.default_locale);
  auto& code_page_setting = code_page_value(hooks.default_code_page);
  if (mode == 0U) {
    if (hooks.map_string_w(0U, 0x100U, L"", 1, nullptr, 0) != 0) {
      mode = 1U;
    } else if (hooks.get_last_error() == 0x78U) {
      mode = 2U;
    }
  }

  if (source_length > 0) {
    for (int index = 0; index < source_length; ++index) {
      if (source[index] == '\0') {
        source_length = index;
        break;
      }
    }
  }

  const auto selected_locale =
      locale == 0U ? locale_setting : locale;
  if (mode == 1U) {
    const auto selected_code_page =
        code_page == 0U ? code_page_setting : code_page;
    const auto query_flags = invalid_character_error != 0 ? 9U : 1U;
    const auto wide_length = hooks.multi_byte_to_wide_char(
        selected_code_page, query_flags, source, source_length, nullptr, 0);
    if (wide_length == 0) return 0;

    const auto wide_bytes =
        (static_cast<std::size_t>(wide_length) * 2U + 3U) & ~std::size_t{3U};
    auto* const wide = static_cast<wchar_t*>(_alloca(wide_bytes));
    if (hooks.multi_byte_to_wide_char(
            selected_code_page, 1U, source, source_length, wide,
            wide_length) == 0) {
      return 0;
    }

    auto result = hooks.map_string_w(
        selected_locale, flags, wide, wide_length, nullptr, 0);
    if (result == 0) return 0;
    if ((flags & 0x400U) != 0U) {
      if (destination == nullptr || result > destination_length) return result;
      // The native sort-key output call leaves the query count in EDI and
      // returns that preserved count even when the output call fails.
      (void)hooks.map_string_w(
          selected_locale, flags, wide, wide_length,
          reinterpret_cast<wchar_t*>(destination), destination_length);
      return result;
    }

    const auto mapped_bytes =
        (static_cast<std::size_t>(result) * 2U + 3U) & ~std::size_t{3U};
    auto* mapped = static_cast<wchar_t*>(_alloca(mapped_bytes));
    if (hooks.map_string_w(
            selected_locale, flags, wide, wide_length, mapped, result) == 0) {
      return result;
    }
    return hooks.wide_char_to_multi_byte(
        selected_code_page, 0U, mapped, result, destination,
        destination_length, nullptr, nullptr);
  }

  if (mode != 2U && mode != 0U) return 0;
  const auto selected_code_page =
      code_page == 0U ? code_page_setting : code_page;
  const auto ansi_code_page = hooks.ansi_code_page(selected_locale);
  if (ansi_code_page == -1) return 0;
  if (static_cast<std::uint32_t>(ansi_code_page) == selected_code_page) {
    return hooks.map_string_a(
        selected_locale, flags, source, source_length, destination,
        destination_length);
  }

  auto converted_length = static_cast<std::uint32_t>(source_length);
  auto* converted = hooks.convert_code_page(
      selected_code_page, static_cast<std::uint32_t>(ansi_code_page), source,
      &converted_length, nullptr, 0);
  if (converted == nullptr) return 0;
  auto mapped_length = hooks.map_string_a(
      selected_locale, flags, converted, static_cast<int>(converted_length),
      nullptr, 0);
  if (mapped_length == 0) {
    hooks.free_memory(converted);
    return 0;
  }

  const auto mapped_bytes = (static_cast<std::size_t>(mapped_length) + 3U) &
      ~std::size_t{3U};
  auto* mapped = static_cast<char*>(_alloca(mapped_bytes));
  std::memset(mapped, 0, static_cast<std::size_t>(mapped_length));
  mapped_length = hooks.map_string_a(
      selected_locale, flags, converted, static_cast<int>(converted_length),
      mapped, mapped_length);
  if (mapped_length == 0) {
    hooks.free_memory(converted);
    return 0;
  }

  auto mapped_source_length = static_cast<std::uint32_t>(mapped_length);
  auto* final_result = hooks.convert_code_page(
      static_cast<std::uint32_t>(ansi_code_page), selected_code_page, mapped,
      &mapped_source_length, destination, destination_length);
  hooks.free_memory(converted);
  return final_result == nullptr ? 0 : 1;
}

}  // namespace caocao::native
