#include <caocao/native/koeicda_get_string_type_a.hpp>
#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_crt.hpp>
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
constexpr std::uintptr_t kNativeDefaultCodePagePreferredAddress = 0x10008CA0U;
constexpr std::uintptr_t kNativeModePreferredAddress = 0x10008CA8U;

std::uint32_t default_mode = 0U;
std::uint32_t default_locale = 0U;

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

int __stdcall default_get_string_type_w(
    std::uint32_t information_type, const wchar_t* source,
    int source_length, std::uint16_t* character_types) noexcept {
  return ::GetStringTypeW(
      information_type, source, source_length, character_types);
}

int __stdcall default_get_string_type_a(
    std::uint32_t locale, std::uint32_t information_type, const char* source,
    int source_length, std::uint16_t* character_types) noexcept {
  return ::GetStringTypeA(
      static_cast<LCID>(locale), information_type, source, source_length,
      character_types);
}

int __stdcall default_multi_byte_to_wide_char(
    std::uint32_t code_page, std::uint32_t flags, const char* source,
    int source_length, wchar_t* destination, int destination_length) noexcept {
  return ::MultiByteToWideChar(
      code_page, flags, source, source_length, destination,
      destination_length);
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

void* __cdecl default_calloc(
    std::uint32_t count, std::uint32_t size) noexcept {
  return koeicda_calloc(count, size);
}

void __cdecl default_free(void* memory) noexcept {
  koeicda_free(memory);
}

const KoeicdaGetStringTypeDependencies kDefaultDependencies = {
    &default_mode,
    &koeicda_string_type_locale_fallback(),
    &koeicda_runtime_dependencies().multibyte_cache.process_code_page,
    &default_get_string_type_w,
    &default_get_string_type_a,
    &default_multi_byte_to_wide_char,
    &default_get_last_error,
    &default_ansi_code_page,
    &default_convert_code_page,
    &default_calloc,
    &default_free,
};

KoeicdaGetStringTypeDependencies dependencies = kDefaultDependencies;

}  // namespace

KoeicdaGetStringTypeDependencies&
koeicda_get_string_type_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_get_string_type_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_mode = 0U;
    koeicda_string_type_locale_fallback() = 0U;
    koeicda_multibyte_process_code_page_value() = 0U;
  }
  dependencies = kDefaultDependencies;
}

std::uint32_t& koeicda_string_type_locale_fallback() noexcept {
  return default_locale;
}

int __cdecl get_koeicda_string_type_a(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept {
  auto& hooks = dependencies;
  auto& mode = mode_value(hooks.mode);
  auto& locale_setting = locale_value(hooks.default_locale);
  auto& code_page_setting = code_page_value(hooks.default_code_page);
  if (mode == 0U) {
    std::uint16_t probe[2]{};
    if (hooks.get_string_type_w(1U, L"", 1, probe) != 0) {
      mode = 1U;
    } else if (hooks.get_last_error() == 0x78U) {
      mode = 2U;
    }
  }

  if (mode == 2U || mode == 0U) {
    const auto selected_locale = locale == 0U ? locale_setting : locale;
    const auto selected_code_page =
        code_page == 0U ? code_page_setting : code_page;
    const auto ansi_code_page = hooks.ansi_code_page(selected_locale);
    if (ansi_code_page == -1) return 0;

    char* converted = nullptr;
    const char* selected_source = source;
    std::uint32_t converted_length = static_cast<std::uint32_t>(source_length);
    if (static_cast<std::uint32_t>(ansi_code_page) != selected_code_page) {
      converted = hooks.convert_code_page(
          selected_code_page, static_cast<std::uint32_t>(ansi_code_page), source,
          &converted_length, nullptr, 0);
      if (converted == nullptr) return 0;
      selected_source = converted;
    }
    const auto result = hooks.get_string_type_a(
        selected_locale, information_type, selected_source,
        static_cast<int>(converted_length), character_types);
    if (converted != nullptr) hooks.free_memory(converted);
    return result;
  }

  if (mode != 1U) return 0;
  const auto flags = invalid_character_error != 0 ? 9U : 1U;
  const auto selected_code_page =
      code_page == 0U ? code_page_setting : code_page;
  const auto wide_length = hooks.multi_byte_to_wide_char(
      selected_code_page, flags, source, source_length, nullptr, 0);
  if (wide_length == 0) return 0;

  const auto wide_bytes =
      (static_cast<std::size_t>(wide_length) * 2U + 3U) & ~std::size_t{3U};
  auto* const wide = static_cast<wchar_t*>(_alloca(wide_bytes));
  std::memset(wide, 0, static_cast<std::size_t>(wide_length) * 2U);
  if (hooks.multi_byte_to_wide_char(
          selected_code_page, 1U, source, source_length, wide,
          wide_length) == 0) {
    return 0;
  }
  return hooks.get_string_type_w(
      information_type, wide, wide_length, character_types);
}

}  // namespace caocao::native
