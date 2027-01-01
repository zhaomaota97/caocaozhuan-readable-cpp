#include <caocao/native/autodll_runtime_queries.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_onexit.hpp>
#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdlib>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllRuntimeQueryState default_state{};

constexpr std::uintptr_t kNativeStartupModePreferredAddress = 0x1000A138U;
constexpr std::uintptr_t kNativeRuntimeVersionPreferredAddress = 0x1000A144U;
constexpr std::uintptr_t kNativeRecordCountPreferredAddress = 0x1000A5CCU;
constexpr std::uintptr_t kNativeRecordsPreferredAddress = 0x1000A5D0U;
constexpr std::uintptr_t kNativeExpectedCookiePreferredAddress = 0x10009580U;
constexpr std::uintptr_t kNativeObjectVtablePreferredAddress = 0x100090A0U;

std::uint32_t& state_word_value(
    AutoDllRuntimeQueryState* state, std::uint32_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(native_address);
  }
  return *fallback;
}

AutoDllRuntimeRecord* records_value(
    AutoDllRuntimeQueryState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<AutoDllRuntimeRecord**>(
          autodll_native_address(kNativeRecordsPreferredAddress));
    }
    return static_cast<AutoDllRuntimeRecord*>(
        autodll_record_allocation_fallback());
  }
  return state->records;
}

std::uint32_t startup_mode_value(AutoDllRuntimeQueryState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeStartupModePreferredAddress));
    }
    return autodll_platform_type_fallback();
  }
  return state->startup_mode;
}

std::uint32_t runtime_version_value(AutoDllRuntimeQueryState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeRuntimeVersionPreferredAddress));
    }
    return autodll_runtime_version_fallback();
  }
  return state->runtime_version;
}

std::uint32_t record_count_value(AutoDllRuntimeQueryState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeRecordCountPreferredAddress));
    }
    return autodll_record_region_count_fallback();
  }
  return state->record_count;
}

std::uint32_t expected_cookie_value(AutoDllRuntimeQueryState* state) noexcept {
  return state_word_value(state, &state->expected_cookie,
                          autodll_native_address(kNativeExpectedCookiePreferredAddress));
}

std::uint32_t& expected_cookie_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        autodll_native_address(kNativeExpectedCookiePreferredAddress));
  }
  return default_state.expected_cookie;
}

std::uint32_t object_vtable_value(std::uint32_t configured) noexcept {
  if (configured == 0U) {
    return static_cast<std::uint32_t>(
        autodll_native_address(kNativeObjectVtablePreferredAddress));
  }
  return configured;
}

void __cdecl autodll_initializer_onexit_noop() noexcept {}

std::uint32_t __cdecl default_exception_status_query(
    std::uint32_t handler) noexcept {
  if (!native_image_is_mapped() && handler == 0x1000224AU) {
    return append_autodll_onexit_handler(static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(
            &autodll_initializer_onexit_noop)));
  }
  return append_autodll_onexit_handler(handler);
}

void __cdecl default_cookie_failure_reporter() noexcept {
  std::abort();
}

AutoDllRuntimeQueryDependencies dependencies = {
    &default_state,
    &default_exception_status_query,
    &default_cookie_failure_reporter,
    0,
};

void write_object_word(void* object, std::size_t offset,
                       std::uint32_t value) noexcept {
  std::memcpy(static_cast<unsigned char*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

AutoDllRuntimeQueryDependencies&
autodll_runtime_query_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_query_dependencies() noexcept {
  default_state = AutoDllRuntimeQueryState{};
  dependencies = {
      &default_state,
      &default_exception_status_query,
      &default_cookie_failure_reporter,
      0,
  };
}

std::uint32_t& autodll_expected_cookie_fallback() noexcept {
  return default_state.expected_cookie;
}

std::uint32_t __cdecl initialize_autodll_security_cookie() noexcept {
  auto& cookie = expected_cookie_storage();
  if (cookie != 0U && cookie != 0xBB40E64EU) return 0U;

  FILETIME system_time{};
  ::GetSystemTimeAsFileTime(&system_time);
  std::uint32_t value = system_time.dwLowDateTime ^ system_time.dwHighDateTime;
  value ^= ::GetCurrentThreadId();
  value ^= ::GetCurrentProcessId();
  LARGE_INTEGER counter{};
  ::QueryPerformanceCounter(&counter);
  value ^= static_cast<std::uint32_t>(counter.LowPart);
  value ^= static_cast<std::uint32_t>(counter.HighPart);
  value ^= ::GetTickCount();
  if (value == 0U) value = 0xBB40E64EU;
  cookie = value;
  return 0U;
}

std::uint32_t __cdecl select_autodll_startup_mode() noexcept {
  auto* const state = dependencies.state;
  return startup_mode_value(state) == 2U &&
                 runtime_version_value(state) >= 5U
             ? 1U
             : 3U;
}

void __cdecl initialize_autodll_object(void* object) noexcept {
  write_object_word(object, 0x54,
                    object_vtable_value(dependencies.object_vtable));
  write_object_word(object, 0x14, 1);
}

AutoDllRuntimeRecord* __cdecl find_autodll_containing_record(
    std::uint32_t address) noexcept {
  auto* const state = dependencies.state;
  const auto count = record_count_value(state);
  auto* const records = records_value(state);
  for (std::uint32_t index = 0; index < count; ++index) {
    auto& record = records[index];
    if (address - record.base_address < 0x100000U) return &record;
  }
  return nullptr;
}

void __fastcall verify_autodll_security_cookie(
    const void* cookie) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(cookie));
  if (value != expected_cookie_value(dependencies.state)) {
    dependencies.report_cookie_failure();
  }
}

std::uint32_t __cdecl convert_autodll_exception_status(
    std::uint32_t exception_code) noexcept {
  return query_autodll_exception_status_under_lock(exception_code) == 0
             ? 0xFFFFFFFFU
             : 0U;
}

std::uint32_t __cdecl query_autodll_exception_status_under_lock(
    std::uint32_t exception_code) noexcept {
  acquire_autodll_lock_8();
  const auto result = dependencies.query_exception_status(exception_code);
  release_autodll_lock_8();
  return result;
}

}  // namespace caocao::native
