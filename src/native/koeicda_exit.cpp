#include <caocao/native/koeicda_exit.hpp>

#include <caocao/native/koeicda_crt.hpp>

#include <array>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t termination_mode = 0U;
std::uint32_t termination_started = 0U;
std::uint8_t retain_lock_flag = 0U;
std::array<KoeicdaExitTerminator, 4> exit_handlers{};
std::array<KoeicdaExitTerminator, 4> early_terminators{};
std::array<KoeicdaExitTerminator, 4> late_terminators{};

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
    exit_handlers.data(),
    exit_handlers.data() + exit_handlers.size(),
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
  termination_mode = 0U;
  termination_started = 0U;
  retain_lock_flag = 0U;
  exit_handlers.fill(nullptr);
  early_terminators.fill(nullptr);
  late_terminators.fill(nullptr);
  dependencies = kDefaultDependencies;
}

void __cdecl perform_runtime_exit(
    std::uint32_t code, int skip_handlers, int retain_lock) noexcept {
  auto& hooks = dependencies;
  auto& state = hooks.state;
  hooks.lock(8);
  if (*state.termination_mode == 1U) {
    hooks.terminate_process(hooks.get_current_process(), code);
  }

  *state.termination_started = 1U;
  *state.retain_lock_flag = static_cast<std::uint8_t>(retain_lock);

  if (skip_handlers == 0) {
    for (;;) {
      const auto begin = reinterpret_cast<std::uintptr_t>(state.handler_begin);
      const auto cursor =
          reinterpret_cast<std::uintptr_t>(state.handler_cursor) -
          sizeof(*state.handler_cursor);
      state.handler_cursor = reinterpret_cast<KoeicdaExitTerminator*>(cursor);
      if (cursor < begin) break;
      if (*state.handler_cursor != nullptr) {
        (*state.handler_cursor)();
      }
    }
    hooks.call_terminators(state.early_begin, state.early_end);
  }
  hooks.call_terminators(state.late_begin, state.late_end);

  if (retain_lock != 0) {
    hooks.unlock(8);
    return;
  }
  *state.termination_mode = 1U;
  hooks.exit_process(static_cast<int>(code));
}

}  // namespace caocao::native
