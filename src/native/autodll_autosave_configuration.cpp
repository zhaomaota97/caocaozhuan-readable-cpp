#include <caocao/native/autodll_autosave_configuration.hpp>

#include <algorithm>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr const char kDefaultSection[] = "DEFAULT";
constexpr const char kEnableFastKey[] = "EnableFastKey";
constexpr const char kFastKeySection[] = "FastKey";
constexpr const char kHotKey[] = "HotKey";
constexpr const char kDelayTime[] = "DelayTime";
constexpr const char kEnableAutoSave[] = "EnableAutoSave";
constexpr const char kAutoSaveSection[] = "AutoSave";
constexpr const char kAutoSaveSlot[] = "AutoSaveSlot";
constexpr const char kConfigurationSuffix[] = "\\AutoDLL.ini";
constexpr char kPathSeparator = '\\';

AutoDllAutoSaveConfigurationState default_state{};

std::uint32_t __stdcall default_get_module_file_name(
    void* module, char* path, std::uint32_t capacity) noexcept {
  return ::GetModuleFileNameA(static_cast<HMODULE>(module), path, capacity);
}

std::uint32_t __stdcall default_get_private_profile_int(
    const char* section, const char* key, std::int32_t default_value,
    const char* file_name) noexcept {
  return ::GetPrivateProfileIntA(section, key, default_value, file_name);
}

const AutoDllAutoSaveConfigurationDependencies kDefaultDependencies = {
    &default_state,
    &default_get_module_file_name,
    &default_get_private_profile_int,
};

AutoDllAutoSaveConfigurationDependencies dependencies =
    kDefaultDependencies;

}  // namespace

AutoDllAutoSaveConfigurationDependencies&
autodll_autosave_configuration_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_autosave_configuration_dependencies() noexcept {
  default_state = AutoDllAutoSaveConfigurationState{};
  dependencies = kDefaultDependencies;
}

void __cdecl load_autodll_autosave_configuration() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto* const path = state.module_path.data();
  if (hooks.get_module_file_name(nullptr, path,
                                 kAutoDllModulePathCapacity) == 0U) {
    return;
  }

  char* terminator = path;
  while (*terminator != '\0') ++terminator;
  auto* separator = terminator;
  for (;;) {
    if (*separator == kPathSeparator) break;
    if (separator == path) return;
    --separator;
  }

  *separator = '\0';
  const auto suffix_size = sizeof(kConfigurationSuffix);
  std::memcpy(separator, kConfigurationSuffix, suffix_size);

  auto& configuration = state.configuration;
  configuration.enable_fast_key =
      hooks.get_private_profile_int(kDefaultSection, kEnableFastKey, 1,
                                    path) != 0U;
  configuration.hot_key = hooks.get_private_profile_int(
      kFastKeySection, kHotKey, 0x20, path);
  configuration.delay_time = hooks.get_private_profile_int(
      kFastKeySection, kDelayTime, 10, path);
  configuration.enable_auto_save =
      hooks.get_private_profile_int(kDefaultSection, kEnableAutoSave, 1,
                                    path) != 0U;

  auto slot = static_cast<std::int32_t>(hooks.get_private_profile_int(
      kAutoSaveSection, kAutoSaveSlot, 9, path));
  --slot;
  if (slot < 0 || slot > 9) slot = 9;
  configuration.auto_save_slot = slot;
}

}  // namespace caocao::native
