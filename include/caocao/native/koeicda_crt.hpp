#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct KoeicdaLocaleInfo;

struct KoeicdaThreadData {
  std::uint32_t thread_id;
  std::uint32_t thread_handle;
  std::array<std::uint32_t, 3> reserved_before_random_seed;
  std::uint32_t random_seed;
  std::array<std::uint8_t, 0x3c> reserved_before_initializer;
  std::uint32_t initializer_address;
  std::uint32_t exception_context;
  std::uint32_t floating_point_selector;
  std::uint32_t reserved_before_locale;
  void* locale_information;
  std::array<std::uint8_t, 0x24> reserved_after_locale;
};

static_assert(offsetof(KoeicdaThreadData, thread_id) == 0x00);
static_assert(offsetof(KoeicdaThreadData, thread_handle) == 0x04);
static_assert(offsetof(KoeicdaThreadData, random_seed) == 0x14);
static_assert(offsetof(KoeicdaThreadData, initializer_address) == 0x54);
static_assert(offsetof(KoeicdaThreadData, exception_context) == 0x58);
static_assert(offsetof(KoeicdaThreadData, floating_point_selector) == 0x5C);
static_assert(offsetof(KoeicdaThreadData, locale_information) == 0x64);
static_assert(sizeof(KoeicdaThreadData) == 0x8C);

using KoeicdaCrtLockEntry = void(__cdecl*)(int lock_number) noexcept;
using KoeicdaCrtExitEntry = void(__cdecl*)(
    int code, int terminate_quickly, int retain_caller) noexcept;
using KoeicdaCrtThreadDataEntry = KoeicdaThreadData*(__cdecl*)() noexcept;
using KoeicdaCriticalSectionEntry = void(__stdcall*)(void* section) noexcept;
using KoeicdaCrtTerminator = void(__cdecl*)() noexcept;
using KoeicdaMessageEntry = void(__cdecl*)(std::uint32_t message) noexcept;
using KoeicdaBannerEntry = void(__cdecl*)() noexcept;
using KoeicdaProcessExitEntry = void(__stdcall*)(int code) noexcept;
using KoeicdaRuntimeModuleEntry = void*(__cdecl*)(const char* name) noexcept;
using KoeicdaRuntimeProcedureEntry = void*(__cdecl*)(
    void* module, const char* name) noexcept;
using KoeicdaHeapAllocateEntry = void*(__cdecl*)(
    void* heap, std::uint32_t flags, std::size_t size) noexcept;
using KoeicdaHeapReallocateEntry = void*(__cdecl*)(
    void* heap, std::uint32_t flags, void* memory,
    std::size_t size) noexcept;
using KoeicdaVirtualAllocateEntry = void*(__cdecl*)(
    void* address, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept;
using KoeicdaLocaleUpdateEntry = KoeicdaLocaleInfo*(__cdecl*)() noexcept;
using KoeicdaPreinitializerEntry = void(__cdecl*)(int mode) noexcept;
using KoeicdaInitializerEntry = int(__cdecl*)() noexcept;
using KoeicdaInitializerRegistrationEntry = void(__cdecl*)(
    KoeicdaCrtTerminator finalizer) noexcept;
using KoeicdaTlsFreeEntry = void(__stdcall*)(std::uint32_t index) noexcept;
using KoeicdaTlsGetEntry = void*(__stdcall*)(std::uint32_t index) noexcept;
using KoeicdaTlsSetEntry = int(__stdcall*)(
    std::uint32_t index, void* value) noexcept;
using KoeicdaCallocEntry = void*(__cdecl*)(
    std::uint32_t count, std::uint32_t size) noexcept;
using KoeicdaMallocEntry = void*(__cdecl*)(std::uint32_t size) noexcept;
using KoeicdaGetLastErrorEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaSetLastErrorEntry = void(__stdcall*)(std::uint32_t error) noexcept;
using KoeicdaGetCurrentThreadIdEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaInitializeCriticalSectionEntry = int(__stdcall*)(
    void* section, std::uint32_t spin_count) noexcept;
using KoeicdaInitializeCriticalSectionNoSpinEntry = int(__stdcall*)(
    void* section, std::uint32_t spin_count) noexcept;
using KoeicdaTlsAllocEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaEnterCriticalSectionEntry = void(__stdcall*)(void* section) noexcept;
using KoeicdaFreeEntry = void(__cdecl*)(void* pointer) noexcept;
using KoeicdaFreeThreadDataEntry = void(__stdcall*)(void* pointer) noexcept;
using KoeicdaHeapCreateEntry = void*(__stdcall*)(
    std::uint32_t exclusive, std::size_t reserve,
    std::size_t commit) noexcept;
using KoeicdaHeapDestroyEntry = int(__stdcall*)(void* heap) noexcept;
using KoeicdaVirtualFreeEntry = int(__stdcall*)(
    void* address, std::size_t size, std::uint32_t free_type) noexcept;
using KoeicdaHeapFreeEntry = int(__stdcall*)(
    void* heap, std::uint32_t flags, void* pointer) noexcept;
using KoeicdaHeapSelectEntry = std::uint32_t(__cdecl*)() noexcept;
using KoeicdaSmallBlockFindEntry = void*(__cdecl*)(
    std::uint32_t address) noexcept;
using KoeicdaSmallBlockFreeEntry = void(__cdecl*)(
    void* block, void* pointer) noexcept;
using KoeicdaSmallBlockAllocateEntry = void*(__cdecl*)(
    std::uint32_t size) noexcept;

struct KoeicdaThreadContext {
  void* exception_registration;
  void* stack_base;
  void* stack_limit;
};

using KoeicdaThreadContextEntry = void(__cdecl*)(
    KoeicdaThreadContext* context) noexcept;
using KoeicdaVirtualQueryEntry = std::size_t(__stdcall*)(
    const void* address, void* information,
    std::size_t information_size) noexcept;
using KoeicdaInterlockedExchangeEntry = std::int32_t(__stdcall*)(
    volatile std::int32_t* target, std::int32_t value) noexcept;

struct KoeicdaExceptionValidationState {
  std::uint32_t count;
  std::array<std::uint32_t, 16> page_bases;
};

struct KoeicdaSmallBlockHeapState {
  void* first_group;
  std::uint32_t region_count;
  void* allocation;
  std::uint32_t region_size;
  void* current_group;
  std::uint32_t group_capacity;
  std::uint32_t current_group_index;
};

struct KoeicdaCrtLockSlot {
  void* critical_section;
  std::uint32_t dynamically_allocated;
};

struct KoeicdaCrtLockStorage {
  // 0x10008A88..0x10008D9F backs 33 static critical sections.
  static constexpr std::size_t static_slot_count = 33;
  static constexpr std::size_t slot_size = 0x18;
  std::array<std::uint8_t, static_slot_count * slot_size> bytes;
};

struct KoeicdaCrtDependencies {
  KoeicdaCrtLockEntry lock;
  KoeicdaCrtLockEntry unlock;
  KoeicdaCrtExitEntry exit;
  KoeicdaCrtThreadDataEntry get_thread_data;
  KoeicdaCriticalSectionEntry leave_critical_section;
  KoeicdaMessageEntry message_write;
  KoeicdaBannerEntry display_banner;
  KoeicdaRuntimeModuleEntry load_runtime_module;
  KoeicdaRuntimeProcedureEntry resolve_runtime_procedure;
  KoeicdaProcessExitEntry exit_process;
  KoeicdaHeapAllocateEntry heap_allocate;
  KoeicdaHeapReallocateEntry heap_reallocate;
  KoeicdaVirtualAllocateEntry virtual_allocate;
  void* heap_handle;
  KoeicdaLocaleUpdateEntry update_locale_locked;
  KoeicdaSmallBlockHeapState small_block_heap;
  KoeicdaPreinitializerEntry preinitializer;
  std::array<KoeicdaInitializerEntry, 3> initializers;
  KoeicdaInitializerRegistrationEntry register_initializer_terminator;
  std::array<KoeicdaCrtTerminator, 2> finalizers;
  std::uint32_t tls_index;
  KoeicdaTlsFreeEntry tls_free;
  KoeicdaCrtTerminator delete_thread_locks;
  KoeicdaTlsGetEntry tls_get;
  KoeicdaTlsSetEntry tls_set;
  KoeicdaCallocEntry calloc_memory;
  KoeicdaMallocEntry allocate_memory;
  KoeicdaGetLastErrorEntry get_last_error;
  KoeicdaSetLastErrorEntry set_last_error;
  KoeicdaGetCurrentThreadIdEntry get_current_thread_id;
  KoeicdaInitializeCriticalSectionEntry initialize_critical_section;
  KoeicdaCriticalSectionEntry initialize_critical_section_without_spin_import;
  KoeicdaInitializeCriticalSectionEntry
      resolved_initialize_critical_section;
  KoeicdaInitializeCriticalSectionNoSpinEntry
      initialize_critical_section_without_spin;
  KoeicdaEnterCriticalSectionEntry enter_critical_section;
  KoeicdaFreeThreadDataEntry free_thread_data;
  KoeicdaCriticalSectionEntry delete_critical_section;
  KoeicdaFreeEntry free_memory;
  std::array<void*, 64> io_blocks;
  KoeicdaHeapCreateEntry create_heap;
  KoeicdaHeapDestroyEntry destroy_heap;
  KoeicdaVirtualFreeEntry virtual_free;
  KoeicdaHeapFreeEntry free_heap;
  KoeicdaHeapSelectEntry select_heap_type;
  KoeicdaTlsAllocEntry tls_alloc;
  KoeicdaSmallBlockFindEntry find_small_block;
  KoeicdaSmallBlockFreeEntry free_small_block;
  KoeicdaSmallBlockAllocateEntry allocate_small_block;
  std::uint32_t heap_mode;
  std::array<KoeicdaCrtLockSlot, 36> lock_table;
  KoeicdaCrtLockStorage lock_storage;
  KoeicdaThreadContextEntry get_thread_context;
  KoeicdaVirtualQueryEntry virtual_query;
  KoeicdaInterlockedExchangeEntry interlocked_exchange;
};

KoeicdaCrtDependencies& koeicda_crt_dependencies() noexcept;
void reset_koeicda_crt_dependencies() noexcept;
void*& koeicda_crt_heap_handle_fallback() noexcept;
std::uint32_t& koeicda_crt_heap_mode_fallback() noexcept;
KoeicdaSmallBlockHeapState& koeicda_crt_small_block_heap_fallback() noexcept;
std::array<void*, 64>& koeicda_crt_io_blocks_fallback() noexcept;
std::uint32_t& resolve_koeicda_crt_tls_index(
    std::uint32_t* configured) noexcept;
void*& resolve_koeicda_crt_heap_handle(void** configured) noexcept;
std::uint32_t& resolve_koeicda_crt_heap_mode(
    std::uint32_t* configured) noexcept;
std::uint32_t& resolve_koeicda_crt_small_block_region_size(
    std::uint32_t* configured) noexcept;
KoeicdaTlsGetEntry& koeicda_crt_tls_get_entry() noexcept;
KoeicdaTlsSetEntry& koeicda_crt_tls_set_entry() noexcept;
KoeicdaTlsFreeEntry& koeicda_crt_tls_free_entry() noexcept;

// Native entries 0x1000144E and 0x10001457.
void __cdecl acquire_file_io_lock() noexcept;
void __cdecl release_file_io_lock() noexcept;

// Native entries 0x100015A5 and 0x100015B6.
void __cdecl exit_with_code(int code) noexcept;
void __cdecl close_runtime_and_exit() noexcept;

// Native entry 0x100015EB.
void __cdecl initialize_thread_data(KoeicdaThreadData* data) noexcept;

// Native entries 0x100017A1, 0x100017AD, 0x10001927, 0x100019EF,
// 0x10003C5D, 0x10004864, and 0x10004916.
void __cdecl release_crt_lock_13() noexcept;
void __cdecl release_crt_lock_12() noexcept;
void __cdecl release_heap_lock_after_free() noexcept;
void __cdecl release_heap_lock_after_calloc() noexcept;
void __cdecl release_heap_lock_after_malloc() noexcept;
void __cdecl release_heap_lock_after_reallocation() noexcept;
void __cdecl release_heap_lock_after_reallocation_commit() noexcept;

// Native entry 0x100046F3: return the address of the CRT errno field.
std::uint32_t* __cdecl thread_error_number() noexcept;

// Native entry 0x100027CB: release CRT lock 10.
void __cdecl release_crt_lock_10_alias() noexcept;

// Native entry 0x1000271F: release paired critical-section slot index*2.
void __cdecl release_indexed_critical_section(int index) noexcept;

// Native entry 0x10001460: invoke every non-null terminator before end.
void __cdecl call_crt_terminators(
    KoeicdaCrtTerminator* begin, KoeicdaCrtTerminator* end) noexcept;

// Native entry 0x10002AC3: map the four supported code pages to LCIDs.
std::uint32_t __cdecl code_page_to_locale_id(std::uint32_t code_page) noexcept;

// Native entry 0x100013EB: emit the optional fatal-error banner, write the
// diagnostic message and terminate with the fixed status 0xFF.
void __cdecl terminate_with_runtime_error(int message) noexcept;

// Native entry 0x1000141E: optionally hand the exit status to the CLR before
// terminating the process.
void __cdecl exit_process_through_runtime(int code) noexcept;

// Native entry 0x10002A88: hold localization lock 12 while updating the
// thread locale information.
void* __cdecl update_locale_information() noexcept;

// Native entry 0x100029C7: revise the current thread's locale references while
// the caller already holds localization lock 12.
KoeicdaLocaleInfo* __cdecl update_locale_information_locked() noexcept;

// Native entry 0x10002FA5: allocate and initialize the 0x140-byte small-block
// heap descriptor.
std::uint32_t __cdecl initialize_small_block_heap(
    std::uint32_t region_size) noexcept;

// Native entry 0x10003330: grow the region-table capacity when full, allocate
// one 0x41C4-byte descriptor and a 1 MiB virtual region, then append the region.
void* __cdecl allocate_small_block_region() noexcept;

// Native entry 0x100033E7: scan the signed decommit bitmap under the native
// precondition that its high bit is set, initialize the selected group's 63
// size-class lists and eight page free lists, commit its 32 KiB block, and
// publish the committed-group state.
int __cdecl allocate_small_block_group(void* region_entry) noexcept;

// Native entry 0x100034ED: resize an allocated small block in place by
// absorbing a following free block when growing or splitting a following free
// fragment when shrinking. Return zero when the request cannot be satisfied.
int __cdecl resize_small_block(
    void* region_entry, void* allocation, std::uint32_t requested_size
) noexcept;

// Native entry 0x100037CC: allocate a small block from the first region and
// size class matching the aligned request. Reuse the selected free block by
// splitting its tail back into the appropriate class list. Grow the region
// table, commit a group, or allocate a new region only when no existing block
// can satisfy the request.
void* __cdecl allocate_koeicda_small_block(std::uint32_t size) noexcept;

// Native entry 0x1000237C: install the CRT structured-exception frame. This
// ABI primitive deliberately owns the enclosing function's stack frame and
// must retain its native machine instructions.
void __cdecl seh_prolog(
    std::uint32_t scope_table, std::uint32_t frame_size) noexcept;

// Native entry 0x100023B7: restore the preceding exception registration and
// unwind the frame installed by seh_prolog.
void __cdecl seh_epilog() noexcept;

// Native entry 0x1000426E: validate one Visual C++ exception registration and
// maintain the 16-entry process-wide cache of validated image pages.
std::uint32_t __cdecl validate_exception_registrations(
    void* registration) noexcept;
void reset_exception_validation_state() noexcept;
KoeicdaExceptionValidationState exception_validation_state() noexcept;

// Native entry 0x10003018: return an allocation to the small-block heap,
// coalescing adjacent free blocks, maintaining every size-class list and
// region bitmap, and decommitting or releasing an emptied group or region.
void __cdecl release_small_block(
    void* region_entry, void* memory) noexcept;

// Native entry 0x10001478: run the preinitializer, the three ordered C
// initializers, register the fixed atexit finalizer and run two finalizers.
int __cdecl run_c_initializers(int mode) noexcept;

// Native entry 0x10002085: the registered C-initializer finalizer currently
// owns an empty table range and therefore performs no observable work.
void __cdecl run_c_initializer_finalizer() noexcept;

// Native entry 0x100015CE: release the fixed TLS slot when present and clear
// it before tearing down the CRT lock table.
void __cdecl terminate_thread_local_state() noexcept;

// Native entry 0x100017B6: release the current thread record through TLS.
void __cdecl release_thread_data(void* data) noexcept;

// Native entry 0x10001BFE: destroy every critical section in the fixed I/O
// block table and release each block.
void __cdecl terminate_io_streams() noexcept;

// Native entry 0x100020E3: create the runtime heap and select its allocation
// mode, initializing the small-block descriptors when mode three is selected.
int __cdecl initialize_runtime_heap(int reserve_flag) noexcept;

// Native entry 0x10002134: release small-block regions and destroy the runtime
// heap.
void __cdecl terminate_runtime_heap() noexcept;

// Native entry 0x100015FE: resolve or lazily allocate the current CRT thread
// record while preserving the caller's last-error value.
KoeicdaThreadData* __cdecl get_thread_data_record() noexcept;

// Native entry 0x10002681: initialize every statically requested CRT lock.
int __cdecl initialize_lock_table() noexcept;

// Native entry 0x10002734: lazily initialize one CRT lock slot.
int __cdecl initialize_lock_slot(int index) noexcept;

// Native entry 0x100027D4: initialize a missing lock and enter it.
void __cdecl acquire_crt_lock(int index) noexcept;

// Native entry 0x100026CA: release and clear every dynamically owned lock,
// then delete the critical sections backed by static storage.
void __cdecl delete_crt_locks() noexcept;

// Native entry 0x10003B50: initialize a critical section without a spin count
// and return one, preserving the 8-byte stdcall cleanup.
int __stdcall initialize_critical_section_without_spin(
    void* section, std::uint32_t spin_count) noexcept;

// Native entry 0x10003B60: lazily resolve the spin-count variant of the
// critical-section initializer, caching the selected function pointer.
int __cdecl initialize_critical_section_and_spin_count(
    void* section, std::uint32_t spin_count) noexcept;

// Native entry 0x100015C5: allocate the process TLS index and return it.
// The native wrapper is a four-byte stdcall that ignores the FLS callback
// supplied by its caller and terminates with `ret 4`.
std::uint32_t __stdcall allocate_thread_local_storage_index(
    void* ignored_callback) noexcept;

// Native entries 0x100018D4, 0x10001945 and 0x10003BEB.
void __cdecl koeicda_free(void* memory) noexcept;
void* __cdecl koeicda_calloc(std::uint32_t count, std::uint32_t size) noexcept;
void* __cdecl koeicda_heap_alloc(std::uint32_t size) noexcept;

}  // namespace caocao::native
