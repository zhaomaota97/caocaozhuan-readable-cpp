#include <caocao/native/autodll_thread_record.hpp>

#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_thread_cleanup.hpp>

#include <cstdlib>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr auto kThreadRecordSize = 0x8CU;
constexpr auto kNotEnoughThreadData = 0x10U;
constexpr auto kDefaultExceptionRecords = 0x100090A0U;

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
      reinterpret_cast<void*>(std::uintptr_t{kDefaultExceptionRecords}),
  };
}

AutoDllThreadRecordDependencies dependencies = make_default_dependencies();

}  // namespace

AutoDllThreadRecordDependencies&
autodll_thread_record_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_thread_record_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

AutoDllThreadRecord* __cdecl get_or_create_autodll_thread_record() noexcept {
  auto& hooks = dependencies;
  const auto saved_error = hooks.get_last_error();
  const auto index = static_cast<std::uint32_t>(*hooks.tls_index);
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

}  // namespace caocao::native
