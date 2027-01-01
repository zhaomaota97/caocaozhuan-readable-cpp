#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct KoeicdaHeapState {
  std::uint32_t type;
  std::array<std::uint8_t, 8> reserved;
  std::uint32_t version;
};

static_assert(offsetof(KoeicdaHeapState, type) == 0x0);
static_assert(offsetof(KoeicdaHeapState, version) == 0xC);

struct KoeicdaSbcsState {
  // 0x10008DCC..0x10008EFB. The reset routine clears only selected fields,
  // so the untouched bytes remain observable.
  std::array<std::uint8_t, 0x130> bytes;
  // 0x10008F00..0x10008FFF. Case mapping is outside the first hashed block.
  std::array<std::uint8_t, 0x100> upper_lower_map;
  // 0x10008BE4. Set when -2, -3 or -4 requested an automatic code page.
  std::uint32_t automatic_code_page;
};

struct KoeicdaCodePageInfo {
  std::uint32_t maximum_character_size;
  std::array<std::uint8_t, 2> default_character;
  std::array<std::uint8_t, 12> lead_byte;
};

static_assert(offsetof(KoeicdaCodePageInfo, lead_byte) == 0x06);

struct KoeicdaMultibyteCacheState {
  std::uint8_t* block;
  std::uint32_t process_code_page;
};

using KoeicdaExitHandler = void(__cdecl*)();
using KoeicdaOnexitEntry = KoeicdaExitHandler(__cdecl*)(KoeicdaExitHandler);
using KoeicdaNewHandlerEntry = std::uint32_t(__cdecl*)(std::uint32_t);
using KoeicdaHeapAllocationEntry = void*(__cdecl*)(std::uint32_t);
using KoeicdaCookieFailureEntry = void(__cdecl*)();
using KoeicdaRtlUnwindEntry = void(__stdcall*)(
    void*, void*, void*, void*);
using KoeicdaXcptFilterEntry = int(__cdecl*)(std::uint32_t, void*);
using KoeicdaSetMultibyteCodePageEntry = int(__cdecl*)(int);
using KoeicdaMessageWriteEntry = void(__cdecl*)(std::uint32_t);
using KoeicdaBannerCallback = void(__cdecl*)();
using KoeicdaLocalUnwindEntry = void(__cdecl*)(void*, void*) noexcept;
using KoeicdaHeapSizeEntry = std::uint32_t(__stdcall*)(void*, std::uint32_t, const void*) noexcept;
using KoeicdaRuntimeLockEntry = void(__cdecl*)(int) noexcept;
using KoeicdaFreeMemoryEntry = void(__cdecl*)(void*) noexcept;
using KoeicdaLocaleInfoEntry = int(__stdcall*)(std::uint32_t, std::uint32_t, char*, int) noexcept;
using KoeicdaAsciiToLongEntry = std::int32_t(__cdecl*)(const char*) noexcept;
using KoeicdaMemorySizeEntry = std::uint32_t(__cdecl*)(const void*) noexcept;
using KoeicdaReallocationEntry = void*(__cdecl*)(void*, std::uint32_t) noexcept;
using KoeicdaCodePageInfoEntry = int(__stdcall*)(
    std::uint32_t, KoeicdaCodePageInfo*) noexcept;
using KoeicdaCodePageQueryEntry = std::uint32_t(__stdcall*)() noexcept;
using KoeicdaStringMapEntry = int(__cdecl*)(
    std::uint32_t, std::uint32_t, const char*, int, char*, int,
    std::uint32_t, std::uint32_t) noexcept;

struct KoeicdaSmallBlockState {
  std::uint32_t count;
  const std::uint8_t* blocks;
};

struct KoeicdaExceptionContext {
  std::uint32_t eax_value;
  std::uint32_t stack_argument;
  void* frame;
};

struct KoeicdaLocaleNumericData {
  std::array<const void*, 3> values;
};

struct KoeicdaLocaleMonetaryData {
  std::array<const void*, 3> reserved;
  std::array<const void*, 7> values;
};

static_assert(offsetof(KoeicdaLocaleMonetaryData, values) == 0xC);
static_assert(sizeof(KoeicdaLocaleMonetaryData) == 0x28);

struct KoeicdaLocaleTimeData {
  std::array<void*, 43> values;
  std::array<std::uint8_t, 8> reserved;
  std::uint32_t reference_marker;
};

static_assert(offsetof(KoeicdaLocaleTimeData, reference_marker) == 0xB4);

struct KoeicdaLocaleInfo {
  std::uint32_t reference_count;
  std::array<std::uint8_t, 0x28> reserved_04;
  std::uint32_t* marker;
  KoeicdaLocaleNumericData* numeric;
  KoeicdaLocaleMonetaryData* monetary;
  std::uint32_t reserved_38;
  void* shared;
  void* category;
  std::uintptr_t category_tail;
  void* classification_table;
  KoeicdaLocaleTimeData* time_reference;
  void* time;
};

static_assert(offsetof(KoeicdaLocaleInfo, reference_count) == 0x00);
static_assert(offsetof(KoeicdaLocaleInfo, marker) == 0x2C);
static_assert(offsetof(KoeicdaLocaleInfo, numeric) == 0x30);
static_assert(offsetof(KoeicdaLocaleInfo, monetary) == 0x34);
static_assert(offsetof(KoeicdaLocaleInfo, shared) == 0x3C);
static_assert(offsetof(KoeicdaLocaleInfo, category) == 0x40);
static_assert(offsetof(KoeicdaLocaleInfo, category_tail) == 0x44);
static_assert(offsetof(KoeicdaLocaleInfo, classification_table) == 0x48);
static_assert(offsetof(KoeicdaLocaleInfo, time_reference) == 0x4C);
static_assert(offsetof(KoeicdaLocaleInfo, time) == 0x50);

struct KoeicdaLocaleDefaults {
  const void* shared;
  const void* numeric;
  const void* monetary;
  const void* category;
  const void* time;
  const void* thread;
  const void* static_thread;
};

struct KoeicdaLocaleClassificationData {
  std::array<std::uint8_t, 4> reserved_00;
  std::uint32_t argument_04;
  std::array<std::uint8_t, 0x0C> reserved_08;
  std::uint32_t argument_14;
  std::array<std::uint8_t, 0x10> reserved_18;
  std::uint32_t reference_count;
  std::array<std::uint8_t, 0x1C> reserved_2C;
  const std::uint16_t* classification_table;
};

static_assert(offsetof(KoeicdaLocaleClassificationData, argument_04) == 0x04);
static_assert(offsetof(KoeicdaLocaleClassificationData, argument_14) == 0x14);
static_assert(offsetof(KoeicdaLocaleClassificationData, reference_count) == 0x28);
static_assert(offsetof(
    KoeicdaLocaleClassificationData, classification_table) == 0x48);

using KoeicdaStringTypeEntry = int(__cdecl*)(
    std::uint32_t info_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t argument_18,
    std::uint32_t argument_1C, int report_errors) noexcept;

struct KoeicdaOnexitStorage {
  void* allocation;
  void* cursor;
};

struct KoeicdaProcessEnvironment {
  char* strings;
  char** entries;
  std::uint32_t initialized;
};

struct KoeicdaRuntimeDependencies {
  KoeicdaOnexitEntry onexit;
  KoeicdaNewHandlerEntry call_new_handler;
  KoeicdaHeapAllocationEntry heap_allocate;
  KoeicdaCookieFailureEntry report_cookie_failure;
  KoeicdaRtlUnwindEntry rtl_unwind;
  KoeicdaXcptFilterEntry xcpt_filter;
  KoeicdaSetMultibyteCodePageEntry set_multibyte_code_page;
  KoeicdaMessageWriteEntry message_write;
  KoeicdaBannerCallback banner_callback;
  KoeicdaLocalUnwindEntry local_unwind;
  KoeicdaHeapSizeEntry heap_size;
  KoeicdaRuntimeLockEntry lock;
  KoeicdaRuntimeLockEntry unlock;
  KoeicdaFreeMemoryEntry free;
  KoeicdaLocaleInfoEntry get_locale_info;
  KoeicdaAsciiToLongEntry parse_long;
  KoeicdaMemorySizeEntry memory_size;
  KoeicdaReallocationEntry reallocate;
  std::uint32_t new_handler_mode;
  std::uint32_t expected_cookie;
  std::uint32_t multibyte_initialized;
  std::uint32_t banner_mode;
  std::uint32_t banner_secondary_mode;
  KoeicdaHeapState heap_state;
  KoeicdaSbcsState* sbcs_state;
  KoeicdaSmallBlockState small_blocks;
  KoeicdaExceptionContext exception_context;
  void* runtime_heap;
  std::uint32_t runtime_heap_mode;
  KoeicdaLocaleNumericData default_locale_numeric;
  KoeicdaLocaleNumericData static_locale_numeric;
  KoeicdaLocaleMonetaryData default_locale_monetary;
  KoeicdaLocaleMonetaryData static_locale_monetary;
  KoeicdaOnexitStorage* onexit_storage;
  KoeicdaProcessEnvironment process_environment;
  KoeicdaLocaleDefaults locale_defaults;
  KoeicdaCodePageInfoEntry get_code_page_info;
  KoeicdaCodePageQueryEntry get_oem_code_page;
  KoeicdaCodePageQueryEntry get_ansi_code_page;
  KoeicdaStringMapEntry map_string;
  KoeicdaStringTypeEntry get_string_type;
  KoeicdaMultibyteCacheState multibyte_cache;
};

KoeicdaRuntimeDependencies& koeicda_runtime_dependencies() noexcept;
void reset_koeicda_runtime_dependencies() noexcept;
KoeicdaLocaleDefaults koeicda_locale_defaults() noexcept;
KoeicdaLocaleInfo*& koeicda_default_thread_locale_fallback() noexcept;
KoeicdaLocaleInfo* koeicda_static_thread_locale_fallback() noexcept;
std::uint32_t& koeicda_heap_type_value() noexcept;
std::uint32_t& koeicda_heap_version_value() noexcept;
std::uint32_t& koeicda_new_handler_mode_value() noexcept;
std::uint32_t& koeicda_banner_mode_value() noexcept;
std::uint32_t& koeicda_banner_secondary_mode_value() noexcept;
std::uint8_t*& koeicda_multibyte_cache_block_value() noexcept;
std::uint32_t& koeicda_multibyte_process_code_page_value() noexcept;
char*& koeicda_environment_strings_value() noexcept;
char** koeicda_environment_strings_fallback_storage() noexcept;
void*& koeicda_onexit_allocation_fallback() noexcept;
void*& koeicda_onexit_cursor_fallback() noexcept;
std::uint32_t& resolve_koeicda_new_handler_mode(
    std::uint32_t* configured) noexcept;

// Native entries 0x10002041, 0x100020C9 and 0x10002AF2.
void __cdecl initialize_runtime_checks() noexcept;
std::uint32_t __cdecl select_heap_mode() noexcept;
void __cdecl reset_sbcs_state() noexcept;

// Native entries 0x100028DF, 0x10002ABA and 0x10002F7E.
void __cdecl release_file_io_lock_alias() noexcept;
void __cdecl release_crt_lock_12_alias() noexcept;
void __cdecl release_crt_lock_13_alias() noexcept;

// Native entry 0x100028E5.
int __cdecl register_exit_handler(KoeicdaExitHandler handler) noexcept;

// Native entries 0x10003AC8, 0x10003C66 and 0x10003C92.
int __cdecl call_new_handler(std::uint32_t size) noexcept;
void* __cdecl allocate_with_new_handler(
    std::uint32_t size, std::uint32_t enable_new_handler) noexcept;
void* __cdecl malloc_with_runtime_new_mode(std::uint32_t size) noexcept;

// Native entry 0x100046E5. A matching cookie returns without side effects;
// a mismatch transfers control to the cookie-failure reporter.
void __fastcall verify_security_cookie(void* cookie) noexcept;

// Native entry 0x100056CD: initialize the process-wide security cookie.
void __cdecl initialize_security_cookie() noexcept;

// Initializer-table adapter for native entry 0x10002F87.
int __cdecl initialize_multibyte_table_initializer() noexcept;

// Native entries 0x10003AF0, 0x10003CB0, 0x10003CC0, 0x10003DB0,
// 0x10003E40, 0x10004590 and 0x10005390.
void* __cdecl koeicda_fill_memory(
    void* destination, int value, std::uint32_t count) noexcept;
void* __cdecl koeicda_copy_string(
    void* destination, const char* source) noexcept;
void* __cdecl koeicda_concatenate_string(
    void* destination, const char* source) noexcept;
std::uint32_t __cdecl koeicda_string_length(const char* source) noexcept;
void* __cdecl koeicda_copy_string_bounded(
    void* destination, const char* source, std::uint32_t count) noexcept;
void* __cdecl koeicda_memory_copy(
    void* destination, const void* source, std::uint32_t count) noexcept;
void* __cdecl koeicda_memory_move(
    void* destination, const void* source, std::uint32_t count) noexcept;

// Native entries 0x10004F50, 0x10004BF0 and 0x10004F90.
int __cdecl koeicda_compare_string_bounded(
    const char* first, const char* second, std::uint32_t count) noexcept;
std::uint32_t __cdecl koeicda_span_not_in_character_set(
    const char* string, const char* control) noexcept;
char* __cdecl koeicda_find_character_in_set(
    const char* string, const char* control) noexcept;

// Native entries 0x10002361 and 0x10002F87.
int __cdecl translate_cxx_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept;
std::uint32_t __cdecl initialize_multibyte_table() noexcept;

// Native entry 0x10002648: emit the fatal-error banner when either runtime
// banner mode selects it.
void __cdecl display_runtime_banner() noexcept;

// Internal native-message bridge corresponding to the DLL's message writer.
void write_runtime_message(std::uint32_t message) noexcept;

// Native entry 0x10002FED: locate the small-block descriptor containing the
// supplied address within its one-megabyte range.
void* __cdecl find_small_block_containing(std::uint32_t address) noexcept;

// Native entry 0x100028AD: hold the file-I/O lock across the locked onexit
// registrar and release it before returning the registrar result.
KoeicdaExitHandler __cdecl register_onexit_handler(
    KoeicdaExitHandler handler) noexcept;

// Native entry 0x10002885: allocate the 0x80-byte exit-handler table.
int __cdecl initialize_onexit_storage() noexcept;

// Native entry 0x10004256: capture EAX, the single native stack argument and
// the frame pointer into the fixed exception-context record.
void capture_exception_context(
    std::uint32_t eax_value, void* frame,
    std::uint32_t stack_argument) noexcept;

// Native entry 0x10004180: unwind to the DLL continuation address.
void __cdecl global_unwind_to_registered_handler(void* target_frame) noexcept;

// Native entry 0x10005EDE: import thunk for RtlUnwind.
void __stdcall rtl_unwind_thunk(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept;

// Native entry 0x100024B6: forward the frame fields at +0x18 and +0x1C to the
// local-unwind bridge.
void __stdcall local_unwind_from_frame(void* frame) noexcept;

// Native entries 0x10005880 and 0x10005D00: compare ASCII letters without
// regard to case, returning only -1, 0 or 1.
int __cdecl koeicda_ascii_compare_case_insensitive(
    const char* first, const char* second) noexcept;
int __cdecl koeicda_ascii_compare_case_insensitive_bounded(
    const char* first, const char* second, std::uint32_t count) noexcept;

// Native entry 0x100048A9: report a small-block allocation's stored size,
// falling back to the runtime heap for other addresses and heap modes.
std::uint32_t __cdecl koeicda_memory_size(const void* memory) noexcept;

// Native entry 0x10004AAF: release the three locale numeric pointers while
// preserving the runtime-owned defaults.
void __cdecl release_locale_numeric_data(
    KoeicdaLocaleNumericData* data) noexcept;

// Native entry 0x10005A39: read the locale's default paper size and parse it
// as a decimal long, returning -1 when the locale query fails.
std::int32_t __cdecl koeicda_ansi_code_page(std::uint32_t locale) noexcept;

// Native entry 0x10004B0E: release the seven monetary locale pointers while
// preserving the runtime-owned defaults.
void __cdecl release_locale_monetary_data(
    KoeicdaLocaleMonetaryData* data) noexcept;

// Native entry 0x10002805: append an exit handler, growing the fixed global
// handler vector by up to 0x800 bytes when its cursor reaches the end.
std::uint32_t __cdecl append_onexit_handler(std::uint32_t handler) noexcept;

// Native entry 0x10001C4A: convert the double-NUL-terminated environment block
// into a null-terminated pointer vector, skipping entries whose first byte is
// an equals sign.
int __cdecl initialize_process_environment() noexcept;

// Native entry 0x1000491F: release the forty-three locale time pointers in the
// executable's fixed traversal order.
void __cdecl release_locale_time_data(void* data) noexcept;

// Native entry 0x100028F7: release the owned locale record components while
// preserving the process-wide default shared, numeric, monetary, category and
// time objects. Reference markers suppress the corresponding nested release.
void __cdecl release_locale_information(KoeicdaLocaleInfo* info) noexcept;

// Native entry 0x100029C7: drop a non-default thread locale's references,
// install the process default and take matching references on its children.
// The previous record is released when its root count reaches zero, except for
// the native static fallback object. The time reference at +0x4C is distinct
// from the owned time object at +0x50 and is updated through its +0xB4 marker.
KoeicdaLocaleInfo* __cdecl update_locale_information_locked() noexcept;

// Native entry 0x10002B1B: rebuild the SBCS character classification and case
// mapping tables from the active code page, falling back to ASCII when
// GetCPInfo fails.
void __cdecl set_sbcs_upper_lower() noexcept;

// Native entry 0x10002CA7: install a built-in or GetCPInfo-derived code page
// while the multibyte lock is held, then rebuild the SBCS case tables.
int __cdecl set_multibyte_code_page_locked(std::uint32_t code_page) noexcept;

// Native entry 0x10002E37: resolve automatic code-page requests under lock 13,
// install the selected page and snapshot its tables into the 0x220-byte cache.
int __cdecl set_multibyte_code_page(int requested_code_page) noexcept;

// Native entry 0x10005C45: classify one narrow or multibyte character through
// the locale's 16-bit class table, using GetStringTypeA only for characters
// outside the single-byte range.
std::uint32_t __cdecl classify_locale_character(
    const KoeicdaLocaleClassificationData* locale,
    std::uint32_t character, std::uint32_t mask) noexcept;

// Native entry 0x100059B1: parse a base-ten long using the thread locale for
// leading-whitespace classification and signed 32-bit wraparound arithmetic.
std::int32_t __cdecl koeicda_atol(const char* text) noexcept;

}  // namespace caocao::native
