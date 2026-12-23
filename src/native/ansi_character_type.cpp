#include <caocao/native/ansi_character_type.hpp>

#include <caocao/native/character_case_mapping.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/startup_heap.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t __stdcall lookup_wide(
    std::uint32_t character_type, const wchar_t* input,
    std::int32_t input_length, std::uint16_t* output) noexcept {
  return ::GetStringTypeW(
      character_type, input, input_length,
      reinterpret_cast<LPWORD>(output));
}

std::int32_t __stdcall lookup_ansi(
    std::uint32_t locale, std::uint32_t character_type,
    const char* input, std::int32_t input_length,
    std::uint16_t* output) noexcept {
  return ::GetStringTypeA(
      static_cast<LCID>(locale), character_type, input, input_length,
      reinterpret_cast<LPWORD>(output));
}

std::int32_t __stdcall multi_byte_to_wide(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  return ::MultiByteToWideChar(
      code_page, flags, input, input_length, output, output_length);
}

void* __cdecl allocate_buffer(
    std::int32_t element_size, std::int32_t element_count) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      allocate_zeroed_block(element_size, element_count)));
}

void __cdecl release_buffer(void* buffer) noexcept {
  free_heap_block_main(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(buffer)));
}

constexpr AnsiCharacterTypeDependencies kDefaultDependencies = {
    &lookup_wide,
    &lookup_ansi,
    &multi_byte_to_wide,
    &allocate_buffer,
    &release_buffer,
};

AnsiCharacterTypeDependencies dependencies = kDefaultDependencies;

}  // namespace

AnsiCharacterTypeDependencies& ansi_character_type_dependencies() noexcept {
  return dependencies;
}

void reset_ansi_character_type_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl map_ansi_character_type(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept {
  auto& hooks = dependencies;
  auto mode = text_conversion_api_mode();
  if (mode == 0U) {
    const wchar_t wide_probe[1] = {};
    const char narrow_probe[1] = {};
    std::uint16_t probe_type = 0U;
    if (hooks.lookup_wide(1U, wide_probe, 1, &probe_type) != 0) {
      mode = 1U;
    } else if (hooks.lookup_ansi(
                   0U, 1U, narrow_probe, 1, &probe_type) != 0) {
      mode = 2U;
    } else {
      return 0;
    }
    set_text_conversion_api_mode(mode);
  }

  if (mode == 2U) {
    auto effective_locale = static_cast<LCID>(
        reinterpret_cast<std::uintptr_t>(locale));
    if (effective_locale == 0U) {
      effective_locale = static_cast<LCID>(
          reinterpret_cast<std::uintptr_t>(
              character_case_mapping_state().locale));
    }
    return hooks.lookup_ansi(
        static_cast<std::uint32_t>(effective_locale), character_type,
        input, input_length, output);
  }
  if (mode != 1U) return static_cast<std::int32_t>(mode);

  if (code_page == 0U) code_page = text_conversion_code_page();
  const auto conversion_mode = conversion_flags != 0U ? 9U : 1U;
  auto wide_length = hooks.multi_byte_to_wide(
      code_page, conversion_mode, input, input_length, nullptr, 0);
  void* wide = nullptr;
  if (wide_length != 0) {
    wide = hooks.allocate_buffer(2, wide_length);
    if (wide != nullptr) {
      const auto converted_length = hooks.multi_byte_to_wide(
          code_page, 1U, input, input_length,
          static_cast<wchar_t*>(wide), wide_length);
      if (converted_length != 0) {
        const auto result = hooks.lookup_wide(
            character_type, static_cast<const wchar_t*>(wide),
            converted_length, output);
        hooks.release_buffer(wide);
        return result;
      }
    }
  }
  hooks.release_buffer(wide);
  return 0;
}

}  // namespace caocao::native
