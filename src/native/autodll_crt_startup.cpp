#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_command_line.hpp>
#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_environment.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_initializer_tables.hpp>
#include <caocao/native/autodll_io_init.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_dispatch.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>
#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/autodll_thread_initialization.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kThreadRecordSize = 0x8CU;
constexpr std::uintptr_t kNativeStartupReferenceCountPreferredAddress = 0x1000A120U;
constexpr std::uintptr_t kNativeEnvironmentStringsPreferredAddress = 0x1000A124U;
constexpr std::uintptr_t kNativePlatformTypePreferredAddress = 0x1000A138U;
constexpr std::uintptr_t kNativeEncodedBuildPreferredAddress = 0x1000A13CU;
constexpr std::uintptr_t kNativeComposedVersionPreferredAddress = 0x1000A140U;
constexpr std::uintptr_t kNativeMajorVersionPreferredAddress = 0x1000A144U;
constexpr std::uintptr_t kNativeMinorVersionPreferredAddress = 0x1000A148U;
constexpr std::uintptr_t kNativeShutdownStatePreferredAddress = 0x1000A174U;
constexpr std::uintptr_t kNativeCommandLinePreferredAddress = 0x1000A954U;
std::uint32_t default_platform_type = 0U;
std::uint32_t default_major_version = 0U;
std::uint32_t default_minor_version = 0U;
std::uint32_t default_encoded_build = 0U;
std::uint32_t default_composed_version = 0U;
char* default_command_line = nullptr;
char* default_environment_strings = nullptr;
std::int32_t default_startup_reference_count = 0;
std::uint32_t default_shutdown_notification_state = 0U;

template <typename T>
T& startup_state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

std::uint32_t& platform_type_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_platform_type,
                             autodll_native_address(kNativePlatformTypePreferredAddress));
}

std::uint32_t& major_version_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_major_version,
                             autodll_native_address(kNativeMajorVersionPreferredAddress));
}

std::uint32_t& minor_version_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_minor_version,
                             autodll_native_address(kNativeMinorVersionPreferredAddress));
}

std::uint32_t& encoded_build_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_encoded_build,
                             autodll_native_address(kNativeEncodedBuildPreferredAddress));
}

std::uint32_t& composed_version_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_composed_version,
                             autodll_native_address(kNativeComposedVersionPreferredAddress));
}

char*& command_line_value(char** configured) noexcept {
  return startup_state_value(configured, &default_command_line,
                             autodll_native_address(kNativeCommandLinePreferredAddress));
}

char*& environment_strings_value(char** configured) noexcept {
  return startup_state_value(configured, &default_environment_strings,
                             autodll_native_address(kNativeEnvironmentStringsPreferredAddress));
}

std::int32_t& startup_reference_count_value(
    std::int32_t* configured) noexcept {
  return startup_state_value(configured, &default_startup_reference_count,
                             autodll_native_address(kNativeStartupReferenceCountPreferredAddress));
}

std::uint32_t& shutdown_state_value(std::uint32_t* configured) noexcept {
  return startup_state_value(configured, &default_shutdown_notification_state,
                             autodll_native_address(kNativeShutdownStatePreferredAddress));
}

std::int32_t __stdcall default_query_version(
    AutoDllVersionInformation* information) noexcept {
#pragma warning(push)
#pragma warning(disable : 4996)
  return ::GetVersionExA(reinterpret_cast<LPOSVERSIONINFOA>(information));
#pragma warning(pop)
}

char* __stdcall default_get_command_line() noexcept {
  return ::GetCommandLineA();
}

std::uint32_t __stdcall default_get_current_thread_id() noexcept {
  return ::GetCurrentThreadId();
}

std::uint32_t __stdcall default_set_thread_value(
    std::uint32_t index, void* value) noexcept {
  const auto set_value =
      autodll_thread_initialization_dependencies().fls_set_value;
  return set_value == nullptr ? 0U : set_value(index, value);
}

void __cdecl default_initialize_thread_record(void* record) noexcept {
  initialize_autodll_object(record);
}

AutoDllCrtStartupDependencies make_default_dependencies() noexcept {
  return {
      {
          &default_platform_type,
          &default_major_version,
          &default_minor_version,
          &default_encoded_build,
          &default_composed_version,
          &default_command_line,
          &default_environment_strings,
          &default_startup_reference_count,
          &default_shutdown_notification_state,
          autodll_lock_dependencies().fls_index,
      },
      &default_query_version,
      &initialize_autodll_runtime_heap,
      &initialize_autodll_thread_runtime,
      &destroy_autodll_runtime_heap,
      &initialize_autodll_runtime_checks,
      &default_get_command_line,
      &convert_autodll_environment_strings,
      &initialize_autodll_io_handles,
      &initialize_autodll_command_line,
      &initialize_autodll_process_environment,
      &run_autodll_initializer_tables,
      &destroy_autodll_io_handles,
      &terminate_autodll_thread_state,
      &notify_autodll_empty_thread,
      &allocate_autodll_zeroed_block,
      &free_autodll_block,
      &default_initialize_thread_record,
      &default_get_current_thread_id,
      &default_set_thread_value,
      &cleanup_autodll_thread_data,
  };
}

AutoDllCrtStartupDependencies dependencies = make_default_dependencies();

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

std::uint32_t store_word(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
  return value;
}

void cleanup_failed_process_start(AutoDllCrtStartupDependencies& hooks,
                                  bool destroy_io) noexcept {
  if (destroy_io) hooks.destroy_io();
  hooks.terminate_thread_state();
  hooks.destroy_heap();
}

std::int32_t initialize_process(AutoDllCrtStartupDependencies& hooks) noexcept {
  AutoDllVersionInformation version{};
  store_word(version.bytes.data(), static_cast<std::uint32_t>(version.bytes.size()));
  if (hooks.query_version(&version) == 0) return 0;

  auto& state = hooks.state;
  auto& platform_type = platform_type_value(state.platform_type);
  auto& major_version = major_version_value(state.major_version);
  auto& minor_version = minor_version_value(state.minor_version);
  auto& encoded_build_state = encoded_build_value(state.encoded_build);
  auto& composed_version = composed_version_value(state.composed_version);
  platform_type = load_word(version.bytes.data() + 0x10U);
  major_version = load_word(version.bytes.data() + 0x04U);
  minor_version = load_word(version.bytes.data() + 0x08U);
  auto encoded_build = load_word(version.bytes.data() + 0x0CU) & 0x7FFFU;
  if (platform_type != 2U) encoded_build |= 0x8000U;
  encoded_build_state = encoded_build;
  composed_version = (major_version << 8U) + minor_version;

  if (hooks.initialize_heap(1U) == 0U) return 0;
  if (hooks.initialize_thread_runtime() == 0U) {
    hooks.destroy_heap();
    return 0;
  }

  hooks.initialize_runtime_checks();
  command_line_value(state.command_line) = hooks.get_command_line();
  environment_strings_value(state.environment_strings) =
      hooks.convert_environment_strings();
  if (hooks.initialize_io() < 0) {
    cleanup_failed_process_start(hooks, false);
    return 0;
  }
  if (hooks.initialize_command_line() < 0 ||
      hooks.initialize_environment() < 0 ||
      hooks.run_initializers(0U) != 0U) {
    cleanup_failed_process_start(hooks, true);
    return 0;
  }

  ++startup_reference_count_value(state.startup_reference_count);
  return 1;
}

std::int32_t terminate_process(AutoDllCrtStartupDependencies& hooks) noexcept {
  auto& state = hooks.state;
  auto& reference_count =
      startup_reference_count_value(state.startup_reference_count);
  if (reference_count <= 0) return 0;
  --reference_count;
  if (shutdown_state_value(state.shutdown_notification_state) == 0U) {
    hooks.notify_empty_thread();
  }
  hooks.destroy_io();
  hooks.terminate_thread_state();
  hooks.destroy_heap();
  return 1;
}

std::int32_t create_thread_record(
    AutoDllCrtStartupDependencies& hooks) noexcept {
  auto* const record = hooks.allocate_zeroed(1U, kThreadRecordSize);
  if (record == nullptr) return 0;
  const auto index = static_cast<std::uint32_t>(
      resolve_autodll_lock_fls_index(hooks.state.thread_slot));
  if (hooks.set_thread_value(index, record) != 0U) {
    hooks.initialize_thread_record(record);
    store_word(static_cast<std::uint8_t*>(record) + 4U, 0xFFFFFFFFU);
    store_word(record, hooks.get_current_thread_id());
    return 1;
  }
  hooks.free_block(record);
  return 0;
}

}  // namespace

AutoDllCrtStartupDependencies& autodll_crt_startup_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_crt_startup_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_platform_type = 0U;
    default_major_version = 0U;
    default_minor_version = 0U;
    default_encoded_build = 0U;
    default_composed_version = 0U;
    default_command_line = nullptr;
    default_environment_strings = nullptr;
    default_startup_reference_count = 0;
    default_shutdown_notification_state = 0U;
  }
  dependencies = make_default_dependencies();
}

std::uint32_t& autodll_platform_type_fallback() noexcept {
  return default_platform_type;
}

std::uint32_t& autodll_runtime_version_fallback() noexcept {
  return default_major_version;
}

char*& autodll_environment_block_fallback() noexcept {
  return default_environment_strings;
}

char*& autodll_process_command_line_fallback() noexcept {
  return default_command_line;
}

std::uint32_t& autodll_process_termination_started_fallback() noexcept {
  return default_shutdown_notification_state;
}

std::int32_t __stdcall run_autodll_crt_startup(
    void*, std::uint32_t reason, void*) noexcept {
  auto& hooks = dependencies;
  if (reason == 1U) return initialize_process(hooks);
  if (reason == 0U) return terminate_process(hooks);
  if (reason == 2U) return create_thread_record(hooks);
  if (reason == 3U) hooks.cleanup_thread_record(nullptr);
  return 1;
}

}  // namespace caocao::native
