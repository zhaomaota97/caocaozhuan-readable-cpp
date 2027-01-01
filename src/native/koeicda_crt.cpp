#include <caocao/native/koeicda_crt.hpp>

#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <mutex>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

void sync_runtime_heap_state() noexcept {
  if (native_image_is_mapped()) return;
  auto& crt = koeicda_crt_dependencies();
  auto& runtime = koeicda_runtime_dependencies();
  runtime.runtime_heap = crt.heap_handle;
  runtime.runtime_heap_mode = crt.heap_mode;
  runtime.small_blocks = {
      crt.small_block_heap.region_count,
      static_cast<const std::uint8_t*>(crt.small_block_heap.allocation)};
}

constexpr int kFileIoLock = 8;
constexpr int kLock12 = 12;
constexpr int kLock13 = 13;
constexpr int kHeapLock = 4;
constexpr std::uintptr_t kThreadInitializerPreferredAddress = 0x10008070U;
constexpr std::uint32_t kInitialRandomSeed = 1U;
constexpr std::size_t kDefaultLockCount = 16U;
constexpr std::size_t kCriticalSectionCount = 36U;
constexpr char kKernel32DllName[] = {
    'k', 'e', 'r', 'n', 'e', 'l', '3', '2', '.', 'd', 'l', 'l', 0};
constexpr char kInitializeCriticalSectionAndSpinCountName[] = {
    'I', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'C', 'r', 'i', 't',
    'i', 'c', 'a', 'l', 'S', 'e', 'c', 't', 'i', 'o', 'n', 'A', 'n', 'd',
    'S', 'p', 'i', 'n', 'C', 'o', 'u', 'n', 't', 0};
constexpr std::size_t kThreadErrorOffset = 8U;

std::array<std::recursive_mutex, kDefaultLockCount> default_locks;
void __cdecl default_lock(int lock_number) noexcept {
  default_locks[static_cast<std::size_t>(lock_number)].lock();
}

void __cdecl default_unlock(int lock_number) noexcept {
  default_locks[static_cast<std::size_t>(lock_number)].unlock();
}

void __cdecl default_exit(
    int code, int terminate_quickly, int) noexcept {
  std::fprintf(stderr, "koeicda-exit path=default code=%d quick=%d\n",
               code, terminate_quickly);
  std::fflush(stderr);
  if (terminate_quickly != 0) {
    std::_Exit(code);
  }
  std::exit(code);
}

KoeicdaThreadData* __cdecl default_get_thread_data() noexcept {
  return get_thread_data_record();
}

void __stdcall default_leave_critical_section(void* section) noexcept {
  ::LeaveCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

void* __cdecl default_load_runtime_module(const char* name) noexcept {
  return ::GetModuleHandleA(name);
}

void* __cdecl default_resolve_runtime_procedure(
    void* module, const char* name) noexcept {
  return reinterpret_cast<void*>(::GetProcAddress(
      static_cast<HMODULE>(module), name));
}

void __stdcall default_process_exit(int code) noexcept {
  std::fprintf(stderr, "koeicda-exit path=process code=%d\n", code);
  std::fflush(stderr);
  std::_Exit(code);
}

void* __cdecl default_heap_allocate(
    void* heap, std::uint32_t flags, std::size_t size) noexcept {
  return ::HeapAlloc(static_cast<HANDLE>(heap), flags, size);
}

void* __cdecl default_heap_reallocate(
    void* heap, std::uint32_t flags, void* memory,
    std::size_t size) noexcept {
  return ::HeapReAlloc(static_cast<HANDLE>(heap), flags, memory, size);
}

void* __cdecl default_virtual_allocate(
    void*, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  return ::VirtualAlloc(
      nullptr, size, allocation_type, protection);
}

void __cdecl default_preinitializer(int) noexcept {}

void __cdecl default_register_initializer_terminator(
    KoeicdaCrtTerminator finalizer) noexcept {
  (void)register_exit_handler(
      reinterpret_cast<KoeicdaExitHandler>(finalizer));
}

void __stdcall default_tls_free(std::uint32_t index) noexcept {
  ::TlsFree(index);
}

void __cdecl default_delete_thread_locks() noexcept {
  delete_crt_locks();
}

void* __stdcall default_tls_get(std::uint32_t index) noexcept {
  return ::TlsGetValue(index);
}

int __stdcall default_tls_set(std::uint32_t index, void* value) noexcept {
  return ::TlsSetValue(index, value);
}

void* __cdecl default_calloc_memory(
    std::uint32_t count, std::uint32_t size) noexcept {
  return koeicda_calloc(count, size);
}

void* __cdecl default_allocate_memory(std::uint32_t size) noexcept {
  return koeicda_heap_alloc(size);
}

std::uint32_t __stdcall default_get_last_error() noexcept {
  return ::GetLastError();
}

void __stdcall default_set_last_error(std::uint32_t error) noexcept {
  ::SetLastError(error);
}

std::uint32_t __stdcall default_get_current_thread_id() noexcept {
  return ::GetCurrentThreadId();
}

int __stdcall default_initialize_critical_section(
    void* section, std::uint32_t spin_count) noexcept {
  return ::InitializeCriticalSectionAndSpinCount(
      static_cast<LPCRITICAL_SECTION>(section), spin_count);
}

void __stdcall default_initialize_critical_section_without_spin(
    void* section) noexcept {
  ::InitializeCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

void __stdcall default_enter_critical_section(void* section) noexcept {
  ::EnterCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

void __cdecl default_free_memory(void* pointer) noexcept {
  koeicda_free(pointer);
}

void __stdcall default_free_thread_data(void* pointer) noexcept {
  koeicda_free(pointer);
}

void __stdcall default_delete_critical_section(void* section) noexcept {
  ::DeleteCriticalSection(static_cast<LPCRITICAL_SECTION>(section));
}

void* __stdcall default_create_heap(
    std::uint32_t exclusive, std::size_t reserve,
    std::size_t commit) noexcept {
  return ::HeapCreate(exclusive, reserve, commit);
}

int __stdcall default_destroy_heap(void* heap) noexcept {
  return ::HeapDestroy(static_cast<HANDLE>(heap));
}

int __stdcall default_virtual_free(
    void* address, std::size_t size, std::uint32_t free_type) noexcept {
  return ::VirtualFree(address, size, free_type);
}

int __stdcall default_free_heap(
    void* heap, std::uint32_t flags, void* pointer) noexcept {
  return ::HeapFree(static_cast<HANDLE>(heap), flags, pointer);
}

std::uint32_t __cdecl default_select_heap_type() noexcept {
  OSVERSIONINFOA version{};
  version.dwOSVersionInfoSize = sizeof(version);
#pragma warning(push)
#pragma warning(disable : 4996)
  const bool available = ::GetVersionExA(&version) != 0;
#pragma warning(pop)
  return available && version.dwPlatformId == VER_PLATFORM_WIN32_NT &&
                 version.dwMajorVersion > 4U
             ? 1U
             : 3U;
}

std::uint32_t __stdcall default_tls_alloc() noexcept {
  return ::TlsAlloc();
}

void* __cdecl default_find_small_block(std::uint32_t address) noexcept {
  return find_small_block_containing(address);
}

void __cdecl default_free_small_block(void* block, void* memory) noexcept {
  release_small_block(block, memory);
}

void* __cdecl default_allocate_small_block(std::uint32_t size) noexcept {
  return allocate_koeicda_small_block(size);
}

const KoeicdaCrtDependencies kDefaultDependencies = {
    &default_lock,
    &default_unlock,
    &default_exit,
    &default_get_thread_data,
    &default_leave_critical_section,
    &write_runtime_message,
    &display_runtime_banner,
    &default_load_runtime_module,
    &default_resolve_runtime_procedure,
    &default_process_exit,
    &default_heap_allocate,
    &default_heap_reallocate,
    &default_virtual_allocate,
    nullptr,
    &update_locale_information_locked,
    {},
    &default_preinitializer,
    {nullptr, &initialize_onexit_storage,
     &initialize_multibyte_table_initializer},
    &default_register_initializer_terminator,
    {nullptr, &initialize_security_cookie},
    0xFFFFFFFFU,
    &default_tls_free,
    &default_delete_thread_locks,
    &default_tls_get,
    &default_tls_set,
    &default_calloc_memory,
    &default_allocate_memory,
    &default_get_last_error,
    &default_set_last_error,
    &default_get_current_thread_id,
    &default_initialize_critical_section,
    &default_initialize_critical_section_without_spin,
    nullptr,
    &default_initialize_critical_section,
    &default_enter_critical_section,
    &default_free_thread_data,
    &default_delete_critical_section,
    &default_free_memory,
    {},
    &default_create_heap,
    &default_destroy_heap,
    &default_virtual_free,
    &default_free_heap,
    &default_select_heap_type,
    &default_tls_alloc,
    &default_find_small_block,
    &default_free_small_block,
    &default_allocate_small_block,
    0,
    {},
    {},
    nullptr,
    nullptr,
    nullptr,
};

KoeicdaCrtDependencies dependencies = kDefaultDependencies;

std::uint32_t load_word(const void* address) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_word(void* address, std::uint32_t value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint8_t* load_pointer(const void* address) noexcept {
  std::uint8_t* value = nullptr;
  std::memcpy(&value, address, sizeof(value));
  return value;
}

void store_pointer(void* address, const void* value) noexcept {
  std::memcpy(address, &value, sizeof(value));
}

std::uint32_t small_block_class(std::uint32_t size) noexcept {
  const auto index = static_cast<std::uint32_t>(
      (static_cast<std::int32_t>(size) >> 4) - 1);
  return index < 0x3FU ? index : 0x3FU;
}

std::uint32_t* small_block_group_bitmap(
    std::uint8_t* descriptor, std::uint32_t group_index,
    std::uint32_t block_class) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      descriptor + (block_class < 0x20U ? 0x44U : 0xC4U) +
      group_index * sizeof(std::uint32_t));
}

std::uint32_t* small_block_region_bitmap(
    std::uint8_t* region_entry, std::uint32_t block_class) noexcept {
  return reinterpret_cast<std::uint32_t*>(
      region_entry + (block_class < 0x20U ? 0U : 4U));
}

void remove_small_block_from_class(
    std::uint8_t* region_entry, std::uint8_t* descriptor,
    std::uint32_t group_index, std::uint8_t* group,
    std::uint8_t* block, std::uint32_t size) noexcept {
  const auto block_class = small_block_class(size);
  if (load_pointer(block + 4) == load_pointer(block + 8)) {
    const auto mask = 0x80000000U >> block_class;
    auto* const group_bitmap =
        small_block_group_bitmap(descriptor, group_index, block_class);
    store_word(group_bitmap, load_word(group_bitmap) & ~mask);

    auto* const count = descriptor + 4U + block_class;
    const auto previous_count = *count;
    const auto remaining_count = static_cast<std::uint8_t>(previous_count - 1U);
    *count = remaining_count;
    if (remaining_count == 0) {
      auto* const region_bitmap =
          small_block_region_bitmap(region_entry, block_class);
      store_word(region_bitmap, load_word(region_bitmap) & ~mask);
    }
  }

  auto* const previous = load_pointer(block + 4);
  auto* const next = load_pointer(block + 8);
  store_pointer(previous + 8, next);
  store_pointer(next + 4, previous);
  (void)group;
}

void insert_small_block_into_class(
    std::uint8_t* region_entry, std::uint8_t* descriptor,
    std::uint32_t group_index, std::uint8_t* group,
    std::uint8_t* block, std::uint32_t size) noexcept {
  const auto block_class = small_block_class(size);
  auto* const head = group + block_class * 8U;
  auto* const previous_first = load_pointer(head + 4);
  store_pointer(block + 8, head);
  store_pointer(block + 4, previous_first);
  store_pointer(head + 4, block);
  store_pointer(previous_first + 8, block);

  if (load_pointer(block + 4) == load_pointer(block + 8)) {
    const auto mask = 0x80000000U >> block_class;
    auto* const count = descriptor + 4U + block_class;
    const auto previous_count = *count;
    *count = static_cast<std::uint8_t>(previous_count + 1U);
    if (previous_count == 0) {
      auto* const region_bitmap =
          small_block_region_bitmap(region_entry, block_class);
      store_word(region_bitmap, load_word(region_bitmap) | mask);
    }
    auto* const group_bitmap =
        small_block_group_bitmap(descriptor, group_index, block_class);
    store_word(group_bitmap, load_word(group_bitmap) | mask);
  }
}

void release_lock(int lock_number) noexcept {
  dependencies.unlock(lock_number);
}

void*& heap_handle_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(
        koeicda_native_address(0x10009000U));
  }
  return dependencies.heap_handle;
}

std::uint32_t& heap_mode_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(0x10009004U));
  }
  return dependencies.heap_mode;
}

KoeicdaSmallBlockHeapState& small_block_heap_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaSmallBlockHeapState*>(
        koeicda_native_address(0x10008DB0U));
  }
  return dependencies.small_block_heap;
}

std::array<KoeicdaCrtLockSlot, 36>& lock_table_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<KoeicdaCrtLockSlot, 36>*>(
        koeicda_native_address(0x10008190U));
  }
  return dependencies.lock_table;
}

KoeicdaCrtLockStorage& lock_storage_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaCrtLockStorage*>(
        koeicda_native_address(0x10008A88U));
  }
  return dependencies.lock_storage;
}

std::array<void*, 64>& io_blocks_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<void*, 64>*>(
        koeicda_native_address(0x10009020U));
  }
  return dependencies.io_blocks;
}

KoeicdaInitializeCriticalSectionEntry&
resolved_initialize_critical_section_entry() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaInitializeCriticalSectionEntry*>(
        koeicda_native_address(0x10008BF0U));
  }
  return dependencies.resolved_initialize_critical_section;
}

}  // namespace

KoeicdaCrtDependencies& koeicda_crt_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_crt_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  reset_exception_validation_state();
}

std::array<void*, 64>& koeicda_crt_io_blocks_fallback() noexcept {
  return dependencies.io_blocks;
}

std::uint32_t& resolve_koeicda_crt_tls_index(
    std::uint32_t* configured) noexcept {
  if (configured == &dependencies.tls_index && native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(0x10008038U));
  }
  return *configured;
}

void*& resolve_koeicda_crt_heap_handle(void** configured) noexcept {
  if (configured == &dependencies.heap_handle &&
      native_image_is_mapped()) {
    return heap_handle_state();
  }
  return *configured;
}

std::uint32_t& resolve_koeicda_crt_heap_mode(
    std::uint32_t* configured) noexcept {
  if (configured == &dependencies.heap_mode &&
      native_image_is_mapped()) {
    return heap_mode_state();
  }
  return *configured;
}

std::uint32_t& resolve_koeicda_crt_small_block_region_size(
    std::uint32_t* configured) noexcept {
  if (configured == &dependencies.small_block_heap.region_size &&
      native_image_is_mapped()) {
    return small_block_heap_state().region_size;
  }
  return *configured;
}

KoeicdaTlsGetEntry& koeicda_crt_tls_get_entry() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaTlsGetEntry*>(
        koeicda_native_address(0x10008968U));
  }
  return dependencies.tls_get;
}

KoeicdaTlsSetEntry& koeicda_crt_tls_set_entry() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaTlsSetEntry*>(
        koeicda_native_address(0x1000896CU));
  }
  return dependencies.tls_set;
}

KoeicdaTlsFreeEntry& koeicda_crt_tls_free_entry() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaTlsFreeEntry*>(
        koeicda_native_address(0x10008970U));
  }
  return dependencies.tls_free;
}

// 0x1000144E: lock(8); the entry has no parameters and returns void.
void __cdecl acquire_file_io_lock() noexcept {
  dependencies.lock(kFileIoLock);
}

// 0x10001457: unlock(8); the entry has no parameters and returns void.
void __cdecl release_file_io_lock() noexcept {
  release_lock(kFileIoLock);
}

// 0x100015A5: doexit(code, 1, 0).
void __cdecl exit_with_code(int code) noexcept {
  dependencies.exit(code, 1, 0);
}

// 0x100015B6: doexit(0, 0, 1).
void __cdecl close_runtime_and_exit() noexcept {
  dependencies.exit(0, 0, 1);
}

// 0x100015EB: overwrite the initializer at +0x54 and the random seed at +0x14.
void __cdecl initialize_thread_data(KoeicdaThreadData* data) noexcept {
  data->initializer_address = static_cast<std::uint32_t>(
      koeicda_native_address(kThreadInitializerPreferredAddress));
  data->random_seed = kInitialRandomSeed;
}

// Seven distinct native entry points share the same unlock(4) behavior.
void __cdecl release_crt_lock_13() noexcept {
  release_lock(kLock13);
}

void __cdecl release_crt_lock_12() noexcept {
  release_lock(kLock12);
}

void __cdecl release_heap_lock_after_free() noexcept {
  release_lock(kHeapLock);
}

void __cdecl release_heap_lock_after_calloc() noexcept {
  release_lock(kHeapLock);
}

void __cdecl release_heap_lock_after_malloc() noexcept {
  release_lock(kHeapLock);
}

void __cdecl release_heap_lock_after_reallocation() noexcept {
  release_lock(kHeapLock);
}

void __cdecl release_heap_lock_after_reallocation_commit() noexcept {
  release_lock(kHeapLock);
}

// 0x100046F3: resolve the current CRT per-thread record and return its errno
// field at offset 8 without reading or modifying any other field.
std::uint32_t* __cdecl thread_error_number() noexcept {
  auto* data = dependencies.get_thread_data();
  auto* bytes = reinterpret_cast<std::uint8_t*>(data);
  return reinterpret_cast<std::uint32_t*>(bytes + kThreadErrorOffset);
}

// 0x100027CB: unlock(10) through the lock-unlock entry.
void __cdecl release_crt_lock_10_alias() noexcept {
  dependencies.unlock(10);
}

// 0x1000271F reads the pointer paired with index at the fixed lock table and
// forwards it unchanged to LeaveCriticalSection.
void __cdecl release_indexed_critical_section(int index) noexcept {
  dependencies.leave_critical_section(
      lock_table_state()[static_cast<std::size_t>(index)].critical_section);
}

// 0x10001460 walks [begin,end) pointer by pointer, invoking only non-null
// terminator entries with no arguments.
void __cdecl call_crt_terminators(
    KoeicdaCrtTerminator* begin, KoeicdaCrtTerminator* end) noexcept {
  while (begin < end) {
    const auto terminator = *begin;
    if (terminator != nullptr) terminator();
    ++begin;
  }
}

// 0x10002AC3 maps the four ANSI code pages selected by the native table and
// returns zero for every other value.
std::uint32_t __cdecl code_page_to_locale_id(std::uint32_t code_page) noexcept {
  switch (code_page) {
    case 0x3A4U:
      return 0x411U;
    case 0x3A8U:
      return 0x804U;
    case 0x3B5U:
      return 0x412U;
    case 0x3B6U:
      return 0x404U;
    default:
      return 0;
  }
}

// 0x100013EB emits the fatal-error banner for the same two mode combinations
// as the banner helper, writes the diagnostic and exits through _exit(0xFF).
void __cdecl terminate_with_runtime_error(int message) noexcept {
  dependencies.display_banner();
  dependencies.message_write(static_cast<std::uint32_t>(message));
  exit_with_code(0xFF);
}

// 0x1000141E looks up mscoree.dll and CorExitProcess, forwards the status when
// both are present, then always transfers to the process-exit dependency.
void __cdecl exit_process_through_runtime(int code) noexcept {
  std::fprintf(stderr, "koeicda-exit path=runtime code=%d\n", code);
  std::fflush(stderr);
  auto* module = dependencies.load_runtime_module("mscoree.dll");
  if (module != nullptr) {
    const auto cor_exit_process = reinterpret_cast<KoeicdaProcessExitEntry>(
        dependencies.resolve_runtime_procedure(module, "CorExitProcess"));
    if (cor_exit_process != nullptr) {
      cor_exit_process(code);
    }
  }
  dependencies.exit_process(code);
}

// 0x10002A88 locks locale state 12 for the complete update and always releases
// the lock while preserving the update result.
void* __cdecl update_locale_information() noexcept {
  dependencies.lock(kLock12);
  auto* result = dependencies.update_locale_locked();
  dependencies.unlock(kLock12);
  return result;
}

// 0x100029C7 swaps a non-default thread locale back to the process default.
// Each level is decremented before the corresponding default level is
// incremented. The +0x4C time reference and +0x50 owned time allocation are
// deliberately separate; only the former is touched on this update path.
KoeicdaLocaleInfo* __cdecl update_locale_information_locked() noexcept {
  KoeicdaThreadData* thread = dependencies.get_thread_data();
  auto* info = static_cast<KoeicdaLocaleInfo*>(thread->locale_information);
  const auto defaults = koeicda_locale_defaults();
  auto* default_info = static_cast<KoeicdaLocaleInfo*>(
      const_cast<void*>(defaults.thread));
  if (info == default_info) return info;

  if (info != nullptr) {
    --info->reference_count;
    if (info->marker != nullptr) --*info->marker;
    if (info->monetary != nullptr) {
      --*reinterpret_cast<std::uint32_t*>(info->monetary);
    }
    if (info->numeric != nullptr) {
      --*reinterpret_cast<std::uint32_t*>(info->numeric);
    }
    if (info->category != nullptr) {
      --*reinterpret_cast<std::uint32_t*>(info->category);
    }
    --info->time_reference->reference_marker;
  }

  thread->locale_information = default_info;
  ++default_info->reference_count;
  if (default_info->marker != nullptr) ++*default_info->marker;
  if (default_info->monetary != nullptr) {
    ++*reinterpret_cast<std::uint32_t*>(default_info->monetary);
  }
  if (default_info->numeric != nullptr) {
    ++*reinterpret_cast<std::uint32_t*>(default_info->numeric);
  }
  if (default_info->category != nullptr) {
    ++*reinterpret_cast<std::uint32_t*>(default_info->category);
  }
  ++default_info->time_reference->reference_marker;

  if (info != nullptr && info->reference_count == 0 &&
      info != defaults.static_thread) {
    release_locale_information(info);
  }
  return default_info;
}

// 0x10002FA5 allocates a 0x140-byte descriptor and initializes the fixed
// small-block heap fields only when the allocation succeeds.
std::uint32_t __cdecl initialize_small_block_heap(
    std::uint32_t region_size) noexcept {
  auto& heap = small_block_heap_state();
  heap.allocation = dependencies.heap_allocate(
      heap_handle_state(), 0, 0x140);
  if (heap.allocation == nullptr) {
    return 0;
  }
  heap.first_group = nullptr;
  heap.region_count = 0;
  heap.current_group = heap.allocation;
  heap.region_size = region_size;
  heap.group_capacity = 0x10;
  sync_runtime_heap_state();
  return 1;
}

// 0x10003330 appends one small-block region. A full region table is first
// enlarged by sixteen entries; descriptor or virtual-allocation failure leaves
// the region count unchanged and releases any descriptor already allocated.
void* __cdecl allocate_small_block_region() noexcept {
  auto& heap = small_block_heap_state();
  if (heap.region_count == heap.group_capacity) {
    const std::uint32_t size =
        (heap.group_capacity * 5U + 0x50U) * 4U;
    auto* allocation = static_cast<std::uint8_t*>(
        dependencies.heap_reallocate(
            heap_handle_state(), 0, heap.allocation, size));
    if (allocation == nullptr) return nullptr;
    heap.group_capacity += 0x10U;
    heap.allocation = allocation;
    sync_runtime_heap_state();
  }

  const auto entry_offset = heap.region_count * 0x14U;
  auto* entry = static_cast<std::uint8_t*>(heap.allocation) + entry_offset;
  auto* descriptor = dependencies.heap_allocate(
      heap_handle_state(), 8, 0x41C4);
  std::memcpy(entry + 0x10, &descriptor, sizeof(descriptor));
  if (descriptor == nullptr) return nullptr;

  auto* region = dependencies.virtual_allocate(
      nullptr, 0x100000, 0x2000, 4);
  std::memcpy(entry + 0x0C, &region, sizeof(region));
  if (region == nullptr) {
    dependencies.free_heap(heap_handle_state(), 0, descriptor);
    return nullptr;
  }

  const std::uint32_t missing = 0xFFFFFFFFU;
  std::memcpy(entry + 8, &missing, sizeof(missing));
  std::memset(entry, 0, 8);
  ++heap.region_count;
  std::memcpy(descriptor, &missing, sizeof(missing));
  sync_runtime_heap_state();
  return entry;
}

// 0x100033E7 creates one 32 KiB group inside an existing 1 MiB region. The
// signed decommit bitmap scan continues only while the shifted bitmap remains
// nonnegative. A valid call has the high bit set and therefore selects group
// zero. The selected group's list metadata is initialized before the commit
// attempt and remains changed even when VirtualAlloc fails.
int __cdecl allocate_small_block_group(void* region_entry_pointer) noexcept {
  auto* region_entry = static_cast<std::uint8_t*>(region_entry_pointer);
  auto* descriptor = load_pointer(region_entry + 0x10);
  auto* region_base = load_pointer(region_entry + 0x0C);
  auto decommit_bits = load_word(region_entry + 8);
  std::uint32_t group_index = 0;
  while (static_cast<std::int32_t>(decommit_bits) >= 0) {
    ++group_index;
    decommit_bits <<= 1;
  }

  auto* const group =
      descriptor + 0x144U + group_index * 0x204U;
  for (std::uint32_t block_class = 0; block_class < 0x3FU; ++block_class) {
    auto* const head = group + block_class * 8U;
    store_pointer(head + 4, head);
    store_pointer(head + 8, head);
  }

  auto* const commit_address = region_base + group_index * 0x8000U;
  if (dependencies.virtual_allocate(
          commit_address, 0x8000U, 0x1000U, 4U) == nullptr) {
    return -1;
  }

  for (std::uint32_t page_index = 0; page_index < 8; ++page_index) {
    auto* const page = commit_address + 0x10U + page_index * 0x1000U;
    store_word(page - 8U, 0xFFFFFFFFU);
    store_word(page + 0xFECU, 0xFFFFFFFFU);
    store_pointer(page, page + 0xFFCU);
    store_word(page - 4U, 0xFF0U);
    store_pointer(page + 4U, page - 0x1004U);
    store_word(page + 0xFE8U, 0xFF0U);
  }

  auto* const sentinel = group + 0x1F8U;
  store_pointer(sentinel + 4U, commit_address + 0x0CU);
  store_pointer(commit_address + 0x14U, sentinel);
  store_pointer(sentinel + 8U, commit_address + 0x700CU);
  store_pointer(commit_address + 0x7010U, sentinel);

  store_word(descriptor + 0x44U + group_index * 4U, 0);
  store_word(descriptor + 0xC4U + group_index * 4U, 1);
  auto* const committed_group_count = descriptor + 0x43U;
  const auto previous_committed_groups = *committed_group_count;
  *committed_group_count =
      static_cast<std::uint8_t>(previous_committed_groups + 1U);
  if (previous_committed_groups == 0) {
    store_word(region_entry + 4U, load_word(region_entry + 4U) | 1U);
  }
  const auto group_mask = 0x80000000U >> (group_index & 0x1FU);
  store_word(region_entry + 8U,
             load_word(region_entry + 8U) & ~group_mask);
  return static_cast<int>(group_index);
}

// 0x100034ED resizes one allocated small block in place. Growing can absorb a
// single following free block; shrinking splits the tail and merges that tail
// with the following free block when possible. Every touched free block keeps
// its size-class list, descriptor bitmaps and group-level count synchronized.
int __cdecl resize_small_block(
    void* region_entry_pointer, void* allocation_pointer,
    std::uint32_t requested_size) noexcept {
  auto* region_entry = static_cast<std::uint8_t*>(region_entry_pointer);
  auto* allocation = static_cast<std::uint8_t*>(allocation_pointer);
  auto* descriptor = load_pointer(region_entry + 0x10);
  auto* region_base = load_pointer(region_entry + 0x0C);
  const auto group_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(allocation) -
       reinterpret_cast<std::uintptr_t>(region_base)) >> 15);
  auto* const group =
      descriptor + 0x144U + group_index * 0x204U;
  const auto requested_block_size = (requested_size + 0x17U) & ~0x0FU;
  auto* const header = allocation - 4U;
  const auto previous_block_size = load_word(header) - 1U;
  auto* const following = header + previous_block_size;
  const auto following_size = load_word(following);

  if (previous_block_size < requested_block_size) {
    if ((following_size & 1U) != 0 ||
        static_cast<std::int32_t>(following_size + previous_block_size) <
            static_cast<std::int32_t>(requested_block_size)) {
      return 0;
    }
    remove_small_block_from_class(
        region_entry, descriptor, group_index, group, following,
        following_size);
    const auto remainder =
        following_size + (previous_block_size - requested_block_size);
    if (static_cast<std::int32_t>(remainder) > 0) {
      auto* const split = header + requested_block_size;
      insert_small_block_into_class(
          region_entry, descriptor, group_index, group, split, remainder);
      store_word(split, remainder);
      store_word(split + remainder - 4U, remainder);
    }
    store_word(header, requested_block_size + 1U);
    store_word(header + requested_block_size - 4U,
               requested_block_size + 1U);
    return 1;
  }

  if (requested_block_size < previous_block_size) {
    auto remainder = previous_block_size - requested_block_size;
    store_word(header, requested_block_size + 1U);
    auto* split = header + requested_block_size;
    store_word(split - 4U, requested_block_size + 1U);
    if ((following_size & 1U) == 0) {
      remove_small_block_from_class(
          region_entry, descriptor, group_index, group, following,
          following_size);
      remainder += following_size;
    }
    insert_small_block_into_class(
        region_entry, descriptor, group_index, group, split, remainder);
    store_word(split, remainder);
    store_word(split + remainder - 4U, remainder);
  }
  return 1;
}

// 0x100037CC chooses the first region with a suitable size class, preferring
// the cached current region and then regions before it. When none exists, it
// scans every region for a decommitted group before growing the region table.
// The selected free node is unlinked only when its remainder moves to another
// class; otherwise the node is resized in place and its tail becomes the
// allocation. All bitmaps and descriptor class counts are updated atomically
// with the doubly linked size-class list.
void* __cdecl allocate_koeicda_small_block(std::uint32_t size) noexcept {
  auto& heap = small_block_heap_state();
  const std::uint32_t aligned_size = (size + 0x17U) & 0xFFFFFFF0U;
  const auto requested_class = static_cast<std::int32_t>(
      static_cast<std::int32_t>(size + 0x17U) >> 4) - 1;

  std::uint32_t low_mask = 0;
  std::uint32_t high_mask = 0;
  if (requested_class < 0x20) {
    low_mask = 0xFFFFFFFFU >> (requested_class & 0x1F);
    high_mask = 0xFFFFFFFFU;
  } else {
    low_mask = 0;
    high_mask = 0xFFFFFFFFU >> ((requested_class - 0x20) & 0x1F);
  }

  auto* const table = static_cast<std::uint8_t*>(heap.allocation);
  auto* const end = table + heap.region_count * 0x14U;
  auto* const cached = static_cast<std::uint8_t*>(heap.current_group);
  const auto has_class = [low_mask, high_mask](const std::uint8_t* entry) {
    return (load_word(entry + 4U) & high_mask) != 0 ||
           (load_word(entry) & low_mask) != 0;
  };

  auto* selected = cached;
  while (selected < end && !has_class(selected)) selected += 0x14U;
  if (selected == end) {
    auto* scan = table;
    while (scan < cached && !has_class(scan)) scan += 0x14U;
    if (scan != cached) {
      selected = scan;
    } else {
      scan = table;
      while (scan < end && load_word(scan + 8U) == 0) scan += 0x14U;
      selected = scan;
      if (selected == end) {
        selected = static_cast<std::uint8_t*>(allocate_small_block_region());
        if (selected == nullptr) return nullptr;
      }

      const auto group_index = allocate_small_block_group(selected);
      store_word(load_pointer(selected + 0x10U), group_index);
      if (load_word(load_pointer(selected + 0x10U)) == 0xFFFFFFFFU) {
        return nullptr;
      }
    }
  }

  heap.current_group = selected;
  auto* const descriptor = load_pointer(selected + 0x10U);
  auto group_index = static_cast<std::int32_t>(load_word(descriptor));
  bool group_has_class = false;
  if (group_index != -1) {
    const auto group = static_cast<std::uint32_t>(group_index);
    group_has_class =
        ((load_word(descriptor + 0x44U + group * 4U) & low_mask) |
         (load_word(descriptor + 0xC4U + group * 4U) & high_mask)) != 0;
  }
  if (!group_has_class) {
    group_index = 0;
    while (((load_word(descriptor + 0x44U +
                         static_cast<std::uint32_t>(group_index) * 4U) &
              low_mask) |
            (load_word(descriptor + 0xC4U +
                       static_cast<std::uint32_t>(group_index) * 4U) &
             high_mask)) == 0) {
      ++group_index;
    }
  }

  const auto selected_group = static_cast<std::uint32_t>(group_index);
  auto* const group =
      descriptor + 0x144U + selected_group * 0x204U;
  auto class_bits =
      load_word(descriptor + 0x44U + selected_group * 4U) & low_mask;
  std::uint32_t block_class = 0;
  if (class_bits == 0) {
    class_bits =
        load_word(descriptor + 0xC4U + selected_group * 4U) & high_mask;
    block_class = 0x20U;
  }
  while (static_cast<std::int32_t>(class_bits) >= 0) {
    class_bits <<= 1;
    ++block_class;
  }

  auto* const head = group + block_class * 8U;
  auto* free_block = load_pointer(head + 4U);
  const auto free_size = load_word(free_block);
  const auto remaining = static_cast<std::int32_t>(free_size - aligned_size);
  auto remainder_class = static_cast<std::int32_t>((remaining >> 4) - 1);
  if (remainder_class > 0x3F) remainder_class = 0x3F;

  if (static_cast<std::uint32_t>(remainder_class) != block_class) {
    remove_small_block_from_class(
        selected, descriptor, selected_group, group, free_block, free_size);
    if (remaining != 0) {
      insert_small_block_into_class(
          selected, descriptor, selected_group, group, free_block,
          static_cast<std::uint32_t>(remaining));
    }
  }

  if (remaining != 0) {
    store_word(free_block, static_cast<std::uint32_t>(remaining));
    store_word(free_block + remaining - 4,
               static_cast<std::uint32_t>(remaining));
  }

  auto* const allocation =
      free_block + static_cast<std::uint32_t>(remaining);
  store_word(allocation, aligned_size + 1U);
  store_word(allocation + aligned_size - 4U, aligned_size + 1U);

  const auto previous_group_count = load_word(group);
  store_word(group, previous_group_count + 1U);
  if (previous_group_count == 0 && selected == heap.first_group &&
      selected_group == heap.current_group_index) {
    heap.first_group = nullptr;
  }
  store_word(descriptor, selected_group);
  return allocation + 4U;
}

// 0x10003018 returns an allocation to a small-block region. The current block
// and both neighbors share one doubly linked size-class list. The release
// combines every adjacent free block, updates the group and region bitmaps,
// then decommits an emptied 32 KiB group and releases a fully empty region.
void __cdecl release_small_block(
    void* region_entry_pointer, void* memory_pointer) noexcept {
  auto& heap = small_block_heap_state();
  auto* region_entry = static_cast<std::uint8_t*>(region_entry_pointer);
  auto* memory = static_cast<std::uint8_t*>(memory_pointer);
  auto* descriptor = load_pointer(region_entry + 0x10);
  auto* region_base = load_pointer(region_entry + 0x0C);
  const auto group_index = static_cast<std::uint32_t>(
      (reinterpret_cast<std::uintptr_t>(memory) -
       reinterpret_cast<std::uintptr_t>(region_base)) >> 15);
  auto* const group =
      descriptor + 0x144U + group_index * 0x204U;
  auto* block = memory - 4;
  std::uint32_t block_size = load_word(block) - 1U;
  const auto previous_word = load_word(memory - 8);

  if ((block_size & 1U) == 0) {
    auto* const next = block + block_size;
    const auto next_size = load_word(next);
    if ((next_size & 1U) == 0) {
      remove_small_block_from_class(
          region_entry, descriptor, group_index, group, next, next_size);
      block_size += next_size;
    }
  }

  const auto next_class = small_block_class(block_size);
  const auto previous_is_allocated = (previous_word & 1U) != 0;
  const auto previous_class = previous_is_allocated
                                  ? next_class
                                  : small_block_class(previous_word);
  if (!previous_is_allocated) {
    block -= previous_word;
    block_size += previous_word;
    const auto merged_class = small_block_class(block_size);
    if (previous_class != merged_class) {
      remove_small_block_from_class(
          region_entry, descriptor, group_index, group, block,
          previous_word);
    }
  }
  const auto final_class = small_block_class(block_size);

  if (previous_is_allocated || previous_class != final_class) {
    insert_small_block_into_class(
        region_entry, descriptor, group_index, group, block, block_size);
  }

  store_word(block, block_size);
  store_word(block + block_size - 4, block_size);
  auto* const group_count = group;
  store_word(group_count, load_word(group_count) - 1U);
  if (load_word(group_count) == 0) {
    auto* const current_region =
        static_cast<std::uint8_t*>(heap.first_group);
    if (current_region != nullptr) {
      const auto current_index = heap.current_group_index;
      auto* const current_base = load_pointer(current_region + 0x0C);
      dependencies.virtual_free(
          current_base + current_index * 0x8000U, 0x8000U, 0x4000U);

      auto* const current_descriptor = load_pointer(current_region + 0x10);
      const auto group_mask = 0x80000000U >> current_index;
      store_word(current_region + 8,
                 load_word(current_region + 8) | group_mask);
      store_word(current_descriptor + 0xC4U +
                     current_index * sizeof(std::uint32_t),
                 0);
      auto* const committed_group_count = current_descriptor + 0x43;
      const auto previous_committed_groups = *committed_group_count;
      *committed_group_count =
          static_cast<std::uint8_t>(previous_committed_groups - 1U);
      if (*committed_group_count == 0) {
        store_word(current_region + 4, load_word(current_region + 4) & ~1U);
      }

      if (load_word(current_region + 8) == 0xFFFFFFFFU) {
        dependencies.virtual_free(current_base, 0, 0x8000U);
        dependencies.free_heap(
            heap_handle_state(), 0, current_descriptor);
        auto* const table = static_cast<std::uint8_t*>(heap.allocation);
        const auto table_end = reinterpret_cast<std::uintptr_t>(table) +
                               heap.region_count * 0x14U;
        const auto source =
            reinterpret_cast<std::uintptr_t>(current_region + 0x14);
        std::memmove(current_region, current_region + 0x14,
                     table_end - source);
        --heap.region_count;
        if (reinterpret_cast<std::uintptr_t>(current_region) <
            reinterpret_cast<std::uintptr_t>(region_entry)) {
          region_entry -= 0x14;
        }
        heap.current_group = heap.allocation;
      }
    }
    heap.first_group = region_entry;
    heap.current_group_index = group_index;
  }
}

// 0x10001478 invokes the optional preinitializer, stops at the first failing
// initializer, registers the native finalizer and then invokes both finalizers.
int __cdecl run_c_initializers(int mode) noexcept {
  if (dependencies.preinitializer != nullptr) {
    dependencies.preinitializer(mode);
  }
  int result = 0;
  for (const auto initializer : dependencies.initializers) {
    if (result != 0) return result;
    if (initializer != nullptr) result = initializer();
  }
  if (result != 0) return result;
  dependencies.register_initializer_terminator(
      &run_c_initializer_finalizer);
  for (const auto finalizer : dependencies.finalizers) {
    if (finalizer != nullptr) finalizer();
  }
  return 0;
}

// 0x10002085 is the registered atexit finalizer. Both ends of its fixed
// finalizer table are equal, so the native loop performs no calls.
void __cdecl run_c_initializer_finalizer() noexcept {}

// 0x100015CE frees and clears the fixed TLS slot before deleting every lock.
void __cdecl terminate_thread_local_state() noexcept {
  auto& tls_index = resolve_koeicda_crt_tls_index(
      &dependencies.tls_index);
  if (tls_index != 0xFFFFFFFFU) {
    koeicda_crt_tls_free_entry()(tls_index);
    tls_index = 0xFFFFFFFFU;
  }
  dependencies.delete_thread_locks();
}

// 0x100017B6 resolves a null thread record through the fixed TLS index, frees
// its nested state and then stores null back into that TLS slot.
void __cdecl release_thread_data(void* data) noexcept {
  auto& tls_index = resolve_koeicda_crt_tls_index(
      &dependencies.tls_index);
  if (tls_index == 0xFFFFFFFFU) return;
  auto* record = data != nullptr
                     ? data
                     : koeicda_crt_tls_get_entry()(tls_index);
  dependencies.free_thread_data(record);
  koeicda_crt_tls_set_entry()(tls_index, nullptr);
}

// 0x10001BFE walks 64 fixed four-byte stream-block pointers. Each non-null
// block owns 32 stride-0x24 records whose marker at +8 selects destruction of
// the critical section at +0xC; the complete block is then freed and cleared.
void __cdecl terminate_io_streams() noexcept {
  for (auto& slot : io_blocks_state()) {
    auto* block = reinterpret_cast<std::uint8_t*>(slot);
    if (block == nullptr) continue;
    for (std::size_t offset = 0; offset < 0x480; offset += 0x24) {
      std::uint32_t marker = 0;
      std::memcpy(&marker, block + offset + 8, sizeof(marker));
      if (marker != 0) {
        dependencies.delete_critical_section(block + offset + 0x0C);
      }
    }
    dependencies.free_memory(block);
    slot = nullptr;
  }
}

// 0x100020E3 creates the runtime heap, selects the allocator mode and tears the
// heap down again when mode three cannot initialize its small-block state.
int __cdecl initialize_runtime_heap(int reserve_flag) noexcept {
  auto& heap_handle = heap_handle_state();
  auto& heap_mode = heap_mode_state();
  heap_handle = dependencies.create_heap(
      reserve_flag == 0 ? 1U : 0U, 0x1000, 0);
  if (heap_handle == nullptr) return 0;
  heap_mode = dependencies.select_heap_type();
  if (heap_mode == 3 &&
      initialize_small_block_heap(0x3F8) == 0) {
    dependencies.destroy_heap(heap_handle);
    return 0;
  }
  sync_runtime_heap_state();
  return 1;
}

// 0x10002134 releases every stride-0x14 small-block region, frees its backing
// descriptor and finally destroys the runtime heap.
void __cdecl terminate_runtime_heap() noexcept {
  auto& heap = small_block_heap_state();
  auto& heap_handle = heap_handle_state();
  auto& heap_mode = heap_mode_state();
  if (heap_mode == 3) {
    auto* allocation = reinterpret_cast<std::uint8_t*>(heap.allocation);
    for (std::uint32_t index = 0; index < heap.region_count; ++index) {
      auto* entry = allocation + 0x0C + index * 0x14;
      void* region = nullptr;
      void* region_allocation = nullptr;
      std::memcpy(&region, entry, sizeof(region));
      std::memcpy(&region_allocation, entry + 4, sizeof(region_allocation));
      dependencies.virtual_free(region, 0x100000, 0x4000);
      dependencies.virtual_free(region, 0, 0x8000);
      dependencies.free_heap(
          heap_handle, 0, region_allocation);
    }
    dependencies.free_heap(
        heap_handle, 0, heap.allocation);
  }
  dependencies.destroy_heap(heap_handle);
  if (!native_image_is_mapped()) {
    auto& runtime = koeicda_runtime_dependencies();
    runtime.runtime_heap = nullptr;
    runtime.runtime_heap_mode = 0U;
    runtime.small_blocks = {};
  }
}

// 0x100015FE preserves GetLastError around TLS lookup, allocates a zeroed
// 0x8C-byte thread record when absent and installs it through TlsSetValue.
KoeicdaThreadData* __cdecl get_thread_data_record() noexcept {
  const auto saved_error = dependencies.get_last_error();
  auto& tls_index = resolve_koeicda_crt_tls_index(
      &dependencies.tls_index);
  auto* data = static_cast<KoeicdaThreadData*>(
      koeicda_crt_tls_get_entry()(tls_index));
  if (data == nullptr) {
    data = static_cast<KoeicdaThreadData*>(
        dependencies.calloc_memory(1, 0x8C));
    if (data != nullptr &&
        koeicda_crt_tls_set_entry()(tls_index, data)) {
      data->initializer_address = static_cast<std::uint32_t>(
          koeicda_native_address(kThreadInitializerPreferredAddress));
      data->random_seed = kInitialRandomSeed;
      data->thread_handle = 0xFFFFFFFFU;
      data->thread_id = dependencies.get_current_thread_id();
    } else {
      terminate_with_runtime_error(0x10);
    }
  }
  dependencies.set_last_error(saved_error);
  return data;
}

// 0x10002681 creates critical sections only for lock-table entries whose
// secondary word is one and clears a slot when creation fails.
int __cdecl initialize_lock_table() noexcept {
  auto& lock_storage = lock_storage_state();
  auto& lock_table = lock_table_state();
  auto* storage = lock_storage.bytes.data();
  for (std::size_t index = 0; index < lock_table.size(); ++index) {
    auto& slot = lock_table[index];
    if (slot.dynamically_allocated != 1) continue;
    if (storage == lock_storage.bytes.data() +
                       lock_storage.bytes.size()) {
      slot.critical_section = nullptr;
      return 0;
    }
    slot.critical_section = storage;
    storage += KoeicdaCrtLockStorage::slot_size;
    if (!dependencies.initialize_critical_section(
            slot.critical_section, 4000)) {
      slot.critical_section = nullptr;
      return 0;
    }
  }
  return 1;
}

// 0x10002734 allocates and initializes one missing lock while holding lock 10,
// releasing a raced allocation and reporting ENOMEM on either failure path.
int __cdecl initialize_lock_slot(int index) noexcept {
  auto& lock_table = lock_table_state();
  if (index < 0 || index >= static_cast<int>(lock_table.size())) {
    return 0;
  }
  auto& slot = lock_table[static_cast<std::size_t>(index)];
  if (slot.critical_section != nullptr) return 1;
  void* memory = dependencies.allocate_memory(0x18);
  if (memory == nullptr) {
    *thread_error_number() = 12;
    return 0;
  }
  dependencies.lock(10);
  if (slot.critical_section == nullptr) {
    if (!dependencies.initialize_critical_section(memory, 4000)) {
      dependencies.free_memory(memory);
      *thread_error_number() = 12;
      std::uint32_t unwind_record = 0;
      koeicda_runtime_dependencies().local_unwind(
          &unwind_record,
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(0xFFFFFFFFU)));
      return 0;
    }
    slot.critical_section = memory;
  } else {
    dependencies.free_memory(memory);
  }
  dependencies.unlock(10);
  return 1;
}

// 0x100027D4 lazily creates the requested lock, raises runtime error 0x11 when
// creation fails and otherwise enters the selected critical section.
void __cdecl acquire_crt_lock(int index) noexcept {
  auto& lock_table = lock_table_state();
  auto& slot = lock_table[static_cast<std::size_t>(index)];
  if (slot.critical_section == nullptr && initialize_lock_slot(index) == 0) {
    terminate_with_runtime_error(0x11);
  }
  dependencies.enter_critical_section(slot.critical_section);
}

// 0x100026CA first deletes and frees every non-static allocation, then
// deletes static critical sections without releasing their backing storage.
void __cdecl delete_crt_locks() noexcept {
  auto& lock_table = lock_table_state();
  for (auto& slot : lock_table) {
    if (slot.critical_section != nullptr &&
        slot.dynamically_allocated != 1U) {
      dependencies.delete_critical_section(slot.critical_section);
      dependencies.free_memory(slot.critical_section);
      slot.critical_section = nullptr;
    }
  }
  for (auto& slot : lock_table) {
    if (slot.critical_section != nullptr &&
        slot.dynamically_allocated == 1U) {
      dependencies.delete_critical_section(slot.critical_section);
    }
  }
}

// 0x10003B50 initializes through the one-argument Win32 import, but the CRT
// wrapper retains the 8-byte stdcall cleanup used by the two-argument callers.
int __stdcall initialize_critical_section_without_spin(
    void* section, std::uint32_t) noexcept {
  dependencies.initialize_critical_section_without_spin_import(section);
  return 1;
}

// 0x10003B60 resolves InitializeCriticalSectionAndSpinCount once. Type-one
// heaps skip resolution and use the compatibility implementation.
int __cdecl initialize_critical_section_and_spin_count(
    void* section, std::uint32_t spin_count) noexcept {
  auto& cached_function = resolved_initialize_critical_section_entry();
  auto function = cached_function;
  if (function == nullptr) {
    if (koeicda_heap_type_value() != 1U) {
      void* module = dependencies.load_runtime_module(kKernel32DllName);
      if (module != nullptr) {
        function = reinterpret_cast<KoeicdaInitializeCriticalSectionEntry>(
            dependencies.resolve_runtime_procedure(
                module, kInitializeCriticalSectionAndSpinCountName));
      }
    }
    if (function == nullptr) {
      function = &initialize_critical_section_without_spin;
    }
    cached_function = function;
  }
  return function(section, spin_count);
}

// 0x100015C5 ignores the FLS callback, returns the TlsAlloc result unchanged
// and consumes that callback through the native four-byte stdcall convention.
std::uint32_t __stdcall allocate_thread_local_storage_index(
    void* ignored_callback) noexcept {
  (void)ignored_callback;
  return dependencies.tls_alloc();
}

// 0x100018D4 attempts the small-block free path only for heap mode three.
// A matching descriptor completes the operation; otherwise control releases
// the heap lock and falls through to HeapFree.
void __cdecl koeicda_free(void* memory) noexcept {
  if (memory == nullptr) return;
  auto& heap_mode = heap_mode_state();
  if (heap_mode == 3U) {
    dependencies.lock(kHeapLock);
    void* block = dependencies.find_small_block(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory)));
    if (block != nullptr) {
      dependencies.free_small_block(block, memory);
    }
    release_heap_lock_after_free();
    if (block != nullptr) return;
  }
  dependencies.free_heap(heap_handle_state(), 0, memory);
}

// 0x10001945 zero-initializes a product using the small-block heap while it
// fits, then retries HeapAlloc through the enabled CRT new handler. The native
// 16-byte alignment applies to the HeapAlloc request but not the memset length.
void* __cdecl koeicda_calloc(
    std::uint32_t count, std::uint32_t size) noexcept {
  const std::uint32_t requested = count * size;
  std::uint32_t heap_size = requested == 0 ? 1U : requested;
  auto& heap_mode = heap_mode_state();
  for (;;) {
    void* memory = nullptr;
    if (heap_size < 0xFFFFFFE1U) {
      bool used_small_block = false;
      if (heap_mode == 3U) {
        heap_size = (heap_size + 0x0FU) & 0xFFFFFFF0U;
        used_small_block =
            requested <= small_block_heap_state().region_size;
      }
      if (used_small_block) {
        dependencies.lock(kHeapLock);
        memory = dependencies.allocate_small_block(requested);
        release_heap_lock_after_calloc();
        if (memory != nullptr) {
          std::memset(memory, 0, requested);
          return memory;
        }
      }
      memory = dependencies.heap_allocate(
          heap_handle_state(), 8, heap_size);
    }
    if (memory != nullptr) return memory;
    if (koeicda_new_handler_mode_value() == 0 ||
        call_new_handler(heap_size) == 0) {
      return nullptr;
    }
  }
}

// 0x10003BEB prefers the small-block heap for requests within the configured
// region threshold. Fallback HeapAlloc uses a one-byte minimum, aligns for
// every heap mode except one and requests zero flags.
void* __cdecl koeicda_heap_alloc(std::uint32_t size) noexcept {
  auto& heap_mode = heap_mode_state();
  if (heap_mode == 3U &&
      size <= small_block_heap_state().region_size) {
    dependencies.lock(kHeapLock);
    void* memory = dependencies.allocate_small_block(size);
    release_heap_lock_after_malloc();
    if (memory != nullptr) return memory;
  }
  if (size == 0) size = 1;
  if (heap_mode != 1U) {
    size = (size + 0x0FU) & 0xFFFFFFF0U;
  }
  return dependencies.heap_allocate(heap_handle_state(), 0, size);
}

}  // namespace caocao::native
