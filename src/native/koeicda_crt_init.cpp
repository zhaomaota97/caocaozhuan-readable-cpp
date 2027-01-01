#include <caocao/native/koeicda_crt_init.hpp>

#include <caocao/native/environment_argument_table.hpp>
#include <caocao/native/koeicda_command_line.hpp>
#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_environment_strings.hpp>
#include <caocao/native/koeicda_exit.hpp>
#include <caocao/native/koeicda_io_init.hpp>
#include <caocao/native/koeicda_multithreading.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdlib>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uint32_t kThreadDataSize = 0x8CU;
constexpr std::uintptr_t kNativeStartupReferenceCountPreferredAddress = 0x10008908U;
constexpr std::uintptr_t kNativeEnvironmentStringsPreferredAddress = 0x1000890CU;
constexpr std::uintptr_t kNativePlatformIdPreferredAddress = 0x10008920U;
constexpr std::uintptr_t kNativeBuildNumberPreferredAddress = 0x10008924U;
constexpr std::uintptr_t kNativeComposedVersionPreferredAddress = 0x10008928U;
constexpr std::uintptr_t kNativeMajorVersionPreferredAddress = 0x1000892CU;
constexpr std::uintptr_t kNativeMinorVersionPreferredAddress = 0x10008930U;
constexpr std::uintptr_t kNativeShutdownStartedPreferredAddress = 0x1000895CU;
constexpr std::uintptr_t kNativeCommandLinePreferredAddress = 0x10009134U;
constexpr std::uintptr_t kNativeThreadLocalIndexPreferredAddress = 0x10008038U;

std::uint32_t minor_version = 0U;
std::uint32_t build_number = 0U;
std::uint32_t composed_version = 0U;
char* environment_strings = nullptr;
std::int32_t startup_reference_count = 0;

template <typename T>
T& crt_state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

std::uint32_t& platform_id_value(std::uint32_t* configured) noexcept {
  return crt_state_value(
      configured, &koeicda_runtime_dependencies().heap_state.type,
      koeicda_native_address(kNativePlatformIdPreferredAddress));
}

std::uint32_t& major_version_value(std::uint32_t* configured) noexcept {
  return crt_state_value(
      configured, &koeicda_runtime_dependencies().heap_state.version,
      koeicda_native_address(kNativeMajorVersionPreferredAddress));
}

std::uint32_t& minor_version_value(std::uint32_t* configured) noexcept {
  return crt_state_value(
      configured, &minor_version,
      koeicda_native_address(kNativeMinorVersionPreferredAddress));
}

std::uint32_t& build_number_value(std::uint32_t* configured) noexcept {
  return crt_state_value(
      configured, &build_number,
      koeicda_native_address(kNativeBuildNumberPreferredAddress));
}

std::uint32_t& composed_version_value(std::uint32_t* configured) noexcept {
  return crt_state_value(configured, &composed_version,
                         koeicda_native_address(
                             kNativeComposedVersionPreferredAddress));
}

char*& command_line_value(char** configured) noexcept {
  return crt_state_value(
      configured, koeicda_command_line_fallback_storage(),
      koeicda_native_address(kNativeCommandLinePreferredAddress));
}

char*& environment_strings_value(char** configured) noexcept {
  return crt_state_value(configured, &environment_strings,
                         koeicda_native_address(
                             kNativeEnvironmentStringsPreferredAddress));
}

std::int32_t& startup_reference_count_value(
    std::int32_t* configured) noexcept {
  return crt_state_value(configured, &startup_reference_count,
                         koeicda_native_address(
                             kNativeStartupReferenceCountPreferredAddress));
}

std::uint32_t& shutdown_started_value(std::uint32_t* configured) noexcept {
  return crt_state_value(
      configured, &koeicda_exit_termination_started_fallback(),
                         koeicda_native_address(
                             kNativeShutdownStartedPreferredAddress));
}

std::uint32_t* default_thread_local_index() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeThreadLocalIndexPreferredAddress));
  }
  return &koeicda_crt_dependencies().tls_index;
}

int __stdcall default_query_version(
    KoeicdaVersionInfo* information) noexcept {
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

int __stdcall default_set_thread_value(
    std::uint32_t index, void* value) noexcept {
  auto& multithreading = koeicda_multithreading_dependencies();
  if (multithreading.fls_set_value != nullptr) {
    return multithreading.fls_set_value(index, value);
  }
  return koeicda_crt_tls_set_entry()(index, value);
}

void __cdecl default_cleanup_exit() noexcept {
  perform_runtime_exit(0U, 0, 1);
}

void __cdecl default_release_current_thread_data() noexcept {
  release_thread_data(nullptr);
}

int __cdecl default_initialize_environment() noexcept {
  auto& state_environment = environment_strings_value(&environment_strings);
  auto& runtime_environment = koeicda_environment_strings_value();
  runtime_environment = state_environment;
  const int result = initialize_process_environment();
  state_environment = runtime_environment;
  return result;
}

KoeicdaCrtInitState make_default_state() noexcept {
  return {
      &koeicda_runtime_dependencies().heap_state.type,
      &koeicda_runtime_dependencies().heap_state.version,
      &minor_version,
      &build_number,
      &composed_version,
      koeicda_command_line_fallback_storage(),
      &environment_strings,
      &startup_reference_count,
      &koeicda_exit_termination_started_fallback(),
      nullptr,
  };
}

KoeicdaCrtInitDependencies make_default_dependencies() noexcept {
  KoeicdaCrtInitDependencies result = {
      &default_query_version,
      &initialize_runtime_heap,
      &initialize_multithreading,
      &initialize_runtime_checks,
      &default_get_command_line,
      &convert_koeicda_environment_strings,
      &initialize_io_streams,
      &initialize_koeicda_argument_vector,
      &default_initialize_environment,
      &run_c_initializers,
      &terminate_io_streams,
      &terminate_thread_local_state,
      &terminate_runtime_heap,
      &default_cleanup_exit,
      &default_release_current_thread_data,
      &koeicda_calloc,
      &koeicda_free,
      &initialize_thread_data,
      &default_set_thread_value,
      &default_get_current_thread_id,
      make_default_state(),
  };
  result.state.thread_local_index = default_thread_local_index();
  return result;
}

KoeicdaCrtInitDependencies dependencies = make_default_dependencies();

int initialize_process(KoeicdaCrtInitDependencies& hooks) noexcept {
  KoeicdaVersionInfo version{};
  version.size = sizeof(version);
  if (hooks.query_version(&version) == 0) return 0;

  auto& state = hooks.state;
  platform_id_value(state.platform_id) = version.platform_id;
  major_version_value(state.major_version) = version.major_version;
  minor_version_value(state.minor_version) = version.minor_version;
  std::uint32_t encoded_build = version.build_number & 0x7FFFU;
  if (version.platform_id != 2U) encoded_build |= 0x8000U;
  build_number_value(state.build_number) = encoded_build;
  composed_version_value(state.composed_version) =
      (version.major_version << 8) + version.minor_version;

  if (hooks.initialize_heap(1) == 0) return 0;
  if (hooks.initialize_multithreading() == 0) {
    hooks.terminate_heap();
    return 0;
  }

  hooks.initialize_runtime_checks();
  command_line_value(state.command_line) = hooks.get_command_line();
  environment_strings_value(state.environment_strings) =
      hooks.get_environment_strings();
  if (hooks.initialize_io() < 0) {
    hooks.terminate_multithreading();
    hooks.terminate_heap();
    return 0;
  }
  if (hooks.initialize_arguments() < 0 ||
      hooks.initialize_environment() < 0 ||
      hooks.initialize_c(0) != 0) {
    hooks.terminate_io();
    hooks.terminate_multithreading();
    hooks.terminate_heap();
    return 0;
  }

  ++startup_reference_count_value(state.startup_reference_count);
  return 1;
}

int terminate_process(KoeicdaCrtInitDependencies& hooks) noexcept {
  auto& state = hooks.state;
  auto& reference_count =
      startup_reference_count_value(state.startup_reference_count);
  if (reference_count <= 0) return 0;
  --reference_count;
  if (shutdown_started_value(state.shutdown_started) == 0U) {
    hooks.cleanup_exit();
  }
  hooks.terminate_io();
  hooks.terminate_multithreading();
  hooks.terminate_heap();
  return 1;
}

int create_thread_record(KoeicdaCrtInitDependencies& hooks) noexcept {
  auto& state = hooks.state;
  auto* record = static_cast<KoeicdaThreadData*>(
      hooks.allocate_thread_data(1U, kThreadDataSize));
  if (record == nullptr) return 0;
  auto& thread_local_index = resolve_koeicda_crt_tls_index(
      state.thread_local_index);
  if (hooks.set_thread_value(thread_local_index, record) != 0) {
    hooks.initialize_thread_data(record);
    record->thread_handle = 0xFFFFFFFFU;
    record->thread_id = hooks.get_current_thread_id();
    return 1;
  }
  hooks.free_thread_data(record);
  return 0;
}

}  // namespace

KoeicdaCrtInitDependencies& koeicda_crt_init_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_crt_init_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    koeicda_runtime_dependencies().heap_state.type = 0U;
    koeicda_runtime_dependencies().heap_state.version = 0U;
    minor_version = 0U;
    build_number = 0U;
    composed_version = 0U;
    *koeicda_command_line_fallback_storage() = nullptr;
    environment_strings = nullptr;
    startup_reference_count = 0;
    koeicda_exit_termination_started_fallback() = 0U;
  }
  dependencies = make_default_dependencies();
}

std::int32_t& resolve_koeicda_crt_startup_reference_count(
    std::int32_t* configured) noexcept {
  return startup_reference_count_value(configured);
}

int __stdcall initialize_crt_runtime(
    void*, std::uint32_t reason, void*) noexcept {
  if (reason == 1U) return initialize_process(dependencies);
  if (reason == 0U) return terminate_process(dependencies);
  if (reason == 2U) return create_thread_record(dependencies);
  if (reason == 3U) dependencies.release_current_thread_data();
  return 1;
}

}  // namespace caocao::native
