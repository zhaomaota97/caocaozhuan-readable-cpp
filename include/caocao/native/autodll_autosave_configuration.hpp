#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

constexpr std::size_t kAutoDllModulePathCapacity = 0x7D0U;

struct AutoDllAutoSaveConfiguration {
  bool enable_fast_key;
  std::uint32_t hot_key;
  std::uint32_t delay_time;
  bool enable_auto_save;
  std::int32_t auto_save_slot;
};

struct AutoDllAutoSaveConfigurationState {
  std::array<char, kAutoDllModulePathCapacity> module_path;
  AutoDllAutoSaveConfiguration configuration;
};

using AutoDllGetModuleFileNameEntry = std::uint32_t(__stdcall*)(
    void* module, char* path, std::uint32_t capacity) noexcept;
using AutoDllGetPrivateProfileIntEntry = std::uint32_t(__stdcall*)(
    const char* section, const char* key, std::int32_t default_value,
    const char* file_name) noexcept;

struct AutoDllAutoSaveConfigurationDependencies {
  AutoDllAutoSaveConfigurationState* state;
  AutoDllGetModuleFileNameEntry get_module_file_name;
  AutoDllGetPrivateProfileIntEntry get_private_profile_int;
};

AutoDllAutoSaveConfigurationDependencies&
autodll_autosave_configuration_dependencies() noexcept;
void reset_autodll_autosave_configuration_dependencies() noexcept;

// Native entry 0x10001000. Replace the final path component of the loaded
// module with AutoDLL.ini, then load the five shipped settings from the DEFAULT,
// FastKey and AutoSave sections. A missing path separator leaves the settings
// untouched; inactive fast-key and auto-save values are normalized to zero or
// one, while the one-based auto-save slot is converted to its native zero-based
// value and values outside zero through nine are clamped to nine.
void __cdecl load_autodll_autosave_configuration() noexcept;

}  // namespace caocao::native
