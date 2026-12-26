#include <caocao/native/autodll_environment.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstddef>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kErrorCallNotImplemented = 0x78U;
constexpr std::uintptr_t kNativeCharacterStatePreferredAddress = 0x1000A94CU;
constexpr std::uintptr_t kNativeEnvironmentBlockPreferredAddress = 0x1000A124U;
constexpr std::uintptr_t kNativeEnvironmentVectorPreferredAddress = 0x1000A158U;
constexpr std::uintptr_t kNativeEnvironmentInitializedPreferredAddress = 0x1000A940U;
constexpr std::uintptr_t kNativeApiModePreferredAddress = 0x1000A298U;
std::uint32_t default_character_state_initialized = 0U;
char* default_environment_block = nullptr;
char** default_environment_vector = nullptr;
std::uint32_t default_environment_initialized = 0U;
std::uint32_t default_api_mode = 0U;

template <typename T>
T& mapped_state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

std::uint32_t& character_state_value(std::uint32_t* configured) noexcept {
  return mapped_state_value(
      configured, &default_character_state_initialized,
      autodll_native_address(kNativeCharacterStatePreferredAddress));
}

char*& environment_block_value(char** configured) noexcept {
  return mapped_state_value(
      configured, &default_environment_block, autodll_native_address(kNativeEnvironmentBlockPreferredAddress));
}

char**& environment_vector_value(char*** configured) noexcept {
  return mapped_state_value(
      configured, &default_environment_vector, autodll_native_address(kNativeEnvironmentVectorPreferredAddress));
}

std::uint32_t& environment_initialized_value(
    std::uint32_t* configured) noexcept {
  return mapped_state_value(
      configured, &default_environment_initialized,
      autodll_native_address(kNativeEnvironmentInitializedPreferredAddress));
}

std::uint32_t& api_mode_value(std::uint32_t* configured) noexcept {
  return mapped_state_value(
      configured, &default_api_mode, autodll_native_address(kNativeApiModePreferredAddress));
}

const AutoDllEnvironmentState kDefaultState = {
    &default_character_state_initialized,
    &default_environment_block,
    &default_environment_vector,
    &default_environment_initialized,
    &default_api_mode,
};

std::uint32_t __cdecl default_measure(const char* text) noexcept {
  return static_cast<std::uint32_t>(std::strlen(text));
}

void* __cdecl default_allocate(std::uint32_t size) noexcept {
  return allocate_autodll_with_new_handler(size);
}

void __cdecl default_release(void* block) noexcept {
  free_autodll_block(block);
}

char* __cdecl default_copy(char* destination, const char* source) noexcept {
  const auto size = std::strlen(source) + 1U;
  std::memcpy(destination, source, size);
  return destination;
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

const AutoDllProcessEnvironmentDependencies kDefaultProcessDependencies = {
    &initialize_autodll_character_state,
    &default_measure,
    &default_allocate,
    &default_release,
    &default_copy,
    kDefaultState,
};

const AutoDllEnvironmentStringsDependencies kDefaultStringDependencies = {
    &default_get_wide,
    &default_get_ansi,
    &default_free_wide,
    &default_free_ansi,
    &default_convert,
    &default_get_last_error,
    &default_allocate,
    &default_release,
    kDefaultState,
};

AutoDllProcessEnvironmentDependencies process_dependencies =
    kDefaultProcessDependencies;
AutoDllEnvironmentStringsDependencies string_dependencies =
    kDefaultStringDependencies;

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
      while (*cursor != L'\0') ++cursor;
      ++cursor;
    } while (*cursor != '\0');
  }
  return static_cast<std::uint32_t>(cursor - block) + 1U;
}

}  // namespace

AutoDllProcessEnvironmentDependencies&
autodll_process_environment_dependencies() noexcept {
  return process_dependencies;
}

void reset_autodll_process_environment_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_character_state_initialized = 0U;
    default_environment_block = nullptr;
    default_environment_vector = nullptr;
    default_environment_initialized = 0U;
    default_api_mode = 0U;
  }
  process_dependencies = kDefaultProcessDependencies;
}

int __cdecl initialize_autodll_process_environment() noexcept {
  auto& hooks = process_dependencies;
  auto& state = hooks.state;
  auto& character_state =
      character_state_value(state.character_state_initialized);
  auto& environment_block = environment_block_value(state.environment_block);
  auto& environment_vector = environment_vector_value(state.environment_vector);
  auto& environment_initialized =
      environment_initialized_value(state.environment_initialized);
  if (character_state == 0U) {
    hooks.initialize_character_state();
  }

  auto* cursor = environment_block;
  if (cursor == nullptr) return -1;

  std::uint32_t entry_count = 0U;
  for (; *cursor != '\0'; cursor += hooks.measure(cursor) + 1U) {
    if (*cursor != '=') ++entry_count;
  }

  auto** vector = static_cast<char**>(hooks.allocate(entry_count * 4U + 4U));
  environment_vector = vector;
  if (vector == nullptr) return -1;

  cursor = environment_block;
  while (*cursor != '\0') {
    const auto length = hooks.measure(cursor) + 1U;
    if (*cursor != '=') {
      auto* copy = static_cast<char*>(hooks.allocate(length));
      *vector = copy;
      if (copy == nullptr) {
        hooks.release(environment_vector);
        environment_vector = nullptr;
        return -1;
      }
      hooks.copy(copy, cursor);
      ++vector;
    }
    cursor += length;
  }

  hooks.release(environment_block);
  environment_block = nullptr;
  *vector = nullptr;
  environment_initialized = 1U;
  return 0;
}

AutoDllEnvironmentStringsDependencies&
autodll_environment_strings_dependencies() noexcept {
  return string_dependencies;
}

void reset_autodll_environment_strings_dependencies() noexcept {
  if (!native_image_is_mapped()) default_api_mode = 0U;
  string_dependencies = kDefaultStringDependencies;
}

char* __cdecl convert_autodll_environment_strings() noexcept {
  auto& hooks = string_dependencies;
  auto& api_mode = api_mode_value(hooks.state.api_mode);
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
    if (api_mode != 2U && api_mode != 0U) {
      return nullptr;
    }

    ansi_block = hooks.get_ansi();
    if (ansi_block == nullptr) return nullptr;
    const auto byte_count = ansi_block_size(ansi_block);
    auto* converted = static_cast<char*>(hooks.allocate(byte_count));
    if (converted != nullptr) std::memcpy(converted, ansi_block, byte_count);
    (void)hooks.free_ansi(ansi_block);
    return converted;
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
