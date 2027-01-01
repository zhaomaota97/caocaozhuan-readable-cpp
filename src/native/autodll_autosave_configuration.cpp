#include <caocao/native/autodll_autosave_configuration.hpp>

#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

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

constexpr std::uintptr_t kNativeHotKeyPreferredAddress = 0x10009030U;
constexpr std::uintptr_t kNativeDelayTimePreferredAddress = 0x10009034U;
constexpr std::uintptr_t kNativeEnableAutoSavePreferredAddress = 0x10009038U;
constexpr std::uintptr_t kNativeEnableFastKeyPreferredAddress = 0x10009039U;
constexpr std::uintptr_t kNativeAutoSaveSlotPreferredAddress = 0x1000903CU;
constexpr std::uintptr_t kNativeModulePathPreferredAddress = 0x10009950U;
bool uses_native_state(const AutoDllAutoSaveConfigurationState* state) noexcept {
  return state == &default_state && autodll_reference_image_is_mapped();
}

std::array<char, kAutoDllModulePathCapacity>& module_path_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<std::array<char, kAutoDllModulePathCapacity>*>(
                   autodll_native_address(kNativeModulePathPreferredAddress))
             : state->module_path;
}

template <typename T>
T& configuration_value(
    AutoDllAutoSaveConfigurationState* state,
    T AutoDllAutoSaveConfiguration::*field,
    std::uintptr_t native_address) noexcept {
  return uses_native_state(state)
             ? *reinterpret_cast<T*>(autodll_native_address(native_address))
             : state->configuration.*field;
}

bool& enable_fast_key_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return configuration_value(state,
                             &AutoDllAutoSaveConfiguration::enable_fast_key,
                             kNativeEnableFastKeyPreferredAddress);
}

std::uint32_t& hot_key_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return configuration_value(state,
                             &AutoDllAutoSaveConfiguration::hot_key,
                             kNativeHotKeyPreferredAddress);
}

std::uint32_t& delay_time_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return configuration_value(state,
                             &AutoDllAutoSaveConfiguration::delay_time,
                             kNativeDelayTimePreferredAddress);
}

bool& enable_auto_save_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return configuration_value(state,
                             &AutoDllAutoSaveConfiguration::enable_auto_save,
                             kNativeEnableAutoSavePreferredAddress);
}

std::int32_t& auto_save_slot_value(
    AutoDllAutoSaveConfigurationState* state) noexcept {
  return configuration_value(state,
                             &AutoDllAutoSaveConfiguration::auto_save_slot,
                             kNativeAutoSaveSlotPreferredAddress);
}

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
  if (!native_image_is_mapped()) {
    default_state = AutoDllAutoSaveConfigurationState{};
  }
  dependencies = kDefaultDependencies;
}

bool& autodll_autosave_enable_auto_save_fallback() noexcept {
  return default_state.configuration.enable_auto_save;
}

std::int32_t& autodll_autosave_slot_fallback() noexcept {
  return default_state.configuration.auto_save_slot;
}

bool& autodll_autosave_enable_fast_key_fallback() noexcept {
  return default_state.configuration.enable_fast_key;
}

std::uint32_t& autodll_autosave_hot_key_fallback() noexcept {
  return default_state.configuration.hot_key;
}

std::uint32_t& autodll_autosave_delay_time_fallback() noexcept {
  return default_state.configuration.delay_time;
}

void __cdecl load_autodll_autosave_configuration() noexcept {
  auto& hooks = dependencies;
  auto& state = *hooks.state;
  auto* const path = module_path_value(&state).data();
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

  enable_fast_key_value(&state) =
      hooks.get_private_profile_int(kDefaultSection, kEnableFastKey, 1,
                                    path) != 0U;
  hot_key_value(&state) = hooks.get_private_profile_int(
      kFastKeySection, kHotKey, 0x20, path);
  delay_time_value(&state) = hooks.get_private_profile_int(
      kFastKeySection, kDelayTime, 10, path);
  enable_auto_save_value(&state) =
      hooks.get_private_profile_int(kDefaultSection, kEnableAutoSave, 1,
                                    path) != 0U;

  auto slot = static_cast<std::int32_t>(hooks.get_private_profile_int(
      kAutoSaveSection, kAutoSaveSlot, 9, path));
  --slot;
  if (slot < 0 || slot > 9) slot = 9;
  auto_save_slot_value(&state) = slot;
}

void load_autodll_autosave_configuration_file(
    const char* configuration_path) noexcept {
  if (configuration_path == nullptr || *configuration_path == '\0') return;
  auto& hooks = dependencies;
  auto& state = *hooks.state;

  enable_fast_key_value(&state) =
      hooks.get_private_profile_int(kDefaultSection, kEnableFastKey, 1,
                                    configuration_path) != 0U;
  hot_key_value(&state) = hooks.get_private_profile_int(
      kFastKeySection, kHotKey, 0x20, configuration_path);
  delay_time_value(&state) = hooks.get_private_profile_int(
      kFastKeySection, kDelayTime, 10, configuration_path);
  enable_auto_save_value(&state) =
      hooks.get_private_profile_int(kDefaultSection, kEnableAutoSave, 1,
                                    configuration_path) != 0U;

  auto slot = static_cast<std::int32_t>(hooks.get_private_profile_int(
      kAutoSaveSection, kAutoSaveSlot, 9, configuration_path));
  --slot;
  if (slot < 0 || slot > 9) slot = 9;
  auto_save_slot_value(&state) = slot;
}

AutoDllAutoSaveConfiguration current_autodll_autosave_configuration() noexcept {
  auto& state = *dependencies.state;
  return {
      enable_fast_key_value(&state),
      hot_key_value(&state),
      delay_time_value(&state),
      enable_auto_save_value(&state),
      auto_save_slot_value(&state),
  };
}

}  // namespace caocao::native
