#pragma once

#include <caocao/native/koeicda_convert_code_page.hpp>
#include <caocao/native/koeicda_get_string_type_a.hpp>
#include <caocao/native/koeicda_lcmap_string_a.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <cstdint>

namespace caocao::native {

using AutoDllGetStringTypeDependencies = KoeicdaGetStringTypeDependencies;
using AutoDllLcmapStringDependencies = KoeicdaLcmapStringDependencies;
using AutoDllConvertCodePageDependencies =
    KoeicdaConvertCodePageDependencies;

struct AutoDllLocaleParsingDependencies {
  KoeicdaLocaleClassificationData* process_default_thread_locale;
  KoeicdaLocaleClassificationData* thread_locale;
  KoeicdaStringTypeEntry get_string_type;
  KoeicdaLocaleClassificationData* (__cdecl* update_locale_information)();
  std::uint32_t (__stdcall* get_locale_info)(std::uint32_t, std::uint32_t,
                                             char*, int) noexcept;
  std::int32_t (__cdecl* parse_long)(const char* text) noexcept;
};

AutoDllGetStringTypeDependencies&
autodll_get_string_type_dependencies() noexcept;
void reset_autodll_get_string_type_dependencies() noexcept;
AutoDllLcmapStringDependencies&
autodll_lcmap_string_dependencies() noexcept;
void reset_autodll_lcmap_string_dependencies() noexcept;
AutoDllConvertCodePageDependencies&
autodll_convert_code_page_dependencies() noexcept;
void reset_autodll_convert_code_page_dependencies() noexcept;
AutoDllLocaleParsingDependencies&
autodll_locale_parsing_dependencies() noexcept;
void reset_autodll_locale_parsing_dependencies() noexcept;
std::uint32_t& autodll_default_locale_fallback() noexcept;
std::uint32_t& autodll_default_code_page_fallback() noexcept;
void* autodll_default_classification_table_fallback() noexcept;

// Native entries 0x10004F48, 0x10005190 and 0x10005C3C retain the same
// capability probing, code-page conversion and allocation contracts as the
// adjacent Koeicda CRT build, but use AutoDLL's independently configured
// capability bytes and callbacks.
int __cdecl get_autodll_string_type_a(
    std::uint32_t information_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int invalid_character_error) noexcept;
int __cdecl map_autodll_string_a(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, int invalid_character_error) noexcept;
char* __cdecl convert_autodll_code_page(
    std::uint32_t source_code_page, std::uint32_t destination_code_page,
    const char* source, std::uint32_t* source_length, char* destination,
    std::int32_t destination_capacity) noexcept;

// Native entries 0x10005BF9, 0x10005E05 and 0x10005B71. The numeric locale
// query and decimal parser are injected so the character classifier can retain
// its native two-byte lead test and wrapped signed result.
std::int32_t __cdecl get_autodll_ansi_code_page(
    std::uint32_t locale) noexcept;
std::uint32_t __cdecl classify_autodll_locale_character(
    const KoeicdaLocaleClassificationData* locale, std::uint32_t character,
    std::uint32_t mask) noexcept;
std::int32_t __cdecl parse_autodll_locale_long(const char* text) noexcept;

}  // namespace caocao::native
