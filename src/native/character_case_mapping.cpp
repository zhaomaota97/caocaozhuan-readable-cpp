#include <caocao/native/character_case_mapping.hpp>

#include <caocao/native/ansi_character_type.hpp>
#include <caocao/native/ansi_string_case_mapping.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

CharacterCaseMappingState state = {nullptr, 0, nullptr};

constexpr std::uintptr_t kNativeLocale = 0x004BCCC0U;
constexpr std::uintptr_t kNativeCodePageVersion = 0x0049179CU;
constexpr std::uintptr_t kNativeAnsiFlags = 0x00491590U;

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
    std::uint32_t output_length, std::uint32_t code_page,
    std::uint32_t conversion_flags) noexcept {
  return map_ansi_string_case(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(locale)),
      map_flags, input, static_cast<std::int32_t>(input_length),
      reinterpret_cast<char*>(output),
      static_cast<std::int32_t>(output_length), code_page,
      conversion_flags);
}

std::int32_t __cdecl lookup_default_character_type(
    std::uint32_t character_type, const char* input,
    std::int32_t input_length, std::uint16_t* output,
    std::uint32_t code_page, void* locale,
    std::uint32_t conversion_flags) noexcept {
  return map_ansi_character_type(
      character_type, input, input_length, output, code_page, locale,
      conversion_flags);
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
  if (!native_image_is_mapped()) state = {nullptr, 0, nullptr};
}

void*& character_case_mapping_locale() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeLocale);
  }
  return state.locale;
}

std::int32_t& character_case_mapping_code_page_version() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::int32_t*>(kNativeCodePageVersion);
  }
  return state.code_page_version;
}

const std::uint16_t*& character_case_mapping_ansi_flags() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<const std::uint16_t**>(kNativeAnsiFlags);
  }
  return state.ansi_character_flags;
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
  auto* const ansi_flags = character_case_mapping_ansi_flags();
  if (character + 1U <= 0x100U) {
    if (ansi_flags == nullptr) return 0U;
    return static_cast<std::uint32_t>(
        ansi_flags[character]) & flags;
  }

  const auto high_byte = (character >> 8) & 0xFFU;
  const auto high_flags = ansi_flags == nullptr
      ? static_cast<std::uint16_t>(0U)
      : ansi_flags[high_byte];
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
  auto* const locale = character_case_mapping_locale();
  if (locale == nullptr) {
    const auto signed_character = static_cast<std::int32_t>(character);
    if (signed_character >= 0x41 && signed_character <= 0x5A) {
      return character + 0x20U;
    }
    return character;
  }

  auto& hooks = dependencies;
  if (static_cast<std::int32_t>(character) < 0x100) {
    const auto classification = character_case_mapping_code_page_version() <= 1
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
      locale, 0x100U, input.data(), input_length, &mapped, 3U, 0U, 1U);
  if (mapped_length == 0) return character;
  if (mapped_length == 1) return mapped & 0xFFU;
  return ((mapped >> 8) & 0xFFU) << 8 | (mapped & 0xFFU);
}

}  // namespace caocao::native
