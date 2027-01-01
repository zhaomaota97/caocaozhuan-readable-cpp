#include <caocao/native/koeicda_exit.hpp>

#include <caocao/native/koeicda_crt.hpp>
#include <caocao/native/koeicda_runtime.hpp>
#include <caocao/native/native_module_addresses.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdio>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeEarlyBeginPreferredAddress = 0x1000801CU;
constexpr std::uintptr_t kNativeEarlyEndPreferredAddress = 0x10008020U;
constexpr std::uintptr_t kNativeLateBeginPreferredAddress = 0x10008024U;
constexpr std::uintptr_t kNativeLateEndPreferredAddress = 0x10008028U;
constexpr std::uintptr_t kNativeRetainLockPreferredAddress = 0x10008958U;
constexpr std::uintptr_t kNativeTerminationStartedPreferredAddress = 0x1000895CU;
constexpr std::uintptr_t kNativeTerminationModePreferredAddress = 0x10008960U;
constexpr std::uintptr_t kNativeHandlerCursorPreferredAddress = 0x10009124U;
constexpr std::uintptr_t kNativeHandlerBeginPreferredAddress = 0x10009128U;

std::uint32_t termination_mode = 0U;
std::uint32_t termination_started = 0U;
std::uint8_t retain_lock_flag = 0U;
std::array<KoeicdaExitTerminator, 4> early_terminators{};
std::array<KoeicdaExitTerminator, 4> late_terminators{};
KoeicdaExitTerminator* const kSharedHandlerStorage =
    reinterpret_cast<KoeicdaExitTerminator*>(std::uintptr_t{1});

template <typename T>
T& state_value(
    T* configured, T* fallback, std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return *reinterpret_cast<T*>(native_address);
  }
  return *configured;
}

KoeicdaExitTerminator*& handler_pointer_value(
    KoeicdaExitTerminator*& configured, KoeicdaExitTerminator* fallback,
    std::uintptr_t native_address, void*& fallback_storage) noexcept {
  if (configured == fallback) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<KoeicdaExitTerminator**>(native_address);
    }
    return reinterpret_cast<KoeicdaExitTerminator*&>(fallback_storage);
  }
  return configured;
}

KoeicdaExitTerminator* terminator_range_value(
    KoeicdaExitTerminator* configured, KoeicdaExitTerminator* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return reinterpret_cast<KoeicdaExitTerminator*>(native_address);
  }
  return configured;
}

void __cdecl default_lock(int number) noexcept {
  acquire_crt_lock(number);
}

void __cdecl default_unlock(int number) noexcept {
  koeicda_crt_dependencies().unlock(number);
}

void* __stdcall default_get_current_process() noexcept {
  return ::GetCurrentProcess();
}

int __stdcall default_terminate_process(
    void* process, std::uint32_t code) noexcept {
  return ::TerminateProcess(static_cast<HANDLE>(process), code);
}

const KoeicdaExitState kDefaultState = {
    &termination_mode,
    &termination_started,
    &retain_lock_flag,
    kSharedHandlerStorage,
    kSharedHandlerStorage,
    early_terminators.data(),
    early_terminators.data() + 1,
    late_terminators.data(),
    late_terminators.data() + 1,
};

const KoeicdaExitDependencies kDefaultDependencies = {
    &default_lock,
    &default_unlock,
    &default_get_current_process,
    &default_terminate_process,
    &call_crt_terminators,
    &exit_process_through_runtime,
    kDefaultState,
};

KoeicdaExitDependencies dependencies = kDefaultDependencies;

}  // namespace

KoeicdaExitDependencies& koeicda_exit_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_exit_dependencies() noexcept {
  if (!native_image_is_mapped()) {
    termination_mode = 0U;
    termination_started = 0U;
    retain_lock_flag = 0U;
    early_terminators.fill(nullptr);
    late_terminators.fill(nullptr);
  }
  dependencies = kDefaultDependencies;
}

std::uint32_t& koeicda_exit_termination_started_fallback() noexcept {
  return termination_started;
}

void __cdecl perform_runtime_exit(
    std::uint32_t code, int skip_handlers, int retain_lock) noexcept {
  std::fprintf(stderr,
               "koeicda-exit path=perform code=%lu skip=%d retain=%d\n",
               static_cast<unsigned long>(code), skip_handlers, retain_lock);
  std::fflush(stderr);
  auto& hooks = dependencies;
  auto& state = hooks.state;
  hooks.lock(8);
  auto& termination_mode_state = state_value(
      state.termination_mode, &termination_mode,
      koeicda_native_address(kNativeTerminationModePreferredAddress));
  auto& termination_started_state = state_value(
      state.termination_started, &termination_started,
      koeicda_native_address(kNativeTerminationStartedPreferredAddress));
  auto& retain_lock_state = state_value(
      state.retain_lock_flag, &retain_lock_flag,
      koeicda_native_address(kNativeRetainLockPreferredAddress));
  if (termination_mode_state == 1U) {
    hooks.terminate_process(hooks.get_current_process(), code);
  }

  termination_started_state = 1U;
  retain_lock_state = static_cast<std::uint8_t>(retain_lock);

  if (skip_handlers == 0) {
    auto& handler_begin = handler_pointer_value(
        state.handler_begin, kSharedHandlerStorage,
        koeicda_native_address(kNativeHandlerBeginPreferredAddress),
        koeicda_onexit_allocation_fallback());
    auto& handler_cursor = handler_pointer_value(
        state.handler_cursor, kSharedHandlerStorage,
        koeicda_native_address(kNativeHandlerCursorPreferredAddress),
        koeicda_onexit_cursor_fallback());
    for (;;) {
      const auto begin = reinterpret_cast<std::uintptr_t>(handler_begin);
      const auto cursor =
          reinterpret_cast<std::uintptr_t>(handler_cursor) -
          sizeof(*state.handler_cursor);
      handler_cursor = reinterpret_cast<KoeicdaExitTerminator*>(cursor);
      if (cursor < begin) break;
      if (*handler_cursor != nullptr) {
        (*handler_cursor)();
      }
    }
    hooks.call_terminators(
        terminator_range_value(state.early_begin, early_terminators.data(),
                               koeicda_native_address(
                                   kNativeEarlyBeginPreferredAddress)),
        terminator_range_value(
            state.early_end, early_terminators.data() + 1,
            koeicda_native_address(kNativeEarlyEndPreferredAddress)));
  }
  hooks.call_terminators(
      terminator_range_value(state.late_begin, late_terminators.data(),
                             koeicda_native_address(
                                 kNativeLateBeginPreferredAddress)),
      terminator_range_value(
          state.late_end, late_terminators.data() + 1,
          koeicda_native_address(kNativeLateEndPreferredAddress)));

  if (retain_lock != 0) {
    hooks.unlock(8);
    return;
  }
  termination_mode_state = 1U;
  hooks.exit_process(static_cast<int>(code));
}

}  // namespace caocao::native
