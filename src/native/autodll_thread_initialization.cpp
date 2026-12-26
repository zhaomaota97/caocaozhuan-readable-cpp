#include <caocao/native/autodll_thread_initialization.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_calloc.hpp>
#include <caocao/native/autodll_thread_record.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr auto kThreadRecordSize = 0x8CU;
constexpr auto kInvalidFlsIndex = 0xFFFFFFFFU;
constexpr std::uintptr_t kExceptionRecordTableAddressPreferredAddress = 0x100090A0U;
void __stdcall default_free_fls(std::uint32_t index) noexcept {
  ::FlsFree(static_cast<DWORD>(index));
}

void* __stdcall default_tls_get_value(std::uint32_t index) noexcept {
  return ::TlsGetValue(static_cast<DWORD>(index));
}

std::uint32_t __stdcall default_tls_set_value(
    std::uint32_t index, void* value) noexcept {
  return ::TlsSetValue(static_cast<DWORD>(index), value) ? 1U : 0U;
}

void __stdcall default_tls_free(std::uint32_t index) noexcept {
  ::TlsFree(static_cast<DWORD>(index));
}

void __stdcall default_release_thread_record(void* data) noexcept {
  release_autodll_thread_record(static_cast<AutoDllThreadRecord*>(data));
}

AutoDllThreadInitializationDependencies make_default_dependencies() noexcept {
  return {
      autodll_thread_cleanup_dependencies().fls_index,
      &initialize_autodll_lock_table,
      &terminate_autodll_thread_state,
      reinterpret_cast<AutoDllThreadInitializationLoadLibraryEntry>(
          &::LoadLibraryA),
      reinterpret_cast<AutoDllThreadInitializationGetProcAddressEntry>(
          &::GetProcAddress),
      &allocate_autodll_zeroed_block,
      reinterpret_cast<AutoDllThreadInitializationGetCurrentThreadIdEntry>(
          &::GetCurrentThreadId),
      nullptr,
      nullptr,
      nullptr,
      &default_free_fls,
      &allocate_autodll_thread_local_storage,
      reinterpret_cast<AutoDllFlsGetValueEntry>(&::TlsGetValue),
      reinterpret_cast<AutoDllFlsSetValueEntry>(&::TlsSetValue),
      &default_tls_free,
      &default_release_thread_record,
  };
}

AutoDllThreadInitializationDependencies& dependency_storage() noexcept {
  static AutoDllThreadInitializationDependencies dependencies =
      make_default_dependencies();
  return dependencies;
}

}  // namespace

AutoDllThreadInitializationDependencies&
autodll_thread_initialization_dependencies() noexcept {
  return dependency_storage();
}

void reset_autodll_thread_initialization_dependencies() noexcept {
  dependency_storage() = make_default_dependencies();
}

std::uint32_t __stdcall allocate_autodll_thread_local_storage(
    AutoDllThreadCleanupEntry) noexcept {
  return ::TlsAlloc();
}

std::uint32_t __cdecl initialize_autodll_thread_runtime() noexcept {
  auto& dependencies = dependency_storage();
  if (dependencies.initialize_lock_table() == 0U) {
    dependencies.terminate_thread_state();
    return 0U;
  }

  const auto module = dependencies.load_library("kernel32.dll");
  if (module != 0U) {
    dependencies.fls_alloc =
        reinterpret_cast<AutoDllThreadInitializationFlsAllocEntry>(
            dependencies.get_proc_address(module, "FlsAlloc"));
    dependencies.fls_get_value =
        reinterpret_cast<AutoDllFlsGetValueEntry>(
            dependencies.get_proc_address(module, "FlsGetValue"));
    dependencies.fls_set_value =
        reinterpret_cast<AutoDllFlsSetValueEntry>(
            dependencies.get_proc_address(module, "FlsSetValue"));
    dependencies.fls_free = reinterpret_cast<AutoDllFlsFreeEntry>(
        dependencies.get_proc_address(module, "FlsFree"));

    if (dependencies.fls_get_value == nullptr) {
      dependencies.fls_alloc = dependencies.tls_alloc_fallback;
      dependencies.fls_get_value = dependencies.tls_get_value_fallback;
      dependencies.fls_set_value = dependencies.tls_set_value_fallback;
      dependencies.fls_free = dependencies.tls_free_fallback;
    }
  }

  const auto index =
      dependencies.fls_alloc(dependencies.record_release_callback);
  auto* const cleanup_index =
      autodll_thread_cleanup_dependencies().fls_index;
  auto* const index_storage =
      dependencies.fls_index == cleanup_index
          ? autodll_thread_cleanup_fls_index_storage()
          : dependencies.fls_index;
  *index_storage = static_cast<std::int32_t>(index);
  if (index == kInvalidFlsIndex) {
    dependencies.terminate_thread_state();
    return 0U;
  }

  auto* record = static_cast<AutoDllThreadRecord*>(
      dependencies.allocate_record(1U, kThreadRecordSize));
  if (record == nullptr ||
      dependencies.fls_set_value(index, record) == 0U) {
    dependencies.terminate_thread_state();
    return 0U;
  }

  record->exception_records = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(autodll_native_address(kExceptionRecordTableAddressPreferredAddress)));
  record->random_seed = 1U;
  record->thread_handle |= 0xFFFFFFFFU;
  record->thread_id = dependencies.get_current_thread_id();
  return 1U;
}

}  // namespace caocao::native
