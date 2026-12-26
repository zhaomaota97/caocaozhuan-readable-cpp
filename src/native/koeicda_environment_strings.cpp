#include <caocao/native/koeicda_environment_strings.hpp>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/koeicda_runtime.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kErrorCallNotImplemented = 0x78U;
constexpr std::uintptr_t kNativeApiModePreferredAddress = 0x10008A80U;

std::uint32_t api_mode_storage = 0U;

std::uint32_t& api_mode_value(std::uint32_t* configured) noexcept {
  if (configured == &api_mode_storage && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeApiModePreferredAddress));
  }
  return *configured;
}

wchar_t* __stdcall default_get_wide() noexcept {
  return ::GetEnvironmentStringsW();
}

char* __stdcall default_get_ansi() noexcept {
  return ::GetEnvironmentStringsA();
}

std::int32_t __stdcall default_free_wide(wchar_t* strings) noexcept {
  return ::FreeEnvironmentStringsW(strings);
}

std::int32_t __stdcall default_free_ansi(char* strings) noexcept {
  return ::FreeEnvironmentStringsA(strings);
}

std::int32_t __stdcall default_convert(
    std::uint32_t code_page, std::uint32_t flags,
    const wchar_t* wide_string, std::int32_t wide_count,
    char* output, std::int32_t output_count,
    const char* default_character, std::int32_t* used_default) noexcept {
  return ::WideCharToMultiByte(code_page, flags, wide_string, wide_count,
                               output, output_count, default_character,
                               used_default);
}

std::uint32_t __stdcall default_get_last_error() noexcept {
  return ::GetLastError();
}

void* __cdecl default_allocate(std::uint32_t size) noexcept {
  return malloc_with_runtime_new_mode(size);
}

void __cdecl default_release(void* block) noexcept {
  const auto release = koeicda_runtime_dependencies().free;
  if (release != nullptr) release(block);
}

const KoeicdaEnvironmentStringDependencies kDefaultDependencies = {
    &default_get_wide,
    &default_get_ansi,
    &default_free_wide,
    &default_free_ansi,
    &default_convert,
    &default_get_last_error,
    &default_allocate,
    &default_release,
    &api_mode_storage,
};

KoeicdaEnvironmentStringDependencies dependencies = kDefaultDependencies;

std::int32_t wide_block_character_count(const wchar_t* block) noexcept {
  auto* cursor = block;
  if (*cursor != L'\0') {
    do {
      ++cursor;
      while (*cursor != L'\0') ++cursor;
      ++cursor;
    } while (*cursor != L'\0');
  }
  return static_cast<std::int32_t>(cursor - block) + 1;
}

std::uint32_t ansi_block_size(const char* block) noexcept {
  auto* cursor = block;
  if (*cursor != '\0') {
    do {
      ++cursor;
      while (*cursor != '\0') ++cursor;
      ++cursor;
    } while (*cursor != '\0');
  }
  return static_cast<std::uint32_t>(cursor - block) + 1U;
}

}  // namespace

KoeicdaEnvironmentStringDependencies&
koeicda_environment_string_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_environment_string_dependencies() noexcept {
  if (!native_image_is_mapped()) api_mode_storage = 0U;
  dependencies = kDefaultDependencies;
}

char* __cdecl convert_koeicda_environment_strings() noexcept {
  auto& hooks = dependencies;
  auto& api_mode = api_mode_value(hooks.api_mode);
  wchar_t* wide_block = nullptr;
  char* ansi_block = nullptr;

  if (api_mode == 0U) {
    wide_block = hooks.get_wide();
    if (wide_block != nullptr) {
      api_mode = 1U;
    } else if (hooks.get_last_error() == kErrorCallNotImplemented) {
      api_mode = 2U;
    }
  }

  if (api_mode != 1U) {
    if (api_mode != 2U && api_mode != 0U) return nullptr;

    ansi_block = hooks.get_ansi();
    if (ansi_block == nullptr) return nullptr;
    const auto byte_count = ansi_block_size(ansi_block);
    void* converted = hooks.allocate(byte_count);
    if (converted != nullptr) {
      std::memcpy(converted, ansi_block, byte_count);
    }
    (void)hooks.free_ansi(ansi_block);
    return static_cast<char*>(converted);
  }

  if (wide_block == nullptr) {
    wide_block = hooks.get_wide();
    if (wide_block == nullptr) return nullptr;
  }

  const auto wide_count = wide_block_character_count(wide_block);
  const auto byte_count = hooks.convert(
      0U, 0U, wide_block, wide_count, nullptr, 0, nullptr, nullptr);
  char* converted = nullptr;
  if (byte_count != 0) {
    converted = static_cast<char*>(hooks.allocate(
        static_cast<std::uint32_t>(byte_count)));
    if (converted != nullptr &&
        hooks.convert(0U, 0U, wide_block, wide_count, converted, byte_count,
                      nullptr, nullptr) == 0) {
      hooks.release(converted);
      converted = nullptr;
    }
  }
  (void)hooks.free_wide(wide_block);
  return converted;
}

}  // namespace caocao::native
