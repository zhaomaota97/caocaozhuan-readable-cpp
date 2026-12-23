#include <caocao/native/character_case_mapping.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <cstdint>
#include <vector>

namespace caocao::native {
namespace {

CharacterCaseMappingState state = {nullptr, 0, nullptr, 0};

std::uint16_t __cdecl lookup_default_flags(
    std::uint32_t index) noexcept {
  return static_cast<std::uint16_t>(lookup_ansi_character_flags(index, 0xFFFFU));
}

std::uint32_t __cdecl classify_default_character(
    std::uint32_t character, std::uint32_t flags) noexcept {
  return static_cast<std::uint32_t>(
      lookup_default_flags(character) & static_cast<std::uint16_t>(flags));
}

std::int32_t __cdecl map_default_case(
    void* locale, std::uint32_t map_flags, const char* input,
    std::uint32_t input_length, std::uint32_t* output,
    std::uint32_t output_length, std::uint32_t, std::uint32_t) noexcept {
  return ::LCMapStringA(
      static_cast<LCID>(reinterpret_cast<std::uintptr_t>(locale)), map_flags,
      input, static_cast<int>(input_length), reinterpret_cast<LPSTR>(output),
      static_cast<int>(output_length));
}

std::int32_t __cdecl lookup_default_character_type(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept {
  static std::uint32_t api_mode = 0U;
  if (api_mode == 0U) {
    const wchar_t wide_probe[1] = {};
    const char narrow_probe[1] = {};
    std::uint16_t probe_type = 0U;
    if (::GetStringTypeW(1U, wide_probe, 1, &probe_type) != 0) {
      api_mode = 1U;
    } else if (::GetStringTypeA(
                   0U, 1U, narrow_probe, 1, &probe_type) != 0) {
      api_mode = 2U;
    } else {
      return 0;
    }
  }

  if (api_mode == 2U) {
    auto effective_locale = static_cast<LCID>(
        reinterpret_cast<std::uintptr_t>(locale));
    if (effective_locale == 0U) {
      effective_locale = static_cast<LCID>(
          reinterpret_cast<std::uintptr_t>(state.locale));
    }
    return ::GetStringTypeA(
        effective_locale, character_type, input, input_length, output);
  }

  if (code_page == 0U) code_page = state.default_code_page;
  const auto wide_length = ::MultiByteToWideChar(
      code_page, conversion_flags != 0U ? 9U : 1U, input, input_length,
      nullptr, 0);
  if (wide_length <= 0) return 0;
  std::vector<wchar_t> wide(static_cast<std::size_t>(wide_length));
  if (::MultiByteToWideChar(code_page, 1U, input, input_length,
                            wide.data(), wide_length) != wide_length) {
    return 0;
  }
  return ::GetStringTypeW(
      character_type, wide.data(), wide_length, output);
}

constexpr CharacterCaseMappingDependencies kDefaultDependencies = {
    &lookup_default_flags,
    &classify_default_character,
    &map_default_case,
    &lookup_default_character_type,
};

CharacterCaseMappingDependencies dependencies = kDefaultDependencies;

}  // namespace

CharacterCaseMappingState& character_case_mapping_state() noexcept {
  return state;
}

void reset_character_case_mapping_state() noexcept {
  state = {nullptr, 0, nullptr, 0};
}

CharacterCaseMappingDependencies&
character_case_mapping_dependencies() noexcept {
  return dependencies;
}

void reset_character_case_mapping_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __cdecl lookup_ansi_character_flags(
    std::uint32_t character, std::uint32_t flags) noexcept {
  auto& hooks = dependencies;
  if (character + 1U <= 0x100U) {
    if (state.ansi_character_flags == nullptr) return 0U;
    return static_cast<std::uint32_t>(
        state.ansi_character_flags[character]) & flags;
  }

  const auto high_byte = (character >> 8) & 0xFFU;
  const auto high_flags = state.ansi_character_flags == nullptr
      ? static_cast<std::uint16_t>(0U)
      : state.ansi_character_flags[high_byte];
  std::array<char, 3> input{};
  std::int32_t input_length = 1;
  if ((high_flags & 0x8000U) != 0U) {
    input[0] = static_cast<char>(high_byte);
    input[1] = static_cast<char>(character & 0xFFU);
    input_length = 2;
  } else {
    input[0] = static_cast<char>(character & 0xFFU);
  }

  std::uint16_t character_type = 0U;
  if (hooks.lookup_character_type(
          1U, input.data(), input_length, &character_type, 0U,
          nullptr, 1U) == 0) {
    return 0U;
  }
  return static_cast<std::uint32_t>(character_type) & flags;
}

std::uint32_t __cdecl lowercase_narrow_character(
    std::uint32_t character) noexcept {
  if (state.locale == nullptr) {
    const auto signed_character = static_cast<std::int32_t>(character);
    if (signed_character >= 0x41 && signed_character <= 0x5A) {
      return character + 0x20U;
    }
    return character;
  }

  auto& hooks = dependencies;
  if (static_cast<std::int32_t>(character) < 0x100) {
    const auto classification = state.code_page_version <= 1
        ? static_cast<std::uint32_t>(hooks.lookup_flags(character) & 1U)
        : hooks.classify_character(character, 1U);
    if (classification == 0U) return character;
  }

  std::array<char, 4> input{};
  std::uint32_t input_length = 1U;
  const auto high_byte = (character >> 8) & 0xFFU;
  if ((hooks.lookup_flags(high_byte) & 0x8000U) != 0U) {
    input[0] = static_cast<char>(high_byte);
    input[1] = static_cast<char>(character & 0xFFU);
    input_length = 2U;
  } else {
    input[0] = static_cast<char>(character & 0xFFU);
  }

  std::uint32_t mapped = 0U;
  const auto mapped_length = hooks.map_case(
      state.locale, 0x100U, input.data(), input_length, &mapped, 3U, 0U, 1U);
  if (mapped_length == 0) return character;
  if (mapped_length == 1) return mapped & 0xFFU;
  return ((mapped >> 8) & 0xFFU) << 8 | (mapped & 0xFFU);
}

}  // namespace caocao::native
