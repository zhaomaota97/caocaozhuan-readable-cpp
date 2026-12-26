#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_locale_release.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <cstdlib>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr auto kThreadRecordSize = 0x8CU;
constexpr auto kNotEnoughThreadData = 0x10U;
constexpr std::uintptr_t kDefaultExceptionRecordsPreferredAddress = 0x100090A0U;
constexpr std::uintptr_t kStaticLocaleInformationPreferredAddress = 0x100092E8U;
constexpr std::uintptr_t kStaticTemporaryReferencePreferredAddress = 0x1000A5E8U;
constexpr std::uintptr_t kDefaultLocaleInformationPreferredAddress = 0x1000933CU;
AutoDllLocaleTimeData default_locale_time_storage{};
AutoDllLocaleInfo default_locale_storage{};

struct DefaultLocaleStateInitializer {
  DefaultLocaleStateInitializer() noexcept {
    default_locale_storage.time_reference = &default_locale_time_storage;
  }
};

DefaultLocaleStateInitializer default_locale_state_initializer{};

void* __cdecl default_calloc_record(
    std::uint32_t count, std::uint32_t size) noexcept {
  return std::calloc(count, size);
}

AutoDllThreadRecordDependencies make_default_dependencies() noexcept {
  return {
      autodll_thread_cleanup_dependencies().fls_index,
      reinterpret_cast<AutoDllGetLastErrorEntry>(&::GetLastError),
      reinterpret_cast<AutoDllThreadTlsGetEntry>(&::TlsGetValue),
      &default_calloc_record,
      &terminate_autodll_with_runtime_error,
      reinterpret_cast<AutoDllThreadTlsSetEntry>(&::TlsSetValue),
      reinterpret_cast<AutoDllGetCurrentThreadIdEntry>(&::GetCurrentThreadId),
      reinterpret_cast<AutoDllSetLastErrorEntry>(&::SetLastError),
      reinterpret_cast<void*>(std::uintptr_t{autodll_native_address(kDefaultExceptionRecordsPreferredAddress)}),
  };
}

AutoDllThreadRecordDependencies dependencies = make_default_dependencies();

void __cdecl lock_record_reference(int index) noexcept {
  acquire_autodll_lock(static_cast<std::uint32_t>(index));
}

void __cdecl unlock_record_reference(int index) noexcept {
  release_autodll_lock(static_cast<std::uint32_t>(index));
}

AutoDllThreadRecordReleaseDependencies make_default_release_dependencies() noexcept {
  auto* const static_locale = reinterpret_cast<AutoDllLocaleInfo*>(
      autodll_native_address(kStaticLocaleInformationPreferredAddress));
  return {
      &std::free,
      &lock_record_reference,
      &unlock_record_reference,
      &release_autodll_locale_information,
      reinterpret_cast<void*>(
          autodll_native_address(kDefaultExceptionRecordsPreferredAddress)),
      reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kStaticTemporaryReferencePreferredAddress)),
      &default_locale_storage,
      static_locale,
  };
}

AutoDllThreadRecordReleaseDependencies release_dependencies =
    make_default_release_dependencies();

void release_optional(void* pointer) noexcept {
  if (pointer != nullptr) release_dependencies.free_memory(pointer);
}

void decrement_reference(std::uint32_t* pointer) noexcept {
  if (pointer != nullptr) --*pointer;
}

void release_temporary_reference(AutoDllThreadRecord* record) noexcept {
  auto* reference = record->temporary_reference;
  if (reference == nullptr) return;
  if (--*reference != 0U) return;
  if (reference == release_dependencies.static_temporary_reference) return;
  release_dependencies.free_memory(reference);
}

void release_locale_reference(AutoDllThreadRecord* record) noexcept {
  auto* locale = record->locale_information;
  if (locale == nullptr) return;

  --locale->reference_count;
  decrement_reference(locale->marker);
  decrement_reference(locale->monetary_marker);
  decrement_reference(locale->numeric_marker);
  decrement_reference(locale->category_marker);
  --locale->time_reference->reference_marker;

  const auto* const default_locale =
      release_dependencies.default_locale_information ==
                  &default_locale_storage &&
              native_image_is_mapped()
          ? *reinterpret_cast<AutoDllLocaleInfo**>(autodll_native_address(
                kDefaultLocaleInformationPreferredAddress))
          : release_dependencies.default_locale_information;
  if (locale == default_locale) return;
  if (locale == release_dependencies.static_locale_information) return;
  if (locale->reference_count != 0U) return;
  release_dependencies.release_locale_information(locale);
}

}  // namespace

AutoDllThreadRecordDependencies&
autodll_thread_record_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_thread_record_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

AutoDllThreadRecordReleaseDependencies&
autodll_thread_record_release_dependencies() noexcept {
  return release_dependencies;
}

void reset_autodll_thread_record_release_dependencies() noexcept {
  release_dependencies = make_default_release_dependencies();
}

AutoDllThreadRecord* __cdecl get_or_create_autodll_thread_record() noexcept {
  auto& hooks = dependencies;
  const auto saved_error = hooks.get_last_error();
  const auto* const cleanup_index =
      autodll_thread_cleanup_dependencies().fls_index;
  const auto* const index_storage =
      hooks.tls_index == cleanup_index
          ? autodll_thread_cleanup_fls_index_storage()
          : hooks.tls_index;
  const auto index = static_cast<std::uint32_t>(*index_storage);
  auto* record = static_cast<AutoDllThreadRecord*>(
      hooks.get_tls_value(index));

  if (record == nullptr) {
    record = static_cast<AutoDllThreadRecord*>(
        hooks.calloc_record(1U, kThreadRecordSize));
    if (record == nullptr ||
        hooks.set_tls_value(index, record) == 0U) {
      hooks.report_runtime_error(kNotEnoughThreadData);
    } else {
      record->exception_records = hooks.exception_records;
      record->random_seed = 1U;
      record->thread_handle |= 0xFFFFFFFFU;
      record->thread_id = hooks.get_current_thread_id();
    }
  }

  hooks.set_last_error(saved_error);
  return record;
}

void __stdcall release_autodll_thread_record(AutoDllThreadRecord* record) noexcept {
  if (record == nullptr) return;

  release_optional(record->owned_24);
  release_optional(record->owned_2c);
  release_optional(record->owned_34);
  release_optional(record->owned_3c);
  release_optional(record->owned_44);
  release_optional(record->owned_48);
  if (record->exception_records !=
      release_dependencies.default_initializer_address) {
    release_dependencies.free_memory(record->exception_records);
  }

  release_dependencies.lock(13);
  release_temporary_reference(record);
  release_dependencies.unlock(13);

  release_dependencies.lock(12);
  release_locale_reference(record);
  release_dependencies.unlock(12);

  release_dependencies.free_memory(record);
}

}  // namespace caocao::native
