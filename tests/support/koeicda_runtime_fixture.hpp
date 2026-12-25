#pragma once

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/exception_context_capture.hpp>
#include <caocao/native/local_unwind.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <intrin.h>

struct RuntimeVector {
  std::string name;
  std::string operations;
  std::vector<std::uint32_t> allocation_results;
  std::uint32_t new_handler_result;
  std::uint32_t new_handler_present;
  std::uint32_t new_handler_mode;
  std::uint32_t expected_cookie;
  std::uint32_t onexit_nonnull;
  std::uint32_t heap_type;
  std::uint32_t heap_version;
  std::string expected;
};

namespace koeicda_runtime_test_support {

inline std::vector<std::uint32_t> parse_words(
    const std::string& text, int base = 16, char delimiter = ',') {
  std::vector<std::uint32_t> values;
  if (text.empty() || text == "-") return values;
  std::size_t start = 0;
  for (;;) {
    const auto end = text.find(delimiter, start);
    values.push_back(static_cast<std::uint32_t>(std::stoul(
        text.substr(start, end == std::string::npos
                               ? std::string::npos
                               : end - start),
        nullptr, base)));
    if (end == std::string::npos) break;
    start = end + 1;
  }
  return values;
}

inline std::vector<RuntimeVector> load_vectors(const std::string& path) {
  std::ifstream stream(path);
  if (!stream) throw std::runtime_error("cannot open runtime vectors");
  std::vector<RuntimeVector> vectors;
  std::string line;
  std::getline(stream, line);
  while (std::getline(stream, line)) {
    if (line.empty()) continue;
    std::array<std::string, 11> fields;
    std::istringstream row(line);
    for (auto& field : fields) {
      if (!std::getline(row, field, '\t')) {
        throw std::runtime_error("invalid runtime vector");
      }
    }
    auto word = [](const std::string& value) {
      return static_cast<std::uint32_t>(std::stoul(value, nullptr, 16));
    };
    vectors.push_back({
        fields[0], fields[1], parse_words(fields[2]), word(fields[3]),
        word(fields[4]), word(fields[5]), word(fields[6]), word(fields[7]),
        word(fields[8]), word(fields[9]), fields[10]});
  }
  return vectors;
}

namespace detail {

inline std::string events;
inline std::string returns;
inline const RuntimeVector* current = nullptr;
inline std::size_t allocation_index = 0;
inline std::array<std::uint8_t, 0x16000> buffer{};
inline std::int32_t xcpt_filter_result = 0;
inline std::int32_t multibyte_code_page_result = 0;
inline std::uint32_t runtime_module_present = 0;
inline std::uint32_t runtime_procedure_present = 0;
inline std::uint32_t locale_result_offset = 0;
inline std::uint32_t heap_size_result = 0;
inline std::int32_t locale_info_result = 0;
inline std::array<char, 6> locale_info_text{};
inline std::int32_t string_type_result = 0;
inline std::uint16_t string_type_output = 0;
inline std::uint32_t sbcs_up_low_mode = 0;
inline std::uint32_t multibyte_locked_code_page = 0;
inline std::uint32_t multibyte_code_page_request = 0;
inline std::uint32_t oem_code_page_result = 0;
inline std::uint32_t ansi_code_page_result = 0;
inline std::uint32_t onexit_memory_size = 0;
inline std::size_t reallocation_index = 0;
inline caocao::native::KoeicdaOnexitStorage onexit_storage{};
inline std::uint32_t cinit_preinitializer_present = 0;
inline std::array<std::uint32_t, 3> cinit_results{};
inline std::array<std::uint32_t, 3> cinit_present{};
inline std::array<std::uint32_t, 2> cinit_finalizer_present{};
inline std::uint32_t tls_index = 0xFFFFFFFFU;
inline std::uint32_t tls_record_present = 0;
inline std::uint32_t io_block_present = 0;
inline std::uint32_t io_marker_present = 0;
inline std::uint32_t heap_create_present = 0;
inline std::uint32_t heap_mode_result = 0;
inline std::uint32_t ptd_last_error = 0;
inline std::uint32_t ptd_thread_id = 0;
inline std::uint32_t ptd_calloc_present = 0;
inline std::uint32_t ptd_tls_set_success = 0;
inline std::uint32_t thread_record_offset = 0x100;
inline std::uint32_t lock_init_failure_index = 0xFFFFFFFFU;
inline std::uint32_t tls_alloc_result = 0xFFFFFFFFU;
inline std::uint32_t critical_procedure_present = 1;
inline std::uint32_t small_block_alloc_result = 0xFFFFFFFFU;
inline std::uint32_t heap_realloc_result = 0;
inline std::uint32_t virtual_alloc_result = 0;
inline caocao::native::LocalUnwindRegistration* local_unwind_registration = nullptr;
inline std::uint32_t local_unwind_cleanup_mask = 0;
inline std::uint32_t local_unwind_capture_count = 0;
inline std::uint32_t local_unwind_cleanup_count = 0;
inline std::int32_t local_unwind_pending_cleanup = -1;
inline std::uint32_t local_unwind_bad = 0;

inline std::uint32_t lock_section_event_offset(void* section) noexcept;

inline std::string hex32(std::uint32_t value) {
  std::ostringstream text;
  text << std::hex << std::setfill('0') << std::setw(8) << value;
  return text.str();
}

inline std::string pointer_text(void* pointer) {
  return hex32(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(pointer)));
}

inline void add_event(const std::string& event) {
  events += event;
  events += ';';
}

inline void add_return(std::uint32_t value) {
  if (!returns.empty()) returns += ',';
  returns += hex32(value);
}

inline void add_buffer_result(const void* result) {
  const auto offset = static_cast<const std::uint8_t*>(result) -
                      detail::buffer.data();
  add_return(static_cast<std::uint32_t>(offset));
}

inline void add_optional_buffer_result(const void* result) {
  if (result == nullptr) {
    add_return(0xFFFFFFFFU);
  } else {
    add_buffer_result(result);
  }
}

inline void __cdecl record_unlock(int number) noexcept {
  add_event("unlock:" + hex32(static_cast<std::uint32_t>(number)));
}

inline void __cdecl record_lock(int number) noexcept {
  add_event("lock:" + hex32(static_cast<std::uint32_t>(number)));
}

inline void __cdecl fake_exit_handler() noexcept {}

inline caocao::native::KoeicdaExitHandler __cdecl record_onexit(
    caocao::native::KoeicdaExitHandler) noexcept {
  add_event("onexit");
  return current->onexit_nonnull != 0
             ? &fake_exit_handler
             : nullptr;
}

inline std::uint32_t __cdecl record_new_handler(
    std::uint32_t size) noexcept {
  add_event("newhandler:" + hex32(size));
  return current->new_handler_result;
}

inline void* __cdecl record_allocation(std::uint32_t size) noexcept {
  add_event("allocate:" + hex32(size));
  const auto index = allocation_index++;
  if (index >= current->allocation_results.size()) return nullptr;
  const auto result = current->allocation_results[index];
  return result != 0 && result < buffer.size()
             ? buffer.data() + result
             : reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline void __cdecl record_cookie_failure() noexcept {
  add_event("cookie-failure");
}

inline void __stdcall record_unwind(
    void* frame, void* target, void* record, void* value) noexcept {
  add_event("unwind:" + pointer_text(frame) + ':' + pointer_text(target) +
            ':' + pointer_text(record) + ':' + pointer_text(value));
}

inline void __cdecl record_local_unwind(void* target, void* value) noexcept {
  const auto address = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(target));
  const auto target_text = address < 0x10000000U
                               ? std::string("stack")
                               : hex32(address);
  add_event("local-unwind:" + target_text + ':' +
            pointer_text(value));
}

template <std::uint32_t Id>
inline void __cdecl record_koeicda_local_unwind_cleanup() noexcept;

inline std::int32_t koeicda_local_unwind_cleanup_id(
    std::uint32_t cleanup_entry) noexcept {
  const std::array<std::uint32_t, 6> entries{{
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<0>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<1>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<2>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<3>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<4>)),
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &record_koeicda_local_unwind_cleanup<5>)),
  }};
  for (std::int32_t index = 0; index < 6; ++index) {
    if (entries[static_cast<std::size_t>(index)] == cleanup_entry) {
      return index;
    }
  }
  return -1;
}

inline void check_koeicda_local_unwind_registration() noexcept {
#if defined(_M_IX86)
  const auto list = __readfsdword(0);
  if (list == 0U) {
    local_unwind_bad |= 4U;
    return;
  }
  const auto* const node = reinterpret_cast<const std::uint32_t*>(list);
  if (node[1] != 0x100041A0U) local_unwind_bad |= 8U;
  const auto expected_scope = local_unwind_pending_cleanup == 5
      ? 0xFFFFFFFFU : local_unwind_pending_cleanup >= 0
      ? static_cast<std::uint32_t>(local_unwind_pending_cleanup + 1)
      : 0xFFFFFFFEU;
  if (node[2] != expected_scope) local_unwind_bad |= 16U;
  if (node[3] != static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(
                        local_unwind_registration))) {
    local_unwind_bad |= 32U;
  }
#else
  local_unwind_bad |= 4U;
#endif
}

inline void __cdecl record_koeicda_local_unwind_capture(
    std::uint32_t cleanup_token, std::uint32_t cleanup_entry) noexcept {
  ++local_unwind_capture_count;
  local_unwind_pending_cleanup =
      koeicda_local_unwind_cleanup_id(cleanup_entry);
  if (cleanup_token != 0x101U || local_unwind_pending_cleanup < 0) {
    local_unwind_bad |= 1U;
  }
  check_koeicda_local_unwind_registration();
  std::uint32_t caller_frame[3]{0U, 0U, cleanup_token};
  caocao::native::capture_exception_context_from_caller_frame(
      caller_frame, cleanup_entry);
  const auto capture =
      caocao::native::exception_context_capture_snapshot();
  if (capture.selected_value != cleanup_token ||
      capture.accumulator != cleanup_entry ||
      capture.frame_pointer != static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(caller_frame))) {
    local_unwind_bad |= 2U;
  }
}

template <std::uint32_t Id>
inline void __cdecl record_koeicda_local_unwind_cleanup() noexcept {
  ++local_unwind_cleanup_count;
  local_unwind_cleanup_mask |= 1U << Id;
  if (local_unwind_pending_cleanup != static_cast<std::int32_t>(Id)) {
    local_unwind_bad |= 64U;
  }
  check_koeicda_local_unwind_registration();
  local_unwind_pending_cleanup = -1;
}

inline void run_koeicda_local_unwind(
    std::int32_t current_index, std::int32_t stop_index) noexcept {
  std::array<caocao::native::LocalUnwindHandlerEntry, 6> handlers{{
      {1, 0U, &record_koeicda_local_unwind_cleanup<0>},
      {2, 1U, &record_koeicda_local_unwind_cleanup<1>},
      {3, 0U, &record_koeicda_local_unwind_cleanup<2>},
      {4, 0U, &record_koeicda_local_unwind_cleanup<3>},
      {5, 0U, &record_koeicda_local_unwind_cleanup<4>},
      {-1, 0U, &record_koeicda_local_unwind_cleanup<5>},
  }};
  caocao::native::LocalUnwindRegistration registration{
      0U, 1U, handlers.data(), current_index};
  local_unwind_registration = &registration;
  local_unwind_cleanup_mask = 0;
  local_unwind_capture_count = 0;
  local_unwind_cleanup_count = 0;
  local_unwind_pending_cleanup = -1;
  local_unwind_bad = 0U;
  caocao::native::reset_local_unwind_capture_dependencies();
  caocao::native::local_unwind_capture_dependencies() =
      &record_koeicda_local_unwind_capture;
#if defined(_M_IX86)
  const auto previous = __readfsdword(0);
#else
  const auto previous = 0UL;
#endif
  caocao::native::local_unwind2_koeicda(&registration, stop_index);
  if (local_unwind_pending_cleanup != -1) local_unwind_bad |= 128U;
#if defined(_M_IX86)
  const bool restored = __readfsdword(0) == previous;
#else
  const bool restored = false;
#endif
  caocao::native::reset_local_unwind_capture_dependencies();
  add_event("koeicda-local-unwind:" + hex32(local_unwind_cleanup_mask) +
            ':' + hex32(local_unwind_capture_count) + ':' +
            hex32(local_unwind_cleanup_count) + ':' +
            hex32(static_cast<std::uint32_t>(registration.current_index)) +
            ':' + (restored ? "1" : "0") + ':' +
            hex32(local_unwind_bad));
}

inline int __cdecl record_xcpt_filter(
    std::uint32_t exception_code, void* exception_pointers) noexcept {
  const auto offset = static_cast<const std::uint8_t*>(exception_pointers) -
                      buffer.data();
  add_event("xcpt:" + hex32(exception_code) + ':' +
            hex32(static_cast<std::uint32_t>(offset)));
  return xcpt_filter_result;
}

inline int __cdecl record_multibyte_code_page(int code_page) noexcept {
  add_event("mbc:" + hex32(static_cast<std::uint32_t>(code_page)));
  return multibyte_code_page_result;
}

inline std::uint32_t __stdcall record_oem_code_page() noexcept {
  add_event("oem-code-page");
  return oem_code_page_result;
}

inline std::uint32_t __stdcall record_ansi_code_page() noexcept {
  add_event("ansi-code-page");
  return ansi_code_page_result;
}

inline void __cdecl record_message_write(std::uint32_t message) noexcept {
  add_event("msg:" + hex32(message));
}

inline void __cdecl record_banner_callback() noexcept {
  add_event("banner-callback");
}

inline void __cdecl record_display_banner() noexcept {
  const auto& runtime = caocao::native::koeicda_runtime_dependencies();
  if (runtime.banner_mode == 1 ||
      (runtime.banner_mode == 0 && runtime.banner_secondary_mode == 1)) {
    caocao::native::display_runtime_banner();
  add_event("banner-entry");
}

  }

inline void __cdecl record_crt_exit(
    int code, int terminate_quickly, int retain_caller) noexcept {
  add_event("crt-exit:" + hex32(static_cast<std::uint32_t>(code)) + ':' +
            hex32(static_cast<std::uint32_t>(terminate_quickly)) + ':' +
            hex32(static_cast<std::uint32_t>(retain_caller)));
}

inline void* __cdecl record_load_runtime_module(const char*) noexcept {
  add_event("load-runtime");
  return runtime_module_present != 0
             ? reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12340000U))
             : nullptr;
}

inline void* __cdecl record_resolve_runtime_procedure(
    void*, const char*) noexcept {
  add_event("resolve-runtime");
  return runtime_procedure_present != 0
             ? reinterpret_cast<void*>(&record_crt_exit)
             : nullptr;
}

inline void __cdecl record_runtime_process_exit(int code) noexcept {
  add_event("runtime-exit:" + hex32(static_cast<std::uint32_t>(code)));
}

inline void __cdecl record_process_exit(int code) noexcept {
  add_event("process-exit:" + hex32(static_cast<std::uint32_t>(code)));
}

inline void* __cdecl record_heap_allocate(
    void*, std::uint32_t flags, std::size_t size) noexcept {
  add_event("heap-alloc:" + hex32(flags) + ':' +
            hex32(static_cast<std::uint32_t>(size)));
  const auto index = allocation_index++;
  if (index >= current->allocation_results.size()) return nullptr;
  const auto result = current->allocation_results[index];
  return result != 0 && result < buffer.size() ? buffer.data() + result
                                               : reinterpret_cast<void*>(
                                                     static_cast<std::uintptr_t>(
                                                         result));
}

inline void* __cdecl record_heap_reallocate(
    void*, std::uint32_t flags, void* memory,
    std::size_t size) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(memory) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("heap-realloc:" + hex32(flags) + ':' +
            hex32(static_cast<std::uint32_t>(offset)) + ':' +
            hex32(static_cast<std::uint32_t>(size)));
  return heap_realloc_result != 0 && heap_realloc_result < buffer.size()
             ? buffer.data() + heap_realloc_result
             : reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                   heap_realloc_result));
}

inline void* __cdecl record_virtual_allocate(
    void*, std::size_t size, std::uint32_t allocation_type,
    std::uint32_t protection) noexcept {
  add_event("virtual-alloc:" + hex32(static_cast<std::uint32_t>(size)) + ':' +
            hex32(allocation_type) + ':' + hex32(protection));
  return virtual_alloc_result != 0 && virtual_alloc_result < buffer.size()
             ? buffer.data() + virtual_alloc_result
             : reinterpret_cast<void*>(static_cast<std::uintptr_t>(
                   virtual_alloc_result));
}

inline caocao::native::KoeicdaLocaleInfo* __cdecl
record_locale_update() noexcept {
  add_event("locale-update");
  return reinterpret_cast<caocao::native::KoeicdaLocaleInfo*>(
      buffer.data() + locale_result_offset);
}

inline std::string small_heap_state_text(
    const caocao::native::KoeicdaSmallBlockHeapState& heap) {
  return "sbh:allocation=" + std::string(heap.allocation ? "1" : "0") +
         ":first=" + (heap.first_group ? "1" : "0") +
         ":second=" + hex32(heap.region_count) +
         ":current=" + (heap.current_group ? "1" : "0") +
         ":size=" + hex32(heap.region_size) +
         ":capacity=" + hex32(heap.group_capacity);
}

inline std::string small_region_state_text() {
  const auto& heap = caocao::native::koeicda_crt_dependencies()
                         .small_block_heap;
  const auto index = heap.region_count == 0 ? 0 : heap.region_count - 1;
  auto* entry = static_cast<const std::uint8_t*>(heap.allocation) + index * 0x14;
  std::array<std::uint32_t, 5> fields{};
  std::memcpy(fields.data(), entry, sizeof(fields));
  const auto pointer_offset = [](const void* pointer) {
    return pointer == nullptr ? std::string("null") : hex32(
        static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(pointer) -
            reinterpret_cast<std::uintptr_t>(buffer.data())));
  };
  const auto field_offset = [](std::uint32_t value) {
    return value == 0 ? std::string("null") : hex32(value - static_cast<
        std::uint32_t>(reinterpret_cast<std::uintptr_t>(buffer.data())));
  };
  return "region-state:count=" + hex32(heap.region_count) +
         ":capacity=" + hex32(heap.group_capacity) +
         ":table=" + pointer_offset(heap.allocation) +
         ":entry=" + pointer_offset(entry) +
         ":first=" + hex32(fields[0]) + ":second=" + hex32(fields[1]) +
         ":free=" + hex32(fields[2]) + ":region=" + field_offset(fields[3]) +
         ":descriptor=" + field_offset(fields[4]);
}

constexpr std::size_t kSmallBlockTableOffset = 0x20;
constexpr std::size_t kSmallBlockDescriptorOffset = 0x80;
constexpr std::size_t kSmallBlockRegionOffset = 0x600;
constexpr std::size_t kSmallBlockFirstOffset = 0x700;
constexpr std::size_t kSmallGroupTableOffset = 0x20;
constexpr std::size_t kSmallGroupDescriptorOffset = 0x80;
constexpr std::size_t kSmallGroupRegionOffset = 0x5000;

inline std::int32_t small_group_result = 0;
inline std::uint32_t small_group_candidate = 0;
inline std::int32_t small_resize_result = 0;
inline std::uint32_t small_resize_requested_size = 0;
inline const void* small_alloc_result_value = nullptr;
inline std::uint32_t small_alloc_requested_size = 0;
inline std::string small_alloc_scenario;
inline caocao::native::KoeicdaThreadContext validation_thread_context{};
inline std::uint32_t validation_query_result = 0;
inline std::uint32_t validation_memory_type = 0;
inline std::uint32_t validation_memory_protect = 0;
inline std::uint32_t validation_allocation_base = 0xFFFFFFFFU;
inline std::uint32_t validation_lock_result = 0;
// EH3 vector support marker.

inline std::string release_pointer_text(const void* pointer) {
  return pointer == nullptr ? std::string("null") : hex32(
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(pointer) -
          reinterpret_cast<std::uintptr_t>(buffer.data())));
}

inline void write_release_word(std::size_t offset, std::uint32_t value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline void write_release_pointer(std::size_t offset, const void* value) {
  std::memcpy(buffer.data() + offset, &value, sizeof(value));
}

inline void link_release_free_block(
    std::uint8_t* head, std::uint8_t* block) {
  write_release_pointer(static_cast<std::size_t>(block - buffer.data()) + 4,
                        head);
  write_release_pointer(static_cast<std::size_t>(block - buffer.data()) + 8,
                        head);
  write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4,
                        block);
  write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8,
                        block);
}

inline void configure_small_block_release(const std::string& scenario) {
  buffer.fill(0);
  auto* const table = buffer.data() + kSmallBlockTableOffset;
  auto* const entry = table;
  auto* const descriptor = buffer.data() + kSmallBlockDescriptorOffset;
  auto* const region = buffer.data() + kSmallBlockRegionOffset;
  auto* const group = descriptor + 0x144;
  write_release_word(kSmallBlockTableOffset + 0x14, 0x11111111U);
  write_release_word(kSmallBlockTableOffset + 0x18, 0x22222222U);
  write_release_word(kSmallBlockTableOffset + 0x1C, 0x33333333U);
  write_release_pointer(kSmallBlockTableOffset + 0x20,
                        static_cast<const void*>(buffer.data() + 0x900));
  write_release_pointer(kSmallBlockTableOffset + 0x24,
                        static_cast<const void*>(buffer.data() + 0xC00));
  write_release_pointer(kSmallBlockTableOffset + 0x0C,
                        static_cast<const void*>(region));
  write_release_pointer(kSmallBlockTableOffset + 0x10,
                        static_cast<const void*>(descriptor));

  for (std::uint32_t block_class = 0; block_class < 64; ++block_class) {
    auto* const head = group + block_class * 8;
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4,
                          head);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8,
                          head);
  }

  const bool release_region = scenario == "release";
  const bool decommit_group = scenario == "decommit" || release_region;
  const bool merge_next = scenario == "next" || scenario == "both";
  const bool merge_previous = scenario == "previous" || scenario == "both";
  write_release_word(kSmallBlockTableOffset + 8,
                     release_region ? 0x7FFFFFFFU : 0);
  write_release_word(kSmallBlockTableOffset + 4, decommit_group ? 1U : 0U);
  write_release_word(kSmallBlockDescriptorOffset + 0x43, 1);
  write_release_word(static_cast<std::size_t>(group - buffer.data()),
                     decommit_group ? 1U : 2U);

  auto* const current = buffer.data() + kSmallBlockFirstOffset;
  auto* const previous = current - 0x40;
  auto* const next = current + 0x40;
  auto* const class_three_head = group + 3 * 8;
  if (merge_previous || merge_next) {
    const auto class_mask = 0x80000000U >> 3;
    write_release_word(kSmallBlockTableOffset, class_mask);
    write_release_word(kSmallBlockDescriptorOffset + 0x44, class_mask);
    write_release_word(kSmallBlockDescriptorOffset + 7, 1);
  }

  if (merge_previous && merge_next) {
    auto* const head = class_three_head;
    write_release_word(static_cast<std::size_t>(previous - buffer.data()),
                       0x40);
    write_release_word(static_cast<std::size_t>(previous - buffer.data()) + 0x3C,
                       0x40);
    write_release_word(static_cast<std::size_t>(next - buffer.data()), 0x40);
    write_release_word(static_cast<std::size_t>(next - buffer.data()) + 0x3C,
                       0x40);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4,
                          previous);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8,
                          next);
    write_release_pointer(static_cast<std::size_t>(previous - buffer.data()) + 4,
                          head);
    write_release_pointer(static_cast<std::size_t>(previous - buffer.data()) + 8,
                          next);
    write_release_pointer(static_cast<std::size_t>(next - buffer.data()) + 4,
                          previous);
    write_release_pointer(static_cast<std::size_t>(next - buffer.data()) + 8,
                          head);
    write_release_word(kSmallBlockDescriptorOffset + 7, 2);
  } else if (merge_previous) {
    write_release_word(static_cast<std::size_t>(previous - buffer.data()),
                       0x40);
    write_release_word(static_cast<std::size_t>(previous - buffer.data()) + 0x3C,
                       0x40);
    link_release_free_block(class_three_head, previous);
  } else if (merge_next) {
    write_release_word(static_cast<std::size_t>(next - buffer.data()), 0x40);
    write_release_word(static_cast<std::size_t>(next - buffer.data()) + 0x3C,
                       0x40);
    link_release_free_block(class_three_head, next);
  }

  write_release_word(static_cast<std::size_t>(current - buffer.data()) - 4,
                     merge_previous ? 0x40 : 1);
  write_release_word(static_cast<std::size_t>(current - buffer.data()), 0x41);
  write_release_word(static_cast<std::size_t>(current - buffer.data()) + 0x3C,
                     0x41);
  auto* const after = merge_next ? next + 0x40 : next;
  write_release_word(static_cast<std::size_t>(after - buffer.data()), 1);

  auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
  heap.first_group = entry;
  heap.region_count = 2;
  heap.allocation = table;
  heap.region_size = 0x3F8;
  heap.current_group = table;
  heap.group_capacity = 0x10;
  heap.current_group_index = 0;
}

inline std::string small_block_release_state_text() {
  const auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
  auto* const table = static_cast<const std::uint8_t*>(heap.allocation);
  auto* const entry = static_cast<const std::uint8_t*>(heap.first_group);
  auto* const descriptor = entry == nullptr ? nullptr : *reinterpret_cast<
      const std::uint8_t* const*>(entry + 0x10);
  auto* const group = descriptor == nullptr ? nullptr : descriptor + 0x144;
  auto word = [](const std::uint8_t* address) {
    std::uint32_t value = 0;
    std::memcpy(&value, address, sizeof(value));
    return value;
  };
  auto pointer = [](const std::uint8_t* address) {
    const auto* value = *reinterpret_cast<const std::uint8_t* const*>(address);
    return release_pointer_text(value);
  };
  const auto entry_text = release_pointer_text(entry);
  const auto table_text = release_pointer_text(table);
  std::string entry_fields = "null";
  if (entry != nullptr) {
    entry_fields = hex32(word(entry)) + ':' + hex32(word(entry + 4)) + ':' +
                   hex32(word(entry + 8)) + ':' + pointer(entry + 0x0C) +
                   ':' + pointer(entry + 0x10);
  }
  std::string descriptor_fields = "null";
  std::string group_fields = "null";
  std::string blocks = "null";
  if (descriptor != nullptr) {
    descriptor_fields = hex32(descriptor[0x43]) + ':' +
        hex32(word(descriptor + 7)) + ':' + hex32(word(descriptor + 0x44)) +
        ':' + hex32(word(descriptor + 0xC4));
    group_fields = hex32(word(group)) + ':' + pointer(group + 3 * 8 + 4) +
                   ':' + pointer(group + 3 * 8 + 8) + ':' +
                   pointer(group + 7 * 8 + 4) + ':' +
                   pointer(group + 7 * 8 + 8);
    const auto current_offset = kSmallBlockRegionOffset + 0x100;
    blocks = hex32(word(buffer.data() + current_offset - 0x44)) + ':' +
             hex32(word(buffer.data() + current_offset - 0x40)) + ':' +
             hex32(word(buffer.data() + current_offset - 4)) + ':' +
             hex32(word(buffer.data() + current_offset)) + ':' +
             hex32(word(buffer.data() + current_offset + 0x3C)) + ':' +
             hex32(word(buffer.data() + current_offset + 0x40)) + ':' +
             hex32(word(buffer.data() + current_offset + 0x7C)) + ':' +
             hex32(word(buffer.data() + current_offset + 0x80)) + ':' +
             hex32(word(buffer.data() + current_offset + 0xFC));
  }
  return "release-state:region=" + entry_text + ":table=" + table_text +
         ":count=" + hex32(heap.region_count) + ":index=" +
         hex32(heap.current_group_index) + ":entry=" + entry_fields +
         ":descriptor=" + descriptor_fields + ":group=" + group_fields +
         ":blocks=" + blocks;
}

inline void configure_small_block_group(const std::string& scenario) {
  buffer.fill(0);
  auto* const entry = buffer.data() + kSmallGroupTableOffset;
  auto* const descriptor = buffer.data() + kSmallGroupDescriptorOffset;
  auto* const region = buffer.data() + kSmallGroupRegionOffset;
  write_release_pointer(kSmallGroupTableOffset + 0x0C, region);
  write_release_pointer(kSmallGroupTableOffset + 0x10, descriptor);
  small_group_candidate = 0;
  write_release_word(kSmallGroupTableOffset + 8, 0xFFFFFFFFU);
  write_release_word(kSmallGroupDescriptorOffset + 0x43,
                     scenario == "committed" ? 2U : 0U);
  virtual_alloc_result = scenario == "failure" ? 0U : 1U;
  auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
  heap.allocation = entry;
  heap.region_count = 1;
  heap.region_size = 0x3F8;
  heap.first_group = entry;
  heap.current_group = entry;
  heap.group_capacity = 0x10;
  heap.current_group_index = 0;
}

inline std::string small_block_group_state_text() {
  auto* const entry = buffer.data() + kSmallGroupTableOffset;
  auto* const descriptor = buffer.data() + kSmallGroupDescriptorOffset;
  auto* const region = buffer.data() + kSmallGroupRegionOffset;
  auto* const group = descriptor + 0x144 + small_group_candidate * 0x204;
  auto word = [](const std::uint8_t* address) {
    std::uint32_t value = 0;
    std::memcpy(&value, address, sizeof(value));
    return value;
  };
  auto pointer = [](const std::uint8_t* address) {
    const auto* value = *reinterpret_cast<const std::uint8_t* const*>(address);
    return release_pointer_text(value);
  };
  auto* const group0 = region;
  auto* const group1 = region + 0x8000;
  const auto candidate = small_group_candidate;
  return "small-group-state:result=" + hex32(static_cast<std::uint32_t>(
             small_group_result)) + ":candidate=" + hex32(candidate) +
         ":entry=" + hex32(word(entry + 4)) + ':' + hex32(word(entry + 8)) +
         ":descriptor=" + hex32(descriptor[0x43]) + ':' +
         hex32(word(descriptor + 0x44)) + ':' +
         hex32(word(descriptor + 0xC4)) + ':' +
         hex32(word(descriptor + 0x44 + candidate * 4)) + ':' +
         hex32(word(descriptor + 0xC4 + candidate * 4)) + ":lists=" +
         pointer(group + 4) + ':' + pointer(group + 8) + ':' +
         pointer(group + 0x1F0 + 4) + ':' + pointer(group + 0x1F0 + 8) +
         ':' + pointer(group + 0x1FC) + ':' + pointer(group + 0x200) +
         ":pages=" + hex32(word(group0 + 8)) + ':' +
         hex32(word(group0 + 0x0C)) + ':' + pointer(group0 + 0x10) + ':' +
         pointer(group0 + 0x14) + ':' + hex32(word(group0 + 0xFF8)) + ':' +
         hex32(word(group0 + 0xFFC)) + ':' + hex32(word(group1 + 8)) + ':' +
         hex32(word(group1 + 0x0C)) + ':' + pointer(group1 + 0x10) + ':' +
         pointer(group1 + 0x14) + ':' + hex32(word(group1 + 0xFF8)) +
         ':' + hex32(word(group1 + 0xFFC));
}

constexpr std::size_t kSmallAllocDescriptor0Offset = 0x80;
constexpr std::size_t kSmallAllocDescriptor1Offset = 0x9000;
constexpr std::size_t kSmallAllocRegion0Offset = 0x4500;
constexpr std::size_t kSmallAllocRegion1Offset = 0xA000;
constexpr std::size_t kSmallAllocBlock0Offset = 0x4700;
constexpr std::size_t kSmallAllocBlock1Offset = 0xA500;

inline std::uint32_t small_alloc_class(std::uint32_t size) {
  auto block_class = static_cast<std::int32_t>((size >> 4) - 1U);
  if (block_class > 0x3F) block_class = 0x3F;
  return static_cast<std::uint32_t>(block_class);
}

inline void initialize_small_alloc_group(
    std::uint8_t* descriptor, std::uint32_t group_index) {
  write_release_word(static_cast<std::size_t>(descriptor - buffer.data()),
                     group_index);
  descriptor[0x43] = 1;
  auto* const group = descriptor + 0x144U + group_index * 0x204U;
  for (std::uint32_t block_class = 0; block_class < 0x3FU; ++block_class) {
    auto* const head = group + block_class * 8U;
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4U,
                          head);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8U,
                          head);
  }
}

inline void add_small_alloc_free_block(
    std::uint8_t* entry, std::uint8_t* descriptor,
    std::uint32_t group_index, std::uint8_t* block, std::uint32_t size) {
  const auto block_class = small_alloc_class(size);
  const auto class_mask = 0x80000000U >> block_class;
  auto* const group = descriptor + 0x144U + group_index * 0x204U;
  auto* const head = group + block_class * 8U;
  write_release_word(static_cast<std::size_t>(block - buffer.data()), size);
  write_release_word(static_cast<std::size_t>(block - buffer.data()) + size - 4U,
                     size);
  link_release_free_block(head, block);
  descriptor[4U + block_class] = 1;
  write_release_word(static_cast<std::size_t>(descriptor - buffer.data()) +
                         (block_class < 0x20U ? 0x44U : 0xC4U) +
                         group_index * 4U,
                     class_mask);
  write_release_word(static_cast<std::size_t>(entry - buffer.data()) +
                         (block_class < 0x20U ? 0U : 4U),
                     class_mask);
}

inline void configure_small_block_alloc(const std::string& scenario) {
  small_alloc_scenario = scenario;
  buffer.fill(0);
  auto* const table = buffer.data() + kSmallBlockTableOffset;
  auto* const entry0 = table;
  auto* const entry1 = table + 0x14U;
  auto* const descriptor0 = buffer.data() + kSmallAllocDescriptor0Offset;
  auto* const descriptor1 = buffer.data() + kSmallAllocDescriptor1Offset;
  auto* const region0 = buffer.data() + kSmallAllocRegion0Offset;
  auto* const region1 = buffer.data() + kSmallAllocRegion1Offset;
  auto* const block0 = buffer.data() + kSmallAllocBlock0Offset;
  auto* const block1 = buffer.data() + kSmallAllocBlock1Offset;
  auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
  heap.allocation = table;
  heap.region_size = 0x3F8;
  heap.group_capacity = 0x10U;
  heap.first_group = nullptr;
  heap.current_group_index = 0;

  const auto initialize_region = [](std::uint8_t* entry,
                                    std::uint8_t* descriptor,
                                    std::uint8_t* region) {
    write_release_pointer(static_cast<std::size_t>(entry - buffer.data()) + 0x0C,
                          region);
    write_release_pointer(static_cast<std::size_t>(entry - buffer.data()) + 0x10,
                          descriptor);
    write_release_word(static_cast<std::size_t>(entry - buffer.data()) + 8U,
                       0xFFFFFFFFU);
    write_release_word(static_cast<std::size_t>(descriptor - buffer.data()),
                       0U);
  };

  if (scenario == "split" || scenario == "exact" ||
      scenario == "clear_cache" || scenario == "boundary") {
    initialize_region(entry0, descriptor0, region0);
    initialize_small_alloc_group(descriptor0, 0);
    add_small_alloc_free_block(entry0, descriptor0, 0, block0,
                               scenario == "exact" ? 0x40U :
                               scenario == "boundary" ? 0x300U : 0x80U);
    heap.region_count = 1;
    heap.first_group = scenario == "clear_cache" ? entry0 : nullptr;
    heap.current_group = entry0;
  } else if (scenario == "forward" || scenario == "backward") {
    initialize_region(entry0, descriptor0, region0);
    initialize_region(entry1, descriptor1, region1);
    initialize_small_alloc_group(descriptor0, 0);
    initialize_small_alloc_group(descriptor1, 0);
    if (scenario == "forward") {
      add_small_alloc_free_block(entry1, descriptor1, 0, block1, 0x80U);
    } else {
      add_small_alloc_free_block(entry0, descriptor0, 0, block0, 0x80U);
    }
    heap.region_count = 2;
    heap.current_group = scenario == "forward" ? entry0 : entry1;
  } else if (scenario == "new_group" || scenario == "group_failure") {
    initialize_region(entry0, descriptor0, region0);
    write_release_word(kSmallAllocDescriptor0Offset, 0xFFFFFFFFU);
    heap.region_count = 1;
    heap.first_group = entry0;
    heap.current_group = entry0;
    virtual_alloc_result = scenario == "group_failure" ? 0U : 0x5000U;
  } else if (scenario == "new_region" || scenario == "region_failure") {
    heap.region_count = 0;
    heap.current_group = table;
    virtual_alloc_result = 0x5000U;
  }
}

inline std::string small_block_alloc_state_text(
    const void* result, std::uint32_t requested) {
  const auto& heap = caocao::native::koeicda_crt_dependencies()
                         .small_block_heap;
  auto word = [](const std::uint8_t* address) {
    std::uint32_t value = 0;
    std::memcpy(&value, address, sizeof(value));
    return value;
  };
  auto pointer = [](const std::uint8_t* address) {
    const auto* value = *reinterpret_cast<const std::uint8_t* const*>(address);
    return release_pointer_text(value);
  };
  auto pointer_offset = [](const void* value) {
    return value == nullptr ? std::string("null") : hex32(
        static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(value) -
            reinterpret_cast<std::uintptr_t>(buffer.data())));
  };
  auto* const current = static_cast<std::uint8_t*>(heap.current_group);
  auto* const descriptor = current == nullptr ? nullptr : *reinterpret_cast<
      std::uint8_t* const*>(current + 0x10U);
  const auto group_index = descriptor == nullptr
                               ? 0xFFFFFFFFU : word(descriptor);
  auto* const group = descriptor == nullptr || group_index == 0xFFFFFFFFU
                          ? nullptr
                          : descriptor + 0x144U + group_index * 0x204U;
  const std::uint32_t count_classes[] = {0, 1, 2, 3, 4, 7, 32, 63};
  const std::uint32_t list_classes[] = {0, 1, 2, 3, 4, 7, 32, 63};
  std::string counts;
  std::string lists;
  for (const auto block_class : count_classes) {
    if (!counts.empty()) counts += ':';
    counts += hex32(descriptor == nullptr ? 0U : descriptor[4U + block_class]);
  }
  for (const auto block_class : list_classes) {
    if (!lists.empty()) lists += ':';
    if (group == nullptr) {
      lists += "null:null";
    } else {
      const auto* const head = group + block_class * 8U;
      lists += pointer(head + 4U) + ':' + pointer(head + 8U);
    }
  }
  auto block_words = [&word, &pointer](const std::uint8_t* block) {
    const std::size_t offsets[] = {0, 4, 8, 0x3C, 0x40, 0x4C, 0x50, 0x7C};
    std::string text;
    for (const auto offset : offsets) {
      if (!text.empty()) text += ':';
      text += offset == 4 || offset == 8 ? pointer(block + offset)
                                         : hex32(word(block + offset));
    }
    return text;
  };
  std::string header = "null";
  if (result != nullptr) {
    const auto* const allocation = static_cast<const std::uint8_t*>(result);
    const auto aligned = (requested + 0x17U) & 0xFFFFFFF0U;
    header = hex32(word(allocation - 4U)) + ':' +
             hex32(word(allocation + aligned - 8U));
  }
  return "small-alloc-state:result=" + pointer_offset(result) +
         ":requested=" + hex32(requested) +
         ":aligned=" + hex32((requested + 0x17U) & 0xFFFFFFF0U) +
         ":first=" + pointer_offset(heap.first_group) +
         ":current=" + pointer_offset(current) +
         ":region-count=" + hex32(heap.region_count) +
         ":entry-bits=" + (current == nullptr ? std::string("null") :
             hex32(word(current)) + ':' + hex32(word(current + 4U)) + ':' +
             hex32(word(current + 8U))) +
         ":descriptor=" + pointer_offset(descriptor) +
         ":group-index=" + hex32(group_index) + ":counts=" + counts +
         ":group-bits=" + (descriptor == nullptr || group_index == 0xFFFFFFFFU
             ? std::string("null") : hex32(word(descriptor + 0x44U +
                 group_index * 4U)) + ':' + hex32(word(descriptor + 0xC4U +
                 group_index * 4U))) +
         ":group-count=" + (group == nullptr ? std::string("null") :
             hex32(word(group))) +
         ":lists=" + lists + ":block=" + block_words(
             buffer.data() + (small_alloc_scenario == "forward"
                                  ? kSmallAllocBlock1Offset
                                  : kSmallAllocBlock0Offset)) +
         ":header=" + header;
}

inline void configure_small_block_resize(const std::string& scenario) {
  buffer.fill(0);
  auto* const entry = buffer.data() + kSmallBlockTableOffset;
  auto* const descriptor = buffer.data() + kSmallBlockDescriptorOffset;
  auto* const region = buffer.data() + kSmallBlockRegionOffset;
  auto* const header = buffer.data() + kSmallBlockFirstOffset;
  auto* const group = descriptor + 0x144;
  write_release_pointer(kSmallBlockTableOffset + 0x0C, region);
  write_release_pointer(kSmallBlockTableOffset + 0x10, descriptor);
  for (std::uint32_t block_class = 0; block_class < 64; ++block_class) {
    auto* const head = group + block_class * 8;
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4,
                          head);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8,
                          head);
  }

  auto link_free = [&](std::uint8_t* block, std::uint32_t size) {
    const auto block_class = size / 16 - 1;
    auto* const head = group + block_class * 8;
    write_release_word(static_cast<std::size_t>(block - buffer.data()), size);
    write_release_word(static_cast<std::size_t>(block - buffer.data()) + size - 4,
                       size);
    write_release_pointer(static_cast<std::size_t>(block - buffer.data()) + 4,
                          head);
    write_release_pointer(static_cast<std::size_t>(block - buffer.data()) + 8,
                          head);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 4,
                          block);
    write_release_pointer(static_cast<std::size_t>(head - buffer.data()) + 8,
                          block);
    descriptor[4 + block_class] = 1;
    const auto mask = 0x80000000U >> block_class;
    write_release_word(kSmallBlockDescriptorOffset + 0x44, mask);
    write_release_word(kSmallBlockTableOffset, mask);
  };

  std::uint32_t current_size = 0x40;
  std::uint32_t following_size = 1;
  small_resize_requested_size = 0x50;
  if (scenario == "grow_merge") {
    following_size = 0x40;
  } else if (scenario == "grow_exact") {
    following_size = 0x20;
    small_resize_requested_size = 0x49;
  } else if (scenario == "grow_fail") {
    small_resize_requested_size = 0x60;
  } else if (scenario == "shrink_plain") {
    current_size = 0x80;
    small_resize_requested_size = 0x40;
  } else if (scenario == "shrink_merge") {
    current_size = 0x80;
    following_size = 0x40;
    small_resize_requested_size = 0x40;
  }
  write_release_word(kSmallBlockFirstOffset, current_size + 1);
  write_release_word(kSmallBlockFirstOffset + current_size - 4,
                     current_size + 1);
  auto* const following = header + current_size;
  if ((following_size & 1U) != 0) {
    write_release_word(static_cast<std::size_t>(following - buffer.data()), 1);
  } else {
    link_free(following, following_size);
    write_release_word(static_cast<std::size_t>(following - buffer.data()) +
                       following_size, 1);
  }

  auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
  heap.allocation = entry;
  heap.region_count = 1;
  heap.region_size = 0x3F8;
  heap.first_group = entry;
  heap.current_group = entry;
  heap.group_capacity = 0x10;
  heap.current_group_index = 0;
}

inline std::string small_block_resize_state_text() {
  auto* const entry = buffer.data() + kSmallBlockTableOffset;
  auto* const descriptor = buffer.data() + kSmallBlockDescriptorOffset;
  auto* const group = descriptor + 0x144;
  auto* const header = buffer.data() + kSmallBlockFirstOffset;
  auto word = [](const std::uint8_t* address) {
    std::uint32_t value = 0;
    std::memcpy(&value, address, sizeof(value));
    return value;
  };
  auto pointer = [](const std::uint8_t* address) {
    const auto* value = *reinterpret_cast<const std::uint8_t* const*>(address);
    return release_pointer_text(value);
  };
  auto list = [&](std::uint32_t block_class) {
    auto* const head = group + block_class * 8;
    return pointer(head + 4) + ':' + pointer(head + 8);
  };
  return "small-resize-state:result=" + hex32(static_cast<std::uint32_t>(
             small_resize_result)) + ":requested=" +
         hex32(small_resize_requested_size) + ":entry=" +
         hex32(word(entry)) + ':' + hex32(word(entry + 4)) + ':' +
         hex32(word(entry + 8)) + ":counts=" +
         hex32(descriptor[4]) + ':' + hex32(descriptor[5]) + ':' +
         hex32(descriptor[6]) + ':' + hex32(descriptor[7]) +
         ":bitmaps=" + hex32(word(descriptor + 0x44)) + ':' +
         hex32(word(entry)) + ":lists=" + list(0) + ':' + list(1) + ':' +
         list(2) + ':' + list(3) + ':' + list(6) + ':' + list(7) +
         ":words=" +
         hex32(word(header)) + ':' + hex32(word(header + 0x3C)) + ':' +
         hex32(word(header + 0x40)) + ':' + hex32(word(header + 0x4C)) + ':' +
         hex32(word(header + 0x50)) + ':' + hex32(word(header + 0x5C)) + ':' +
         hex32(word(header + 0x60)) + ':' + hex32(word(header + 0x6C)) + ':' +
         hex32(word(header + 0x70)) + ':' + hex32(word(header + 0x7C)) + ':' +
         hex32(word(header + 0x80));
}

inline std::string environment_pointer_text(const void* pointer) {
  if (pointer == nullptr) return "null";
  const auto offset = static_cast<const std::uint8_t*>(pointer) - buffer.data();
  return hex32(static_cast<std::uint32_t>(offset));
}

inline std::string environment_state_text() {
  const auto& environment =
      caocao::native::koeicda_runtime_dependencies().process_environment;
  std::string strings;
  auto** entries = environment.entries;
  for (std::size_t index = 0; index < 64 && entries != nullptr; ++index) {
    const auto* entry = entries[index];
    if (entry == nullptr) break;
    if (!strings.empty()) strings += ',';
    for (std::size_t offset = 0; offset < 0x100 && entry[offset] != '\0';
         ++offset) {
      strings += hex32(static_cast<std::uint8_t>(entry[offset])).substr(6);
    }
  }
  if (strings.empty()) strings = "-";
  return "environment:block=" + environment_pointer_text(environment.strings) +
         ":entries=" + environment_pointer_text(environment.entries) +
         ":initialized=" + hex32(environment.initialized) +
         ":strings=" + strings;
}

inline int __stdcall record_code_page_info(
    std::uint32_t code_page,
    caocao::native::KoeicdaCodePageInfo* info) noexcept;

inline int __cdecl record_sbcs_string_type(
    std::uint32_t info_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int report_errors) noexcept;

inline int __cdecl record_sbcs_map_string(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, std::uint32_t reserved) noexcept;

inline std::uint32_t state_hash(
    const caocao::native::KoeicdaSbcsState& state,
    bool mask_cache_pointer = false) {
  std::uint32_t hash = 2166136261U;
  for (std::size_t index = 0; index < state.bytes.size(); ++index) {
    if (mask_cache_pointer && index >= 0x04 && index < 0x08) continue;
    const auto value = state.bytes[index];
    hash = (hash ^ value) * 16777619U;
  }
  return hash;
}

inline void configure_sbcs_up_low(std::uint32_t mode) {
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  auto& state = *runtime.sbcs_state;
  state.bytes.fill(0);
  state.upper_lower_map.fill(0);
  const std::uint32_t locale = 0x00000411U;
  const std::uint32_t code_page = 0x000003A4U;
  std::memcpy(state.bytes.data(), &locale, sizeof(locale));
  std::memcpy(state.bytes.data() + 0x118, &code_page, sizeof(code_page));
  state.bytes[0x15 + 0x42] = 0x80;
  sbcs_up_low_mode = mode;
  runtime.get_code_page_info = &record_code_page_info;
  runtime.map_string = &record_sbcs_map_string;
  runtime.get_string_type = &record_sbcs_string_type;
}

inline void configure_multibyte_locked(
    std::uint32_t automatic, std::uint32_t mode,
    std::uint32_t code_page) {
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  auto& state = *runtime.sbcs_state;
  state.bytes.fill(0);
  state.upper_lower_map.fill(0);
  state.automatic_code_page = automatic;
  multibyte_locked_code_page = code_page;
  sbcs_up_low_mode = mode;
  runtime.get_code_page_info = &record_code_page_info;
  runtime.map_string = &record_sbcs_map_string;
  runtime.get_string_type = &record_sbcs_string_type;
}

inline void configure_multibyte_install(
    std::uint32_t requested, std::uint32_t mode,
    std::uint32_t current_code_page, std::uint32_t process_code_page,
    std::uint32_t oem_code_page, std::uint32_t ansi_code_page,
    std::uint32_t cache_offset, std::uint32_t cache_state,
    std::uint32_t initial_automatic) {
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  auto& state = *runtime.sbcs_state;
  state.bytes.fill(0);
  state.upper_lower_map.fill(0);
  state.automatic_code_page = initial_automatic;
  std::memcpy(state.bytes.data() + 0x118, &current_code_page,
              sizeof(current_code_page));
  multibyte_code_page_request = requested;
  oem_code_page_result = oem_code_page;
  ansi_code_page_result = ansi_code_page;
  sbcs_up_low_mode = mode;
  runtime.get_code_page_info = &record_code_page_info;
  runtime.map_string = &record_sbcs_map_string;
  runtime.get_string_type = &record_sbcs_string_type;
  runtime.get_oem_code_page = &record_oem_code_page;
  runtime.get_ansi_code_page = &record_ansi_code_page;
  runtime.multibyte_cache.process_code_page = process_code_page;
  auto* cache = cache_offset == 0 ? nullptr : buffer.data() + cache_offset;
  runtime.multibyte_cache.block = cache;
  std::memcpy(state.bytes.data() + 0x04, &cache, sizeof(cache));
  if (cache_offset != 0) {
    std::memcpy(buffer.data() + cache_offset, &cache_state,
                sizeof(cache_state));
  }
}

inline std::string sbcs_up_low_state_text() {
  const auto& state = *caocao::native::koeicda_runtime_dependencies()
                           .sbcs_state;
  std::uint32_t upper_hash = 2166136261U;
  for (const auto value : state.upper_lower_map) {
    upper_hash = (upper_hash ^ value) * 16777619U;
  }
  return "sbcs-up-low-state:" + hex32(state_hash(state)) + ':' +
         hex32(upper_hash) + ':' +
         hex32(static_cast<std::uint32_t>(state.bytes[0x15 + 'A'])) + ':' +
         hex32(static_cast<std::uint32_t>(state.bytes[0x15 + 'a'])) + ':' +
         hex32(static_cast<std::uint32_t>(state.upper_lower_map['A'])) + ':' +
         hex32(static_cast<std::uint32_t>(state.upper_lower_map['a']));
}

inline std::string multibyte_locked_state_text() {
  const auto& state = *caocao::native::koeicda_runtime_dependencies()
                           .sbcs_state;
  std::uint32_t upper_hash = 2166136261U;
  for (const auto value : state.upper_lower_map) {
    upper_hash = (upper_hash ^ value) * 16777619U;
  }
  auto word = [&state](std::size_t offset) {
    std::uint32_t value = 0;
    std::memcpy(&value, state.bytes.data() + offset, sizeof(value));
    return value;
  };
  return "mbc-locked-state:" + hex32(state_hash(state)) + ':' +
         hex32(upper_hash) + ':' + hex32(state.automatic_code_page) + ':' +
         hex32(word(0x00)) + ':' + hex32(word(0x08)) + ':' +
         hex32(word(0x118)) + ':' + hex32(word(0x124)) + ':' +
         hex32(word(0x128)) + ':' + hex32(word(0x12C)) + ':' +
         hex32(static_cast<std::uint32_t>(state.bytes[0x15 + 0x40])) + ':' +
         hex32(static_cast<std::uint32_t>(state.bytes[0x15 + 0x81])) + ':' +
         hex32(static_cast<std::uint32_t>(state.bytes[0x15 + 'A'])) + ':' +
         hex32(static_cast<std::uint32_t>(state.upper_lower_map['A']));
}

inline std::string multibyte_install_state_text() {
  const auto& runtime = caocao::native::koeicda_runtime_dependencies();
  const auto& state = *runtime.sbcs_state;
  auto* cache = runtime.multibyte_cache.block;
  const auto cache_offset = cache == nullptr ? 0xFFFFFFFFU :
      static_cast<std::uint32_t>(cache - buffer.data());
  std::uint32_t cache_hash = 2166136261U;
  std::uint32_t cache_00 = 0;
  std::uint32_t cache_04 = 0;
  std::uint32_t cache_08 = 0;
  std::uint32_t cache_0c = 0;
  if (cache != nullptr) {
    for (std::size_t index = 0; index < 0x220; ++index) {
      cache_hash = (cache_hash ^ cache[index]) * 16777619U;
    }
    std::memcpy(&cache_00, cache, sizeof(cache_00));
    std::memcpy(&cache_04, cache + 0x04, sizeof(cache_04));
    std::memcpy(&cache_08, cache + 0x08, sizeof(cache_08));
    std::memcpy(&cache_0c, cache + 0x0C, sizeof(cache_0c));
  }
  std::uint32_t upper_hash = 2166136261U;
  for (const auto value : state.upper_lower_map) {
    upper_hash = (upper_hash ^ value) * 16777619U;
  }
  return "mbc-install-state:" + hex32(state_hash(state, true)) + ':' +
         hex32(upper_hash) + ':' + hex32(state.automatic_code_page) + ':' +
         hex32(cache_offset) + ':' +
         hex32(cache == nullptr ? 0 : cache_hash) + ':' +
         hex32(cache_00) + ':' + hex32(cache_04) + ':' +
         hex32(cache_08) + ':' + hex32(cache_0c) + ':' +
         hex32(runtime.multibyte_cache.process_code_page);
}

inline void __cdecl record_preinitializer(int mode) noexcept {
  add_event("preinitializer:" + hex32(static_cast<std::uint32_t>(mode)));
}

inline int __cdecl record_initializer_0() noexcept {
  add_event("initializer:0");
  return static_cast<int>(cinit_results[0]);
}

inline int __cdecl record_initializer_1() noexcept {
  add_event("initializer:1");
  return static_cast<int>(cinit_results[1]);
}

inline int __cdecl record_initializer_2() noexcept {
  add_event("initializer:2");
  return static_cast<int>(cinit_results[2]);
}

inline void __cdecl record_initializer_registration(
    caocao::native::KoeicdaCrtTerminator finalizer) noexcept {
  add_event("register-initializer");
  caocao::native::register_exit_handler(finalizer);
}

inline void __cdecl record_finalizer_0() noexcept {
  add_event("finalizer:0");
}

inline void __cdecl record_finalizer_1() noexcept {
  add_event("finalizer:1");
}

inline void __cdecl record_tls_free(std::uint32_t index) noexcept {
  add_event("tls-free:" + hex32(index));
}

inline void __cdecl record_delete_thread_locks() noexcept {
  add_event("delete-locks");
}

inline void* __stdcall record_tls_get(std::uint32_t index) noexcept {
  add_event("tls-get:" + hex32(index));
  return tls_record_present != 0 ? buffer.data() + 0x20 : nullptr;
}

inline int __stdcall record_tls_set(
    std::uint32_t index, void* value) noexcept {
  add_event("tls-set:" + hex32(index) + ':' +
            (value == nullptr ? std::string("null") : hex32(
                static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(value) -
                    reinterpret_cast<std::uintptr_t>(buffer.data())))));
  return value == nullptr ? 1 : static_cast<int>(ptd_tls_set_success);
}

inline void __stdcall record_free_thread_data(void* pointer) noexcept {
  add_event("free-thread:" +
            (pointer == nullptr ? std::string("null") : hex32(
                static_cast<std::uint32_t>(
                    reinterpret_cast<std::uintptr_t>(pointer) -
                    reinterpret_cast<std::uintptr_t>(buffer.data())))));
}

inline void __stdcall record_delete_critical_section(
    void* section) noexcept {
  add_event("delete-section:" + hex32(lock_section_event_offset(section)));
}

inline void __cdecl record_free_memory(void* pointer) noexcept {
  add_event("free-memory:" + hex32(lock_section_event_offset(pointer)));
}

inline void* __stdcall record_create_heap(
    std::uint32_t exclusive, std::size_t reserve,
    std::size_t commit) noexcept {
  add_event("create-heap:" + hex32(exclusive) + ':' + hex32(reserve) + ':' +
            hex32(static_cast<std::uint32_t>(commit)));
  return heap_create_present != 0
             ? reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12350000U))
             : nullptr;
}

inline int __stdcall record_destroy_heap(void* heap) noexcept {
  add_event("destroy-heap:" + (heap == nullptr ? std::string("null")
                                                : std::string("heap")));
  return 1;
}

inline int __stdcall record_virtual_free(
    void* address, std::size_t size, std::uint32_t free_type) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(address) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("virtual-free:" + hex32(static_cast<std::uint32_t>(offset)) +
            ':' + hex32(static_cast<std::uint32_t>(size)) + ':' +
            hex32(free_type));
  return 1;
}

inline int __stdcall record_free_heap(
    void* heap, std::uint32_t, void* pointer) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(pointer) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("free-heap:" + (heap == nullptr ? std::string("null")
                                             : std::string("heap")) +
            ':' + hex32(static_cast<std::uint32_t>(offset)));
  return 1;
}

inline std::uint32_t __stdcall record_heap_size(
    void* heap, std::uint32_t flags, const void* pointer) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(pointer) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("heap-size:" + (heap == nullptr ? std::string("null")
                                             : std::string("heap")) +
            ':' + hex32(flags) + ':'
            + hex32(static_cast<std::uint32_t>(offset)));
  return heap_size_result;
}

inline int __stdcall record_get_locale_info(
    std::uint32_t locale, std::uint32_t type, char* destination,
    int size) noexcept {
  add_event("locale-info:" + hex32(locale) + ':' + hex32(type) + ':' +
            hex32(static_cast<std::uint32_t>(size)));
  if (destination != nullptr && size > 0) {
    std::memcpy(destination, locale_info_text.data(),
                std::min<std::size_t>(
                    locale_info_text.size(),
                    static_cast<std::size_t>(size)));
  }
  return locale_info_result;
}

inline std::int32_t __cdecl record_parse_long(const char* text) noexcept {
  std::string value;
  for (std::size_t index = 0; index < 6 && text[index] != '\0'; ++index) {
    value += text[index];
  }
  add_event("parse-long:" + value);
  return static_cast<std::int32_t>(std::atol(text));
}

inline int __cdecl record_get_string_type(
    std::uint32_t info_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t argument_18,
    std::uint32_t argument_1C, int report_errors) noexcept {
  std::string bytes;
  for (int index = 0; index < source_length; ++index) {
    bytes += hex32(static_cast<std::uint8_t>(source[index])).substr(6);
  }
  add_event("string-type:" + hex32(info_type) + ':' + bytes + ':' +
            hex32(static_cast<std::uint32_t>(source_length)) + ':' +
            hex32(argument_18) + ':' + hex32(argument_1C) + ':' +
            hex32(static_cast<std::uint32_t>(report_errors)));
  if (character_types != nullptr) *character_types = string_type_output;
  return string_type_result;
}

inline int __stdcall record_code_page_info(
    std::uint32_t code_page,
    caocao::native::KoeicdaCodePageInfo* info) noexcept {
  add_event("code-page-info:" + hex32(code_page) + ':' +
            hex32(sbcs_up_low_mode));
  if (sbcs_up_low_mode == 0) return 0;
  std::memset(info, 0, sizeof(*info));
  if (sbcs_up_low_mode == 1) {
    info->maximum_character_size = 2;
    info->lead_byte = {0x81, 0x84, 0x90, 0x90, 0, 0, 0, 0, 0, 0, 0, 0};
  } else {
    info->maximum_character_size = 1;
  }
  return 1;
}

inline int __cdecl record_sbcs_string_type(
    std::uint32_t info_type, const char* source, int source_length,
    std::uint16_t* character_types, std::uint32_t code_page,
    std::uint32_t locale, int report_errors) noexcept {
  add_event("sbcs-string-type:" + hex32(info_type) + ':' +
            hex32(static_cast<std::uint32_t>(source_length)) + ':' +
            hex32(code_page) + ':' + hex32(locale) + ':' +
            hex32(static_cast<std::uint32_t>(report_errors)));
  if (character_types != nullptr) {
    for (int index = 0; index < source_length; ++index) {
      const auto character = static_cast<std::uint8_t>(source[index]);
      character_types[index] = character == 'A' ? 1U
                               : character == 'a' ? 2U
                                                  : 0U;
    }
  }
  return 1;
}

inline int __cdecl record_sbcs_map_string(
    std::uint32_t locale, std::uint32_t flags, const char* source,
    int source_length, char* destination, int destination_length,
    std::uint32_t code_page, std::uint32_t reserved) noexcept {
  add_event("sbcs-map:" + hex32(locale) + ':' + hex32(flags) + ':' +
            hex32(static_cast<std::uint32_t>(source_length)) + ':' +
            hex32(static_cast<std::uint32_t>(destination_length)) + ':' +
            hex32(code_page) + ':' + hex32(reserved));
  if (destination != nullptr) {
    for (int index = 0; index < destination_length; ++index) {
      destination[index] = static_cast<char>(
          static_cast<std::uint8_t>(index) +
          static_cast<std::uint8_t>(flags == 0x100U ? 1U : 2U));
    }
  }
  (void)source;
  return destination_length;
}

inline std::uint32_t __cdecl record_runtime_memory_size(
    const void* pointer) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(pointer) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("memory-size:" + hex32(static_cast<std::uint32_t>(offset)));
  return onexit_memory_size;
}

inline void* __cdecl record_reallocation(
    void* pointer, std::uint32_t size) noexcept {
  const auto offset = reinterpret_cast<std::uintptr_t>(pointer) -
                      reinterpret_cast<std::uintptr_t>(buffer.data());
  add_event("realloc:" + hex32(static_cast<std::uint32_t>(offset)) + ':' +
            hex32(size));
  const auto index = reallocation_index++;
  if (index >= current->allocation_results.size()) return nullptr;
  const auto result = current->allocation_results[index];
  if (result == 0) return nullptr;
  return result < buffer.size()
             ? buffer.data() + result
             : reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline void __cdecl record_free_small_block(
    void* block, void* pointer) noexcept {
  const auto block_offset = static_cast<const std::uint8_t*>(block) -
                            buffer.data();
  const auto pointer_offset = static_cast<const std::uint8_t*>(pointer) -
                              buffer.data();
  add_event("sbh-free:" + hex32(static_cast<std::uint32_t>(block_offset)) +
            ':' + hex32(static_cast<std::uint32_t>(pointer_offset)));
}

inline void* __cdecl record_allocate_small_block(std::uint32_t size) noexcept {
  add_event("sbh-alloc:" + hex32(size));
  return small_block_alloc_result == 0xFFFFFFFFU
             ? nullptr : buffer.data() + small_block_alloc_result;
}

inline void __cdecl record_exception_thread_context(
    caocao::native::KoeicdaThreadContext* context) noexcept {
  *context = validation_thread_context;
  auto offset = [](const void* pointer) {
    return pointer == nullptr ? 0xFFFFFFFFU : static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(pointer) -
        reinterpret_cast<std::uintptr_t>(buffer.data()));
  };
  add_event("eh3-thread:" + hex32(offset(context->exception_registration)) +
            ':' + hex32(offset(context->stack_limit)) + ':' +
            hex32(offset(context->stack_base)));
}

inline std::size_t __stdcall record_exception_virtual_query(
    const void* address, void* information, std::size_t size) noexcept {
  const auto address_offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(address) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
  add_event("eh3-query:" + hex32(address_offset) + ':' +
            hex32(validation_query_result) + ':' +
            hex32(validation_memory_type) + ':' +
            hex32(validation_memory_protect) + ':' +
            hex32(validation_allocation_base));
  if (validation_query_result == 0 || information == nullptr ||
      size < 0x1CU) {
    return validation_query_result;
  }
  std::memset(information, 0, 0x1CU);
  const auto base = reinterpret_cast<std::uintptr_t>(buffer.data());
  const auto table = static_cast<std::uint32_t>(base) + 0x1100U;
  std::memcpy(information, &table, 4);
  const auto allocation = validation_allocation_base == 0xFFFFFFFFU
                              ? static_cast<std::uint32_t>(0)
                              : static_cast<std::uint32_t>(
                                    base + validation_allocation_base);
  std::memcpy(static_cast<std::uint8_t*>(information) + 4U,
              &allocation, 4);
  const std::uint32_t region_size = 0x1000U;
  std::memcpy(static_cast<std::uint8_t*>(information) + 0x0CU,
              &region_size, 4);
  const std::uint32_t state = 0x1000U;
  std::memcpy(static_cast<std::uint8_t*>(information) + 0x10U,
              &state, 4);
  std::memcpy(static_cast<std::uint8_t*>(information) + 0x14U,
              &validation_memory_protect, 4);
  std::memcpy(static_cast<std::uint8_t*>(information) + 0x18U,
              &validation_memory_type, 4);
  return 0x1CU;
}

inline std::int32_t __stdcall record_exception_interlocked_exchange(
    volatile std::int32_t* target, std::int32_t value) noexcept {
  add_event("eh3-lock:" + hex32(validation_lock_result) + ':' +
            hex32(static_cast<std::uint32_t>(value)));
  (void)target;
  return static_cast<std::int32_t>(validation_lock_result);
}

inline std::uint32_t __cdecl record_select_heap_type() noexcept {
  add_event("select-heap");
  return heap_mode_result;
}

inline std::uint32_t __stdcall record_get_last_error() noexcept {
  add_event("get-last-error");
  return ptd_last_error;
}

inline void __stdcall record_set_last_error(std::uint32_t error) noexcept {
  add_event("set-last-error:" + hex32(error));
}

inline std::uint32_t __stdcall record_current_thread_id() noexcept {
  return ptd_thread_id;
}

inline void* __cdecl record_calloc_memory(
    std::uint32_t count, std::uint32_t size) noexcept {
  add_event("calloc:" + hex32(count) + ':' + hex32(size));
  return ptd_calloc_present != 0 ? buffer.data() + 0x280 : nullptr;
}

inline void* __cdecl record_allocate_lock_memory(std::uint32_t size) noexcept {
  add_event("malloc-lock:" + hex32(size));
  const auto index = allocation_index++;
  if (index >= current->allocation_results.size()) return nullptr;
  const auto result = current->allocation_results[index];
  return result < buffer.size()
             ? buffer.data() + result
             : reinterpret_cast<void*>(static_cast<std::uintptr_t>(result));
}

inline std::uint32_t lock_section_event_offset(void* section) noexcept {
  const auto value = reinterpret_cast<std::uintptr_t>(section);
  const auto storage = reinterpret_cast<std::uintptr_t>(
      caocao::native::koeicda_crt_dependencies().lock_storage.bytes.data());
  if (value >= storage && value < storage +
      caocao::native::koeicda_crt_dependencies().lock_storage.bytes.size()) {
    return static_cast<std::uint32_t>(value - storage);
  }
  return static_cast<std::uint32_t>(value -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
}

inline int __stdcall record_initialize_critical_section(
    void* section, std::uint32_t spin_count) noexcept {
  const auto offset = lock_section_event_offset(section);
  add_event("init-section:" + hex32(offset) + ':' + hex32(spin_count));
  const auto index = offset / 0x18;
  return lock_init_failure_index == index ? 0 : 1;
}

inline void __stdcall record_initialize_critical_section_without_spin(
    void* section) noexcept {
  add_event("init-section-nospin:" +
            hex32(lock_section_event_offset(section)));
}

inline void* __cdecl record_resolve_critical_section(
    void*, const char*) noexcept {
  add_event("resolve-critical");
  return critical_procedure_present != 0
             ? reinterpret_cast<void*>(&record_initialize_critical_section)
             : nullptr;
}

inline std::uint32_t __stdcall record_tls_alloc() noexcept {
  add_event("tls-alloc");
  return tls_alloc_result;
}

inline void __stdcall record_enter_critical_section(void* section) noexcept {
  add_event("enter-section:" + hex32(lock_section_event_offset(section)));
}

inline caocao::native::KoeicdaThreadData* __cdecl
record_thread_record() noexcept {
  add_event("tls-get:" + hex32(tls_index));
  return reinterpret_cast<caocao::native::KoeicdaThreadData*>(
      buffer.data() + thread_record_offset);
}

inline void configure_locale_information(std::uint32_t mode) {
  using namespace caocao::native;
  auto* info = reinterpret_cast<KoeicdaLocaleInfo*>(buffer.data() + 0x20);
  std::memset(info, 0, sizeof(*info));

  auto* marker = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x180);
  auto* numeric = reinterpret_cast<KoeicdaLocaleNumericData*>(
      buffer.data() + 0x190);
  auto* monetary = reinterpret_cast<KoeicdaLocaleMonetaryData*>(
      buffer.data() + 0x1A0);
  auto* shared = reinterpret_cast<KoeicdaLocaleNumericData*>(
      buffer.data() + 0x200);
  auto* category = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x240);
  auto* category_tail = buffer.data() + 0x250;
  auto* time = reinterpret_cast<KoeicdaLocaleTimeData*>(
      buffer.data() + 0x280);
  auto* default_shared = buffer.data() + 0x430;
  auto* default_numeric = buffer.data() + 0x438;
  auto* default_monetary = buffer.data() + 0x440;
  auto* default_category = buffer.data() + 0x448;
  auto* default_time = buffer.data() + 0x450;

  *marker = 0;
  std::memset(numeric, 0, sizeof(*numeric));
  std::memset(monetary, 0, sizeof(*monetary));
  std::memset(shared, 0, sizeof(*shared));
  for (std::size_t index = 0; index < shared->values.size(); ++index) {
    shared->values[index] = buffer.data() + 0x480 + index * 4;
  }
  auto* shared_monetary = reinterpret_cast<KoeicdaLocaleMonetaryData*>(shared);
  for (std::size_t index = 0; index < shared_monetary->values.size(); ++index) {
    shared_monetary->values[index] = buffer.data() + 0x4A0 + index * 4;
  }
  *category = 0;
  std::memset(time, 0, sizeof(*time));
  for (std::size_t index = 0; index < time->values.size(); ++index) {
    time->values[index] = buffer.data() + 0x380 + index * 4;
  }
  *reinterpret_cast<std::uint32_t*>(default_shared) = 0;
  *reinterpret_cast<std::uint32_t*>(default_numeric) = 0;
  *reinterpret_cast<std::uint32_t*>(default_monetary) = 0;
  *reinterpret_cast<std::uint32_t*>(default_category) = 0;
  *reinterpret_cast<std::uint32_t*>(default_time) = 0;

  info->marker = marker;
  info->numeric = numeric;
  info->monetary = monetary;
  info->shared = shared;
  info->category = category;
  info->category_tail = reinterpret_cast<std::uintptr_t>(category_tail) + 0xFEU;
  info->time = time;

  const auto& defaults = caocao::native::koeicda_runtime_dependencies()
                             .locale_defaults;
  if (mode == 2 || mode == 10) info->shared = const_cast<void*>(defaults.shared);
  if (mode == 3) *marker = 1;
  if (mode == 4 || mode == 10) info->monetary = static_cast<
      KoeicdaLocaleMonetaryData*>(const_cast<void*>(defaults.monetary));
  if (mode == 5 || mode == 10) info->numeric = static_cast<
      KoeicdaLocaleNumericData*>(const_cast<void*>(defaults.numeric));
  if (mode == 6 || mode == 10) info->category = const_cast<void*>(defaults.category);
  if (mode == 7) info->category = nullptr;
  if (mode == 8 || mode == 10) info->time = const_cast<void*>(defaults.time);
  if (mode == 9) time->reference_marker = 1;
  if (mode == 11) *reinterpret_cast<std::uint32_t*>(numeric) = 1;
  if (mode == 12) *category = 1;
}

inline void configure_locale_update(std::uint32_t mode) {
  using namespace caocao::native;
  auto* thread = reinterpret_cast<KoeicdaThreadData*>(buffer.data() + 0x280);
  auto* old_info = reinterpret_cast<KoeicdaLocaleInfo*>(
      buffer.data() + 0x100);
  auto* default_info = reinterpret_cast<KoeicdaLocaleInfo*>(
      buffer.data() + 0x160);
  auto* static_info = reinterpret_cast<KoeicdaLocaleInfo*>(
      buffer.data() + 0x1C0);
  std::memset(thread, 0, sizeof(*thread));
  std::memset(old_info, 0, sizeof(*old_info));
  std::memset(default_info, 0, sizeof(*default_info));
  std::memset(static_info, 0, sizeof(*static_info));

  auto* old_marker = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x220);
  auto* old_monetary = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x224);
  auto* old_numeric = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x228);
  auto* old_category = reinterpret_cast<std::uint32_t*>(buffer.data() + 0x22C);
  auto* old_time_reference = reinterpret_cast<KoeicdaLocaleTimeData*>(
      buffer.data() + 0x340);
  auto* default_marker = reinterpret_cast<std::uint32_t*>(
      buffer.data() + 0x230);
  auto* default_monetary = reinterpret_cast<std::uint32_t*>(
      buffer.data() + 0x234);
  auto* default_numeric = reinterpret_cast<std::uint32_t*>(
      buffer.data() + 0x238);
  auto* default_category = reinterpret_cast<std::uint32_t*>(
      buffer.data() + 0x23C);
  auto* default_time_reference = reinterpret_cast<KoeicdaLocaleTimeData*>(
      buffer.data() + 0x3A0);

  *old_marker = 5;
  *old_monetary = 6;
  *old_numeric = 7;
  *old_category = 8;
  old_time_reference->reference_marker = 9;
  old_info->reference_count = 2;
  old_info->marker = old_marker;
  old_info->monetary = reinterpret_cast<KoeicdaLocaleMonetaryData*>(
      old_monetary);
  old_info->numeric = reinterpret_cast<KoeicdaLocaleNumericData*>(old_numeric);
  old_info->category = old_category;
  old_info->time_reference = old_time_reference;

  *default_marker = 10;
  *default_monetary = 11;
  *default_numeric = 12;
  *default_category = 13;
  default_time_reference->reference_marker = 14;
  default_info->reference_count = 3;
  default_info->marker = default_marker;
  default_info->monetary = reinterpret_cast<KoeicdaLocaleMonetaryData*>(
      default_monetary);
  default_info->numeric = reinterpret_cast<KoeicdaLocaleNumericData*>(
      default_numeric);
  default_info->category = default_category;
  default_info->time_reference = default_time_reference;

  static_info->reference_count = 4;
  static_info->marker = default_marker;
  static_info->monetary = reinterpret_cast<KoeicdaLocaleMonetaryData*>(
      default_monetary);
  static_info->numeric = reinterpret_cast<KoeicdaLocaleNumericData*>(
      default_numeric);
  static_info->category = default_category;
  static_info->time_reference = default_time_reference;
  thread->locale_information = old_info;
  if (mode == 0) thread->locale_information = default_info;
  if (mode == 1) thread->locale_information = nullptr;
  if (mode == 3 || mode == 5) old_info->reference_count = 1;
  if (mode == 3) {
    old_info->shared = nullptr;
    old_info->category = nullptr;
    old_info->time = nullptr;
  }
  if (mode == 4) {
    static_info->reference_count = 1;
    thread->locale_information = static_info;
  }
  if (mode == 5) old_info->time_reference = old_time_reference;

  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  runtime.locale_defaults.thread = default_info;
  runtime.locale_defaults.static_thread = static_info;
  thread_record_offset = 0x280;
}

inline std::string locale_update_state_text() {
  using namespace caocao::native;
  auto* thread = reinterpret_cast<KoeicdaThreadData*>(buffer.data() + 0x280);
  auto* old_info = reinterpret_cast<KoeicdaLocaleInfo*>(
      buffer.data() + 0x100);
  auto* default_info = reinterpret_cast<KoeicdaLocaleInfo*>(
      buffer.data() + 0x160);
  const auto offset = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(thread->locale_information) -
      reinterpret_cast<std::uintptr_t>(buffer.data()));
  return std::string("locale-update-state:") + hex32(offset) + ':' +
         hex32(old_info->reference_count) + ':' +
         hex32(default_info->reference_count) + ':' +
         hex32(*default_info->marker) + ':' +
         hex32(*reinterpret_cast<std::uint32_t*>(default_info->monetary)) + ':' +
         hex32(*reinterpret_cast<std::uint32_t*>(default_info->numeric)) + ':' +
         hex32(*reinterpret_cast<std::uint32_t*>(default_info->category)) + ':' +
         hex32(default_info->time_reference->reference_marker);
}

inline void configure_character_locale(std::uint32_t mode) {
  using namespace caocao::native;
  const auto custom_locale = mode != 0;
  auto* thread = reinterpret_cast<KoeicdaThreadData*>(buffer.data() + 0x300);
  std::memset(thread, 0, sizeof(*thread));
  auto* locale = reinterpret_cast<KoeicdaLocaleClassificationData*>(
      buffer.data() + 0x3A0);
  std::memset(locale, 0, sizeof(*locale));
  auto* table = reinterpret_cast<std::uint16_t*>(buffer.data() + 0x100);
  std::fill_n(table, 256, static_cast<std::uint16_t>(0));
  table[' '] = 0x0008;
  table['\t'] = 0x0008;
  table['A'] = 0x0102;
  table[0xFF] = 0x1234;
  table[0x12] = 0x8000;
  locale->argument_04 = 0x00120004;
  locale->argument_14 = 0x00000409;
  locale->reference_count = 1;
  locale->classification_table = table;
  thread->locale_information = locale;
  locale_result_offset = 0x3A0;
  auto& runtime = caocao::native::koeicda_runtime_dependencies();
  runtime.locale_defaults.thread = custom_locale
                                       ? static_cast<const void*>(
                                             buffer.data() + 0x3F8)
                                       : static_cast<const void*>(locale);
  runtime.get_string_type = &record_get_string_type;
}

inline bool handle_extended_operation(const std::string& operation) {
  using namespace caocao::native;
  if (operation == "deleteLocks") {
    delete_crt_locks();
  } else if (operation.rfind("localUnwind:", 0) == 0) {
    local_unwind_from_frame(buffer.data() + static_cast<std::uint32_t>(
        std::stoul(operation.substr(12), nullptr, 16)));
  } else if (operation.rfind("koeicdaLocalUnwind:", 0) == 0) {
    const auto fields = parse_words(operation.substr(19), 16, ':');
    if (fields.size() != 2) {
      throw std::runtime_error("invalid Koeicda local-unwind vector");
    }
    run_koeicda_local_unwind(
        static_cast<std::int32_t>(fields[0]),
        static_cast<std::int32_t>(fields[1]));
  } else if (operation.rfind("setTlsAlloc:", 0) == 0) {
    tls_alloc_result = static_cast<std::uint32_t>(
        std::stoul(operation.substr(12), nullptr, 16));
  } else if (operation == "tlsAlloc") {
    add_return(allocate_thread_local_storage_index(nullptr));
  } else if (operation.rfind("asciiStricmp:", 0) == 0) {
    const auto fields = parse_words(operation.substr(13), 16, ':');
    add_return(static_cast<std::uint32_t>(
        koeicda_ascii_compare_case_insensitive(
            reinterpret_cast<const char*>(buffer.data() + fields[0]),
            reinterpret_cast<const char*>(buffer.data() + fields[1]))));
  } else if (operation.rfind("asciiStrnicmp:", 0) == 0) {
    const auto fields = parse_words(operation.substr(14), 16, ':');
    add_return(static_cast<std::uint32_t>(
        koeicda_ascii_compare_case_insensitive_bounded(
            reinterpret_cast<const char*>(buffer.data() + fields[0]),
            reinterpret_cast<const char*>(buffer.data() + fields[1]),
            fields[2])));
  } else if (operation.rfind("initCriticalNoSpin:", 0) == 0) {
    const auto fields = parse_words(operation.substr(19), 16, ':');
    add_return(static_cast<std::uint32_t>(
        initialize_critical_section_without_spin(
            buffer.data() + fields[0], fields[1])));
  } else if (operation.rfind("initCriticalCached:", 0) == 0) {
    const auto fields = parse_words(operation.substr(19), 16, ':');
    koeicda_crt_dependencies().resolved_initialize_critical_section =
        &record_initialize_critical_section;
    add_return(static_cast<std::uint32_t>(
        initialize_critical_section_and_spin_count(
            buffer.data() + fields[0], fields[1])));
  } else if (operation.rfind("initCriticalFallback:", 0) == 0) {
    const auto fields = parse_words(operation.substr(21), 16, ':');
    auto& crt = koeicda_crt_dependencies();
    crt.resolved_initialize_critical_section = nullptr;
    runtime_module_present = 0;
    runtime_procedure_present = 0;
    add_return(static_cast<std::uint32_t>(
        initialize_critical_section_and_spin_count(
            buffer.data() + fields[0], fields[1])));
  } else if (operation.rfind("initCriticalModule:", 0) == 0) {
    const auto fields = parse_words(operation.substr(19), 16, ':');
    auto& crt = koeicda_crt_dependencies();
    crt.resolved_initialize_critical_section = nullptr;
    crt.resolve_runtime_procedure = &record_resolve_critical_section;
    runtime_module_present = 1;
    add_return(static_cast<std::uint32_t>(
        initialize_critical_section_and_spin_count(
            buffer.data() + fields[0], fields[1])));
    add_return(static_cast<std::uint32_t>(
        initialize_critical_section_and_spin_count(
            buffer.data() + fields[0], fields[1])));
  } else if (operation.rfind("setHeapMode:", 0) == 0) {
    koeicda_crt_dependencies().heap_mode = static_cast<std::uint32_t>(
        std::stoul(operation.substr(12), nullptr, 16));
  } else if (operation.rfind("setSmallRegion:", 0) == 0) {
    koeicda_crt_dependencies().small_block_heap.region_size =
        static_cast<std::uint32_t>(
            std::stoul(operation.substr(15), nullptr, 16));
  } else if (operation.rfind("setSbhAlloc:", 0) == 0) {
    small_block_alloc_result = static_cast<std::uint32_t>(
        std::stoul(operation.substr(12), nullptr, 16));
  } else if (operation.rfind("setMsizeMode:", 0) == 0) {
    koeicda_runtime_dependencies().runtime_heap_mode =
        static_cast<std::uint32_t>(
            std::stoul(operation.substr(13), nullptr, 16));
  } else if (operation.rfind("setMsizeResult:", 0) == 0) {
    heap_size_result = static_cast<std::uint32_t>(
        std::stoul(operation.substr(15), nullptr, 16));
  } else if (operation.rfind("smallAllocationSize:", 0) == 0) {
    const auto fields = parse_words(operation.substr(20), 16, ':');
    const auto size = fields[1];
    std::memcpy(buffer.data() + fields[0] - 4, &size, sizeof(size));
  } else if (operation.rfind("msizeActual:", 0) == 0) {
    add_return(koeicda_memory_size(buffer.data() + std::stoul(
        operation.substr(12), nullptr, 16)));
  } else if (operation.rfind("localeInfo:", 0) == 0) {
    const auto first = operation.find(':', 11);
    locale_info_result = static_cast<std::int32_t>(std::stoul(
        operation.substr(11, first - 11), nullptr, 16));
    locale_info_text.fill('\0');
    const std::string text = operation.substr(first + 1);
    std::memcpy(locale_info_text.data(), text.data(),
                std::min(locale_info_text.size(), text.size()));
  } else if (operation.rfind("ansiCp:", 0) == 0) {
    add_return(static_cast<std::uint32_t>(koeicda_ansi_code_page(
        static_cast<std::uint32_t>(
            std::stoul(operation.substr(7), nullptr, 16)))));
  } else if (operation.rfind("localeNumeric:", 0) == 0) {
    const auto mode = std::stoul(operation.substr(14), nullptr, 16);
    KoeicdaLocaleNumericData data{};
    if (mode != 0) {
      const auto& runtime = koeicda_runtime_dependencies();
      for (std::size_t index = 0; index < data.values.size(); ++index) {
        const void* regular = buffer.data() + 0x100 + index * 4;
        const bool use_static = mode == 3 || (mode == 4 && index == 1) ||
                                (mode == 5 && index == 2);
        const bool use_default = mode == 2 || (mode == 4 && index == 0) ||
                                 (mode == 5 && index == 1);
        data.values[index] = use_default
                                 ? runtime.default_locale_numeric.values[index]
                                 : use_static
                                       ? runtime.static_locale_numeric.values[index]
                                       : regular;
      }
    }
    release_locale_numeric_data(mode == 0 ? nullptr : &data);
  } else if (operation.rfind("localeMonetary:", 0) == 0) {
    const auto mode = std::stoul(operation.substr(15), nullptr, 16);
    KoeicdaLocaleMonetaryData data{};
    if (mode != 0) {
      const auto& runtime = koeicda_runtime_dependencies();
      for (std::size_t index = 0; index < data.values.size(); ++index) {
        const void* regular = buffer.data() + 0x140 + index * 4;
        const bool use_static = mode == 3 || (mode == 4 && index % 2 != 0);
        const bool use_default = mode == 2 || (mode == 4 && index % 2 == 0);
        data.values[index] = use_default
                                 ? runtime.default_locale_monetary.values[index]
                                 : use_static
                                       ? runtime.static_locale_monetary.values[index]
                                       : regular;
      }
    }
    release_locale_monetary_data(mode == 0 ? nullptr : &data);
  } else if (operation.rfind("setOnexitState:", 0) == 0) {
    const auto fields = parse_words(operation.substr(15), 16, ':');
    onexit_storage = {buffer.data() + fields[0], buffer.data() + fields[1]};
  } else if (operation.rfind("setMemorySize:", 0) == 0) {
    onexit_memory_size = static_cast<std::uint32_t>(
        std::stoul(operation.substr(14), nullptr, 16));
  } else if (operation.rfind("appendOnexit:", 0) == 0) {
    add_return(append_onexit_handler(static_cast<std::uint32_t>(
        std::stoul(operation.substr(13), nullptr, 16))));
  } else if (operation == "onexitState") {
    const auto allocation = onexit_storage.allocation == nullptr ? 0xFFFFFFFFU
        : static_cast<std::uint32_t>(
              static_cast<std::uint8_t*>(onexit_storage.allocation) -
              buffer.data());
    const auto cursor = onexit_storage.cursor == nullptr ? 0xFFFFFFFFU
        : static_cast<std::uint32_t>(
              static_cast<std::uint8_t*>(onexit_storage.cursor) -
              buffer.data());
    std::uint32_t last = 0;
    if (onexit_storage.cursor != nullptr &&
        onexit_storage.cursor > onexit_storage.allocation) {
      std::memcpy(&last, static_cast<std::uint8_t*>(onexit_storage.cursor) - 4,
                  sizeof(last));
    }
    add_event("onexit-state:" + hex32(allocation) + ':' + hex32(cursor) +
              ':' + hex32(last));
  } else if (operation.rfind("setEnvironment:", 0) == 0) {
    const auto offset = static_cast<std::uint32_t>(
        std::stoul(operation.substr(15), nullptr, 16));
    koeicda_runtime_dependencies().process_environment.strings =
        offset == 0 ? nullptr : reinterpret_cast<char*>(buffer.data() + offset);
  } else if (operation == "environmentp") {
    add_return(static_cast<std::uint32_t>(initialize_process_environment()));
  } else if (operation == "environmentState") {
    add_event(environment_state_text());
  } else if (operation == "setLocaleTimeTable") {
    for (std::uint32_t index = 0; index < 43; ++index) {
      auto* pointer = buffer.data() + 0x200 + index * 4;
      std::memcpy(buffer.data() + 0x100 + index * 4,
                  &pointer, sizeof(pointer));
    }
  } else if (operation == "releaseLocaleTime") {
    release_locale_time_data(buffer.data() + 0x100);
  } else if (operation == "releaseLocaleTimeNull") {
    release_locale_time_data(nullptr);
  } else if (operation.rfind("setLocaleInfo:", 0) == 0) {
    configure_locale_information(static_cast<std::uint32_t>(
        std::stoul(operation.substr(14), nullptr, 16)));
  } else if (operation == "releaseLocaleInfo") {
    release_locale_information(reinterpret_cast<KoeicdaLocaleInfo*>(
        buffer.data() + 0x20));
  } else if (operation.rfind("setLocaleUpdate:", 0) == 0) {
    configure_locale_update(static_cast<std::uint32_t>(
        std::stoul(operation.substr(16), nullptr, 16)));
  } else if (operation == "updateLocaleLocked") {
    add_optional_buffer_result(update_locale_information_locked());
  } else if (operation == "localeUpdateState") {
    add_event(locale_update_state_text());
  } else if (operation.rfind("setCharacterLocale:", 0) == 0) {
    configure_character_locale(static_cast<std::uint32_t>(
        std::stoul(operation.substr(19), nullptr, 16)));
  } else if (operation.rfind("classify:", 0) == 0) {
    const auto fields = parse_words(operation.substr(9), 16, ':');
    add_return(classify_locale_character(
        reinterpret_cast<KoeicdaLocaleClassificationData*>(
            buffer.data() + 0x3A0), fields[0], fields[1]));
  } else if (operation.rfind("stringTypeResult:", 0) == 0) {
    const auto fields = parse_words(operation.substr(17), 16, ':');
    string_type_result = static_cast<std::int32_t>(fields[0]);
    string_type_output = static_cast<std::uint16_t>(fields[1]);
  } else if (operation.rfind("atol:", 0) == 0) {
    add_return(static_cast<std::uint32_t>(koeicda_atol(
        reinterpret_cast<const char*>(buffer.data() + std::stoul(
            operation.substr(5), nullptr, 16)))));
  } else if (operation.rfind("freeActual:", 0) == 0) {
    const auto offset = static_cast<std::uint32_t>(
        std::stoul(operation.substr(11), nullptr, 16));
    koeicda_free(offset == 0 ? nullptr : buffer.data() + offset);
  } else if (operation.rfind("callocActual:", 0) == 0) {
    const auto fields = parse_words(operation.substr(13), 16, ':');
    add_optional_buffer_result(koeicda_calloc(fields[0], fields[1]));
  } else if (operation.rfind("heapAllocActual:", 0) == 0) {
    add_optional_buffer_result(koeicda_heap_alloc(
        static_cast<std::uint32_t>(
            std::stoul(operation.substr(16), nullptr, 16))));
  } else {
    return false;
  }
  return true;
}

inline void call_operation(const std::string& operation) {
  using namespace caocao::native;
  if (handle_extended_operation(operation)) return;
  if (operation == "releaseFileAlias") {
    release_file_io_lock_alias();
  } else if (operation == "releaseLock12Alias") {
    release_crt_lock_12_alias();
  } else if (operation == "releaseLock13Alias") {
    release_crt_lock_13_alias();
  } else if (operation == "releaseLock10Alias") {
    release_crt_lock_10_alias();
  } else if (operation == "registerExit") {
    add_return(static_cast<std::uint32_t>(
        register_exit_handler(&fake_exit_handler)));
  } else if (operation == "onexitActual") {
    const auto result = register_onexit_handler(&fake_exit_handler);
    add_return(result == nullptr ? 0xFFFFFFFFU : 1U);
  } else if (operation.rfind("setBanner:", 0) == 0) {
    const auto fields = parse_words(operation.substr(10), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid banner vector");
    auto& runtime = koeicda_runtime_dependencies();
    runtime.banner_mode = fields[0];
    runtime.banner_secondary_mode = fields[1];
    runtime.banner_callback = fields[2] != 0 ? &record_banner_callback
                                              : nullptr;
  } else if (operation == "banner") {
    display_runtime_banner();
  } else if (operation.rfind("runtimeError:", 0) == 0) {
    terminate_with_runtime_error(static_cast<int>(std::stoul(
        operation.substr(13), nullptr, 16)));
  } else if (operation.rfind("setProcessBranch:", 0) == 0) {
    const auto fields = parse_words(operation.substr(17), 16, ':');
    if (fields.size() != 2) {
      throw std::runtime_error("invalid process branch vector");
    }
    runtime_module_present = fields[0];
    runtime_procedure_present = fields[1];
  } else if (operation.rfind("processExit:", 0) == 0) {
    exit_process_through_runtime(static_cast<int>(std::stoul(
        operation.substr(12), nullptr, 16)));
  } else if (operation.rfind("setLocaleResult:", 0) == 0) {
    locale_result_offset = static_cast<std::uint32_t>(std::stoul(
        operation.substr(16), nullptr, 16));
  } else if (operation == "updateLocale") {
    add_optional_buffer_result(update_locale_information());
  } else if (operation.rfind("eh3Context:", 0) == 0) {
    const auto fields = parse_words(operation.substr(11), 16, ':');
    if (fields.size() != 3) {
      throw std::runtime_error("invalid EH3 context vector");
    }
    const auto pointer = [](std::uint32_t offset) {
      return offset == 0xFFFFFFFFU ? nullptr : buffer.data() + offset;
    };
    validation_thread_context = {
        pointer(fields[2]), pointer(fields[1]), pointer(fields[0])};
  } else if (operation.rfind("eh3Setup:", 0) == 0) {
    const auto fields = parse_words(operation.substr(9), 16, ':');
    if (fields.size() != 8) {
      throw std::runtime_error("invalid EH3 registration vector");
    }
    auto* const registration = buffer.data() + fields[0];
    auto* const table = fields[1] == 0xFFFFFFFFU
                            ? nullptr : buffer.data() + fields[1];
    std::memcpy(registration + 8U, &table, sizeof(table));
    std::memcpy(registration + 0x0CU, &fields[2], sizeof(fields[2]));
    const auto base_entry = fields[7] == 0xFFFFFFFFU
                                ? nullptr : buffer.data() + fields[7];
    std::memcpy(registration - 8U, &base_entry, sizeof(base_entry));
    if (table != nullptr) {
      std::memcpy(table, &fields[3], 4);
      std::memcpy(table + 4U, &fields[4], 4);
      std::memcpy(table + 0x0CU, &fields[5], 4);
      std::memcpy(table + 0x10U, &fields[6], 4);
    }
  } else if (operation.rfind("eh3Memory:", 0) == 0) {
    const auto fields = parse_words(operation.substr(10), 16, ':');
    if (fields.size() != 4) {
      throw std::runtime_error("invalid EH3 memory vector");
    }
    validation_query_result = fields[0];
    validation_memory_type = fields[1];
    validation_memory_protect = fields[2];
    validation_allocation_base = fields[3];
  } else if (operation.rfind("eh3RegState:", 0) == 0) {
    const auto offset = static_cast<std::uint32_t>(std::stoul(
        operation.substr(13), nullptr, 16));
    auto* const registration = buffer.data() + offset;
    const auto table = static_cast<const std::uint8_t*>(
        *reinterpret_cast<void* const*>(registration + 8U));
    const auto count = *reinterpret_cast<const std::uint32_t*>(
        registration + 0x0CU);
    const auto base = static_cast<const std::uint8_t*>(
        *reinterpret_cast<void* const*>(registration - 8U));
    auto offset_text = [](const std::uint8_t* pointer) {
      return pointer == nullptr ? 0xFFFFFFFFU : static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(pointer) -
          reinterpret_cast<std::uintptr_t>(buffer.data()));
    };
    std::ostringstream state;
    state << "eh3-reg:" << hex32(offset_text(table)) << ':'
          << hex32(count) << ':' << hex32(offset_text(base));
    if (table != nullptr) {
      const auto* const words = reinterpret_cast<const std::uint32_t*>(table);
      state << ':' << hex32(words[0]) << ':' << hex32(words[1]) << ':'
            << hex32(words[3]) << ':' << hex32(words[4]);
    }
    add_event(state.str());
  } else if (operation.rfind("eh3Lock:", 0) == 0) {
    validation_lock_result = static_cast<std::uint32_t>(std::stoul(
        operation.substr(8), nullptr, 16));
  } else if (operation.rfind("eh3Image:", 0) == 0) {
    const auto fields = parse_words(operation.substr(9), 16, ':');
    if (fields.size() != 3) {
      throw std::runtime_error("invalid EH3 image vector");
    }
    auto* const image = buffer.data() + fields[0];
    std::memset(image, 0, 0x1000U);
    const std::uint16_t mz = fields[2] != 0 ? 0x5A4DU : 0U;
    std::memcpy(image, &mz, sizeof(mz));
    const std::uint32_t pe_offset = 0x40U;
    std::memcpy(image + 0x3CU, &pe_offset, sizeof(pe_offset));
    auto* const pe = image + pe_offset;
    const std::uint32_t signature = 0x00004550U;
    std::memcpy(pe, &signature, sizeof(signature));
    const std::uint16_t section_count = 1U;
    std::memcpy(pe + 6U, &section_count, sizeof(section_count));
    const std::uint16_t optional_size = 0xE0U;
    std::memcpy(pe + 0x14U, &optional_size, sizeof(optional_size));
    const std::uint16_t magic = 0x010BU;
    std::memcpy(pe + 0x18U, &magic, sizeof(magic));
    auto* const section = image + 0x138U;
    const std::uint32_t section_size = 0x1000U;
    std::memcpy(section + 8U, &section_size, sizeof(section_size));
    const std::uint32_t section_address = fields[1] - fields[0];
    std::memcpy(section + 0x0CU, &section_address,
                sizeof(section_address));
    section[0x27U] = 0x80U;
  } else if (operation.rfind("callEh3:", 0) == 0) {
    const auto offset = static_cast<std::uint32_t>(std::stoul(
        operation.substr(8), nullptr, 16));
    add_return(validate_exception_registrations(buffer.data() + offset));
  } else if (operation == "eh3State") {
    const auto state = exception_validation_state();
    const auto page_origin = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(buffer.data())) & ~0xFFFU;
    std::string text = "eh3-state:" + hex32(state.count);
    for (std::uint32_t index = 0; index < state.count; ++index) {
      text += ':' + hex32(state.page_bases[index] - page_origin);
    }
    add_event(text);
  } else if (operation == "sehBytes") {
    std::array<std::uint8_t, 59> prolog{};
    std::array<std::uint8_t, 17> epilog{};
    std::memcpy(prolog.data(), reinterpret_cast<const void*>(&seh_prolog),
                prolog.size());
    std::memcpy(epilog.data(), reinterpret_cast<const void*>(&seh_epilog),
                epilog.size());
    auto bytes = [](const auto& data) {
      std::ostringstream value;
      value << std::hex << std::setfill('0');
      for (const auto byte : data) {
        value << std::setw(2) << static_cast<unsigned>(byte);
      }
      return value.str();
    };
    add_event("seh-bytes:" + bytes(prolog) + ':' + bytes(epilog));
  } else if (operation.rfind("sbhInit:", 0) == 0) {
    add_return(initialize_small_block_heap(static_cast<std::uint32_t>(
        std::stoul(operation.substr(8), nullptr, 16))));
  } else if (operation.rfind("smallAllocate:", 0) == 0) {
    const auto payload = operation.substr(14);
    const auto separator = payload.find(':');
    if (separator == std::string::npos) {
      throw std::runtime_error("invalid small-allocation vector");
    }
    configure_small_block_alloc(payload.substr(0, separator));
    small_alloc_requested_size = static_cast<std::uint32_t>(std::stoul(
        payload.substr(separator + 1), nullptr, 16));
    small_alloc_result_value =
        allocate_koeicda_small_block(small_alloc_requested_size);
    add_optional_buffer_result(small_alloc_result_value);
  } else if (operation == "smallAllocState") {
    add_event(small_block_alloc_state_text(
        small_alloc_result_value, small_alloc_requested_size));
  } else if (operation == "smallHeapState") {
    add_event(small_heap_state_text(
        koeicda_crt_dependencies().small_block_heap));
  } else if (operation.rfind("setRegionState:", 0) == 0) {
    const auto fields = parse_words(operation.substr(15), 16, ':');
    if (fields.size() != 3) {
      throw std::runtime_error("invalid small-region state vector");
    }
    auto& heap = koeicda_crt_dependencies().small_block_heap;
    heap.region_count = fields[0];
    heap.group_capacity = fields[1];
    heap.allocation = buffer.data() + fields[2];
  } else if (operation.rfind("setHeapReallocResult:", 0) == 0) {
    heap_realloc_result = static_cast<std::uint32_t>(std::stoul(
        operation.substr(21), nullptr, 16));
  } else if (operation.rfind("setVirtualAllocResult:", 0) == 0) {
    virtual_alloc_result = static_cast<std::uint32_t>(std::stoul(
        operation.substr(22), nullptr, 16));
  } else if (operation == "newSmallRegion") {
    add_optional_buffer_result(allocate_small_block_region());
  } else if (operation == "regionState") {
    add_event(small_region_state_text());
  } else if (operation.rfind("releaseSmallBlock:", 0) == 0) {
    configure_small_block_release(operation.substr(18));
    auto& heap = caocao::native::koeicda_crt_dependencies().small_block_heap;
    release_small_block(heap.first_group, buffer.data() + kSmallBlockFirstOffset + 4);
  } else if (operation == "releaseState") {
    add_event(small_block_release_state_text());
  } else if (operation.rfind("newSmallGroup:", 0) == 0) {
    configure_small_block_group(operation.substr(14));
    small_group_result = allocate_small_block_group(buffer.data() +
                                                    kSmallGroupTableOffset);
    add_return(static_cast<std::uint32_t>(small_group_result));
  } else if (operation == "smallGroupState") {
    add_event(small_block_group_state_text());
  } else if (operation.rfind("resizeSmallBlock:", 0) == 0) {
    configure_small_block_resize(operation.substr(17));
    small_resize_result = resize_small_block(
        buffer.data() + kSmallBlockTableOffset,
        buffer.data() + kSmallBlockFirstOffset + 4,
        small_resize_requested_size);
    add_return(static_cast<std::uint32_t>(small_resize_result));
  } else if (operation == "smallResizeState") {
    add_event(small_block_resize_state_text());
  } else if (operation.rfind("smallBlocks:", 0) == 0) {
    koeicda_runtime_dependencies().small_blocks = {
        static_cast<std::uint32_t>(std::stoul(
            operation.substr(12), nullptr, 16)), buffer.data()};
  } else if (operation.rfind("coverSmallBlock:", 0) == 0) {
    const auto index = static_cast<std::uint32_t>(std::stoul(
        operation.substr(16), nullptr, 16));
    const auto base = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(buffer.data()));
    std::memcpy(buffer.data() + index * 0x14 + 0x0C, &base, sizeof(base));
  } else if (operation.rfind("findBlock:", 0) == 0) {
    add_optional_buffer_result(find_small_block_containing(
        static_cast<std::uint32_t>(std::stoul(
            operation.substr(10), nullptr, 16))));
  } else if (operation.rfind("captureContext:", 0) == 0) {
    const auto fields = parse_words(operation.substr(15), 16, ':');
    if (fields.size() != 3) {
      throw std::runtime_error("invalid exception-context vector");
    }
    auto* frame = buffer.data() + fields[2];
    capture_exception_context(fields[0], frame, fields[1]);
    const auto& context = koeicda_runtime_dependencies().exception_context;
    const auto frame_offset = static_cast<const std::uint8_t*>(context.frame) -
                              buffer.data();
    add_event("context:" + hex32(context.eax_value) + ':' +
              hex32(context.stack_argument) + ':' +
              hex32(static_cast<std::uint32_t>(frame_offset)));
  } else if (operation.rfind("callNewHandler:", 0) == 0) {
    const auto size = static_cast<std::uint32_t>(
        std::stoul(operation.substr(15), nullptr, 16));
    add_return(static_cast<std::uint32_t>(call_new_handler(size)));
  } else if (operation.rfind("allocate:", 0) == 0) {
    const auto first = operation.find(':', 9);
    const auto size = static_cast<std::uint32_t>(std::stoul(
        operation.substr(9, first - 9), nullptr, 16));
    const auto enabled = static_cast<std::uint32_t>(std::stoul(
        operation.substr(first + 1), nullptr, 16));
    add_return(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        allocate_with_new_handler(size, enabled))));
  } else if (operation.rfind("malloc:", 0) == 0) {
    const auto size = static_cast<std::uint32_t>(
        std::stoul(operation.substr(7), nullptr, 16));
    add_return(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
        malloc_with_runtime_new_mode(size))));
  } else if (operation.rfind("cookie:", 0) == 0) {
    const auto cookie = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        std::stoul(operation.substr(7), nullptr, 16)));
    verify_security_cookie(cookie);
  } else if (operation.rfind("unwind:", 0) == 0) {
    const auto values = parse_words(operation.substr(7), 16, ':');
    if (values.size() != 3) throw std::runtime_error("invalid unwind vector");
    rtl_unwind_thunk(reinterpret_cast<void*>(0x11111111),
                     reinterpret_cast<void*>(values[0]),
                     reinterpret_cast<void*>(values[1]),
                     reinterpret_cast<void*>(values[2]));
  } else if (operation == "globalUnwind") {
    global_unwind_to_registered_handler(
        reinterpret_cast<void*>(0x22222222U));
  } else if (operation.rfind("setXcptResult:", 0) == 0) {
    xcpt_filter_result = static_cast<std::int32_t>(std::stoul(
        operation.substr(15), nullptr, 16));
  } else if (operation.rfind("setMbcResult:", 0) == 0) {
    multibyte_code_page_result = static_cast<std::int32_t>(std::stoul(
        operation.substr(14), nullptr, 16));
  } else if (operation.rfind("setMbcState:", 0) == 0) {
    koeicda_runtime_dependencies().multibyte_initialized =
        static_cast<std::uint32_t>(std::stoul(
            operation.substr(12), nullptr, 16));
  } else if (operation.rfind("exception:", 0) == 0) {
    const auto fields = parse_words(operation.substr(10), 16, ':');
    if (fields.size() != 2) {
      throw std::runtime_error("invalid exception vector");
    }
    add_return(static_cast<std::uint32_t>(translate_cxx_exception(
        fields[0], buffer.data() + fields[1])));
  } else if (operation == "initMbc") {
    add_return(initialize_multibyte_table());
  } else if (operation == "mbcState") {
    add_event("mbc-state:" + hex32(
        koeicda_runtime_dependencies().multibyte_initialized));
  } else if (operation.rfind("setSbcsUpLow:", 0) == 0) {
    configure_sbcs_up_low(static_cast<std::uint32_t>(
        std::stoul(operation.substr(13), nullptr, 16)));
  } else if (operation == "setSbcsUpLow") {
    set_sbcs_upper_lower();
  } else if (operation == "sbcsUpLowState") {
    add_event(sbcs_up_low_state_text());
  } else if (operation.rfind("setMbcpLocked:", 0) == 0) {
    const auto fields = parse_words(operation.substr(14), 16, ':');
    if (fields.size() != 3) {
      throw std::runtime_error("invalid locked multibyte vector");
    }
    configure_multibyte_locked(fields[0], fields[1], fields[2]);
  } else if (operation == "setMbcpLocked") {
    add_return(static_cast<std::uint32_t>(
        set_multibyte_code_page_locked(multibyte_locked_code_page)));
  } else if (operation == "mbcLockedState") {
    add_event(multibyte_locked_state_text());
  } else if (operation.rfind("setMbcp:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 9) {
      throw std::runtime_error("invalid multibyte install vector");
    }
    configure_multibyte_install(
        fields[0], fields[1], fields[2], fields[3], fields[4], fields[5],
        fields[6], fields[7], fields[8]);
  } else if (operation == "setMbcp") {
    add_return(static_cast<std::uint32_t>(set_multibyte_code_page(
        static_cast<int>(multibyte_code_page_request))));
  } else if (operation == "mbcInstallState") {
    add_event(multibyte_install_state_text());
  } else if (operation == "heap") {
    add_return(select_heap_mode());
  } else if (operation == "sbcs") {
    reset_sbcs_state();
  } else if (operation == "rtc") {
    initialize_runtime_checks();
  } else if (operation.rfind("bytes:", 0) == 0) {
    const auto separator = operation.find(':', 6);
    const auto offset = static_cast<std::size_t>(std::stoul(
        operation.substr(6, separator - 6), nullptr, 16));
    const auto bytes = operation.substr(separator + 1);
    if ((bytes.size() & 1U) != 0) {
      throw std::runtime_error("invalid buffer bytes");
    }
    for (std::size_t index = 0; index < bytes.size(); index += 2) {
      buffer[offset + index / 2] = static_cast<std::uint8_t>(std::stoul(
          bytes.substr(index, 2), nullptr, 16));
    }
  } else if (operation == "snapshot") {
    std::string bytes;
    bytes.reserve(64 * 2);
    for (std::size_t index = 0; index < 64; ++index) {
      bytes += hex32(buffer[index]).substr(6);
    }
    add_event("buffer:" + bytes);
  } else if (operation.rfind("memset:", 0) == 0) {
    const auto fields = parse_words(operation.substr(7), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid memset vector");
    add_buffer_result(koeicda_fill_memory(
        buffer.data() + fields[0], static_cast<int>(fields[1]), fields[2]));
  } else if (operation.rfind("strcpy:", 0) == 0) {
    const auto fields = parse_words(operation.substr(7), 16, ':');
    if (fields.size() != 2) throw std::runtime_error("invalid strcpy vector");
    add_buffer_result(koeicda_copy_string(
        buffer.data() + fields[0],
        reinterpret_cast<const char*>(buffer.data() + fields[1])));
  } else if (operation.rfind("strcat:", 0) == 0) {
    const auto fields = parse_words(operation.substr(7), 16, ':');
    if (fields.size() != 2) throw std::runtime_error("invalid strcat vector");
    add_buffer_result(koeicda_concatenate_string(
        buffer.data() + fields[0],
        reinterpret_cast<const char*>(buffer.data() + fields[1])));
  } else if (operation.rfind("strlen:", 0) == 0) {
    add_return(koeicda_string_length(reinterpret_cast<const char*>(
        buffer.data() + std::stoul(operation.substr(7), nullptr, 16))));
  } else if (operation.rfind("strncmp:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid strncmp vector");
    add_return(static_cast<std::uint32_t>(koeicda_compare_string_bounded(
        reinterpret_cast<const char*>(buffer.data() + fields[0]),
        reinterpret_cast<const char*>(buffer.data() + fields[1]), fields[2])));
  } else if (operation.rfind("strcspn:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 2) throw std::runtime_error("invalid strcspn vector");
    add_return(koeicda_span_not_in_character_set(
        reinterpret_cast<const char*>(buffer.data() + fields[0]),
        reinterpret_cast<const char*>(buffer.data() + fields[1])));
  } else if (operation.rfind("strpbrk:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 2) throw std::runtime_error("invalid strpbrk vector");
    add_optional_buffer_result(koeicda_find_character_in_set(
        reinterpret_cast<const char*>(buffer.data() + fields[0]),
        reinterpret_cast<const char*>(buffer.data() + fields[1])));
  } else if (operation.rfind("strncpy:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid strncpy vector");
    add_buffer_result(koeicda_copy_string_bounded(
        buffer.data() + fields[0],
        reinterpret_cast<const char*>(buffer.data() + fields[1]), fields[2]));
  } else if (operation.rfind("memcopy:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid memcopy vector");
    add_buffer_result(koeicda_memory_copy(
        buffer.data() + fields[0], buffer.data() + fields[1], fields[2]));
  } else if (operation.rfind("memmove:", 0) == 0) {
    const auto fields = parse_words(operation.substr(8), 16, ':');
    if (fields.size() != 3) throw std::runtime_error("invalid memmove vector");
    add_buffer_result(koeicda_memory_move(
        buffer.data() + fields[0], buffer.data() + fields[1], fields[2]));
  } else if (operation.rfind("setCinit:", 0) == 0) {
    const auto fields = parse_words(operation.substr(9), 16, ':');
    cinit_preinitializer_present = fields[0];
    for (std::size_t index = 0; index < 3; ++index) {
      cinit_present[index] = fields[index + 1] != 0xFFFFFFFFU;
      cinit_results[index] = fields[index + 1];
    }
    cinit_finalizer_present[0] = fields[4];
    cinit_finalizer_present[1] = fields[5];
    auto& crt = koeicda_crt_dependencies();
    crt.preinitializer = cinit_preinitializer_present != 0
                             ? &record_preinitializer : nullptr;
    crt.initializers = {
        cinit_present[0] != 0 ? &record_initializer_0 : nullptr,
        cinit_present[1] != 0 ? &record_initializer_1 : nullptr,
        cinit_present[2] != 0 ? &record_initializer_2 : nullptr};
    crt.finalizers = {
        cinit_finalizer_present[0] != 0 ? &record_finalizer_0 : nullptr,
        cinit_finalizer_present[1] != 0 ? &record_finalizer_1 : nullptr};
  } else if (operation.rfind("invokeCinit:", 0) == 0) {
    add_return(static_cast<std::uint32_t>(run_c_initializers(
        static_cast<int>(std::stoul(operation.substr(12), nullptr, 16)))));
  } else if (operation.rfind("setTlsIndex:", 0) == 0) {
    tls_index = static_cast<std::uint32_t>(std::stoul(
        operation.substr(12), nullptr, 16));
    koeicda_crt_dependencies().tls_index = tls_index;
  } else if (operation == "terminateTls") {
    terminate_thread_local_state();
    add_event("tls-index:" + hex32(
        koeicda_crt_dependencies().tls_index));
  } else if (operation == "releaseHeapAlias0") {
    release_heap_lock_after_free();
  } else if (operation == "releaseHeapAlias1") {
    release_heap_lock_after_calloc();
  } else if (operation.rfind("setTlsRecord:", 0) == 0) {
    tls_record_present = static_cast<std::uint32_t>(std::stoul(
        operation.substr(13), nullptr, 16));
  } else if (operation.rfind("releaseThread:", 0) == 0) {
    const auto present = std::stoul(operation.substr(14), nullptr, 16);
    release_thread_data(present ? buffer.data() + 0x20 : nullptr);
    add_event("tls-index:" + hex32(koeicda_crt_dependencies().tls_index));
  } else if (operation.rfind("setIoBlock:", 0) == 0) {
    const auto fields = parse_words(operation.substr(11), 16, ':');
    io_block_present = fields[0];
    io_marker_present = fields[1];
    const std::uint32_t marker = io_marker_present;
    std::memcpy(buffer.data() + 8, &marker, sizeof(marker));
    koeicda_crt_dependencies().io_blocks.fill(nullptr);
    if (io_block_present != 0) {
      koeicda_crt_dependencies().io_blocks[0] = buffer.data();
    }
  } else if (operation == "terminateIo") {
    terminate_io_streams();
  } else if (operation.rfind("setHeapInit:", 0) == 0) {
    const auto fields = parse_words(operation.substr(12), 16, ':');
    heap_create_present = fields[0];
    heap_mode_result = fields[1];
  } else if (operation.rfind("heapInit:", 0) == 0) {
    add_return(static_cast<std::uint32_t>(initialize_runtime_heap(
        static_cast<int>(std::stoul(operation.substr(9), nullptr, 16)))));
  } else if (operation.rfind("setHeapState:", 0) == 0) {
    const auto fields = parse_words(operation.substr(13), 16, ':');
    auto& crt = koeicda_crt_dependencies();
    crt.heap_mode = fields[0];
    crt.heap_handle = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
        fields[1] ? 0x12350000U : 0U));
    crt.small_block_heap.region_count = fields[2];
    crt.small_block_heap.allocation = buffer.data() + 0x28;
    if (fields[2] != 0) {
      const auto region = buffer.data() + 0x30;
      const auto region_allocation = buffer.data() + 0x34;
      std::memcpy(buffer.data() + 0x34, &region, sizeof(region));
      std::memcpy(buffer.data() + 0x38, &region_allocation,
                  sizeof(region_allocation));
    }
  } else if (operation == "heapTerm") {
    terminate_runtime_heap();
  } else if (operation.rfind("setPtd:", 0) == 0) {
    const auto fields = parse_words(operation.substr(7), 16, ':');
    ptd_last_error = fields[0];
    ptd_thread_id = fields[1];
    ptd_calloc_present = fields[2];
    ptd_tls_set_success = fields[3];
  } else if (operation == "getPtd") {
    add_buffer_result(get_thread_data_record());
  } else if (operation == "ptdState") {
    auto* record = reinterpret_cast<caocao::native::KoeicdaThreadData*>(
        buffer.data() + 0x280);
    add_event("ptd-state:" + hex32(record->thread_id) + ':' +
              hex32(record->thread_handle) + ':' +
              hex32(record->random_seed) + ':' +
              hex32(record->initializer_address));
  } else if (operation.rfind("setThreadRecord:", 0) == 0) {
    thread_record_offset = static_cast<std::uint32_t>(
        std::stoul(operation.substr(16), nullptr, 16));
  } else if (operation == "threadError") {
    add_event("thread-error:" + hex32(
        *reinterpret_cast<std::uint32_t*>(
            buffer.data() + thread_record_offset + 8)));
  } else if (operation.rfind("setLockFlag:", 0) == 0) {
    const auto fields = parse_words(operation.substr(12), 16, ':');
    koeicda_crt_dependencies().lock_table[fields[0]]
        .dynamically_allocated = fields[1];
  } else if (operation.rfind("setLockPointer:", 0) == 0) {
    const auto fields = parse_words(operation.substr(15), 16, ':');
    auto& crt = koeicda_crt_dependencies();
    crt.lock_table[fields[0]].critical_section = fields[1] != 0
        ? crt.lock_storage.bytes.data() + fields[0] * 0x18
        : nullptr;
  } else if (operation.rfind("setLockInitFailure:", 0) == 0) {
    lock_init_failure_index = static_cast<std::uint32_t>(
        std::stoul(operation.substr(19), nullptr, 16));
  } else if (operation == "initLocks") {
    add_return(static_cast<std::uint32_t>(initialize_lock_table()));
  } else if (operation.rfind("initLock:", 0) == 0) {
    add_return(static_cast<std::uint32_t>(initialize_lock_slot(
        static_cast<int>(std::stoul(operation.substr(9), nullptr, 16)))));
  } else if (operation.rfind("acquireLock:", 0) == 0) {
    acquire_crt_lock(static_cast<int>(std::stoul(
        operation.substr(12), nullptr, 16)));
  } else if (operation.rfind("lockState:", 0) == 0) {
    const auto index = static_cast<std::uint32_t>(
        std::stoul(operation.substr(10), nullptr, 16));
    auto& crt = koeicda_crt_dependencies();
    auto* section = crt.lock_table[index].critical_section;
    const auto offset = section == nullptr ? 0 :
        lock_section_event_offset(section);
    add_event("lock-state:" + hex32(index) + ':' +
              hex32(crt.lock_table[index].dynamically_allocated) + ':' +
              hex32(offset));
  } else {
    throw std::runtime_error("unknown runtime operation: " + operation);
  }
}

}  // namespace detail

inline std::string run(const RuntimeVector& vector) {
  using namespace caocao::native;
  detail::events.clear();
  detail::returns.clear();
  detail::allocation_index = 0;
  detail::xcpt_filter_result = 0;
  detail::multibyte_code_page_result = 0;
  detail::runtime_module_present = 0;
  detail::runtime_procedure_present = 0;
  detail::locale_result_offset = 0;
  detail::heap_size_result = 0;
  detail::locale_info_result = 0;
  detail::locale_info_text.fill('\0');
  detail::string_type_result = 0;
  detail::string_type_output = 0;
  detail::sbcs_up_low_mode = 0;
  detail::multibyte_locked_code_page = 0;
  detail::multibyte_code_page_request = 0;
  detail::oem_code_page_result = 0;
  detail::ansi_code_page_result = 0;
  detail::onexit_memory_size = 0;
  detail::reallocation_index = 0;
  detail::onexit_storage = {};
  detail::cinit_preinitializer_present = 0;
  detail::cinit_results.fill(0);
  detail::cinit_present.fill(0);
  detail::cinit_finalizer_present.fill(0);
  detail::tls_index = 0xFFFFFFFFU;
  detail::tls_record_present = 0;
  detail::io_block_present = 0;
  detail::io_marker_present = 0;
  detail::heap_create_present = 0;
  detail::heap_mode_result = 0;
  detail::ptd_last_error = 0;
  detail::ptd_thread_id = 0;
  detail::ptd_calloc_present = 0;
  detail::ptd_tls_set_success = 0;
  detail::thread_record_offset = 0x100;
  detail::lock_init_failure_index = 0xFFFFFFFFU;
  detail::tls_alloc_result = 0xFFFFFFFFU;
  detail::critical_procedure_present = 1;
  detail::small_block_alloc_result = 0xFFFFFFFFU;
  detail::heap_realloc_result = 0;
  detail::virtual_alloc_result = 0;
  detail::validation_thread_context = {};
  detail::validation_query_result = 0;
  detail::validation_memory_type = 0;
  detail::validation_memory_protect = 0;
  detail::validation_allocation_base = 0xFFFFFFFFU;
  detail::validation_lock_result = 0;
  detail::current = &vector;
  for (std::size_t offset = 0; offset < detail::buffer.size(); ++offset) {
    detail::buffer[offset] = static_cast<std::uint8_t>(
        offset * 0x25U + 0x11U);
  }

  KoeicdaSbcsState state{};
  state.bytes.fill(0xA5);

  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  koeicda_crt_dependencies().lock = &detail::record_lock;
  koeicda_crt_dependencies().unlock = &detail::record_unlock;
  koeicda_crt_dependencies().message_write = &detail::record_message_write;
  koeicda_crt_dependencies().display_banner = &detail::record_display_banner;
  koeicda_crt_dependencies().exit = &detail::record_crt_exit;
  koeicda_crt_dependencies().load_runtime_module =
      &detail::record_load_runtime_module;
  koeicda_crt_dependencies().resolve_runtime_procedure =
      &detail::record_resolve_runtime_procedure;
  koeicda_crt_dependencies().invoke_runtime_process_exit =
      &detail::record_runtime_process_exit;
  koeicda_crt_dependencies().exit_process = &detail::record_process_exit;
  koeicda_crt_dependencies().heap_allocate = &detail::record_heap_allocate;
  koeicda_crt_dependencies().heap_reallocate =
      &detail::record_heap_reallocate;
  koeicda_crt_dependencies().virtual_allocate =
      &detail::record_virtual_allocate;
  koeicda_crt_dependencies().heap_handle =
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x12345000U));
  koeicda_crt_dependencies().update_locale_locked =
      &detail::record_locale_update;
  auto& crt = koeicda_crt_dependencies();
  crt.preinitializer = detail::cinit_preinitializer_present != 0
                           ? &detail::record_preinitializer
                           : nullptr;
  crt.initializers = {
      detail::cinit_present[0] != 0 ? &detail::record_initializer_0 : nullptr,
      detail::cinit_present[1] != 0 ? &detail::record_initializer_1 : nullptr,
      detail::cinit_present[2] != 0 ? &detail::record_initializer_2 : nullptr};
  crt.register_initializer_terminator =
      &detail::record_initializer_registration;
  crt.finalizers = {
      detail::cinit_finalizer_present[0] != 0
          ? &detail::record_finalizer_0 : nullptr,
      detail::cinit_finalizer_present[1] != 0
          ? &detail::record_finalizer_1 : nullptr};
  crt.tls_index = detail::tls_index;
  crt.tls_free = &detail::record_tls_free;
  crt.delete_thread_locks = &detail::record_delete_thread_locks;
  crt.tls_get = &detail::record_tls_get;
  crt.tls_set = &detail::record_tls_set;
  crt.calloc_memory = &detail::record_calloc_memory;
  crt.allocate_memory = &detail::record_allocate_lock_memory;
  crt.get_last_error = &detail::record_get_last_error;
  crt.set_last_error = &detail::record_set_last_error;
  crt.get_current_thread_id = &detail::record_current_thread_id;
  crt.initialize_critical_section =
      &detail::record_initialize_critical_section;
  crt.initialize_critical_section_without_spin_import =
      &detail::record_initialize_critical_section_without_spin;
  crt.resolved_initialize_critical_section = nullptr;
  crt.enter_critical_section = &detail::record_enter_critical_section;
  crt.free_thread_data = &detail::record_free_thread_data;
  crt.delete_critical_section = &detail::record_delete_critical_section;
  crt.free_memory = &detail::record_free_memory;
  crt.io_blocks.fill(nullptr);
  crt.create_heap = &detail::record_create_heap;
  crt.destroy_heap = &detail::record_destroy_heap;
  crt.virtual_free = &detail::record_virtual_free;
  crt.free_heap = &detail::record_free_heap;
  crt.select_heap_type = &detail::record_select_heap_type;
  crt.tls_alloc = &detail::record_tls_alloc;
  crt.find_small_block = &find_small_block_containing;
  crt.free_small_block = &detail::record_free_small_block;
  crt.allocate_small_block = &detail::record_allocate_small_block;
  crt.get_thread_context = &detail::record_exception_thread_context;
  crt.virtual_query = &detail::record_exception_virtual_query;
  crt.interlocked_exchange = &detail::record_exception_interlocked_exchange;
  crt.get_thread_data = &detail::record_thread_record;
  crt.lock_table.fill(caocao::native::KoeicdaCrtLockSlot{});
  crt.lock_storage.bytes.fill(0);
  auto& runtime = koeicda_runtime_dependencies();
  runtime.onexit = &detail::record_onexit;
  runtime.call_new_handler = vector.new_handler_present != 0
                                 ? &detail::record_new_handler
                                 : nullptr;
  runtime.heap_allocate = &detail::record_allocation;
  runtime.report_cookie_failure = &detail::record_cookie_failure;
  runtime.rtl_unwind = &detail::record_unwind;
  runtime.xcpt_filter = &detail::record_xcpt_filter;
  runtime.set_multibyte_code_page = &detail::record_multibyte_code_page;
  runtime.message_write = &detail::record_message_write;
  runtime.banner_callback = nullptr;
  runtime.local_unwind = &detail::record_local_unwind;
  runtime.heap_size = &detail::record_heap_size;
  runtime.lock = &detail::record_lock;
  runtime.unlock = &detail::record_unlock;
  runtime.free = &detail::record_free_memory;
  runtime.get_locale_info = &detail::record_get_locale_info;
  runtime.parse_long = &detail::record_parse_long;
  runtime.memory_size = &detail::record_runtime_memory_size;
  runtime.reallocate = &detail::record_reallocation;
  runtime.new_handler_mode = vector.new_handler_mode;
  runtime.expected_cookie = vector.expected_cookie;
  runtime.heap_state = {vector.heap_type, {}, vector.heap_version};
  runtime.sbcs_state = &state;
  runtime.runtime_heap = detail::buffer.data() + 0x340;
  runtime.runtime_heap_mode = 0;
  runtime.default_locale_numeric = {{
      detail::buffer.data() + 0x200,
      detail::buffer.data() + 0x204,
      detail::buffer.data() + 0x208}};
  runtime.static_locale_numeric = {{
      detail::buffer.data() + 0x300,
      detail::buffer.data() + 0x304,
      detail::buffer.data() + 0x308}};
  runtime.default_locale_monetary = {{}, {
      detail::buffer.data() + 0x200,
      detail::buffer.data() + 0x204,
      detail::buffer.data() + 0x208,
      detail::buffer.data() + 0x20C,
      detail::buffer.data() + 0x210,
      detail::buffer.data() + 0x214,
      detail::buffer.data() + 0x218}};
  runtime.static_locale_monetary = {{}, {
      detail::buffer.data() + 0x300,
      detail::buffer.data() + 0x304,
      detail::buffer.data() + 0x308,
      detail::buffer.data() + 0x30C,
      detail::buffer.data() + 0x310,
      detail::buffer.data() + 0x314,
      detail::buffer.data() + 0x318}};
  runtime.locale_defaults = {
      detail::buffer.data() + 0x430,
      detail::buffer.data() + 0x438,
      detail::buffer.data() + 0x440,
      detail::buffer.data() + 0x448,
      detail::buffer.data() + 0x450,
      detail::buffer.data() + 0x3F8,
      nullptr};
  runtime.get_string_type = &detail::record_get_string_type;
  runtime.onexit_storage = &detail::onexit_storage;

  std::size_t start = 0;
  while (start < vector.operations.size()) {
    const auto end = vector.operations.find(';', start);
    detail::call_operation(vector.operations.substr(
        start, end == std::string::npos ? std::string::npos : end - start));
    if (end == std::string::npos) break;
    start = end + 1;
  }

  std::ostringstream output;
  const bool masks_cache_pointer =
      vector.operations == "setMbcp" ||
      vector.operations.find(";setMbcp;") != std::string::npos;
  output << vector.name << " returns="
         << (detail::returns.empty() ? "-" : detail::returns)
         << " events=" << detail::events << " state=heap:"
         << detail::hex32(runtime.heap_state.type) << ':'
         << detail::hex32(runtime.heap_state.version) << ",sbcs:"
         << detail::hex32(detail::state_hash(state, masks_cache_pointer))
         << ':';
  reset_koeicda_crt_dependencies();
  reset_koeicda_runtime_dependencies();
  detail::current = nullptr;
  return output.str();
}

}  // namespace koeicda_runtime_test_support
