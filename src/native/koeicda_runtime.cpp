#include <caocao/native/koeicda_runtime.hpp>

#include <caocao/native/koeicda_crt.hpp>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <limits>

namespace caocao::native {
namespace {

constexpr std::uint32_t kMaximumHeapRequest = 0xFFFFFFE0U;

KoeicdaSbcsState default_sbcs_state{};

KoeicdaExitHandler __cdecl default_onexit(KoeicdaExitHandler) noexcept {
  return nullptr;
}

std::uint32_t __cdecl default_call_new_handler(
    std::uint32_t) noexcept {
  return 0;
}

void* __cdecl default_heap_allocate(std::uint32_t size) noexcept {
  return std::malloc(size == 0 ? 1U : size);
}

void __cdecl default_report_cookie_failure() noexcept {
  std::abort();
}

void __stdcall default_rtl_unwind(
    void*, void*, void*, void*) noexcept {}

int __cdecl default_xcpt_filter(
    std::uint32_t, void*) noexcept {
  return 0;
}

int __cdecl default_set_multibyte_code_page(int) noexcept {
  return 0;
}

const KoeicdaRuntimeDependencies kDefaultDependencies = {
    &default_onexit,
    &default_call_new_handler,
    &default_heap_allocate,
    &default_report_cookie_failure,
    &default_rtl_unwind,
    &default_xcpt_filter,
    &default_set_multibyte_code_page,
    0,
    0,
    0,
    {0, {}, 0},
    &default_sbcs_state,
};

KoeicdaRuntimeDependencies dependencies = kDefaultDependencies;

}  // namespace

KoeicdaRuntimeDependencies& koeicda_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_runtime_dependencies() noexcept {
  default_sbcs_state = {};
  dependencies = kDefaultDependencies;
}

// 0x10002041 iterates an empty runtime-check descriptor range.
void __cdecl initialize_runtime_checks() noexcept {}

// 0x100020C9 selects the small-block heap only for heap type two when the
// reported version is greater than four; every other case selects type three.
std::uint32_t __cdecl select_heap_mode() noexcept {
  return dependencies.heap_state.type == 2U &&
                 dependencies.heap_state.version > 4U
             ? 1U
             : 3U;
}

// 0x10002AF2 clears selected fields inside 0x10008DCC..0x10008EFB.
void __cdecl reset_sbcs_state() noexcept {
  auto& state = *dependencies.sbcs_state;
  constexpr std::size_t kBase = 0x10008DCCU;
  constexpr std::size_t kTable = 0x10008DE0U - kBase;
  constexpr std::size_t kTableSize = 0x101;
  std::fill_n(state.bytes.begin() + kTable, kTableSize,
              static_cast<std::uint8_t>(0));
  auto clear_word = [&state](std::size_t address) {
    const auto offset = address - kBase;
    std::fill_n(state.bytes.begin() + offset, sizeof(std::uint32_t),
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
  return dependencies.onexit(handler) == nullptr ? -1 : 0;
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
  return allocate_with_new_handler(size, dependencies.new_handler_mode);
}

// 0x100046E5 compares the fastcall cookie with the process cookie and tail
// transfers to the failure reporter only when they differ.
void __fastcall verify_security_cookie(void* cookie) noexcept {
  if (reinterpret_cast<std::uintptr_t>(cookie) !=
      static_cast<std::uintptr_t>(dependencies.expected_cookie)) {
    dependencies.report_cookie_failure();
  }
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
  if (dependencies.multibyte_initialized == 0) {
    dependencies.set_multibyte_code_page(-3);
    dependencies.multibyte_initialized = 1;
  }
  return 0;
}

// 0x10005EDE forwards all four stdcall arguments to RtlUnwind.
void __stdcall rtl_unwind_thunk(
    void* target_frame, void* target_ip, void* exception_record,
    void* return_value) noexcept {
  dependencies.rtl_unwind(
      target_frame, target_ip, exception_record, return_value);
}

}  // namespace caocao::native
