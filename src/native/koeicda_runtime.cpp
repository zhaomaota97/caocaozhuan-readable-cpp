#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_exception_filter.hpp>
#include <caocao/native/koeicda_runtime_message.hpp>
#include <caocao/native/koeicda_get_string_type_a.hpp>
#include <caocao/native/koeicda_lcmap_string_a.hpp>
#include <caocao/native/koeicda_realloc.hpp>
#include <caocao/native/local_unwind.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>

#if defined(_WIN32)
#include <windows.h>
#endif

namespace caocao::native {
namespace {

constexpr std::uint32_t kMaximumHeapRequest = 0xFFFFFFE0U;
constexpr std::uintptr_t kNativeNewHandlerPreferredAddress = 0x10008BE8U;

KoeicdaSbcsState default_sbcs_state{};
KoeicdaOnexitStorage default_onexit_storage{};

struct KoeicdaBuiltInCodePage {
  std::uint32_t code_page;
  std::uint32_t field_04;
  std::uint32_t field_08;
  std::uint32_t field_0c;
  std::array<std::array<std::uint8_t, 8>, 4> ranges;
};

// 0x10008450. Each 0x30-byte record contains three metadata words and four
// lead/current-byte range groups. The category masks are 1, 2, 4 and 8.
constexpr std::array<KoeicdaBuiltInCodePage, 5> kBuiltInCodePages{{
    {932U, 0x82798260U, 0x00000021U, 0U,
     {{{0xA6U, 0xDFU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0xA1U, 0xA5U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0x9FU, 0xE0U, 0xFCU, 0U, 0U, 0U, 0U},
       {0x40U, 0x7EU, 0x80U, 0xFCU, 0U, 0U, 0U, 0U}}}},
    {936U, 0xA3DAA3C1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {949U, 0xA3DAA3C1U, 0x00000020U, 0U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x41U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U}}}},
    {950U, 0xA2E4A2CFU, 0xA2E5001AU, 0x005BA2E8U,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xFEU, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x40U, 0x7EU, 0xA1U, 0xFEU, 0U, 0U, 0U, 0U}}}},
    {1361U, 0xDA5EDA51U, 0xDA5F0020U, 0x0032DA6AU,
     {{{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
       {0x81U, 0xD3U, 0xD8U, 0xDEU, 0xE0U, 0xF9U, 0U, 0U},
       {0x31U, 0x7EU, 0x81U, 0xFEU, 0U, 0U, 0U, 0U}}}},
}};

KoeicdaExitHandler __cdecl default_onexit(KoeicdaExitHandler handler) noexcept {
  return reinterpret_cast<KoeicdaExitHandler>(append_onexit_handler(
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(handler))));
}

std::uint32_t __cdecl default_call_new_handler(std::uint32_t size) noexcept {
  if (native_image_is_mapped()) {
    const auto handler = *reinterpret_cast<KoeicdaNewHandlerEntry*>(
        koeicda_native_address(kNativeNewHandlerPreferredAddress));
    if (handler != nullptr) return handler(size) == 0U ? 0U : 1U;
  }
  return 0;
}

void* __cdecl default_heap_allocate(std::uint32_t size) noexcept {
  return koeicda_heap_alloc(size);
}

void __cdecl default_report_cookie_failure() noexcept {
  std::abort();
}

void __stdcall default_rtl_unwind(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
#if defined(_WIN32)
  ::RtlUnwind(
      target_frame, target_ip,
      static_cast<PEXCEPTION_RECORD>(exception_record), return_value);
#else
  (void)target_frame;
  (void)target_ip;
  (void)exception_record;
  (void)return_value;
#endif
}

int __cdecl default_xcpt_filter(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  return filter_koeicda_structured_exception(
      exception_code, exception_pointers);
}

int __cdecl default_set_multibyte_code_page(int requested_code_page) noexcept {
  return set_multibyte_code_page(requested_code_page);
}

void __cdecl default_message_write(std::uint32_t identifier) noexcept {
  write_koeicda_runtime_message(identifier);
}

void __cdecl default_local_unwind(
    void* registration, void* stop_index) noexcept {
  local_unwind2_koeicda(
      static_cast<LocalUnwindRegistration*>(registration),
      static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(stop_index)));
}

std::uint32_t __stdcall default_heap_size(
    void* heap, std::uint32_t flags, const void* memory) noexcept {
#if defined(_WIN32)
  HANDLE effective_heap = static_cast<HANDLE>(heap);
  if (effective_heap == nullptr) effective_heap = ::GetProcessHeap();
  return static_cast<std::uint32_t>(
      ::HeapSize(effective_heap, flags, memory));
#else
  (void)heap;
  (void)flags;
  (void)memory;
  return 0;
#endif
}

void __cdecl default_runtime_lock(int lock_number) noexcept {
  koeicda_crt_dependencies().lock(lock_number);
}

void __cdecl default_runtime_unlock(int lock_number) noexcept {
  koeicda_crt_dependencies().unlock(lock_number);
}

void __cdecl default_free_memory(void* memory) noexcept {
  koeicda_free(memory);
}

int __stdcall default_get_locale_info(
    std::uint32_t locale, std::uint32_t information_type,
    char* destination, int capacity) noexcept {
#if defined(_WIN32)
  return ::GetLocaleInfoA(
      static_cast<LCID>(locale), static_cast<LCTYPE>(information_type),
      destination, capacity);
#else
  (void)locale;
  (void)information_type;
  (void)destination;
  (void)capacity;
  return 0;
#endif
}

std::int32_t __cdecl default_parse_long(const char* text) noexcept {
  return koeicda_atol(text);
}

int __stdcall default_get_code_page_info(
    std::uint32_t code_page, KoeicdaCodePageInfo* info) noexcept {
#if defined(_WIN32)
  return ::GetCPInfo(code_page, reinterpret_cast<CPINFO*>(info));
#else
  (void)code_page;
  (void)info;
  return 0;
#endif
}

std::uint32_t __stdcall default_get_oem_code_page() noexcept {
#if defined(_WIN32)
  return ::GetOEMCP();
#else
  return 0;
#endif
}

std::uint32_t __stdcall default_get_ansi_code_page() noexcept {
#if defined(_WIN32)
  return ::GetACP();
#else
  return 0;
#endif
}

int __cdecl default_map_string(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, std::uint32_t invalid_character_error) noexcept {
#if defined(_WIN32)
  return map_koeicda_string_a(
      locale, flags, source, source_length, destination, destination_length,
      code_page, static_cast<int>(invalid_character_error));
#else
  (void)locale;
  (void)flags;
  (void)source;
  (void)source_length;
  (void)destination;
  (void)destination_length;
  (void)code_page;
  (void)invalid_character_error;
  return 0;
#endif
}

int __cdecl default_get_string_type(
    std::uint32_t info_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int report_errors) noexcept {
  return get_koeicda_string_type_a(
      info_type, source, source_length, character_types, code_page, locale,
      report_errors);
}

std::uint32_t __cdecl default_memory_size(const void* memory) noexcept {
  return koeicda_memory_size(memory);
}

constexpr std::array<std::uint16_t, 0x101> kStaticLocaleClassificationTable{{
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0020U, 0x0028U, 0x0028U, 0x0028U, 0x0028U, 0x0028U, 0x0020U, 0x0020U,
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U, 0x0020U,
    0x0048U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U, 0x0084U,
    0x0084U, 0x0084U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0081U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U, 0x0001U,
    0x0001U, 0x0001U, 0x0001U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0010U,
    0x0010U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0082U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U, 0x0002U,
    0x0002U, 0x0002U, 0x0002U, 0x0010U, 0x0010U, 0x0010U, 0x0010U, 0x0020U,
}};

KoeicdaLocaleTimeData static_locale_time_storage{};
KoeicdaLocaleInfo static_locale_storage{};
KoeicdaLocaleInfo* default_thread_locale_pointer = nullptr;
constexpr char kLocaleNumericDot[] = ".";
constexpr char kLocaleEmptyString[] = "";

void reset_locale_fallback_storage() noexcept {
  static_locale_time_storage = {};
  static_locale_storage = {};
  static_locale_storage.reference_count = 1U;
  static_locale_storage.classification_table =
      const_cast<std::uint16_t*>(kStaticLocaleClassificationTable.data());
  static_locale_storage.time_reference = &static_locale_time_storage;
  default_thread_locale_pointer = &static_locale_storage;
}

struct LocaleFallbackInitializer {
  LocaleFallbackInitializer() noexcept { reset_locale_fallback_storage(); }
};

LocaleFallbackInitializer locale_fallback_initializer{};

void* __cdecl default_reallocate(void* memory, std::uint32_t size) noexcept {
  return reallocate_memory(memory, size);
}

const KoeicdaRuntimeDependencies kDefaultDependencies = {
    &default_onexit,
    &default_call_new_handler,
    &default_heap_allocate,
    &default_report_cookie_failure,
    &default_rtl_unwind,
    &default_xcpt_filter,
    &default_set_multibyte_code_page,
    &default_message_write,
    nullptr,
    &default_local_unwind,
    &default_heap_size,
    &default_runtime_lock,
    &default_runtime_unlock,
    &default_free_memory,
    &default_get_locale_info,
    &default_parse_long,
    &default_memory_size,
    &default_reallocate,
    0,
    0,
    0,
    0,
    0,
    {0, {}, 0},
    &default_sbcs_state,
    {0, nullptr},
    {0, 0, nullptr},
    nullptr,
    0,
    {{nullptr, nullptr, nullptr}},
    {{nullptr, nullptr, nullptr}},
    {{nullptr, nullptr, nullptr},
     {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr}},
    {{nullptr, nullptr, nullptr},
     {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr}},
    &default_onexit_storage,
    {},
    {},
    &default_get_code_page_info,
    &default_get_oem_code_page,
    &default_get_ansi_code_page,
    &default_map_string,
    &default_get_string_type,
    {},
};

KoeicdaRuntimeDependencies dependencies = kDefaultDependencies;

namespace {

constexpr std::uintptr_t kNativeSbcsBytes = 0x10008DCCU;
constexpr std::uintptr_t kNativeSbcsUpperLower = 0x10008F00U;
constexpr std::uintptr_t kNativeAutomaticCodePage = 0x10008BE4U;
constexpr std::uintptr_t kNativeMultibyteCacheBlock = 0x10008DD0U;
constexpr std::uintptr_t kNativeProcessCodePage = 0x10008CA0U;

bool uses_native_sbcs(const KoeicdaSbcsState* state) noexcept {
  return state == &default_sbcs_state && native_image_is_mapped();
}

std::array<std::uint8_t, 0x130>& sbcs_bytes(
    KoeicdaSbcsState* state) noexcept {
  if (uses_native_sbcs(state)) {
    return *reinterpret_cast<std::array<std::uint8_t, 0x130>*>(
        koeicda_native_address(kNativeSbcsBytes));
  }
  return state->bytes;
}

std::array<std::uint8_t, 0x100>& sbcs_upper_lower_map(
    KoeicdaSbcsState* state) noexcept {
  if (uses_native_sbcs(state)) {
    return *reinterpret_cast<std::array<std::uint8_t, 0x100>*>(
        koeicda_native_address(kNativeSbcsUpperLower));
  }
  return state->upper_lower_map;
}

std::uint32_t& sbcs_automatic_code_page(
    KoeicdaSbcsState* state) noexcept {
  if (uses_native_sbcs(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeAutomaticCodePage));
  }
  return state->automatic_code_page;
}

std::uint8_t*& multibyte_cache_block(
    KoeicdaSbcsState* state) noexcept {
  if (uses_native_sbcs(state)) {
    return *reinterpret_cast<std::uint8_t**>(
        koeicda_native_address(kNativeMultibyteCacheBlock));
  }
  return dependencies.multibyte_cache.block;
}

std::uint32_t& multibyte_process_code_page(
    KoeicdaSbcsState* state) noexcept {
  if (uses_native_sbcs(state)) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeProcessCodePage));
  }
  return dependencies.multibyte_cache.process_code_page;
}

}  // namespace

namespace {

constexpr std::uintptr_t kNativeExceptionContextEaxPreferredAddress = 0x10008544U;
constexpr std::uintptr_t kNativeExceptionContextArgumentPreferredAddress = 0x10008548U;
constexpr std::uintptr_t kNativeExceptionContextFramePreferredAddress = 0x1000854CU;
constexpr std::uintptr_t kNativeBannerModePreferredAddress = 0x10008914U;
constexpr std::uintptr_t kNativeBannerSecondaryModePreferredAddress = 0x10008918U;
constexpr std::uintptr_t kNativeHeapTypePreferredAddress = 0x10008920U;
constexpr std::uintptr_t kNativeHeapVersionPreferredAddress = 0x1000892CU;
constexpr std::uintptr_t kNativeEnvironmentStringsPreferredAddress = 0x1000890CU;
constexpr std::uintptr_t kNativeEnvironmentEntriesPreferredAddress = 0x10008940U;
constexpr std::uintptr_t kNativeRuntimeHeapPreferredAddress = 0x10009000U;
constexpr std::uintptr_t kNativeRuntimeHeapModePreferredAddress = 0x10009004U;
constexpr std::uintptr_t kNativeEnvironmentInitializedPreferredAddress = 0x10009120U;
constexpr std::uintptr_t kNativeOnexitCursorPreferredAddress = 0x10009124U;
constexpr std::uintptr_t kNativeOnexitAllocationPreferredAddress = 0x10009128U;
constexpr std::uintptr_t kNativeMultibyteInitializedPreferredAddress = 0x1000912CU;
constexpr std::uintptr_t kNativeBannerCallbackPreferredAddress = 0x10008A84U;
constexpr std::uintptr_t kNativeSmallBlockCountPreferredAddress = 0x10008DB4U;
constexpr std::uintptr_t kNativeSmallBlockBlocksPreferredAddress = 0x10008DB8U;
constexpr std::uintptr_t kNativeSecurityCookiePreferredAddress = 0x10008550U;
constexpr std::uintptr_t kNativeNewHandlerModePreferredAddress = 0x10008BECU;
constexpr std::uintptr_t kNativeProcessCodePagePreferredAddress = 0x10008CA0U;
constexpr std::uintptr_t kNativeMultibyteCachePreferredAddress = 0x10008DD0U;
constexpr std::uintptr_t kNativeGlobalUnwindContinuationPreferredAddress =
    0x10004198U;

template <typename T>
T& native_scalar(T& fallback, std::uintptr_t preferred_address) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<T*>(
        koeicda_native_address(preferred_address));
  }
  return fallback;
}

std::uint32_t& heap_type_value() noexcept {
  return native_scalar(dependencies.heap_state.type,
                       kNativeHeapTypePreferredAddress);
}

std::uint32_t& heap_version_value() noexcept {
  return native_scalar(dependencies.heap_state.version,
                       kNativeHeapVersionPreferredAddress);
}

std::uint32_t& multibyte_initialized_value() noexcept {
  return native_scalar(dependencies.multibyte_initialized,
                       kNativeMultibyteInitializedPreferredAddress);
}

std::uint32_t& banner_mode_value() noexcept {
  return native_scalar(dependencies.banner_mode,
                       kNativeBannerModePreferredAddress);
}

std::uint32_t& banner_secondary_mode_value() noexcept {
  return native_scalar(dependencies.banner_secondary_mode,
                       kNativeBannerSecondaryModePreferredAddress);
}

KoeicdaBannerCallback banner_callback_value() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<KoeicdaBannerCallback*>(
        koeicda_native_address(kNativeBannerCallbackPreferredAddress));
  }
  return dependencies.banner_callback;
}

std::uint32_t& small_block_count_value() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeSmallBlockCountPreferredAddress));
  }
  if (dependencies.small_blocks.blocks != nullptr ||
      dependencies.small_blocks.count != 0U) {
    return dependencies.small_blocks.count;
  }
  return koeicda_crt_small_block_heap_fallback().region_count;
}

const std::uint8_t* small_block_blocks_value() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<const std::uint8_t**>(
        koeicda_native_address(kNativeSmallBlockBlocksPreferredAddress));
  }
  if (dependencies.small_blocks.blocks != nullptr ||
      dependencies.small_blocks.count != 0U) {
    return dependencies.small_blocks.blocks;
  }
  return static_cast<const std::uint8_t*>(
      koeicda_crt_small_block_heap_fallback().allocation);
}

char*& environment_strings_value() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<char**>(
        koeicda_native_address(kNativeEnvironmentStringsPreferredAddress));
  }
  return dependencies.process_environment.strings;
}

char**& environment_entries_value() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<char***>(
        koeicda_native_address(kNativeEnvironmentEntriesPreferredAddress));
  }
  return dependencies.process_environment.entries;
}

std::uint32_t& environment_initialized_value() noexcept {
  return native_scalar(dependencies.process_environment.initialized,
                       kNativeEnvironmentInitializedPreferredAddress);
}

void*& onexit_allocation_value() noexcept {
  if (native_image_is_mapped() &&
      dependencies.onexit_storage == &default_onexit_storage) {
    return *reinterpret_cast<void**>(
        koeicda_native_address(kNativeOnexitAllocationPreferredAddress));
  }
  return dependencies.onexit_storage->allocation;
}

void*& onexit_cursor_value() noexcept {
  if (native_image_is_mapped() &&
      dependencies.onexit_storage == &default_onexit_storage) {
    return *reinterpret_cast<void**>(
        koeicda_native_address(kNativeOnexitCursorPreferredAddress));
  }
  return dependencies.onexit_storage->cursor;
}

}  // namespace

}  // namespace

KoeicdaRuntimeDependencies& koeicda_runtime_dependencies() noexcept {
  return dependencies;
}

KoeicdaLocaleDefaults koeicda_locale_defaults() noexcept {
  auto defaults = dependencies.locale_defaults;
  if (!native_image_is_mapped()) {
    if (defaults.thread == nullptr) {
      defaults.thread = default_thread_locale_pointer;
    }
    if (defaults.static_thread == nullptr) {
      defaults.static_thread = &static_locale_storage;
    }
    return defaults;
  }
  const auto address = [](std::uintptr_t preferred) noexcept {
    return reinterpret_cast<const void*>(
        koeicda_native_address(preferred));
  };
  const auto slot = [&address](std::uintptr_t preferred) noexcept {
    return *reinterpret_cast<const void* const*>(address(preferred));
  };
  if (defaults.shared == nullptr) defaults.shared = slot(0x10008C60U);
  if (defaults.numeric == nullptr) defaults.numeric = slot(0x10008DACU);
  if (defaults.monetary == nullptr) defaults.monetary = slot(0x10008DA8U);
  if (defaults.category == nullptr) defaults.category = slot(0x10008DA4U);
  if (defaults.time == nullptr) defaults.time = slot(0x10008C5CU);
  if (defaults.thread == nullptr) {
    defaults.thread = slot(0x1000830CU);
  }
  if (defaults.static_thread == nullptr) {
    defaults.static_thread = address(0x100082B8U);
  }
  return defaults;
}

KoeicdaLocaleInfo*& koeicda_default_thread_locale_fallback() noexcept {
  return default_thread_locale_pointer;
}

KoeicdaLocaleInfo* koeicda_static_thread_locale_fallback() noexcept {
  return &static_locale_storage;
}

std::uint32_t& koeicda_heap_type_value() noexcept {
  return heap_type_value();
}

std::uint32_t& koeicda_heap_version_value() noexcept {
  return heap_version_value();
}

std::uint32_t& koeicda_new_handler_mode_value() noexcept {
  return native_scalar(dependencies.new_handler_mode,
                       kNativeNewHandlerModePreferredAddress);
}

std::uint32_t& koeicda_banner_mode_value() noexcept {
  return banner_mode_value();
}

std::uint32_t& koeicda_banner_secondary_mode_value() noexcept {
  return banner_secondary_mode_value();
}

std::uint8_t*& koeicda_multibyte_cache_block_value() noexcept {
  return multibyte_cache_block(&default_sbcs_state);
}

std::uint32_t& koeicda_multibyte_process_code_page_value() noexcept {
  return multibyte_process_code_page(&default_sbcs_state);
}

char*& koeicda_environment_strings_value() noexcept {
  return environment_strings_value();
}

char** koeicda_environment_strings_fallback_storage() noexcept {
  return &dependencies.process_environment.strings;
}

void*& koeicda_onexit_allocation_fallback() noexcept {
  return default_onexit_storage.allocation;
}

void*& koeicda_onexit_cursor_fallback() noexcept {
  return default_onexit_storage.cursor;
}

std::uint32_t& resolve_koeicda_new_handler_mode(
    std::uint32_t* configured) noexcept {
  if (configured == &dependencies.new_handler_mode &&
      native_image_is_mapped()) {
    return koeicda_new_handler_mode_value();
  }
  return *configured;
}

void reset_koeicda_runtime_dependencies() noexcept {
  default_sbcs_state = {};
  reset_locale_fallback_storage();
  reset_koeicda_get_string_type_dependencies();
  dependencies = kDefaultDependencies;
  if (!native_image_is_mapped()) {
    dependencies.default_locale_numeric.values = {
        kLocaleNumericDot, kLocaleEmptyString, kLocaleEmptyString};
    dependencies.static_locale_numeric.values = {
        kLocaleNumericDot, kLocaleEmptyString, kLocaleEmptyString};
    dependencies.default_locale_monetary.values = {
        kLocaleEmptyString, kLocaleEmptyString, kLocaleEmptyString,
        kLocaleEmptyString, kLocaleEmptyString, kLocaleEmptyString,
        kLocaleEmptyString};
    dependencies.static_locale_monetary.values = {
        kLocaleEmptyString, kLocaleEmptyString, kLocaleEmptyString,
        kLocaleEmptyString, kLocaleEmptyString, kLocaleEmptyString,
        kLocaleEmptyString};
  }
}

// 0x10002041 iterates an empty runtime-check descriptor range.
void __cdecl initialize_runtime_checks() noexcept {}

// 0x100020C9 selects the small-block heap only for heap type two when the
// reported version is greater than four; every other case selects type three.
std::uint32_t __cdecl select_heap_mode() noexcept {
  return heap_type_value() == 2U && heap_version_value() > 4U
             ? 1U
             : 3U;
}

// 0x10002AF2 clears selected fields inside 0x10008DCC..0x10008EFB.
void __cdecl reset_sbcs_state() noexcept {
  auto* const state = dependencies.sbcs_state;
  auto& bytes = sbcs_bytes(state);
  constexpr std::size_t kBase = 0x10008DCCU;
  constexpr std::size_t kTable = 0x10008DE0U - kBase;
  constexpr std::size_t kTableSize = 0x101;
  std::fill_n(bytes.begin() + kTable, kTableSize,
              static_cast<std::uint8_t>(0));
  auto clear_word = [&bytes](std::size_t address) {
    const auto offset = address - kBase;
    std::fill_n(bytes.begin() + offset, sizeof(std::uint32_t),
                static_cast<std::uint8_t>(0));
  };
  clear_word(0x10008EE4U);
  clear_word(0x10008DD4U);
  clear_word(0x10008DCCU);
  clear_word(0x10008EF0U);
  clear_word(0x10008EF4U);
  clear_word(0x10008EF8U);
}

// 0x100028DF is another entry onto the file-I/O unlock path.
void __cdecl release_file_io_lock_alias() noexcept {
  release_file_io_lock();
}

// 0x10002ABA releases CRT lock 12.
void __cdecl release_crt_lock_12_alias() noexcept {
  release_crt_lock_12();
}

// 0x10002F7E releases CRT lock 13.
void __cdecl release_crt_lock_13_alias() noexcept {
  release_crt_lock_13();
}

// 0x100028E5 maps a non-null onexit result to zero and null to minus one.
int __cdecl register_exit_handler(KoeicdaExitHandler handler) noexcept {
  return register_onexit_handler(handler) == nullptr ? -1 : 0;
}

// 0x10003AC8 invokes the registered new handler when present and returns one
// only when that handler returns a nonzero result.
int __cdecl call_new_handler(std::uint32_t size) noexcept {
  if (dependencies.call_new_handler == nullptr) return 0;
  return dependencies.call_new_handler(size) != 0 ? 1 : 0;
}

// 0x10003C66 retries allocation through the new handler while enabled.
void* __cdecl allocate_with_new_handler(
    std::uint32_t size, std::uint32_t enable_new_handler) noexcept {
  if (size > kMaximumHeapRequest) return nullptr;
  for (;;) {
    void* allocation = dependencies.heap_allocate(size);
    if (allocation != nullptr || enable_new_handler == 0) {
      return allocation;
    }
    if (call_new_handler(size) == 0) return nullptr;
  }
}

// 0x10003C92 supplies the DLL's global new-handler mode to 0x10003C66.
void* __cdecl malloc_with_runtime_new_mode(std::uint32_t size) noexcept {
  auto& new_handler_mode = native_scalar(
      dependencies.new_handler_mode, kNativeNewHandlerModePreferredAddress);
  return allocate_with_new_handler(size, new_handler_mode);
}

// 0x100046E5 compares the fastcall cookie with the process cookie and tail
// transfers to the failure reporter only when they differ.
void __fastcall verify_security_cookie(void* cookie) noexcept {
  auto& expected_cookie = native_scalar(
      dependencies.expected_cookie, kNativeSecurityCookiePreferredAddress);
  if (reinterpret_cast<std::uintptr_t>(cookie) !=
      static_cast<std::uintptr_t>(expected_cookie)) {
    dependencies.report_cookie_failure();
  }
}

// 0x100056CD leaves an already initialized cookie untouched; otherwise it
// mixes process time, IDs, tick count and performance-counter values.
void __cdecl initialize_security_cookie() noexcept {
  auto& cookie = native_scalar(
      dependencies.expected_cookie, kNativeSecurityCookiePreferredAddress);
  if (cookie != 0U && cookie != 0xBB40E64EU) return;

  ::FILETIME system_time{};
  ::GetSystemTimeAsFileTime(&system_time);
  const auto process_id = ::GetCurrentProcessId();
  const auto thread_id = ::GetCurrentThreadId();
  const auto tick_count = ::GetTickCount();
  ::LARGE_INTEGER performance_counter{};
  ::QueryPerformanceCounter(&performance_counter);
  cookie = system_time.dwHighDateTime ^ system_time.dwLowDateTime ^
      process_id ^ thread_id ^ tick_count ^
      static_cast<std::uint32_t>(performance_counter.HighPart) ^
      performance_counter.LowPart;
  if (cookie == 0U) cookie = 0xBB40E64EU;
}

// 0x10003AF0 fills count bytes with the low byte of value. A zero count
// returns the destination without touching memory.
void* __cdecl koeicda_fill_memory(
    void* destination, int value, std::uint32_t count) noexcept {
  if (count == 0) return destination;
  return std::memset(destination, value & 0xFF, count);
}

// 0x10003CB0 copies the source through and including its terminating NUL,
// then returns the original destination.
void* __cdecl koeicda_copy_string(
    void* destination, const char* source) noexcept {
  auto* output = static_cast<char*>(destination);
  do {
    *output = *source;
    ++output;
    ++source;
  } while (source[-1] != '\0');
  return destination;
}

// 0x10003CC0 scans to the destination terminator, appends the source through
// its terminating NUL, then returns the original destination.
void* __cdecl koeicda_concatenate_string(
    void* destination, const char* source) noexcept {
  auto* output = static_cast<char*>(destination);
  while (*output != '\0') ++output;
  do {
    *output = *source;
    ++output;
    ++source;
  } while (source[-1] != '\0');
  return destination;
}

// 0x10003DB0 scans bytewise until NUL and returns a 32-bit length.
std::uint32_t __cdecl koeicda_string_length(const char* source) noexcept {
  const char* cursor = source;
  while (*cursor != '\0') ++cursor;
  return static_cast<std::uint32_t>(cursor - source);
}

// 0x10004590 copies up to count bytes. If the source terminates first, the
// remaining destination bytes are zero-filled; otherwise no terminator is
// appended. The original destination is returned in either case.
void* __cdecl koeicda_copy_string_bounded(
    void* destination, const char* source, std::uint32_t count) noexcept {
  if (count == 0) return destination;
  auto* output = static_cast<char*>(destination);
  while (count != 0) {
    const char value = *source;
    ++source;
    *output = value;
    ++output;
    --count;
    if (value == '\0') {
      while (count != 0) {
        *output = '\0';
        ++output;
        --count;
      }
      break;
    }
  }
  return destination;
}

// 0x10003E40 selects its copy direction from address and overlap ordering, so
// even overlapping ranges retain memmove semantics.
void* __cdecl koeicda_memory_copy(
    void* destination, const void* source, std::uint32_t count) noexcept {
  return std::memmove(destination, source, count);
}

// 0x10005390 has the same overlap-safe direction selection and observable
// byte result as the adjacent memory-copy routine.
void* __cdecl koeicda_memory_move(
    void* destination, const void* source, std::uint32_t count) noexcept {
  return std::memmove(destination, source, count);
}

// 0x10004F50 compares only the first string's bounded prefix. The prefix
// scan includes a terminating NUL when one occurs before count, so equal NULs
// can end the comparison while a NUL-versus-non-NUL suffix is still unequal.
int __cdecl koeicda_compare_string_bounded(
    const char* first, const char* second, std::uint32_t count) noexcept {
  if (count == 0) return 0;

  std::uint32_t remaining = count;
  const char* scan = first;
  char value;
  do {
    if (remaining == 0) break;
    --remaining;
    value = *scan;
    ++scan;
  } while (value != '\0');

  std::uint32_t compare_count = count - remaining;
  char first_value = '\0';
  char second_value = '\0';
  do {
    if (compare_count == 0) break;
    --compare_count;
    first_value = *first;
    second_value = *second;
    ++first;
    ++second;
  } while (first_value == second_value);

  const auto first_byte = static_cast<unsigned char>(first_value);
  const auto second_byte = static_cast<unsigned char>(second_value);
  if (second_byte <= first_byte) {
    return first_byte == second_byte ? 0 : 1;
  }
  return -1;
}

namespace {

void build_character_set(
    const char* control, std::array<bool, 256>& present) noexcept {
  present.fill(false);
  for (;;) {
    const auto value = static_cast<unsigned char>(*control);
    if (value == 0) return;
    ++control;
    present[value] = true;
  }
}

}  // namespace

// 0x10004BF0 builds the same 256-bit character set and returns the byte count
// before the first member, excluding the terminating NUL from that count.
std::uint32_t __cdecl koeicda_span_not_in_character_set(
    const char* string, const char* control) noexcept {
  std::array<bool, 256> present{};
  build_character_set(control, present);
  std::uint32_t length = 0;
  for (;;) {
    const auto value = static_cast<unsigned char>(*string);
    if (value == 0) return length;
    ++string;
    if (present[value]) return length;
    ++length;
  }
}

// 0x10004F90 returns the first string byte present in control, or null when
// the terminating NUL is reached first.
char* __cdecl koeicda_find_character_in_set(
    const char* string, const char* control) noexcept {
  std::array<bool, 256> present{};
  build_character_set(control, present);
  for (;;) {
    const auto value = static_cast<unsigned char>(*string);
    if (value == 0) return nullptr;
    char* current = const_cast<char*>(string);
    ++string;
    if (present[value]) return current;
  }
}

// 0x10002361 translates only the native C++ exception code and otherwise
// returns zero without consulting the exception filter.
int __cdecl translate_cxx_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  constexpr std::uint32_t kCppExceptionCode = 0xE06D7363U;
  if (exception_code != kCppExceptionCode) return 0;
  return dependencies.xcpt_filter(kCppExceptionCode, exception_pointers);
}

// 0x10002F87 selects the automatic multibyte code page once, records that the
// initialization occurred and always returns zero.
std::uint32_t __cdecl initialize_multibyte_table() noexcept {
  auto& initialized = multibyte_initialized_value();
  if (initialized == 0U) {
    dependencies.set_multibyte_code_page(-3);
    initialized = 1U;
  }
  return 0;
}

int __cdecl initialize_multibyte_table_initializer() noexcept {
  return static_cast<int>(initialize_multibyte_table());
}

// 0x10002B1B refreshes byte classification and upper/lower mappings from the
// active code page. Lead-byte ranges become spaces before the case-mapping
// queries, and classification bits 0x10/0x20 drive the resulting map entries.
void __cdecl set_sbcs_upper_lower() noexcept {
  auto* const state = dependencies.sbcs_state;
  auto& bytes = sbcs_bytes(state);
  auto& upper_lower = sbcs_upper_lower_map(state);
  std::uint32_t code_page = 0;
  std::memcpy(&code_page, bytes.data() + 0x118,
              sizeof(code_page));
  std::uint32_t locale = 0;
  std::memcpy(&locale, bytes.data(), sizeof(locale));
  auto* classification = bytes.data() + 0x15;
  auto* mapped = upper_lower.data();

  KoeicdaCodePageInfo info{};
  if (dependencies.get_code_page_info(code_page, &info) == 1) {
    std::array<char, 0x100> characters{};
    for (std::size_t index = 0; index < characters.size(); ++index) {
      characters[index] = static_cast<char>(index);
    }
    characters[0] = ' ';
    for (std::size_t index = 0;
         index + 1 < info.lead_byte.size() && info.lead_byte[index] != 0;
         index += 2) {
      const auto first = info.lead_byte[index];
      const auto last = info.lead_byte[index + 1];
      if (last == 0 || first > last) continue;
      std::fill(characters.begin() + first,
                characters.begin() + last + 1, ' ');
    }

    std::array<std::uint16_t, 0x100> character_types{};
    std::array<char, 0x100> upper{};
    std::array<char, 0x100> lower{};
    dependencies.get_string_type(
        1, characters.data(), 0x100, character_types.data(), code_page,
        locale, 0);
    dependencies.map_string(
        locale, 0x100, characters.data(), 0x100, upper.data(), 0x100,
        code_page, 0);
    dependencies.map_string(
        locale, 0x200, characters.data(), 0x100, lower.data(), 0x100,
        code_page, 0);
    for (std::size_t index = 0; index < characters.size(); ++index) {
      if ((character_types[index] & 1U) != 0) {
        classification[index] |= 0x10U;
        mapped[index] = static_cast<std::uint8_t>(upper[index]);
      } else if ((character_types[index] & 2U) != 0) {
        classification[index] |= 0x20U;
        mapped[index] = static_cast<std::uint8_t>(lower[index]);
      } else {
        mapped[index] = 0;
      }
    }
    return;
  }

  for (std::size_t index = 0; index < 0x100; ++index) {
    if (index >= 'A' && index <= 'Z') {
      classification[index] |= 0x10U;
      mapped[index] = static_cast<std::uint8_t>(index + 0x20U);
    } else if (index >= 'a' && index <= 'z') {
      classification[index] |= 0x20U;
      mapped[index] = static_cast<std::uint8_t>(index - 0x20U);
    } else {
      mapped[index] = 0;
    }
  }
}

// 0x10002CA7 installs one code page while the multibyte lock is held. The
// five packaged East Asian tables take precedence over GetCPInfo; the dynamic
// path marks lead bytes with bit four and all nontrivial bytes with bit eight.
int __cdecl set_multibyte_code_page_locked(
    std::uint32_t code_page) noexcept {
  auto* const state = dependencies.sbcs_state;
  auto& bytes = sbcs_bytes(state);
  auto& automatic_code_page = sbcs_automatic_code_page(state);
  constexpr std::size_t kClassificationBlock = 0x14U;
  constexpr std::size_t kClassificationSize = 0x101U;
  constexpr std::size_t kClassification = 0x15U;
  constexpr std::size_t kMultibyte = 0x08U;
  constexpr std::size_t kLocale = 0x00U;
  constexpr std::size_t kCodePage = 0x118U;
  constexpr std::size_t kMetadata0 = 0x124U;
  constexpr std::size_t kMetadata1 = 0x128U;
  constexpr std::size_t kMetadata2 = 0x12CU;

  auto clear_classification = [&bytes]() {
    std::fill_n(bytes.begin() + kClassificationBlock,
                kClassificationSize, static_cast<std::uint8_t>(0));
  };
  auto write_word = [&bytes](std::size_t offset, std::uint32_t value) {
    std::memcpy(bytes.data() + offset, &value, sizeof(value));
  };

  if (code_page != 0U) {
    const auto built_in = std::find_if(
        kBuiltInCodePages.begin(), kBuiltInCodePages.end(),
        [code_page](const KoeicdaBuiltInCodePage& entry) {
          return entry.code_page == code_page;
        });
    if (built_in != kBuiltInCodePages.end()) {
      clear_classification();
      constexpr std::array<std::uint8_t, 4> kCategoryMasks{
          1U, 2U, 4U, 8U};
      for (std::size_t group = 0; group < built_in->ranges.size();
           ++group) {
        const auto& ranges = built_in->ranges[group];
        for (std::size_t index = 0;
             index + 1 < ranges.size() && ranges[index] != 0;
             index += 2) {
          const std::uint32_t first = ranges[index];
          const std::uint32_t last = ranges[index + 1];
          if (last == 0) break;
          for (std::uint32_t value = first; value <= last; ++value) {
            bytes[kClassification + value] |= kCategoryMasks[group];
          }
        }
      }
      write_word(kCodePage, code_page);
      write_word(kMultibyte, 1U);
      write_word(kLocale, code_page_to_locale_id(code_page));
      write_word(kMetadata0, built_in->field_04);
      write_word(kMetadata1, built_in->field_08);
      write_word(kMetadata2, built_in->field_0c);
      set_sbcs_upper_lower();
      return 0;
    }

    KoeicdaCodePageInfo info{};
    if (dependencies.get_code_page_info(code_page, &info) == 1) {
      clear_classification();
      write_word(kCodePage, code_page);
      write_word(kLocale, 0U);
      if (info.maximum_character_size < 2U) {
        write_word(kMultibyte, 0U);
      } else {
        for (std::size_t index = 0;
             index + 1 < info.lead_byte.size() &&
             info.lead_byte[index] != 0;
             index += 2) {
          const std::uint32_t first = info.lead_byte[index];
          const std::uint32_t last = info.lead_byte[index + 1];
          if (last == 0) break;
          for (std::uint32_t value = first; value <= last; ++value) {
            bytes[kClassification + value] |= 0x04U;
          }
        }
        for (std::uint32_t value = 1; value < 0xFFU; ++value) {
          bytes[kClassification + value] |= 0x08U;
        }
        write_word(kLocale, code_page_to_locale_id(code_page));
        write_word(kMultibyte, 1U);
      }
      write_word(kMetadata0, 0U);
      write_word(kMetadata1, 0U);
      write_word(kMetadata2, 0U);
      set_sbcs_upper_lower();
      return 0;
    }
    if (automatic_code_page == 0U) return -1;
  }

  reset_sbcs_state();
  set_sbcs_upper_lower();
  return 0;
}

// 0x10002E37 resolves automatic code-page requests under CRT lock 13,
// installs that page, and snapshots the resulting SBCS tables into a
// 0x220-byte cache block. A cached block is reusable only while its first
// word is still zero; otherwise a replacement block is allocated.
int __cdecl set_multibyte_code_page(int requested_code_page) noexcept {
  constexpr int kMultibyteLock = 13;
  constexpr std::uint32_t kCacheSize = 0x220U;
  constexpr std::size_t kStateCodePage = 0x118U;
  constexpr std::size_t kStateMetadata = 0x124U;
  constexpr std::size_t kStateClassification = 0x14U;
  constexpr std::size_t kCacheMetadata = 0x10U;
  constexpr std::size_t kCacheClassification = 0x1CU;
  constexpr std::size_t kCacheCaseMap = 0x11DU;

  int result = -1;
  dependencies.lock(kMultibyteLock);

  auto* const state = dependencies.sbcs_state;
  auto& bytes = sbcs_bytes(state);
  auto& automatic_code_page = sbcs_automatic_code_page(state);
  auto& cache_block = multibyte_cache_block(state);
  auto& process_code_page = multibyte_process_code_page(state);
  automatic_code_page = 0;
  std::uint32_t code_page = static_cast<std::uint32_t>(requested_code_page);
  if (requested_code_page == -2) {
    automatic_code_page = 1;
    code_page = dependencies.get_oem_code_page();
  } else if (requested_code_page == -3) {
    automatic_code_page = 1;
    code_page = dependencies.get_ansi_code_page();
  } else if (requested_code_page == -4) {
    automatic_code_page = 1;
    code_page = process_code_page;
  }

  std::uint32_t installed_code_page = 0;
  std::memcpy(&installed_code_page, bytes.data() + kStateCodePage,
              sizeof(installed_code_page));
  if (code_page == installed_code_page) {
    result = 0;
  } else {
    auto* prior_cache = cache_block;
    auto* cache = prior_cache;
    std::uint32_t cache_state = 0;
    if (prior_cache != nullptr) {
      std::memcpy(&cache_state, prior_cache, sizeof(cache_state));
    }
    if (prior_cache == nullptr || cache_state != 0U) {
      cache = static_cast<std::uint8_t*>(
          malloc_with_runtime_new_mode(kCacheSize));
    }

    if (cache != nullptr) {
      result = set_multibyte_code_page_locked(code_page);
      if (result == 0) {
        const std::uint32_t zero = 0;
        std::memcpy(cache, &zero, sizeof(zero));
        std::memcpy(cache + 0x04, bytes.data() + kStateCodePage,
                    sizeof(installed_code_page));
        std::memcpy(cache + 0x08, bytes.data() + 0x08,
                    sizeof(std::uint32_t));
        std::memcpy(cache + 0x0C, bytes.data(), sizeof(std::uint32_t));
        std::memcpy(cache + kCacheMetadata,
                    bytes.data() + kStateMetadata, 10);
        std::memcpy(cache + kCacheClassification,
                    bytes.data() + kStateClassification, 0x101);
        cache_block = cache;
        std::memcpy(bytes.data() + 0x04, &cache, sizeof(cache));
        std::memcpy(cache + kCacheCaseMap,
                    sbcs_upper_lower_map(state).data(), 0x100);
      }
    }
    if (result == -1 && cache != cache_block) {
      koeicda_free(cache);
    }
  }

  dependencies.unlock(kMultibyteLock);
  return result;
}

// 0x10002648 emits the two fatal-error messages and optional callback only
// when the primary mode is one or the primary mode is zero and the secondary
// mode is one.
void __cdecl display_runtime_banner() noexcept {
  const auto mode = banner_mode_value();
  if (mode != 1U &&
      !(mode == 0U && banner_secondary_mode_value() == 1U)) {
    return;
  }
  dependencies.message_write(0xFCU);
  const auto callback = banner_callback_value();
  if (callback != nullptr) {
    callback();
  }
  dependencies.message_write(0xFFU);
}

void write_runtime_message(std::uint32_t message) noexcept {
  dependencies.message_write(message);
}

// 0x10002FED walks 0x14-byte small-block descriptors and returns the first
// whose base lies no more than 0xFFFFF below the requested address.
void* __cdecl find_small_block_containing(std::uint32_t address) noexcept {
  auto cursor = small_block_blocks_value();
  const auto end = cursor +
      static_cast<std::size_t>(small_block_count_value()) * 0x14U;
  while (cursor < end) {
    std::uint32_t base = 0;
    std::memcpy(&base, cursor + 0x0C, sizeof(base));
    if (address - base < 0x100000U) {
      return const_cast<std::uint8_t*>(cursor);
    }
    cursor += 0x14;
  }
  return nullptr;
}

// 0x100028AD brackets the locked onexit registrar with the file-I/O lock.
KoeicdaExitHandler __cdecl register_onexit_handler(
    KoeicdaExitHandler handler) noexcept {
  acquire_file_io_lock();
  const auto result = dependencies.onexit(handler);
  release_file_io_lock();
  return result;
}

// 0x10004256 captures the hidden EAX value, the first stack argument and the
// active frame pointer into the fixed exception-context fields.
void capture_exception_context(
    std::uint32_t eax_value, void* frame,
    std::uint32_t stack_argument) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint32_t*>(koeicda_native_address(
        kNativeExceptionContextEaxPreferredAddress)) = eax_value;
    *reinterpret_cast<std::uint32_t*>(koeicda_native_address(
        kNativeExceptionContextArgumentPreferredAddress)) = stack_argument;
    *reinterpret_cast<void**>(koeicda_native_address(
        kNativeExceptionContextFramePreferredAddress)) = frame;
    return;
  }
  dependencies.exception_context = {eax_value, stack_argument, frame};
}

// 0x10004180 forwards the caller frame and fixed continuation 0x10004198 to
// RtlUnwind with a null exception record and null return value.
void __cdecl global_unwind_to_registered_handler(void* target_frame) noexcept {
  dependencies.rtl_unwind(
      target_frame,
      reinterpret_cast<void*>(koeicda_native_address(
          kNativeGlobalUnwindContinuationPreferredAddress)),
      nullptr, nullptr);
}

// 0x10005EDE forwards all four stdcall arguments to RtlUnwind.
void __stdcall rtl_unwind_thunk(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  dependencies.rtl_unwind(
      target_frame, target_ip, exception_record, return_value);
}

// 0x100024B6 transfers the two words embedded in the exception registration
// record to local unwinding while preserving the caller's EBP.
void __stdcall local_unwind_from_frame(void* frame) noexcept {
  auto* words = static_cast<std::uint32_t*>(frame);
  dependencies.local_unwind(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(words[6])),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(words[7])));
}

namespace {

std::uint8_t ascii_lower(std::uint8_t value) noexcept {
  return value >= 'A' && value <= 'Z'
             ? static_cast<std::uint8_t>(value + ('a' - 'A'))
             : value;
}

}  // namespace

// 0x10005880 compares NUL-terminated strings by folding only ASCII A-Z.
int __cdecl koeicda_ascii_compare_case_insensitive(
    const char* first, const char* second) noexcept {
  for (;;) {
    const auto left = static_cast<std::uint8_t>(*first++);
    const auto right = static_cast<std::uint8_t>(*second++);
    if (right == 0) return 0;
    if (left == right) continue;
    const auto folded_left = ascii_lower(left);
    const auto folded_right = ascii_lower(right);
    if (folded_left == folded_right) continue;
    return folded_left < folded_right ? -1 : 1;
  }
}

// 0x10005D00 performs the same comparison for at most count input bytes and
// reports the first unequal folded byte using the same signed ordering.
int __cdecl koeicda_ascii_compare_case_insensitive_bounded(
    const char* first, const char* second, std::uint32_t count) noexcept {
  if (count == 0) return 0;
  for (;;) {
    const auto left = static_cast<std::uint8_t>(*first++);
    const auto right = static_cast<std::uint8_t>(*second++);
    if (left == 0 || right == 0) {
      if (left == right) return 0;
      return left < right ? -1 : 1;
    }
    const auto folded_left = ascii_lower(left);
    const auto folded_right = ascii_lower(right);
    if (folded_left != folded_right) {
      return folded_left < folded_right ? -1 : 1;
    }
    if (--count == 0) return 0;
  }
}

// 0x100048A9 prefers the small-block allocation for heap mode three. The
// descriptor hit reports the stored allocation length minus the nine-byte
// native small-block header. Misses and other heap modes query HeapSize.
std::uint32_t __cdecl koeicda_memory_size(const void* memory) noexcept {
  std::uint32_t* runtime_heap_mode = nullptr;
  if (native_image_is_mapped()) {
    runtime_heap_mode = reinterpret_cast<std::uint32_t*>(
        koeicda_native_address(kNativeRuntimeHeapModePreferredAddress));
  } else if (dependencies.runtime_heap != nullptr ||
             dependencies.runtime_heap_mode != 0U) {
    runtime_heap_mode = &dependencies.runtime_heap_mode;
  } else {
    runtime_heap_mode = &koeicda_crt_heap_mode_fallback();
  }
  if (*runtime_heap_mode == 3U) {
    dependencies.lock(4);
    void* block = find_small_block_containing(
        static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory)));
    if (block != nullptr) {
      std::uint32_t stored_size = 0;
      std::memcpy(&stored_size, static_cast<const std::uint8_t*>(memory) - 4,
                  sizeof(stored_size));
      dependencies.unlock(4);
      return stored_size - 9U;
    }
    dependencies.unlock(4);
  }
  void* runtime_heap = nullptr;
  if (native_image_is_mapped()) {
    runtime_heap = *reinterpret_cast<void**>(
        koeicda_native_address(kNativeRuntimeHeapPreferredAddress));
  } else if (dependencies.runtime_heap != nullptr) {
    runtime_heap = dependencies.runtime_heap;
  } else {
    runtime_heap = koeicda_crt_heap_handle_fallback();
  }
  return dependencies.heap_size(runtime_heap, 0, memory);
}

// 0x10004AAF releases each locale numeric pointer unless it aliases the
// corresponding runtime-owned default.
void __cdecl release_locale_numeric_data(
    KoeicdaLocaleNumericData* data) noexcept {
  if (data == nullptr) return;
  for (std::size_t index = 0; index < data->values.size(); ++index) {
    const void* value = data->values[index];
    const auto default_value =
        dependencies.default_locale_numeric.values[index] != nullptr
            ? dependencies.default_locale_numeric.values[index]
            : (native_image_is_mapped()
                   ? *reinterpret_cast<const void* const*>(
                         koeicda_native_address(0x1000878CU + index * 4U))
                   : nullptr);
    const auto static_value =
        dependencies.static_locale_numeric.values[index] != nullptr
            ? dependencies.static_locale_numeric.values[index]
            : (native_image_is_mapped()
                   ? *reinterpret_cast<const void* const*>(
                         koeicda_native_address(0x1000878CU + index * 4U))
                   : nullptr);
    if (value != default_value && value != static_value) {
      dependencies.free(const_cast<void*>(value));
    }
  }
}

// 0x10005A39 queries LOCALE_IDEFAULTPAPERSIZE into a six-byte stack buffer
// and parses that decimal string. A failed query is reported as -1.
std::int32_t __cdecl koeicda_ansi_code_page(std::uint32_t locale) noexcept {
  char text[6];
  char terminating_guard = 0;
  if (dependencies.get_locale_info(locale, 0x1004U, text, 6) == 0) {
    return -1;
  }
  (void)terminating_guard;
  return dependencies.parse_long(text);
}

// 0x10004B0E releases the seven monetary locale pointers at allocation offsets
// 0x0C through 0x24, preserving every group or static default alias.
void __cdecl release_locale_monetary_data(
    KoeicdaLocaleMonetaryData* data) noexcept {
  if (data == nullptr) return;
  for (std::size_t index = 0; index < data->values.size(); ++index) {
    const void* value = data->values[index];
    const auto default_value =
        dependencies.default_locale_monetary.values[index] != nullptr
            ? dependencies.default_locale_monetary.values[index]
            : (native_image_is_mapped()
                   ? *reinterpret_cast<const void* const*>(
                         koeicda_native_address(0x10008798U + index * 4U))
                   : nullptr);
    const auto static_value =
        dependencies.static_locale_monetary.values[index] != nullptr
            ? dependencies.static_locale_monetary.values[index]
            : (native_image_is_mapped()
                   ? *reinterpret_cast<const void* const*>(
                         koeicda_native_address(0x10008798U + index * 4U))
                   : nullptr);
    if (value != default_value && value != static_value) {
      dependencies.free(const_cast<void*>(value));
    }
  }
}

// 0x10002805 appends the handler at the current cursor. Reallocation grows by
// the smaller of the current heap size and 0x800 bytes, with a sixteen-byte
// fallback; failure of both attempts returns zero without changing globals.
std::uint32_t __cdecl append_onexit_handler(std::uint32_t handler) noexcept {
  if (dependencies.onexit_storage == nullptr) return 0;
  auto& allocation = onexit_allocation_value();
  auto& cursor = onexit_cursor_value();
  const auto allocation_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(allocation));
  const auto cursor_address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(cursor));
  const std::uint32_t size = dependencies.memory_size(allocation);
  const std::uint32_t required = cursor_address + 4U - allocation_address;
  if (size < required) {
    const std::uint32_t growth = size < 0x800U ? size : 0x800U;
    void* replacement = dependencies.reallocate(
        allocation, size + growth);
    if (replacement == nullptr) {
      replacement = dependencies.reallocate(
          allocation, size + 0x10U);
      if (replacement == nullptr) return 0;
    }
    const auto cursor_index = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(cursor_address - allocation_address)) >> 2;
    allocation = replacement;
    cursor = reinterpret_cast<void*>(
        static_cast<std::uintptr_t>(
            static_cast<std::uint32_t>(
                reinterpret_cast<std::uintptr_t>(replacement)) +
            static_cast<std::uint32_t>(cursor_index) * 4U));
  }
  *static_cast<std::uint32_t*>(cursor) = handler;
  cursor = static_cast<std::uint8_t*>(cursor) + 4;
  return handler;
}

// 0x10002885 allocates the initial 0x80-byte exit table, clears its first
// word and points the append cursor at the same allocation.
int __cdecl initialize_onexit_storage() noexcept {
  if (dependencies.onexit_storage == nullptr) return 0x18;
  auto& allocation = onexit_allocation_value();
  allocation = malloc_with_runtime_new_mode(0x80U);
  if (allocation == nullptr) return 0x18;
  *static_cast<std::uint32_t*>(allocation) = 0U;
  onexit_cursor_value() = allocation;
  return 0;
}

// 0x10001C4A counts non-assignment environment strings, allocates their
// pointer vector, duplicates each accepted string and releases the original
// block only after the complete vector has been built.
int __cdecl initialize_process_environment() noexcept {
  auto& strings = environment_strings_value();
  auto& entries_state = environment_entries_value();
  auto& initialized = environment_initialized_value();
  if (multibyte_initialized_value() == 0U) {
    initialize_multibyte_table();
  }
  char* cursor = strings;
  if (cursor == nullptr) return -1;

  std::uint32_t count = 0;
  while (*cursor != '\0') {
    if (*cursor != '=') ++count;
    cursor += koeicda_string_length(cursor) + 1;
  }

  auto** entries = static_cast<char**>(malloc_with_runtime_new_mode(
      count * static_cast<std::uint32_t>(sizeof(char*)) +
      static_cast<std::uint32_t>(sizeof(char*))));
  entries_state = entries;
  if (entries == nullptr) return -1;

  cursor = strings;
  for (;;) {
    if (*cursor == '\0') {
      dependencies.free(strings);
      strings = nullptr;
      *entries = nullptr;
      initialized = 1U;
      return 0;
    }
    const std::uint32_t length = koeicda_string_length(cursor);
    if (*cursor != '=') {
      auto* copy = static_cast<char*>(
          malloc_with_runtime_new_mode(length + 1));
      *entries = copy;
      if (copy == nullptr) {
        dependencies.free(entries_state);
        entries_state = nullptr;
        return -1;
      }
      koeicda_copy_string(copy, cursor);
      ++entries;
    }
    cursor += length + 1;
  }
}

// 0x1000491F releases 43 locale-time pointers in the original non-sequential
// order, including null slots, and releases the containing record last.
void __cdecl release_locale_time_data(void* data) noexcept {
  if (data == nullptr) return;
  constexpr std::array<std::uint32_t, 43> kOrder = {
      1, 2, 3, 4, 5, 6, 0, 8, 9, 10, 11, 12, 13, 7, 14, 15, 16,
      17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
      32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42};
  auto* bytes = static_cast<std::uint8_t*>(data);
  for (const auto index : kOrder) {
    void* value = nullptr;
    std::memcpy(&value, bytes + index * sizeof(void*), sizeof(value));
    dependencies.free(value);
  }
}

// 0x100028F7 releases an owned locale record in the native dependency order.
// The shared locale block has a three-level ownership marker: a non-default
// shared object is traversed only when its marker is zero. Numeric and
// monetary subtables use the same marker and are independently skipped when
// they alias the process defaults. Category and time objects have their own
// default aliases and release markers.
void __cdecl release_locale_information(KoeicdaLocaleInfo* info) noexcept {
  const auto defaults = koeicda_locale_defaults();
  if (info->shared != defaults.shared && info->shared != nullptr &&
      *info->marker == 0) {
    if (info->monetary != nullptr && *reinterpret_cast<std::uint32_t*>(
            info->monetary) == 0 &&
        info->monetary != defaults.monetary) {
      dependencies.free(info->monetary);
      release_locale_monetary_data(
          static_cast<KoeicdaLocaleMonetaryData*>(info->shared));
    }
    if (info->numeric != nullptr && *reinterpret_cast<std::uint32_t*>(
            info->numeric) == 0 &&
        info->numeric != defaults.numeric) {
      dependencies.free(info->numeric);
      release_locale_numeric_data(
          static_cast<KoeicdaLocaleNumericData*>(info->shared));
    }
    dependencies.free(info->marker);
    dependencies.free(info->shared);
  }

  if (info->category != defaults.category && info->category != nullptr &&
      *reinterpret_cast<std::uint32_t*>(info->category) == 0) {
    dependencies.free(info->category);
    dependencies.free(reinterpret_cast<void*>(info->category_tail - 0xFEU));
  }

  if (info->time != defaults.time && info->time != nullptr) {
    auto* time = static_cast<KoeicdaLocaleTimeData*>(info->time);
    if (time->reference_marker == 0) {
      release_locale_time_data(time);
      dependencies.free(info->time);
    }
  }

  dependencies.free(info);
}

// 0x10005C45 classifies characters from the locale's native word table. Codes
// outside the byte range first consult the high byte of the lead-byte table
// and then ask the string-type bridge to classify the one- or two-byte string.
std::uint32_t __cdecl classify_locale_character(
    const KoeicdaLocaleClassificationData* locale,
    std::uint32_t character, std::uint32_t mask) noexcept {
  std::uint16_t character_type = 0;
  if (character + 1U <= 0x100U) {
    character_type = locale->classification_table[character];
  } else {
    std::uint8_t source[3] = {};
    const auto lead = (character >> 8) & 0xFFU;
    const auto* table_bytes = reinterpret_cast<const std::uint8_t*>(
        locale->classification_table);
    const int length = (table_bytes[1 + lead * 2U] & 0x80U) != 0 ? 2 : 1;
    source[0] = length == 2
                    ? static_cast<std::uint8_t>(character >> 8)
                    : static_cast<std::uint8_t>(character);
    if (length == 2) {
      source[1] = static_cast<std::uint8_t>(character);
    }
    if (!dependencies.get_string_type(
            1, reinterpret_cast<const char*>(source), length,
            &character_type, locale->argument_04, locale->argument_14, 1)) {
      return 0;
    }
  }
  return character_type & mask;
}

// 0x100059B1 refreshes the thread locale when it is not the process default,
// skips leading whitespace through the locale classifier, accepts one sign and
// accumulates decimal digits with native 32-bit wraparound.
std::int32_t __cdecl koeicda_atol(const char* text) noexcept {
  auto* locale = static_cast<KoeicdaLocaleClassificationData*>(
      koeicda_crt_dependencies().get_thread_data()->locale_information);
  if (locale != koeicda_locale_defaults().thread) {
    locale = static_cast<KoeicdaLocaleClassificationData*>(
        update_locale_information());
  }

  while (classify_locale_character(
      locale, static_cast<std::uint8_t>(*text), 8U) != 0) {
    ++text;
  }

  const std::uint8_t sign = static_cast<std::uint8_t>(*text);
  const char* cursor = text + 1;
  std::uint8_t digit = sign;
  if (sign == '-' || sign == '+') {
    digit = static_cast<std::uint8_t>(*cursor);
    ++cursor;
  }

  std::uint32_t value = 0;
  for (;;) {
    if (digit < '0' || digit > '9') break;
    value = static_cast<std::uint32_t>(digit - '0') + value * 10U;
    digit = static_cast<std::uint8_t>(*cursor);
    ++cursor;
  }
  if (sign == '-') value = 0U - value;
  std::int32_t result;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

}  // namespace caocao::native
