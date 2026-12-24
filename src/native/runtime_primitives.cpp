#include <caocao/native/runtime_primitives.hpp>

#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/signal_dispatch.hpp>

#include <cstddef>
#include <cstring>
#include <intrin.h>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMainExceptionCallbackSlot = 0x004BCCB0U;

std::uint32_t __cdecl ignore_runtime_abort_notification(
    std::uint32_t) noexcept {
  return 0U;
}

std::uint32_t __cdecl exit_aborted_process(std::uint32_t code) noexcept {
  return exit_dispatch_run_slot_2(code);
}

constexpr CrtAbortDependencies kDefaultCrtAbortDependencies = {
    &ignore_runtime_abort_notification,
    &dispatch_signal_handler,
    &exit_aborted_process,
};

CrtAbortDependencies stored_crt_abort_dependencies =
    kDefaultCrtAbortDependencies;

const MainRuntimeAbortDependencies kDefaultMainAbortDependencies = {
    reinterpret_cast<RuntimeTerminationEntry*>(
        kMainExceptionCallbackSlot),
    &abort_crt_runtime,
};

MainRuntimeAbortDependencies main_abort_dependencies =
    kDefaultMainAbortDependencies;

std::uint32_t __cdecl default_abort() noexcept {
  return abort_main_runtime();
}

constexpr RuntimeTerminationDependencies kDefaultTerminationDependencies = {
    &default_abort,
};

RuntimeTerminationDependencies termination_dependencies =
    kDefaultTerminationDependencies;

}  // namespace

MainRuntimeAbortDependencies&
main_runtime_abort_dependencies() noexcept {
  return main_abort_dependencies;
}

void reset_main_runtime_abort_dependencies() noexcept {
  main_abort_dependencies = kDefaultMainAbortDependencies;
}

CrtAbortDependencies& crt_abort_dependencies() noexcept {
  return stored_crt_abort_dependencies;
}

void reset_crt_abort_dependencies() noexcept {
  stored_crt_abort_dependencies = kDefaultCrtAbortDependencies;
}

std::uint32_t __cdecl abort_main_runtime() noexcept {
  auto& hooks = main_runtime_abort_dependencies();
  const auto callback = *hooks.callback_slot;
  if (callback != nullptr) (void)callback();
  return hooks.abort_crt();
}

std::uint32_t __cdecl abort_crt_runtime() noexcept {
  auto& hooks = crt_abort_dependencies();
  (void)hooks.report_runtime_error(0x0AU);
  (void)hooks.dispatch_signal_handler(0x16U);
  return hooks.exit_process(3U);
}

RuntimeTerminationDependencies& runtime_termination_dependencies() noexcept {
  return termination_dependencies;
}

void reset_runtime_termination_dependencies() noexcept {
  termination_dependencies = kDefaultTerminationDependencies;
}

std::uint32_t __cdecl abort_via_main() noexcept {
  return runtime_termination_dependencies().abort();
}

std::uint32_t native_strlen(const char* text) noexcept {
  const auto* cursor = reinterpret_cast<const unsigned char*>(text);
  const auto* begin = cursor;
  while (*cursor != 0U) ++cursor;
  return static_cast<std::uint32_t>(cursor - begin);
}

std::int32_t native_memcmp(
    const void* left, const void* right, std::uint32_t size) noexcept {
  const auto* left_bytes = static_cast<const std::uint8_t*>(left);
  const auto* right_bytes = static_cast<const std::uint8_t*>(right);
  for (std::uint32_t index = 0; index < size; ++index) {
    if (left_bytes[index] < right_bytes[index]) return -1;
    if (left_bytes[index] > right_bytes[index]) return 1;
  }
  return 0;
}

void* native_strncpy(
    char* destination, const char* source, std::uint32_t count) noexcept {
  char* const result = destination;
  while (count != 0U && *source != '\0') {
    *destination++ = *source++;
    --count;
  }
  while (count-- != 0U) *destination++ = '\0';
  return result;
}

void* native_memset(
    void* destination, std::int32_t value, std::uint32_t size) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(destination);
  const auto byte_value = static_cast<std::uint8_t>(value);
  for (std::uint32_t index = 0; index < size; ++index) {
    bytes[index] = byte_value;
  }
  return destination;
}

void __stdcall raise_cpp_exception(
    std::uint32_t object, std::uint32_t type_info) noexcept {
  ULONG_PTR arguments[3] = {
      0x19930520U, static_cast<ULONG_PTR>(object),
      static_cast<ULONG_PTR>(type_info)};
  ::RaiseException(0xE06D7363U, EXCEPTION_NONCONTINUABLE, 3, arguments);
}

std::uint32_t is_cpp_exception_record(
    void* const* exception_pointer) noexcept {
  const auto* record = static_cast<const std::uint32_t*>(*exception_pointer);
  if (record[0] != 0xe06d7363U) return 0;
  if (record[4] != 3U) return 0;
  if (record[5] != 0x19930520U) return 0;
  return record[7] == 0U ? 1U : 0U;
}

std::uint32_t detect_abnormal_termination() noexcept {
#if defined(_M_IX86)
  const auto* registration =
      reinterpret_cast<const std::uint32_t*>(__readfsdword(0));
  if (registration[1] != 0x00480f10U) return 0;
  const auto* nested = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(registration[3]));
  return registration[2] == nested[3] ? 1U : 0U;
#else
  const auto teb = reinterpret_cast<const std::uint8_t*>(
      __readgsqword(0x30));
  std::uintptr_t registration_address = 0;
  std::memcpy(&registration_address, teb, sizeof(registration_address));
  if (registration_address == 0) return 0;
  const auto* registration = reinterpret_cast<const std::uint32_t*>(
      registration_address);
  if (registration[1] != 0x00480f10U) return 0;
  const auto* nested = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(registration[3]));
  return registration[2] == nested[3] ? 1U : 0U;
#endif
}

std::uint32_t __cdecl destruct_cpp_exception_object(
    CppExceptionRecord* record) {
#if defined(_M_IX86)
  const auto previous_registration = __readfsdword(0);
#else
  const std::uint32_t previous_registration = 0U;
#endif
  if (record == nullptr) return previous_registration;
  const auto type_descriptor = reinterpret_cast<const std::uint32_t*>(
      static_cast<std::uintptr_t>(record->exception_information[2]));
  const auto destructor = reinterpret_cast<CppExceptionObjectDestructor>(
      static_cast<std::uintptr_t>(type_descriptor[1]));
  if (destructor == nullptr) return 0U;
  return destructor(record->exception_information[1]);
}

#if defined(_M_IX86)
__declspec(naked) std::uint32_t __stdcall native_adjustor(
    std::uint32_t, void*) noexcept {
  __asm {
    pop eax
    pop ecx
    xchg dword ptr [esp], eax
    jmp eax
  }
}
#else
std::uint32_t __stdcall native_adjustor(
    std::uint32_t, void*) noexcept {
  return 0U;
}
#endif

}  // namespace caocao::native
