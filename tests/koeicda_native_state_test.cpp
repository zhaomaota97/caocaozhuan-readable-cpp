#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_autosave_configuration.hpp>
#include <caocao/native/autodll_autosave_hook.hpp>
#include <caocao/native/autodll_command_line.hpp>
#include <caocao/native/autodll_code_page.hpp>
#include <caocao/native/autodll_environment.hpp>
#include <caocao/native/autodll_hook_worker.hpp>
#include <caocao/native/autodll_initializer_tables.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_locale.hpp>
#include <caocao/native/autodll_locale_cleanup.hpp>
#include <caocao/native/autodll_onexit.hpp>
#include <caocao/native/autodll_process_notification.hpp>
#include <caocao/native/autodll_record_arena.hpp>
#include <caocao/native/autodll_runtime_banner.hpp>
#include <caocao/native/autodll_runtime_allocator.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>
#include <caocao/native/autodll_runtime_dispatch.hpp>
#include <caocao/native/autodll_runtime_error.hpp>
#include <caocao/native/autodll_runtime_heap.hpp>
#include <caocao/native/autodll_runtime_queries.hpp>
#include <caocao/native/autodll_runtime_support.hpp>
#include <caocao/native/autodll_runtime_doexit.hpp>
#include <caocao/native/autodll_stack_overflow.hpp>
#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/autodll_thread_locale.hpp>
#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_crt_init.hpp>
#include <caocao/native/koeicda_command_line.hpp>
#include <caocao/native/koeicda_dll_main_crt_startup.hpp>
#include <caocao/native/koeicda_exit.hpp>
#include <caocao/native/koeicda_get_string_type_a.hpp>
#include <caocao/native/koeicda_io_init.hpp>
#include <caocao/native/koeicda_lcmap_string_a.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/koeicda_runtime_message.hpp>
#include <caocao/native/koeicda_thread_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kSupportBase = 0x10000000U;
constexpr std::size_t kSupportSize = 0x10000U;

int callback_count = 0;
int critical_section_count = 0;
int record_free_count = 0;
void* record_freed_pointer = nullptr;
int onexit_handler_count = 0;
int autodll_onexit_count = 0;
int autodll_runtime_initializer_count = 0;
int autodll_banner_message_count = 0;
int autodll_locale_release_count = 0;
int autodll_cleanup_free_count = 0;
void* autodll_cleanup_freed_pointer = nullptr;
int autodll_record_free_count = 0;
void* autodll_record_freed_pointer = nullptr;
std::uint32_t autodll_code_page_lock_count = 0U;
std::uint32_t koeicda_heap_size_call_count = 0U;
void* koeicda_seen_runtime_heap = nullptr;
int koeicda_free_count = 0;
void* koeicda_freed_pointer = nullptr;
bool autodll_runtime_error_exit_seen = false;
std::uint32_t autodll_runtime_error_exit_code = 0U;
bool koeicda_exit_process_seen = false;
int koeicda_exit_process_code = 0;
std::uint32_t autodll_heap_allocate_count = 0U;
std::uint32_t autodll_special_allocate_count = 0U;
std::uint32_t autodll_allocator_lock_count = 0U;
void* autodll_seen_heap = nullptr;
std::uint32_t autodll_seen_heap_bytes = 0U;
std::array<std::uint32_t, 2> autodll_banner_messages{};
std::array<std::uint8_t, 0x220> autodll_code_page_cache{};
std::array<std::uint8_t, 0x180> autodll_heap_storage{};
caocao::native::AutoDllThreadRecord autodll_locale_test_record{};
caocao::native::KoeicdaThreadData koeicda_locale_thread{};
std::uint32_t autosave_slot_seen = 0U;
std::uint32_t unhooked_handle_seen = 0U;

template <typename T>
void store_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

int __stdcall registered_callback(
    void*, std::uint32_t, void*) noexcept {
  ++callback_count;
  return 1;
}

int __stdcall fixed_callback(void*, std::uint32_t, void*) noexcept {
  return 1;
}

int __stdcall initialize_runtime(void*, std::uint32_t, void*) noexcept {
  return 1;
}

int __stdcall initialize_critical_section(
    void*, std::uint32_t) noexcept {
  ++critical_section_count;
  return 1;
}

void* __stdcall tls_get(std::uint32_t) noexcept {
  return nullptr;
}

int __stdcall tls_set(std::uint32_t, void*) noexcept {
  return 1;
}

void __stdcall tls_free(std::uint32_t) noexcept {}

void __cdecl record_free(void* pointer) noexcept {
  ++record_free_count;
  record_freed_pointer = pointer;
}

void __cdecl ignore_lock(int) noexcept {}

void __stdcall ignore_lock_section(void*) noexcept {}

void __cdecl ignore_koeicda_locale(
    caocao::native::KoeicdaLocaleInfo*) noexcept {}

void __cdecl onexit_handler() noexcept {
  ++onexit_handler_count;
}

void __cdecl ignore_terminators(
    caocao::native::KoeicdaExitTerminator*,
    caocao::native::KoeicdaExitTerminator*) noexcept {}

void __cdecl record_koeicda_exit_process(int code) noexcept {
  koeicda_exit_process_seen = true;
  koeicda_exit_process_code = code;
}

void __stdcall autosave_callback(std::uint32_t slot) noexcept {
  autosave_slot_seen = slot;
}

std::uint32_t __stdcall record_unhook(std::uint32_t hook) noexcept {
  unhooked_handle_seen = hook;
  return 1U;
}

void __cdecl autodll_onexit_handler() noexcept {
  ++autodll_onexit_count;
}

std::uint32_t __cdecl ignore_callback_table(
    caocao::native::AutoDllExitHandlerEntry*,
    caocao::native::AutoDllExitHandlerEntry*) noexcept {
  return 1U;
}

void __cdecl ignore_exit_process(std::uint32_t) noexcept {}

void __cdecl ignore_terminate_process(std::int32_t) noexcept {}

void __cdecl record_autodll_runtime_initializer(std::int32_t) noexcept {
  ++autodll_runtime_initializer_count;
}

void __cdecl record_autodll_banner_message(std::uint32_t message) noexcept {
  if (autodll_banner_message_count <
      static_cast<int>(autodll_banner_messages.size())) {
    autodll_banner_messages[autodll_banner_message_count] = message;
  }
  ++autodll_banner_message_count;
}

caocao::native::AutoDllThreadRecord* __cdecl
get_autodll_locale_test_record() noexcept {
  return &autodll_locale_test_record;
}

void __cdecl record_autodll_locale_release(
    caocao::native::AutoDllLocaleInfo*) noexcept {
  ++autodll_locale_release_count;
}

void __cdecl record_autodll_cleanup_free(void* pointer) noexcept {
  ++autodll_cleanup_free_count;
  autodll_cleanup_freed_pointer = pointer;
}

int __stdcall ignore_autodll_cp_info(
    std::uint32_t, caocao::native::KoeicdaCodePageInfo*) noexcept {
  return 0;
}

int __cdecl ignore_autodll_string_type(
    std::uint32_t, const char*, int, std::uint16_t*, std::uint32_t,
    std::uint32_t, int) noexcept {
  return 0;
}

int __cdecl ignore_autodll_string_map(
    std::uint32_t, std::uint32_t, const char*, int, char*, int,
    std::uint32_t, int) noexcept {
  return 0;
}

void* __cdecl allocate_autodll_code_page_cache(std::uint32_t size) noexcept {
  return size == autodll_code_page_cache.size()
             ? autodll_code_page_cache.data()
             : nullptr;
}

void __cdecl ignore_autodll_code_page_free(void*) noexcept {}

void __cdecl ignore_autodll_runtime_message(std::uint32_t) noexcept {}

void __cdecl record_autodll_runtime_error_exit(
    std::uint32_t code) noexcept {
  autodll_runtime_error_exit_seen = true;
  autodll_runtime_error_exit_code = code;
}

void __cdecl count_autodll_code_page_lock(std::uint32_t) noexcept {
  ++autodll_code_page_lock_count;
}

void __cdecl free_autodll_record(void* pointer) noexcept {
  ++autodll_record_free_count;
  autodll_record_freed_pointer = pointer;
}

void* __cdecl special_allocate_autodll_block(std::uint32_t) noexcept {
  ++autodll_special_allocate_count;
  return autodll_heap_storage.data() + 0x80U;
}

void* __stdcall allocate_autodll_heap_block(
    void* heap, std::uint32_t, std::uint32_t bytes) noexcept {
  ++autodll_heap_allocate_count;
  autodll_seen_heap = heap;
  autodll_seen_heap_bytes = bytes;
  return autodll_heap_storage.data();
}

void __cdecl count_autodll_allocator_lock(std::uint32_t) noexcept {
  ++autodll_allocator_lock_count;
}

std::uint32_t __stdcall record_koeicda_heap_size(
    void* heap, std::uint32_t, const void*) noexcept {
  ++koeicda_heap_size_call_count;
  koeicda_seen_runtime_heap = heap;
  return 0x1234U;
}

void __cdecl record_koeicda_free(void* pointer) noexcept {
  ++koeicda_free_count;
  koeicda_freed_pointer = pointer;
}

std::uint32_t __cdecl report_autodll_onexit_memory_size(
    const void*) noexcept {
  return 0x80U;
}

caocao::native::KoeicdaThreadData* __cdecl
get_koeicda_locale_thread() noexcept {
  return &koeicda_locale_thread;
}

bool verify_koeicda_state() {
  using namespace caocao::native;

  constexpr auto kHeapHandle = 0x12345678U;
  constexpr auto kSmallBlockAllocation = 0x23456789U;
  constexpr auto kLockSection = 0x3456789AU;
  constexpr auto kIoBlock = 0x456789ABU;
  constexpr auto kTlsIndex = 0x55U;
  constexpr auto kEnvironment = 0x56789ABCU;
  constexpr auto kShared = 0x6789ABCDU;
  constexpr auto kNumeric = 0x789ABCDEU;
  constexpr auto kMonetary = 0x89ABCDEFU;
  constexpr auto kCategory = 0x9ABCDEF0U;
  constexpr auto kTime = 0xABCDEF01U;
  constexpr auto kThread = 0xBCDEF012U;

  store_value<std::uint32_t>(kSupportBase + 0x9000U, kHeapHandle);
  store_value<std::uint32_t>(kSupportBase + 0x9004U, 3U);
  store_value<std::uint32_t>(kSupportBase + 0x8DB0U, 0U);
  store_value<std::uint32_t>(kSupportBase + 0x8DB4U, 2U);
  store_value<std::uint32_t>(kSupportBase + 0x8DB8U,
                             kSmallBlockAllocation);
  store_value<std::uint32_t>(kSupportBase + 0x8DBCU, 0x3F8U);
  store_value<std::uint32_t>(kSupportBase + 0x8190U, kLockSection);
  store_value<std::uint32_t>(kSupportBase + 0x8194U, 1U);
  store_value<std::uint8_t>(kSupportBase + 0x8A88U, 0x5AU);
  store_value<std::uint32_t>(kSupportBase + 0x9020U, kIoBlock);
  store_value<std::uint32_t>(
      kSupportBase + 0x8BF0U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &initialize_critical_section)));
  store_value<std::uint32_t>(
      kSupportBase + 0x8968U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &tls_get)));
  store_value<std::uint32_t>(
      kSupportBase + 0x896CU,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &tls_set)));
  store_value<std::uint32_t>(
      kSupportBase + 0x8970U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &tls_free)));
  store_value<std::uint32_t>(kSupportBase + 0x8038U, kTlsIndex);
  store_value<std::uint32_t>(kSupportBase + 0x8920U, 2U);
  store_value<std::uint32_t>(kSupportBase + 0x892CU, 6U);
  store_value<std::uint32_t>(kSupportBase + 0x8BECU, 1U);
  store_value<std::uint32_t>(kSupportBase + 0x890CU, kEnvironment);
  store_value<std::uint32_t>(kSupportBase + 0x8C60U, kShared);
  store_value<std::uint32_t>(kSupportBase + 0x8DACU, kNumeric);
  store_value<std::uint32_t>(kSupportBase + 0x8DA8U, kMonetary);
  store_value<std::uint32_t>(kSupportBase + 0x8DA4U, kCategory);
  store_value<std::uint32_t>(kSupportBase + 0x8C5CU, kTime);
  store_value<std::uint32_t>(kSupportBase + 0x830CU, kThread);
  std::uint32_t temporary_reference = 1U;
  store_value<std::uint32_t>(
      kSupportBase + 0x8DD0U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &temporary_reference)));
  store_value<std::uint32_t>(kSupportBase + 0x8908U, 1);
  store_value<std::uint32_t>(
      kSupportBase + 0x9138U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &registered_callback)));

  reset_koeicda_crt_dependencies();
  reset_koeicda_crt_init_dependencies();
  reset_koeicda_runtime_dependencies();
  reset_koeicda_runtime_message_dependencies();
  reset_koeicda_io_init_dependencies();
  reset_koeicda_dll_main_crt_startup_dependencies();

  auto& crt = koeicda_crt_dependencies();
  if (resolve_koeicda_crt_heap_handle(&crt.heap_handle) !=
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(kHeapHandle))) {
    return false;
  }
  if (resolve_koeicda_crt_heap_mode(&crt.heap_mode) != 3U) return false;
  if (resolve_koeicda_crt_small_block_region_size(
          &crt.small_block_heap.region_size) != 0x3F8U) {
    return false;
  }
  if (resolve_koeicda_crt_tls_index(&crt.tls_index) != kTlsIndex) {
    return false;
  }
  if (koeicda_crt_tls_get_entry() != &tls_get ||
      koeicda_crt_tls_set_entry() != &tls_set ||
      koeicda_crt_tls_free_entry() != &tls_free) {
    return false;
  }

  if (koeicda_heap_type_value() != 2U ||
      koeicda_heap_version_value() != 6U ||
      koeicda_new_handler_mode_value() != 1U ||
      koeicda_environment_strings_value() !=
          reinterpret_cast<char*>(
              static_cast<std::uintptr_t>(kEnvironment))) {
    return false;
  }
  if (koeicda_multibyte_cache_block_value() !=
      reinterpret_cast<std::uint8_t*>(&temporary_reference)) {
    return false;
  }
  if (koeicda_runtime_message_dependencies().shutdown_mode !=
          &koeicda_runtime_dependencies().banner_mode ||
      koeicda_runtime_message_dependencies().diagnostic_mode !=
          &koeicda_runtime_dependencies().banner_secondary_mode) {
    return false;
  }
  if (koeicda_io_init_dependencies().blocks !=
      &koeicda_crt_io_blocks_fallback()) {
    return false;
  }
  if (resolve_koeicda_new_handler_mode(
          &koeicda_runtime_dependencies().new_handler_mode) != 1U) {
    return false;
  }
  const auto defaults = koeicda_locale_defaults();
  if (defaults.shared != reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(kShared)) ||
      defaults.numeric != reinterpret_cast<const void*>(
                              static_cast<std::uintptr_t>(kNumeric)) ||
      defaults.monetary != reinterpret_cast<const void*>(
                               static_cast<std::uintptr_t>(kMonetary)) ||
      defaults.category != reinterpret_cast<const void*>(
                               static_cast<std::uintptr_t>(kCategory)) ||
      defaults.time != reinterpret_cast<const void*>(
                           static_cast<std::uintptr_t>(kTime)) ||
      defaults.thread != reinterpret_cast<const void*>(
                             static_cast<std::uintptr_t>(kThread))) {
    return false;
  }

  critical_section_count = 0;
  if (initialize_critical_section_and_spin_count(nullptr, 4000U) != 1 ||
      critical_section_count != 1) {
    return false;
  }

  auto& dll_main = koeicda_dll_main_crt_startup_dependencies();
  dll_main.fixed_callback = &fixed_callback;
  dll_main.initialize_runtime = &initialize_runtime;
  callback_count = 0;
  if (run_dll_main_crt_startup(nullptr, 0U, nullptr) != 1 ||
      callback_count != 1) {
    return false;
  }
  store_value<std::uint32_t>(kSupportBase + 0x8908U, 0U);
  callback_count = 0;
  if (run_dll_main_crt_startup(nullptr, 0U, nullptr) != 0 ||
      callback_count != 0) {
    return false;
  }

  reset_koeicda_thread_record_dependencies();
  auto& thread_hooks = koeicda_thread_record_dependencies();
  thread_hooks.free_memory = &record_free;
  thread_hooks.lock = &ignore_lock;
  thread_hooks.unlock = &ignore_lock;
  KoeicdaThreadRecord record{};
  record.initializer_address = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x10008070U));
  record.temporary_reference = &temporary_reference;
  record_free_count = 0;
  record_freed_pointer = nullptr;
  release_thread_record(&record);
  if (temporary_reference != 0U || record_free_count != 1 ||
      record_freed_pointer != &record) {
    return false;
  }
  reset_koeicda_thread_record_dependencies();
  return true;
}

bool verify_autodll_state() {
  using namespace caocao::native;

  store_value<std::uint32_t>(kSupportBase + 0xA404U, 1U);
  store_value<std::uint32_t>(kSupportBase + 0x9068U, 0x55U);
  reset_autodll_runtime_dependencies();
  reset_autodll_lock_dependencies();
  reset_autodll_thread_cleanup_dependencies();
  reset_autodll_crt_startup_dependencies();

  if (resolve_autodll_new_handler_mode(
          autodll_runtime_dependencies().new_handler_mode) != 1U) {
    return false;
  }
  if (resolve_autodll_lock_fls_index(
          autodll_lock_dependencies().fls_index) != 0x55) {
    return false;
  }
  if (resolve_autodll_lock_fls_index(
          autodll_crt_startup_dependencies().state.thread_slot) != 0x55) {
    return false;
  }
  return true;
}

}  // namespace

int main() {
  using namespace caocao::native;
  static_assert(sizeof(void*) == 4U);
  void* const support = ::VirtualAlloc(
      reinterpret_cast<void*>(kSupportBase), kSupportSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (support == nullptr) {
    std::cerr << "cannot allocate support-image address range\n";
    return 2;
  }

  caocao::native::set_native_image_mapped(true);
  const bool koeicda_ok = verify_koeicda_state();
  const bool autodll_ok = verify_autodll_state();
  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_koeicda_crt_dependencies();
  caocao::native::reset_koeicda_runtime_dependencies();
  caocao::native::reset_koeicda_runtime_message_dependencies();
  caocao::native::reset_koeicda_get_string_type_dependencies();
  caocao::native::reset_koeicda_lcmap_string_dependencies();
  caocao::native::reset_koeicda_io_init_dependencies();
  caocao::native::reset_koeicda_thread_record_dependencies();
  caocao::native::reset_koeicda_command_line_dependencies();
  caocao::native::reset_koeicda_exit_dependencies();
  caocao::native::reset_koeicda_crt_init_dependencies();
  caocao::native::reset_koeicda_dll_main_crt_startup_dependencies();
  caocao::native::reset_autodll_runtime_dependencies();
  caocao::native::reset_autodll_lock_dependencies();
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  caocao::native::reset_autodll_crt_startup_dependencies();
  const auto koeicda_defaults_unmapped = koeicda_locale_defaults();
  auto* const koeicda_static_locale =
      koeicda_static_thread_locale_fallback();
  if (koeicda_static_locale == nullptr ||
      koeicda_defaults_unmapped.thread != koeicda_static_locale ||
      koeicda_defaults_unmapped.static_thread != koeicda_static_locale ||
      koeicda_default_thread_locale_fallback() != koeicda_static_locale ||
      koeicda_static_locale->reference_count != 1U ||
      koeicda_static_locale->time_reference == nullptr) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda static/default locale fallback is not wired\n";
    return 1;
  }
  koeicda_locale_thread = {};
  koeicda_crt_dependencies().get_thread_data = &get_koeicda_locale_thread;
  auto* const koeicda_updated_locale = update_locale_information_locked();
  if (koeicda_updated_locale != koeicda_static_locale ||
      koeicda_locale_thread.locale_information != koeicda_static_locale ||
      koeicda_static_locale->reference_count != 2U ||
      koeicda_static_locale->time_reference->reference_marker != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda locale update did not install static locale\n";
    return 1;
  }
  if (koeicda_static_locale->classification_table == nullptr ||
      koeicda_atol(" +123") != 123) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda static locale classification table is missing\n";
    return 1;
  }
  reset_koeicda_runtime_dependencies();
  reset_koeicda_crt_dependencies();
  reset_koeicda_exit_dependencies();
  auto& koeicda_exit_hooks = koeicda_exit_dependencies();
  koeicda_exit_hooks.lock = &ignore_lock;
  koeicda_exit_hooks.unlock = &ignore_lock;
  koeicda_exit_hooks.call_terminators = &ignore_terminators;
  koeicda_exit_hooks.exit_process = &record_koeicda_exit_process;
  koeicda_exit_process_seen = false;
  koeicda_exit_process_code = 0;
  exit_with_code(7);
  if (!koeicda_exit_process_seen || koeicda_exit_process_code != 7) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda exit_with_code bypassed runtime exit\n";
    return 1;
  }
  reset_koeicda_exit_dependencies();
  reset_koeicda_crt_dependencies();
  auto& koeicda_locale_runtime = koeicda_runtime_dependencies();
  if (koeicda_locale_runtime.default_locale_numeric.values[0] == nullptr ||
      koeicda_locale_runtime.static_locale_numeric.values[0] !=
          koeicda_locale_runtime.default_locale_numeric.values[0] ||
      std::strcmp(static_cast<const char*>(
                      koeicda_locale_runtime.static_locale_numeric.values[0]),
                  ".") != 0 ||
      std::strcmp(static_cast<const char*>(
                      koeicda_locale_runtime.static_locale_numeric.values[1]),
                  "") != 0 ||
      koeicda_locale_runtime.static_locale_monetary.values[6] == nullptr ||
      std::strcmp(static_cast<const char*>(
                      koeicda_locale_runtime.static_locale_monetary.values[6]),
                  "") != 0) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda static locale tables were not restored\n";
    return 1;
  }
  koeicda_locale_runtime.free = &record_koeicda_free;
  KoeicdaLocaleNumericData koeicda_numeric_release{{
      koeicda_locale_runtime.static_locale_numeric.values[0],
      koeicda_locale_runtime.static_locale_numeric.values[1],
      reinterpret_cast<const void*>(std::uintptr_t{0x1234U})}};
  koeicda_free_count = 0;
  koeicda_freed_pointer = nullptr;
  release_locale_numeric_data(&koeicda_numeric_release);
  if (koeicda_free_count != 1 ||
      koeicda_freed_pointer !=
          reinterpret_cast<void*>(std::uintptr_t{0x1234U})) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda locale numeric aliases were not preserved\n";
    return 1;
  }
  reset_koeicda_runtime_dependencies();
  reset_koeicda_crt_dependencies();
  auto& koeicda_heap_runtime = koeicda_runtime_dependencies();
  koeicda_heap_runtime.heap_size = &record_koeicda_heap_size;
  koeicda_heap_runtime.lock = &ignore_lock;
  koeicda_heap_runtime.unlock = &ignore_lock;
  koeicda_crt_heap_handle_fallback() =
      reinterpret_cast<void*>(std::uintptr_t{0x2468U});
  koeicda_crt_heap_mode_fallback() = 2U;
  koeicda_heap_size_call_count = 0U;
  koeicda_seen_runtime_heap = nullptr;
  std::uint32_t koeicda_dummy_memory = 0U;
  if (koeicda_memory_size(&koeicda_dummy_memory) != 0x1234U ||
      koeicda_heap_size_call_count != 1U ||
      koeicda_seen_runtime_heap !=
          reinterpret_cast<void*>(std::uintptr_t{0x2468U})) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda runtime heap did not read CRT fallback\n";
    return 1;
  }
  std::array<std::uint8_t, 0x200> koeicda_small_buffer{};
  const auto koeicda_small_base = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(koeicda_small_buffer.data()));
  std::array<std::uint8_t, 0x14> koeicda_small_descriptor{};
  std::memcpy(koeicda_small_descriptor.data() + 0x0CU,
              &koeicda_small_base, sizeof(koeicda_small_base));
  std::uint32_t koeicda_stored_size = 0x30U;
  std::memcpy(koeicda_small_buffer.data() + 0x100U,
              &koeicda_stored_size, sizeof(koeicda_stored_size));
  auto& koeicda_small_heap = koeicda_crt_small_block_heap_fallback();
  koeicda_small_heap.region_count = 1U;
  koeicda_small_heap.allocation = koeicda_small_descriptor.data();
  koeicda_crt_heap_mode_fallback() = 3U;
  if (koeicda_memory_size(koeicda_small_buffer.data() + 0x104U) != 0x27U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda runtime did not read CRT small-block state\n";
    return 1;
  }
  reset_koeicda_runtime_dependencies();
  reset_koeicda_crt_dependencies();
  reset_koeicda_thread_record_dependencies();
  auto& koeicda_thread_hooks = koeicda_thread_record_dependencies();
  koeicda_thread_hooks.free_memory = &record_free;
  koeicda_thread_hooks.lock = &ignore_lock;
  koeicda_thread_hooks.unlock = &ignore_lock;
  koeicda_thread_hooks.release_locale_information = &ignore_koeicda_locale;
  KoeicdaThreadRecord koeicda_unmapped_record{};
  koeicda_unmapped_record.initializer_address = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(0x10008070U));
  record_free_count = 0;
  record_freed_pointer = nullptr;
  release_thread_record(&koeicda_unmapped_record);
  if (record_free_count != 1 ||
      record_freed_pointer != &koeicda_unmapped_record) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda thread record freed default initializer\n";
    return 1;
  }
  reset_koeicda_thread_record_dependencies();
  if (caocao::native::autodll_crt_startup_dependencies().state.thread_slot !=
          caocao::native::autodll_fls_index_fallback_storage() ||
      caocao::native::autodll_thread_cleanup_dependencies().fls_index !=
          caocao::native::autodll_fls_index_fallback_storage()) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL FLS fallback storage is not shared\n";
    return 1;
  }
  *caocao::native::autodll_thread_cleanup_dependencies().fls_index = 0x33;
  if (caocao::native::resolve_autodll_lock_fls_index(
          caocao::native::autodll_crt_startup_dependencies()
              .state.thread_slot) != 0x33) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL FLS fallback read/write mismatch\n";
    return 1;
  }
  reset_autodll_runtime_query_dependencies();
  reset_autodll_runtime_diagnostics_dependencies();
  reset_autodll_runtime_banner_dependencies();
  reset_autodll_stack_overflow_dependencies();
  const auto& autodll_crt = autodll_crt_startup_dependencies();
  const auto& autodll_environment =
      autodll_process_environment_dependencies().state;
  const auto& autodll_command = autodll_command_line_dependencies().state;
  if (autodll_crt.state.platform_type != &autodll_platform_type_fallback() ||
      autodll_crt.state.major_version != &autodll_runtime_version_fallback() ||
      autodll_crt.state.environment_strings !=
          &autodll_environment_block_fallback() ||
      autodll_crt.state.command_line !=
          &autodll_process_command_line_fallback() ||
      autodll_crt.state.shutdown_notification_state !=
          &autodll_process_termination_started_fallback() ||
      autodll_environment.character_state_initialized !=
          &autodll_runtime_initialized_fallback() ||
      autodll_environment.environment_block !=
          &autodll_environment_block_fallback() ||
      autodll_command.character_state_initialized !=
          &autodll_runtime_initialized_fallback() ||
      autodll_command.process_command_line !=
          &autodll_process_command_line_fallback() ||
      autodll_stack_overflow_dependencies().platform_type !=
          &autodll_platform_type_fallback()) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime fallback storage is not shared\n";
    return 1;
  }
  autodll_platform_type_fallback() = 2U;
  autodll_runtime_version_fallback() = 5U;
  if (select_autodll_startup_mode() != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime query did not read shared platform state\n";
    return 1;
  }
  autodll_runtime_version_fallback() = 4U;
  if (select_autodll_startup_mode() != 3U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime query did not read shared runtime version\n";
    return 1;
  }
  autodll_shutdown_mode_fallback() = 0U;
  autodll_diagnostic_mode_fallback() = 1U;
  autodll_runtime_banner_dependencies().write_message =
      &record_autodll_banner_message;
  autodll_banner_message_count = 0;
  autodll_banner_messages = {};
  display_autodll_runtime_banner();
  if (autodll_banner_message_count != 2 ||
      autodll_banner_messages[0] != 0xFCU ||
      autodll_banner_messages[1] != 0xFFU) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime banner did not read shared diagnostic state\n";
    return 1;
  }
  reset_autodll_runtime_dependencies();
  autodll_runtime_dependencies().initialize_runtime_part =
      &record_autodll_runtime_initializer;
  autodll_runtime_initializer_count = 0;
  (void)initialize_autodll_character_state();
  (void)initialize_autodll_character_state();
  if (autodll_runtime_initializer_count != 1 ||
      autodll_runtime_initialized_fallback() != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime initialized state was not shared\n";
    return 1;
  }
  reset_autodll_initializer_table_dependencies();
  const auto& autodll_default_initializers =
      *autodll_initializer_table_dependencies().state;
  if (autodll_default_initializers.first_initializers[0] !=
          &initialize_autodll_onexit_table ||
      autodll_default_initializers.first_initializers[1] !=
          &initialize_autodll_character_state ||
      autodll_default_initializers.first_initializers[2] != nullptr ||
      autodll_default_initializers.second_initializers[0] !=
          &initialize_autodll_security_cookie ||
      autodll_default_initializers.second_initializers[1] != nullptr) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL default initializer table is incomplete\n";
    return 1;
  }
  reset_autodll_runtime_query_dependencies();
  if (initialize_autodll_security_cookie() != 0U ||
      autodll_expected_cookie_fallback() == 0U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL security cookie initializer did not set cookie\n";
    return 1;
  }
  const auto autodll_cookie = autodll_expected_cookie_fallback();
  (void)initialize_autodll_security_cookie();
  if (autodll_expected_cookie_fallback() != autodll_cookie) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL security cookie initializer overwrote cookie\n";
    return 1;
  }
  reset_autodll_runtime_dependencies();
  reset_autodll_runtime_heap_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_onexit_dependencies();
  autodll_runtime_heap_mode_fallback() = 1U;
  autodll_runtime_heap_fallback() =
      reinterpret_cast<void*>(std::uintptr_t{0x1234U});
  autodll_runtime_allocator_dependencies().heap_allocate =
      &allocate_autodll_heap_block;
  autodll_heap_storage.fill(0xA5U);
  autodll_heap_allocate_count = 0U;
  if (initialize_autodll_onexit_table() != 0U ||
      autodll_heap_allocate_count != 1U ||
      autodll_onexit_allocation_fallback() != autodll_heap_storage.data() ||
      autodll_onexit_cursor_fallback() != autodll_heap_storage.data() ||
      *reinterpret_cast<std::uint32_t*>(autodll_heap_storage.data()) != 0U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL onexit table initializer failed\n";
    return 1;
  }
  reset_autodll_lock_dependencies();
  auto& autodll_lock = autodll_lock_dependencies();
  std::uint32_t autodll_lock_storage = 0U;
  autodll_lock.state->entries[8].section = &autodll_lock_storage;
  autodll_lock.enter_critical_section = &ignore_lock_section;
  autodll_lock.leave_critical_section = &ignore_lock_section;
  autodll_onexit_dependencies().memory_size =
      &report_autodll_onexit_memory_size;
  reset_autodll_runtime_query_dependencies();
  if (convert_autodll_exception_status(0x1000224AU) != 0U ||
      autodll_onexit_cursor_fallback() !=
          static_cast<std::uint8_t*>(autodll_heap_storage.data()) + 4U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL initializer onexit handler was not resolved\n";
    return 1;
  }
  std::uint32_t autodll_registered_handler = 0U;
  std::memcpy(&autodll_registered_handler, autodll_heap_storage.data(),
              sizeof(autodll_registered_handler));
  if (autodll_registered_handler == 0U ||
      autodll_registered_handler == 0x1000224AU) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL onexit table kept unmapped initializer address\n";
    return 1;
  }
  reset_autodll_lock_dependencies();
  reset_autodll_runtime_query_dependencies();
  reset_autodll_onexit_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_runtime_heap_dependencies();
  reset_autodll_runtime_dependencies();
  reset_autodll_record_arena_dependencies();
  reset_autodll_runtime_heap_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_runtime_query_dependencies();
  const auto& autodll_record_state =
      *autodll_record_arena_dependencies().state;
  const auto& autodll_heap_state =
      *autodll_runtime_heap_dependencies().state;
  if (&autodll_record_state.first_group !=
          &autodll_record_first_group_fallback() ||
      &autodll_record_state.region_count !=
          &autodll_record_region_count_fallback() ||
      &autodll_record_state.allocation !=
          &autodll_record_allocation_fallback() ||
      &autodll_record_state.region_size !=
          &autodll_record_region_size_fallback() ||
      &autodll_record_state.current_group !=
          &autodll_record_current_group_fallback() ||
      &autodll_record_state.group_capacity !=
          &autodll_record_group_capacity_fallback() ||
      &autodll_record_state.current_group_index !=
          &autodll_record_current_group_index_fallback() ||
      &autodll_heap_state.heap != &autodll_runtime_heap_fallback() ||
      &autodll_heap_state.heap_mode !=
          &autodll_runtime_heap_mode_fallback() ||
      autodll_heap_state.arena != &autodll_record_state) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL heap/record fallback storage is not shared\n";
    return 1;
  }
  auto& autodll_allocator = autodll_runtime_allocator_dependencies();
  autodll_allocator.enter_lock = &count_autodll_allocator_lock;
  autodll_allocator.release_lock = &count_autodll_allocator_lock;
  autodll_allocator.special_allocate = &special_allocate_autodll_block;
  autodll_allocator.heap_allocate = &allocate_autodll_heap_block;
  autodll_runtime_heap_mode_fallback() = 1U;
  autodll_runtime_heap_fallback() =
      reinterpret_cast<void*>(std::uintptr_t{0x12345678U});
  autodll_record_region_size_fallback() = 0U;
  autodll_heap_allocate_count = 0U;
  autodll_special_allocate_count = 0U;
  autodll_allocator_lock_count = 0U;
  autodll_seen_heap = nullptr;
  autodll_seen_heap_bytes = 0U;
  if (allocate_autodll_runtime_block(0x21U) !=
          autodll_heap_storage.data() ||
      autodll_heap_allocate_count != 1U ||
      autodll_special_allocate_count != 0U ||
      autodll_allocator_lock_count != 0U ||
      autodll_seen_heap !=
          reinterpret_cast<void*>(std::uintptr_t{0x12345678U}) ||
      autodll_seen_heap_bytes != 0x21U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL allocator did not read shared heap/mode\n";
    return 1;
  }
  autodll_runtime_heap_mode_fallback() = 3U;
  autodll_record_region_size_fallback() = 0x3F8U;
  autodll_heap_allocate_count = 0U;
  autodll_special_allocate_count = 0U;
  autodll_allocator_lock_count = 0U;
  if (allocate_autodll_runtime_block(0x20U) !=
          autodll_heap_storage.data() + 0x80U ||
      autodll_heap_allocate_count != 0U ||
      autodll_special_allocate_count != 1U ||
      autodll_allocator_lock_count != 2U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL allocator did not read shared small-block limit\n";
    return 1;
  }
  reset_autodll_record_arena_dependencies();
  auto& autodll_arena = autodll_record_arena_dependencies();
  autodll_arena.heap_allocate = &allocate_autodll_heap_block;
  autodll_runtime_heap_fallback() =
      reinterpret_cast<void*>(std::uintptr_t{0x87654321U});
  autodll_heap_allocate_count = 0U;
  autodll_seen_heap = nullptr;
  autodll_seen_heap_bytes = 0U;
  if (initialize_autodll_record_arena(0x3F8U) != 1U ||
      autodll_heap_allocate_count != 1U ||
      autodll_seen_heap !=
          reinterpret_cast<void*>(std::uintptr_t{0x87654321U}) ||
      autodll_seen_heap_bytes != 0x140U ||
      autodll_record_allocation_fallback() != autodll_heap_storage.data() ||
      autodll_record_current_group_fallback() !=
          autodll_heap_storage.data() ||
      autodll_record_region_count_fallback() != 0U ||
      autodll_record_region_size_fallback() != 0x3F8U ||
      autodll_record_group_capacity_fallback() != 0x10U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL record arena did not read shared heap state\n";
    return 1;
  }
  std::array<AutoDllRuntimeRecord, 2> autodll_query_records{};
  autodll_query_records[0].base_address = 0x1000U;
  autodll_query_records[1].base_address = 0x2000U;
  autodll_record_allocation_fallback() = autodll_query_records.data();
  autodll_record_region_count_fallback() = 2U;
  reset_autodll_runtime_query_dependencies();
  if (find_autodll_containing_record(0x1010U) !=
          &autodll_query_records[0] ||
      find_autodll_containing_record(0x101FFFU) !=
          &autodll_query_records[1] ||
      find_autodll_containing_record(0x300000U) != nullptr) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime query did not read shared record arena\n";
    return 1;
  }
  reset_autodll_record_arena_dependencies();
  reset_autodll_runtime_heap_dependencies();
  reset_autodll_runtime_allocator_dependencies();
  reset_autodll_runtime_query_dependencies();
  reset_autodll_get_string_type_dependencies();
  reset_autodll_lcmap_string_dependencies();
  reset_autodll_code_page_dependencies();
  reset_autodll_locale_parsing_dependencies();
  const auto& autodll_get_string = autodll_get_string_type_dependencies();
  const auto& autodll_map_string = autodll_lcmap_string_dependencies();
  if (autodll_get_string.default_locale !=
          &autodll_default_locale_fallback() ||
      autodll_map_string.default_locale !=
          &autodll_default_locale_fallback() ||
      autodll_get_string.default_code_page !=
          &autodll_default_code_page_fallback() ||
      autodll_map_string.default_code_page !=
          &autodll_default_code_page_fallback()) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL locale fallback storage is not shared\n";
    return 1;
  }
  autodll_default_locale_fallback() = 0x409U;
  autodll_default_code_page_fallback() = 0x3A8U;
  if (*autodll_get_string.default_locale != 0x409U ||
      *autodll_map_string.default_locale != 0x409U ||
      *autodll_get_string.default_code_page != 0x3A8U ||
      *autodll_map_string.default_code_page != 0x3A8U ||
      autodll_code_page_process_code_page_value() != 0x3A8U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL locale/code-page fallback read mismatch\n";
    return 1;
  }
  const auto& autodll_parsing = autodll_locale_parsing_dependencies();
  if (reinterpret_cast<void*>(autodll_parsing.thread_locale) !=
          autodll_static_locale_information_fallback() ||
      reinterpret_cast<void*>(
          autodll_parsing.process_default_thread_locale) !=
          autodll_static_locale_information_fallback() ||
      classify_autodll_locale_character(
          autodll_parsing.thread_locale, '1', 4U) != 4U ||
      classify_autodll_locale_character(
          autodll_parsing.thread_locale, 'A', 1U) != 1U ||
      classify_autodll_locale_character(
          autodll_parsing.thread_locale, 'a', 2U) != 2U ||
      classify_autodll_locale_character(
          autodll_parsing.thread_locale, ' ', 8U) != 8U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL default classification table is incomplete\n";
    return 1;
  }
  reset_autodll_runtime_dependencies();
  reset_autodll_code_page_dependencies();
  autodll_default_code_page_fallback() = 936U;
  autodll_code_page_cache.fill(0xA5U);
  autodll_code_page_lock_count = 0U;
  auto& autodll_code_page = autodll_code_page_dependencies();
  autodll_code_page.get_code_page_info = &ignore_autodll_cp_info;
  autodll_code_page.get_string_type = &ignore_autodll_string_type;
  autodll_code_page.map_string = &ignore_autodll_string_map;
  autodll_code_page.allocate_memory = &allocate_autodll_code_page_cache;
  autodll_code_page.free_memory = &ignore_autodll_code_page_free;
  autodll_code_page.acquire_lock = &count_autodll_code_page_lock;
  autodll_code_page.release_lock = &count_autodll_code_page_lock;
  if (set_autodll_multibyte_code_page(-4) != 0 ||
      autodll_character_code_page_fallback() != 936U ||
      autodll_character_locale_fallback() != 0x804U ||
      autodll_character_multibyte_fallback() != 1U ||
      autodll_character_cache_block_fallback() !=
          reinterpret_cast<std::uint32_t*>(
              autodll_code_page_cache.data()) ||
      autodll_code_page_lock_count != 2U ||
      *reinterpret_cast<std::uint32_t*>(
          autodll_character_metadata_fallback()) != 0xA3DAA3C1U ||
      (autodll_character_classification_fallback()[0x82] & 0x0CU) != 0x0CU ||
      *reinterpret_cast<std::uint32_t*>(
          autodll_code_page_cache.data() + 4U) != 936U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL code-page character state is not shared\n";
    return 1;
  }
  autodll_locale_test_record = {};
  autodll_locale_test_record.exception_records =
      reinterpret_cast<void*>(0x100090A0U);
  autodll_locale_test_record.temporary_reference =
      autodll_character_cache_block_fallback();
  *autodll_character_cache_block_fallback() = 1U;
  autodll_record_free_count = 0;
  autodll_record_freed_pointer = nullptr;
  reset_autodll_thread_record_release_dependencies();
  auto& autodll_record_release =
      autodll_thread_record_release_dependencies();
  autodll_record_release.free_memory = &free_autodll_record;
  autodll_record_release.lock = &ignore_lock;
  autodll_record_release.unlock = &ignore_lock;
  autodll_record_release.release_locale_information =
      &record_autodll_locale_release;
  autodll_locale_release_count = 0;
  release_autodll_thread_record(&autodll_locale_test_record);
  if (autodll_record_free_count != 1 ||
      autodll_record_freed_pointer != &autodll_locale_test_record ||
      autodll_locale_release_count != 0) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL record release misread cache block pointer\n";
    return 1;
  }
  reset_autodll_code_page_dependencies();
  reset_autodll_runtime_dependencies();
  reset_autodll_thread_record_release_dependencies();
  reset_autodll_thread_record_dependencies();
  reset_autodll_thread_record_release_dependencies();
  auto* const autodll_static_locale =
      autodll_static_locale_information_fallback();
  if (autodll_static_locale == nullptr ||
      autodll_default_locale_information_fallback() !=
          autodll_static_locale ||
      autodll_static_locale->reference_count != 1U ||
      autodll_static_locale->classification_table !=
          autodll_default_classification_table_fallback() ||
      autodll_static_locale->time_reference == nullptr) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL static/default locale fallback is not wired\n";
    return 1;
  }
  reset_autodll_locale_cleanup_dependencies();
  auto& autodll_cleanup = autodll_locale_cleanup_dependencies();
  if (autodll_cleanup.state->default_numeric[0] == nullptr ||
      autodll_cleanup.state->static_numeric[0] !=
          autodll_cleanup.state->default_numeric[0] ||
      std::strcmp(static_cast<const char*>(
                      autodll_cleanup.state->static_numeric[0]),
                  ".") != 0 ||
      std::strcmp(static_cast<const char*>(
                      autodll_cleanup.state->static_numeric[1]),
                  "") != 0 ||
      autodll_cleanup.state->default_monetary[6] == nullptr ||
      std::strcmp(static_cast<const char*>(
                      autodll_cleanup.state->default_monetary[6]),
                  "") != 0) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL static locale cleanup tables were not restored\n";
    return 1;
  }
  autodll_cleanup.free_memory = &record_autodll_cleanup_free;
  std::array<const void*, 3> autodll_cleanup_numeric{
      autodll_cleanup.state->static_numeric[0],
      autodll_cleanup.state->static_numeric[1],
      reinterpret_cast<const void*>(std::uintptr_t{0x1234U})};
  autodll_cleanup_free_count = 0;
  autodll_cleanup_freed_pointer = nullptr;
  release_autodll_locale_numeric_data(autodll_cleanup_numeric.data());
  if (autodll_cleanup_free_count != 1 ||
      autodll_cleanup_freed_pointer !=
          reinterpret_cast<void*>(std::uintptr_t{0x1234U})) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL locale cleanup did not preserve static aliases\n";
    return 1;
  }
  reset_autodll_locale_cleanup_dependencies();
  std::array<std::uint8_t, 0x60> autodll_object{};
  reset_autodll_runtime_query_dependencies();
  initialize_autodll_object(autodll_object.data());
  std::uint32_t autodll_object_table = 0U;
  std::memcpy(&autodll_object_table, autodll_object.data() + 0x54,
              sizeof(autodll_object_table));
  if (autodll_object_table != 0x100090A0U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL object initialization missed exception table\n";
    return 1;
  }
  autodll_locale_test_record = {};
  autodll_locale_release_count = 0;
  reset_autodll_thread_locale_dependencies();
  auto& autodll_locale_hooks = autodll_thread_locale_dependencies();
  autodll_locale_hooks.get_thread_record =
      &get_autodll_locale_test_record;
  autodll_locale_hooks.release_locale = &record_autodll_locale_release;
  auto* const autodll_restored_locale = restore_autodll_thread_locale();
  if (autodll_restored_locale != autodll_static_locale ||
      autodll_locale_test_record.locale_information !=
          autodll_static_locale ||
      autodll_static_locale->reference_count != 2U ||
      autodll_static_locale->time_reference->reference_marker != 1U ||
      autodll_locale_release_count != 0) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL thread locale did not restore static locale\n";
    return 1;
  }
  (void)restore_autodll_thread_locale();
  if (autodll_static_locale->reference_count != 2U ||
      autodll_static_locale->time_reference->reference_marker != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL default thread locale was counted twice\n";
    return 1;
  }
  reset_autodll_thread_locale_dependencies();
  reset_autodll_thread_record_dependencies();
  reset_autodll_thread_record_release_dependencies();
  const auto& crt_init =
      caocao::native::koeicda_crt_init_dependencies();
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  if (crt_init.state.platform_id != &runtime.heap_state.type ||
      crt_init.state.major_version != &runtime.heap_state.version ||
      crt_init.state.command_line !=
          caocao::native::koeicda_command_line_fallback_storage() ||
      crt_init.state.environment_strings !=
          caocao::native::koeicda_environment_strings_fallback_storage() ||
      crt_init.state.shutdown_started !=
          &caocao::native::koeicda_exit_termination_started_fallback()) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda CRT fallback storage is not shared\n";
    return 1;
  }
  *koeicda_environment_strings_fallback_storage() =
      reinterpret_cast<char*>(std::uintptr_t{0x13572468U});
  if (koeicda_environment_strings_value() !=
      reinterpret_cast<char*>(std::uintptr_t{0x13572468U})) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda environment string storage is not shared\n";
    return 1;
  }
  std::array<KoeicdaExitTerminator, 2> onexit_table{
      &onexit_handler, &onexit_handler};
  koeicda_onexit_allocation_fallback() = onexit_table.data();
  koeicda_onexit_cursor_fallback() =
      onexit_table.data() + onexit_table.size();
  auto& exit_hooks = koeicda_exit_dependencies();
  exit_hooks.lock = &ignore_lock;
  exit_hooks.unlock = &ignore_lock;
  exit_hooks.call_terminators = &ignore_terminators;
  onexit_handler_count = 0;
  perform_runtime_exit(0U, 0, 1);
  if (onexit_handler_count != 2 ||
      reinterpret_cast<std::uintptr_t>(koeicda_onexit_cursor_fallback()) +
              sizeof(KoeicdaExitTerminator) !=
          reinterpret_cast<std::uintptr_t>(onexit_table.data())) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda exit did not consume shared onexit table\n";
    return 1;
  }
  koeicda_onexit_allocation_fallback() = nullptr;
  koeicda_onexit_cursor_fallback() = nullptr;
  reset_koeicda_exit_dependencies();
  auto& string_type = koeicda_get_string_type_dependencies();
  auto& lcmap = koeicda_lcmap_string_dependencies();
  if (string_type.mode == lcmap.mode ||
      string_type.default_locale !=
          &koeicda_string_type_locale_fallback() ||
      lcmap.default_locale != &koeicda_string_type_locale_fallback() ||
      string_type.default_code_page !=
          &runtime.multibyte_cache.process_code_page ||
      lcmap.default_code_page !=
          &runtime.multibyte_cache.process_code_page) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda string locale/code-page storage is not shared\n";
    return 1;
  }
  koeicda_string_type_locale_fallback() = 0x7U;
  koeicda_multibyte_process_code_page_value() = 0x3A8U;
  if (*string_type.default_locale != 0x7U ||
      *lcmap.default_locale != 0x7U ||
      *string_type.default_code_page != 0x3A8U ||
      *lcmap.default_code_page != 0x3A8U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "Koeicda string locale/code-page read mismatch\n";
    return 1;
  }
  reset_koeicda_get_string_type_dependencies();
  reset_koeicda_lcmap_string_dependencies();
  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_autosave_hook_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  autodll_autosave_enable_auto_save_fallback() = true;
  autodll_autosave_slot_fallback() = 7;
  autodll_autosave_enable_fast_key_fallback() = true;
  autodll_autosave_hot_key_fallback() = 0x41U;
  autodll_autosave_delay_time_fallback() = 5U;
  auto& autosave_hook = autodll_autosave_hook_dependencies();
  std::array<std::uint8_t, 0x20> first{};
  std::array<std::uint8_t, 8> second{};
  autosave_hook.state->callback = &autosave_callback;
  autosave_hook.memory = {first.data(), second.data()};
  autosave_slot_seen = 0U;
  (void)run_autodll_autosave_hook(false);
  if (autosave_slot_seen != 7U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL autosave hook did not read shared config\n";
    return 1;
  }
  (void)run_autodll_cbt_hook(0, 0x41U, 0);
  if (autodll_hook_worker_dependencies().state->fast_key_active != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL hook worker did not read shared fast key\n";
    return 1;
  }
  autodll_process_shutdown_started_fallback() = 0U;
  autodll_process_hook_handle_fallback() = 0x5678U;
  auto& notification_hooks =
      autodll_process_notification_dependencies();
  notification_hooks.unhook = &record_unhook;
  unhooked_handle_seen = 0U;
  (void)run_autodll_process_notification(nullptr, 0U, nullptr);
  if (unhooked_handle_seen != 0x5678U ||
      autodll_process_shutdown_started_fallback() != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL process notification did not share hook state\n";
    return 1;
  }
  reset_autodll_autosave_configuration_dependencies();
  reset_autodll_autosave_hook_dependencies();
  reset_autodll_hook_worker_dependencies();
  reset_autodll_process_notification_dependencies();
  reset_autodll_runtime_dispatch_dependencies();
  auto& autodll_dispatch = autodll_runtime_dispatch_dependencies();
  if (autodll_dispatch.notify_thread_event == nullptr ||
      autodll_dispatch.handle_cxx_exception == nullptr) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime dispatch defaults are missing\n";
    return 1;
  }
  reset_autodll_onexit_dependencies();
  reset_autodll_runtime_doexit_dependencies();
  auto& autodll_default_exit = autodll_runtime_doexit_dependencies();
  autodll_default_exit.lock = &ignore_lock;
  autodll_default_exit.unlock = &ignore_lock;
  autodll_default_exit.run_callback_table = &ignore_callback_table;
  autodll_default_exit.exit_process = &ignore_exit_process;
  autodll_default_exit.terminate_current_process =
      &ignore_terminate_process;
  std::array<AutoDllExitHandlerEntry, 1> autodll_empty_onexit{nullptr};
  autodll_onexit_allocation_fallback() = autodll_empty_onexit.data();
  autodll_onexit_cursor_fallback() = autodll_empty_onexit.data() + 1U;
  if (notify_autodll_empty_thread() != 0U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL empty-thread dispatch did not use runtime exit\n";
    return 1;
  }
  reset_autodll_runtime_dispatch_dependencies();
  reset_autodll_runtime_doexit_dependencies();
  reset_autodll_runtime_diagnostics_dependencies();
  reset_autodll_runtime_error_dependencies();
  autodll_runtime_error_dependencies().write_message =
      &ignore_autodll_runtime_message;
  auto& autodll_error_exit = autodll_runtime_doexit_dependencies();
  autodll_error_exit.lock = &ignore_lock;
  autodll_error_exit.unlock = &ignore_lock;
  autodll_error_exit.run_callback_table = &ignore_callback_table;
  autodll_error_exit.exit_process = &record_autodll_runtime_error_exit;
  autodll_error_exit.terminate_current_process = &ignore_terminate_process;
  autodll_runtime_error_exit_seen = false;
  autodll_runtime_error_exit_code = 0U;
  terminate_autodll_with_runtime_error(0x55U);
  if (!autodll_runtime_error_exit_seen ||
      autodll_runtime_error_exit_code != 0xFFU) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL runtime error did not route through runtime exit\n";
    return 1;
  }
  reset_autodll_runtime_error_dependencies();
  reset_autodll_runtime_diagnostics_dependencies();
  reset_autodll_runtime_doexit_dependencies();
  reset_autodll_onexit_dependencies();
  reset_autodll_runtime_doexit_dependencies();
  std::array<AutoDllExitHandlerEntry, 2> autodll_onexit_table{
      &autodll_onexit_handler, &autodll_onexit_handler};
  autodll_onexit_allocation_fallback() = autodll_onexit_table.data();
  autodll_onexit_cursor_fallback() =
      autodll_onexit_table.data() + autodll_onexit_table.size();
  auto& autodll_exit = autodll_runtime_doexit_dependencies();
  autodll_exit.lock = &ignore_lock;
  autodll_exit.unlock = &ignore_lock;
  autodll_exit.run_callback_table = &ignore_callback_table;
  autodll_exit.exit_process = &ignore_exit_process;
  autodll_exit.terminate_current_process = &ignore_terminate_process;
  autodll_onexit_count = 0;
  autodll_process_termination_started_fallback() = 0U;
  do_exit_autodll_runtime(0, 0, 1);
  if (autodll_onexit_count != 2 ||
      reinterpret_cast<std::uintptr_t>(
          autodll_onexit_cursor_fallback()) +
              sizeof(AutoDllExitHandlerEntry) !=
          reinterpret_cast<std::uintptr_t>(
              autodll_onexit_table.data()) ||
      autodll_process_termination_started_fallback() != 1U) {
    ::VirtualFree(support, 0, MEM_RELEASE);
    std::cerr << "AutoDLL exit did not consume shared onexit table\n";
    return 1;
  }
  reset_autodll_onexit_dependencies();
  reset_autodll_runtime_doexit_dependencies();
  ::VirtualFree(support, 0, MEM_RELEASE);

  if (!koeicda_ok || !autodll_ok) {
    std::cerr << "native state mapping failed: koeicda=" << koeicda_ok
              << " autodll=" << autodll_ok << '\n';
    return 1;
  }
  std::cout << "Koeicda/AutoDLL native state mapping tests passed\n";
  return 0;
}
