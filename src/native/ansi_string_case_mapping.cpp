#include <caocao/native/ansi_string_case_mapping.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/startup_heap.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t __stdcall map_ansi(
    std::uint32_t locale, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    char* output, std::int32_t output_length) noexcept {
  return static_cast<std::int32_t>(::LCMapStringA(
      static_cast<LCID>(locale), flags, input, input_length,
      reinterpret_cast<LPSTR>(output), output_length));
}

std::int32_t __stdcall map_wide(
    std::uint32_t locale, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  return static_cast<std::int32_t>(::LCMapStringW(
      static_cast<LCID>(locale), flags, input, input_length, output,
      output_length));
}

std::int32_t __stdcall multi_byte_to_wide(
    std::uint32_t code_page, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    wchar_t* output, std::int32_t output_length) noexcept {
  return static_cast<std::int32_t>(::MultiByteToWideChar(
      code_page, flags, input, input_length, output, output_length));
}

std::int32_t __stdcall wide_to_multi_byte(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* input, std::int32_t input_length,
    char* output, std::int32_t output_length,
    const char* default_character,
    std::int32_t* used_default_character) noexcept {
  return static_cast<std::int32_t>(::WideCharToMultiByte(
      code_page, flags, input, input_length,
      reinterpret_cast<LPSTR>(output), output_length, default_character,
      reinterpret_cast<LPBOOL>(used_default_character)));
}

void* __cdecl allocate_bytes(std::int32_t bytes) noexcept {
  const auto block =
      allocate_heap_block_main(static_cast<std::uint32_t>(bytes));
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(block));
}

void __cdecl release_bytes(void* buffer) noexcept {
  free_heap_block_main(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(buffer)));
}

constexpr AnsiStringCaseDependencies kDefaultDependencies = {
    &map_ansi,
    &map_wide,
    &multi_byte_to_wide,
    &wide_to_multi_byte,
    &allocate_bytes,
    &release_bytes,
};

AnsiStringCaseDependencies dependencies = kDefaultDependencies;

std::int32_t byte_count(std::int32_t character_count) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(character_count) * 2U);
}

}  // namespace

AnsiStringCaseDependencies& ansi_string_case_dependencies() noexcept {
  return dependencies;
}

void reset_ansi_string_case_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl map_ansi_string_case(
    std::uint32_t locale, std::uint32_t flags,
    const char* input, std::int32_t input_length,
    char* output, std::int32_t output_length,
    std::uint32_t code_page,
    std::uint32_t conversion_flags) noexcept {
  auto& hooks = dependencies;
  auto mode = text_case_api_mode();
  if (mode == 0U) {
    const wchar_t wide_probe[1] = {};
    const char narrow_probe[1] = {};
    if (hooks.map_wide(0U, 0x100U, wide_probe, 1, nullptr, 0) != 0) {
      mode = 1U;
    } else if (hooks.map_ansi(
                   0U, 0x100U, narrow_probe, 1, nullptr, 0) != 0) {
      mode = 2U;
    } else {
      return 0;
    }
    set_text_case_api_mode(mode);
  }

  auto effective_length = input_length;
  if (input_length > 0) {
    effective_length = static_cast<std::int32_t>(
        bounded_string_length(
            input, static_cast<std::uint32_t>(input_length)));
  }

  if (mode == 2U) {
    return hooks.map_ansi(
        locale, flags, input, effective_length, output, output_length);
  }
  if (mode != 1U) return static_cast<std::int32_t>(mode);

  if (code_page == 0U) code_page = text_conversion_code_page();
  const std::uint32_t probe_flags =
      conversion_flags != 0U ? 9U : 1U;
  const auto wide_length = hooks.multi_byte_to_wide(
      code_page, probe_flags, input, effective_length, nullptr, 0);
  if (wide_length == 0) return 0;

  wchar_t* wide = static_cast<wchar_t*>(
      hooks.allocate_buffer(byte_count(wide_length)));
  if (wide == nullptr) return 0;

  if (hooks.multi_byte_to_wide(
          code_page, 1U, input, effective_length, wide,
          wide_length) == 0) {
    hooks.release_buffer(wide);
    hooks.release_buffer(nullptr);
    return 0;
  }

  const auto mapped_length = hooks.map_wide(
      locale, flags, wide, wide_length, nullptr, 0);
  wchar_t* mapped = nullptr;
  if (mapped_length == 0) {
    hooks.release_buffer(wide);
    hooks.release_buffer(mapped);
    return 0;
  }

  if ((flags & 0x400U) != 0U) {
    if (output_length == 0) {
      hooks.release_buffer(wide);
      hooks.release_buffer(mapped);
      return mapped_length;
    }
    if (mapped_length > output_length) {
      hooks.release_buffer(wide);
      hooks.release_buffer(mapped);
      return 0;
    }
    if (hooks.map_wide(
            locale, flags, wide, wide_length,
            reinterpret_cast<wchar_t*>(output), output_length) == 0) {
      hooks.release_buffer(wide);
      hooks.release_buffer(mapped);
      return 0;
    }
    hooks.release_buffer(wide);
    hooks.release_buffer(mapped);
    return mapped_length;
  }

  mapped = static_cast<wchar_t*>(
      hooks.allocate_buffer(byte_count(mapped_length)));
  if (mapped == nullptr ||
      hooks.map_wide(locale, flags, wide, wide_length, mapped,
                     mapped_length) == 0) {
    hooks.release_buffer(wide);
    hooks.release_buffer(mapped);
    return 0;
  }

  const std::int32_t converted_length = hooks.wide_to_multi_byte(
      code_page, 0x220U, mapped, mapped_length,
      output_length == 0 ? nullptr : output, output_length,
      nullptr, nullptr);
  hooks.release_buffer(wide);
  hooks.release_buffer(mapped);
  return converted_length;
}

}  // namespace caocao::native
