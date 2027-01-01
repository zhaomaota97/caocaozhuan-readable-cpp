#include <caocao/native/autodll_locale.hpp>
#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/autodll_thread_locale.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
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

std::uint32_t get_string_type_mode = 0U;
std::uint32_t map_string_mode = 0U;
std::uint32_t default_locale_setting = 0U;
std::uint32_t default_code_page_setting = 0U;

constexpr std::uintptr_t kNativeDefaultLocalePreferredAddress = 0x1000A4A8U;
constexpr std::uintptr_t kNativeDefaultCodePagePreferredAddress = 0x1000A4B8U;
constexpr std::uintptr_t kNativeGetStringTypeModePreferredAddress = 0x1000A4C0U;
constexpr std::uintptr_t kNativeMapStringModePreferredAddress = 0x1000A4E8U;
constexpr std::uintptr_t kNativeDefaultThreadLocalePreferredAddress = 0x1000933CU;
std::uint32_t& state_value(
    std::uint32_t* configured, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *configured;
}

std::uint32_t& get_string_type_mode_value(
    std::uint32_t* configured) noexcept {
  return state_value(configured, &get_string_type_mode,
                     autodll_native_address(kNativeGetStringTypeModePreferredAddress));
}

std::uint32_t& map_string_mode_value(std::uint32_t* configured) noexcept {
  return state_value(configured, &map_string_mode, autodll_native_address(kNativeMapStringModePreferredAddress));
}

std::uint32_t& get_string_type_locale_value(
    std::uint32_t* configured) noexcept {
  return state_value(configured, &default_locale_setting,
                     autodll_native_address(kNativeDefaultLocalePreferredAddress));
}

std::uint32_t& map_string_locale_value(
    std::uint32_t* configured) noexcept {
  return state_value(configured, &default_locale_setting,
                     autodll_native_address(kNativeDefaultLocalePreferredAddress));
}

std::uint32_t& get_string_type_code_page_value(
    std::uint32_t* configured) noexcept {
  return state_value(configured, &default_code_page_setting,
                     autodll_native_address(kNativeDefaultCodePagePreferredAddress));
}

std::uint32_t& map_string_code_page_value(
    std::uint32_t* configured) noexcept {
  return state_value(configured, &default_code_page_setting,
                     autodll_native_address(kNativeDefaultCodePagePreferredAddress));
}

std::array<std::uint16_t, 0x101> default_classification_table{};
constexpr std::array<std::uint16_t, 0x101> kDefaultClassificationTable{{
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0020U, 0x0028U, 0x0028U, 0x0028U, 0x0028U, 0x0028U, 0x0020U, 0x0020U,
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0048U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U,
    0x0084U, 0x0084U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0020U,
}};

void initialize_default_classification_table() noexcept {
  default_classification_table = kDefaultClassificationTable;
}

KoeicdaLocaleClassificationData* default_classification_locale() noexcept {
  return reinterpret_cast<KoeicdaLocaleClassificationData*>(
      autodll_static_locale_information_fallback());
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

std::int32_t __cdecl default_ansi_code_page(
    std::uint32_t locale) noexcept {
  return get_autodll_ansi_code_page(locale);
}

char* __cdecl default_convert_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  return convert_autodll_code_page(
      source_code_page, destination_code_page, source, source_length,
      destination, destination_capacity);
}

std::uint32_t __stdcall default_get_code_page_info(
    std::uint32_t code_page, KoeicdaCodePageInfo* information) noexcept {
  return ::GetCPInfo(code_page, reinterpret_cast<CPINFO*>(information));
}

std::uint32_t __stdcall default_get_locale_info(
    std::uint32_t locale, std::uint32_t information_type, char* destination,
    int capacity) noexcept {
  return ::GetLocaleInfoA(static_cast<LCID>(locale),
                          static_cast<LCTYPE>(information_type), destination,
                          capacity);
}

KoeicdaLocaleClassificationData* __cdecl default_update_locale_information(
    ) noexcept {
  auto* const locale = default_classification_locale();
  return locale->classification_table == nullptr
             ? nullptr
             : locale;
}

std::int32_t __cdecl default_parse_long(const char* text) noexcept {
  return parse_autodll_locale_long(text);
}

int __cdecl default_classify_string_type(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept {
  return get_autodll_string_type_a(
      information_type, source, source_length, character_types, code_page,
      locale, invalid_character_error);
}

const AutoDllGetStringTypeDependencies kDefaultGetStringTypeDependencies = {
    &get_string_type_mode,
    &default_locale_setting,
    &default_code_page_setting,
    &default_get_string_type_w,
    &default_get_string_type_a,
    &default_multi_byte_to_wide_char,
    &default_get_last_error,
    &default_ansi_code_page,
    &default_convert_code_page,
    &allocate_autodll_zeroed_block,
    &free_autodll_block,
};

const AutoDllLcmapStringDependencies kDefaultLcmapStringDependencies = {
    &map_string_mode,
    &default_locale_setting,
    &default_code_page_setting,
    &default_map_string_w,
    &default_map_string_a,
    &default_multi_byte_to_wide_char,
    &default_wide_char_to_multi_byte,
    &default_get_last_error,
    &default_ansi_code_page,
    &default_convert_code_page,
    &allocate_autodll_with_new_handler,
    &free_autodll_block,
};

const AutoDllConvertCodePageDependencies
    kDefaultConvertCodePageDependencies = {
        &default_get_code_page_info,
        &default_multi_byte_to_wide_char,
        &default_wide_char_to_multi_byte,
        &allocate_autodll_zeroed_block,
        &free_autodll_block,
    };

AutoDllGetStringTypeDependencies get_string_type_dependencies =
    kDefaultGetStringTypeDependencies;
AutoDllLcmapStringDependencies map_string_dependencies =
    kDefaultLcmapStringDependencies;
AutoDllConvertCodePageDependencies convert_code_page_dependencies =
    kDefaultConvertCodePageDependencies;

AutoDllLocaleParsingDependencies parsing_dependencies{};

void reset_default_locales() noexcept {
  initialize_default_classification_table();
  auto* const locale = default_classification_locale();
  locale->classification_table = default_classification_table.data();
  parsing_dependencies = {
      locale,
      locale,
      &default_classify_string_type,
      &default_update_locale_information,
      &default_get_locale_info,
      &default_parse_long,
  };
}

bool is_single_byte_code_page(std::uint32_t code_page) noexcept {
  KoeicdaCodePageInfo information{};
  return convert_code_page_dependencies.get_code_page_info(
             code_page, &information) != 0U &&
         information.maximum_character_size == 1U;
}

struct LocaleParsingInitializer {
  LocaleParsingInitializer() noexcept { reset_default_locales(); }
};

LocaleParsingInitializer locale_parsing_initializer{};

}  // namespace

AutoDllGetStringTypeDependencies&
autodll_get_string_type_dependencies() noexcept {
  return get_string_type_dependencies;
}

void reset_autodll_get_string_type_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    get_string_type_mode = 0U;
    default_locale_setting = 0U;
    default_code_page_setting = 0U;
  }
  get_string_type_dependencies = kDefaultGetStringTypeDependencies;
}

AutoDllLcmapStringDependencies&
autodll_lcmap_string_dependencies() noexcept {
  return map_string_dependencies;
}

void reset_autodll_lcmap_string_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    map_string_mode = 0U;
    default_locale_setting = 0U;
    default_code_page_setting = 0U;
  }
  map_string_dependencies = kDefaultLcmapStringDependencies;
}

std::uint32_t& autodll_default_locale_fallback() noexcept {
  return default_locale_setting;
}

std::uint32_t& autodll_default_code_page_fallback() noexcept {
  return default_code_page_setting;
}

void* autodll_default_classification_table_fallback() noexcept {
  return default_classification_table.data();
}

AutoDllConvertCodePageDependencies&
autodll_convert_code_page_dependencies() noexcept {
  return convert_code_page_dependencies;
}

void reset_autodll_convert_code_page_dependencies() noexcept {
  convert_code_page_dependencies = kDefaultConvertCodePageDependencies;
}

AutoDllLocaleParsingDependencies&
autodll_locale_parsing_dependencies() noexcept {
  return parsing_dependencies;
}

void reset_autodll_locale_parsing_dependencies() noexcept {
  reset_default_locales();
}

int __cdecl get_autodll_string_type_a(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept {
  auto& hooks = get_string_type_dependencies;
  auto& mode = get_string_type_mode_value(hooks.mode);
  auto& locale_setting =
      get_string_type_locale_value(hooks.default_locale);
  auto& code_page_setting =
      get_string_type_code_page_value(hooks.default_code_page);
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

int __cdecl map_autodll_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, int invalid_character_error) noexcept {
  auto& hooks = map_string_dependencies;
  auto& mode = map_string_mode_value(hooks.mode);
  auto& locale_setting = map_string_locale_value(hooks.default_locale);
  auto& code_page_setting =
      map_string_code_page_value(hooks.default_code_page);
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

  const auto selected_locale = locale == 0U ? locale_setting : locale;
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

char* __cdecl convert_autodll_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept {
  if (source_code_page == destination_code_page) return nullptr;

  auto& hooks = convert_code_page_dependencies;
  const bool single_byte = is_single_byte_code_page(source_code_page) &&
                           is_single_byte_code_page(destination_code_page);
  const auto original_length = *source_length;
  std::uint32_t wide_length = original_length;
  if (single_byte &&
      original_length == std::numeric_limits<std::uint32_t>::max()) {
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
          source_code_page, 1U, source, static_cast<int>(original_length), wide,
          static_cast<int>(wide_length)) == 0) {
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
      wide_length = output_length;
      if (wide_length > wide_input_length) {
        auto* const extended = static_cast<wchar_t*>(
            _alloca(static_cast<std::size_t>(wide_length) * 2U));
        std::memset(extended, 0,
                    static_cast<std::size_t>(wide_length) * 2U);
        std::memcpy(extended, wide,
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
             ? nullptr
             : destination;
}

std::int32_t __cdecl get_autodll_ansi_code_page(
    std::uint32_t locale) noexcept {
  char text[6];
  char terminating_guard = 0;
  if (parsing_dependencies.get_locale_info(
          locale, 0x1004U, text, 6) == 0U) {
    return -1;
  }
  (void)terminating_guard;
  return parsing_dependencies.parse_long(text);
}

std::uint32_t __cdecl classify_autodll_locale_character(
    const KoeicdaLocaleClassificationData* locale, std::uint32_t character,
    std::uint32_t mask) noexcept {
  std::uint16_t character_type = 0;
  if (character + 1U <= 0x100U) {
    character_type = locale->classification_table[character];
  } else {
    std::uint8_t source[3] = {};
    const auto lead = (character >> 8) & 0xFFU;
    const auto* table_bytes = reinterpret_cast<const std::uint8_t*>(
        locale->classification_table);
    const int length = (table_bytes[1 + lead * 2U] & 0x80U) != 0 ? 2 : 1;
    source[0] = length == 2
                    ? static_cast<std::uint8_t>(character >> 8)
                    : static_cast<std::uint8_t>(character);
    if (length == 2) {
      source[1] = static_cast<std::uint8_t>(character);
    }
    if (!parsing_dependencies.get_string_type(
            1, reinterpret_cast<const char*>(source), length,
            &character_type, locale->argument_04, locale->argument_14, 1)) {
      return 0;
    }
  }
  return character_type & mask;
}

std::int32_t __cdecl parse_autodll_locale_long(const char* text) noexcept {
  auto* locale = parsing_dependencies.thread_locale;
  auto* process_default =
      parsing_dependencies.process_default_thread_locale;
  auto* const default_locale = default_classification_locale();
  const bool use_thread_record_locale =
      parsing_dependencies.thread_locale == default_locale &&
      parsing_dependencies.process_default_thread_locale ==
          default_locale;
  if (use_thread_record_locale) {
    if (native_image_is_mapped()) {
      process_default =
          *reinterpret_cast<KoeicdaLocaleClassificationData**>(
              autodll_native_address(
                  kNativeDefaultThreadLocalePreferredAddress));
      auto* const record = get_or_create_autodll_thread_record();
      locale = reinterpret_cast<KoeicdaLocaleClassificationData*>(
          record->locale_information);
    } else {
      process_default = default_locale;
      locale = reinterpret_cast<KoeicdaLocaleClassificationData*>(
          autodll_default_locale_information_fallback());
    }
  }
  if (locale != process_default) {
    locale = use_thread_record_locale
                 ? reinterpret_cast<KoeicdaLocaleClassificationData*>(
                       restore_autodll_thread_locale())
                 : parsing_dependencies.update_locale_information();
  }

  while (classify_autodll_locale_character(
      locale, static_cast<std::uint8_t>(*text), 8U) != 0) {
    ++text;
  }

  const std::uint8_t sign = static_cast<std::uint8_t>(*text);
  const char* cursor = text + 1;
  std::uint8_t digit = sign;
  if (sign == '-' || sign == '+') {
    digit = static_cast<std::uint8_t>(*cursor);
    ++cursor;
  }

  std::uint32_t value = 0;
  for (;;) {
    if (digit < '0' || digit > '9') break;
    value = static_cast<std::uint32_t>(digit - '0') + value * 10U;
    digit = static_cast<std::uint8_t>(*cursor);
    ++cursor;
  }
  if (sign == '-') value = 0U - value;
  std::int32_t result;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

}  // namespace caocao::native
