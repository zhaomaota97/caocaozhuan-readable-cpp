#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_free.hpp>
#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

struct alignas(8) AutoDllLockStorage {
  std::uint8_t bytes[0x18];
};

constexpr std::uintptr_t kNativeFlsIndexPreferredAddress = 0x10009068U;
constexpr std::uintptr_t kNativeLockTablePreferredAddress = 0x100091C0U;
constexpr std::uintptr_t kNativeHeapTypePreferredAddress = 0x1000A138U;
constexpr std::uintptr_t kNativeSectionStoragePreferredAddress = 0x1000A2A0U;
constexpr std::uintptr_t kNativeInitializeCriticalSectionPreferredAddress = 0x1000A408U;
AutoDllLockState default_state{};
std::int32_t default_fls_index = -1;

AutoDllLockTableEntry& lock_entry(
    AutoDllLockState* state, std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<AutoDllLockTableEntry*>(
        autodll_native_address(kNativeLockTablePreferredAddress) + index * sizeof(AutoDllLockTableEntry));
  }
  return state->entries[index];
}

std::uint8_t* lock_storage(
    AutoDllLockState* state, std::size_t index) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(autodll_native_address(kNativeSectionStoragePreferredAddress) + index * 0x18U);
  }
  return state->section_storage[index].data();
}

std::uint32_t& heap_type_value(AutoDllLockState* state) noexcept {
  if (state == &default_state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::uint32_t*>(
          autodll_native_address(kNativeHeapTypePreferredAddress));
    }
    return autodll_platform_type_fallback();
  }
  return state->heap_type;
}

std::uintptr_t& initialize_critical_section_cache(
    AutoDllLockState* state) noexcept {
  if (state == &default_state && native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(autodll_native_address(kNativeInitializeCriticalSectionPreferredAddress));
  }
  return state->resolved_initialize_critical_section;
}

std::int32_t& fls_index_value(std::int32_t* configured) noexcept {
  if (configured == &default_fls_index && native_image_is_mapped()) {
    return *reinterpret_cast<std::int32_t*>(autodll_native_address(kNativeFlsIndexPreferredAddress));
  }
  return *configured;
}

void __stdcall default_enter_critical_section(void* section) noexcept {
  ::EnterCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

void __stdcall default_leave_critical_section(void* section) noexcept {
  ::LeaveCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

std::uint32_t __cdecl default_initialize_critical_section(
    void* section, std::uint32_t spin_count) noexcept {
  return initialize_autodll_critical_section_and_spin_count(
      section, spin_count);
}

void __stdcall default_delete_critical_section(void* section) noexcept {
  ::DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

std::uint32_t* __cdecl default_get_last_error() noexcept {
  static thread_local std::uint32_t value = 0;
  return &value;
}

void __cdecl default_invalid_parameter(std::uint32_t parameter) noexcept {
  terminate_autodll_with_runtime_error(parameter);
}

void __cdecl default_unwind_lock_initialization(
    std::int32_t, void*) noexcept {}

void __stdcall default_free_fls(std::uint32_t index) noexcept {
  ::FlsFree(static_cast<DWORD>(index));
}

void __cdecl default_local_unwind_continuation() noexcept {}

void __stdcall default_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  ::RtlUnwind(target_frame, target_ip,
              static_cast<PEXCEPTION_RECORD>(exception_record),
              return_value);
}

std::uintptr_t __stdcall default_get_module_handle(
    const char* module_name) noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetModuleHandleA(module_name));
}

std::uintptr_t __stdcall default_get_proc_address(
    std::uintptr_t module, const char* procedure_name) noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetProcAddress(
      reinterpret_cast<HMODULE>(module), procedure_name));
}

void __stdcall default_set_last_error(std::uint32_t error) noexcept {
  ::SetLastError(error);
}

const AutoDllLockDependencies kDefaultDependencies = {
    &default_state,
    &default_enter_critical_section,
    &default_leave_critical_section,
    &default_initialize_critical_section,
    &default_delete_critical_section,
    &free_autodll_block,
    &allocate_autodll_with_new_handler,
    &default_get_last_error,
    &default_invalid_parameter,
    &default_unwind_lock_initialization,
    &default_free_fls,
    &default_rtl_unwind,
    &default_fls_index,
    &default_local_unwind_continuation,
    &default_get_module_handle,
    &default_get_proc_address,
    &default_set_last_error,
    &initialize_autodll_critical_section_without_spin,
};

AutoDllLockDependencies dependencies = kDefaultDependencies;

}  // namespace

AutoDllLockDependencies& autodll_lock_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_lock_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    default_state.entries.fill(AutoDllLockTableEntry{});
    for (auto& storage : default_state.section_storage) storage.fill(0);
    default_state.heap_type = 0;
    default_state.resolved_initialize_critical_section = 0;
    default_fls_index = -1;
  }
  dependencies = kDefaultDependencies;
}

std::int32_t* autodll_fls_index_fallback_storage() noexcept {
  return &default_fls_index;
}

std::int32_t& resolve_autodll_lock_fls_index(
    std::int32_t* configured) noexcept {
  return fls_index_value(configured);
}

std::uint32_t __stdcall initialize_autodll_critical_section_without_spin(
    void* section, std::uint32_t) noexcept {
  ::InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
  return 1U;
}

std::uint32_t __cdecl initialize_autodll_lock_slot(
    std::uint32_t index) noexcept {
  auto& entry = lock_entry(dependencies.state, index);
  if (entry.section != nullptr) return 1;

  auto* allocation = static_cast<AutoDllLockStorage*>(
      dependencies.allocate_lock_storage(sizeof(AutoDllLockStorage)));
  if (allocation == nullptr) {
    *dependencies.get_last_error() = 12;
    return 0;
  }

  acquire_autodll_lock(10);
  std::uint32_t result = 1;
  if (entry.section != nullptr) {
    dependencies.free_lock_storage(allocation);
  } else if (dependencies.initialize_critical_section(
                 allocation->bytes, 0xFA0U) == 0) {
    dependencies.free_lock_storage(allocation);
    *dependencies.get_last_error() = 12;
    dependencies.unwind_lock_initialization(-1, allocation);
    return 0;
  } else {
    entry.section = allocation->bytes;
  }
  release_autodll_lock(10);
  return result;
}

void __cdecl acquire_autodll_lock(std::uint32_t index) noexcept {
  auto& entry = lock_entry(dependencies.state, index);
  if (entry.section == nullptr && initialize_autodll_lock_slot(index) == 0) {
    dependencies.invalid_parameter(17);
  }
  dependencies.enter_critical_section(entry.section);
}

void acquire_autodll_lock_8() noexcept {
  acquire_autodll_lock(8);
}

void __cdecl release_autodll_lock(std::uint32_t index) noexcept {
  dependencies.leave_critical_section(
      lock_entry(dependencies.state, index).section);
}

std::uint32_t __stdcall
initialize_autodll_critical_section_and_spin_count(
    void* section, std::uint32_t spin_count) noexcept {
  constexpr char kKernel32DllName[] = "kernel32.dll";
  constexpr char kInitializeName[] =
      "InitializeCriticalSectionAndSpinCount";
  constexpr std::uint32_t kNoMemory = 0xC0000017U;

  auto& resolved = initialize_critical_section_cache(dependencies.state);
  if (resolved == 0U) {
    if (heap_type_value(dependencies.state) != 1U) {
      const auto module = dependencies.get_module_handle(kKernel32DllName);
      if (module != 0U) {
        resolved = dependencies.get_proc_address(module, kInitializeName);
      }
    }
    if (resolved == 0U) {
      resolved = reinterpret_cast<std::uintptr_t>(
          dependencies.initialize_critical_section_without_spin);
    }
  }

  const auto function =
      reinterpret_cast<AutoDllInitializeCriticalSectionAndSpinEntry>(resolved);
  __try {
    return function(section, spin_count);
  } __except (GetExceptionCode() == kNoMemory
                  ? EXCEPTION_EXECUTE_HANDLER
                  : EXCEPTION_CONTINUE_SEARCH) {
    dependencies.set_last_error(8U);
    return 0U;
  }
}

std::uint32_t initialize_autodll_lock_table() noexcept {
  auto& state = *dependencies.state;
  std::size_t storage_index = 0;
  for (std::size_t index = 0; index < state.entries.size(); ++index) {
    auto& entry = lock_entry(&state, index);
    if (entry.flags != 1) continue;
    entry.section = lock_storage(&state, storage_index++);
    if (dependencies.initialize_critical_section(entry.section, 0xFA0U) == 0) {
      entry.section = nullptr;
      return 0;
    }
  }
  return 1;
}

void destroy_autodll_lock_table() noexcept {
  auto& state = *dependencies.state;
  for (std::size_t index = 0; index < state.entries.size(); ++index) {
    auto& entry = lock_entry(&state, index);
    if (entry.section == nullptr || entry.flags == 1) continue;
    dependencies.delete_critical_section(entry.section);
    dependencies.free_lock_storage(entry.section);
    entry.section = nullptr;
  }
  for (std::size_t index = 0; index < state.entries.size(); ++index) {
    auto& entry = lock_entry(&state, index);
    if (entry.section == nullptr || entry.flags != 1) continue;
    dependencies.delete_critical_section(entry.section);
  }
}

void terminate_autodll_thread_state() noexcept {
  auto& fls_index = fls_index_value(dependencies.fls_index);
  const auto index = fls_index;
  if (index != -1) {
    dependencies.free_fls(static_cast<std::uint32_t>(index));
    fls_index = -1;
  }
  destroy_autodll_lock_table();
}

void unwind_autodll_local_frame(void* target_frame) noexcept {
  dependencies.rtl_unwind(target_frame, dependencies.local_unwind_continuation,
                           nullptr, nullptr);
}

void release_autodll_lock_8() noexcept {
  release_autodll_lock(8);
}

void release_autodll_lock_13() noexcept {
  release_autodll_lock(13);
}

void release_autodll_lock_12() noexcept {
  release_autodll_lock(12);
}

void release_autodll_lock_4_variant_a() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_b() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_10() noexcept {
  release_autodll_lock(10);
}

void release_autodll_lock_8_variant_b() noexcept {
  release_autodll_lock(8);
}

void release_autodll_lock_12_variant_b() noexcept {
  release_autodll_lock(12);
}

void release_autodll_lock_13_variant_b() noexcept {
  release_autodll_lock(13);
}

void release_autodll_lock_4_variant_c() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_d() noexcept {
  release_autodll_lock(4);
}

void release_autodll_lock_4_variant_e() noexcept {
  release_autodll_lock(4);
}

void __cdecl autodll_dummy_export() noexcept {}

void __stdcall autodll_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  if (dependencies.rtl_unwind != nullptr) {
    dependencies.rtl_unwind(target_frame, target_ip, exception_record,
                             return_value);
  }
}

}  // namespace caocao::native
