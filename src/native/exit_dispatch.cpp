#include <caocao/native/exit_dispatch.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uintptr_t __stdcall system_current_process() noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetCurrentProcess());
}

std::uint32_t __stdcall system_terminate_process(
    std::uintptr_t process, std::uint32_t code) noexcept {
  return ::TerminateProcess(reinterpret_cast<HANDLE>(process), code);
}

std::uint32_t __stdcall system_exit_process(
    std::uint32_t code) noexcept {
  ::ExitProcess(code);
  __assume(0);
}

constexpr ExitDispatchDependencies kDefaultDependencies = {
    &system_current_process,
    &system_terminate_process,
    &system_exit_process,
};

ExitDispatchState dispatch_state;
ExitDispatchDependencies dependencies = kDefaultDependencies;

void invoke_callback(std::uintptr_t callback) noexcept {
  if (callback == 0U) return;
  const auto entry = reinterpret_cast<ExitCallback>(callback);
  (void)entry();
}

}  // namespace

ExitDispatchState& exit_dispatch_state() noexcept {
  return dispatch_state;
}

void reset_exit_dispatch_state() noexcept {
  dispatch_state = {};
}

ExitDispatchDependencies& exit_dispatch_dependencies() noexcept {
  return dependencies;
}

void reset_exit_dispatch_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl call_exit_callback_range(
    const std::uintptr_t* begin,
    const std::uintptr_t* end) noexcept {
  const auto begin_address = reinterpret_cast<std::uintptr_t>(begin);
  const auto end_address = reinterpret_cast<std::uintptr_t>(end);
  if (begin_address >= end_address) return;
  auto address = begin_address;
  do {
    const auto callback = *reinterpret_cast<const std::uintptr_t*>(address);
    invoke_callback(callback);
    address += sizeof(std::uintptr_t);
  } while (address < end_address);
}

void __cdecl exit_process_dispatch(
    std::uint32_t code, std::uint32_t second,
    std::uint32_t third) noexcept {
  auto& state = dispatch_state;
  auto& hooks = dependencies;
  if (state.exit_initialized == 1U) {
    const auto process = hooks.get_current_process();
    (void)hooks.terminate_process(process, code);
  }

  state.shutdown_started = 1U;
  state.shutdown_mode = static_cast<std::uint8_t>(third);
  if (second == 0U) {
    auto storage_begin = state.dynamic_storage_begin;
    if (storage_begin != 0U) {
      auto cursor = state.dynamic_storage_end - sizeof(std::uintptr_t);
      while (cursor >= storage_begin) {
        const auto callback = *reinterpret_cast<const std::uintptr_t*>(cursor);
        invoke_callback(callback);
        storage_begin = state.dynamic_storage_begin;
        cursor -= sizeof(std::uintptr_t);
      }
    }
    call_exit_callback_range(
        state.first_registered_callbacks.data(),
        state.first_registered_callbacks.data() +
            state.first_registered_callbacks.size());
  }
  call_exit_callback_range(
      state.second_registered_callbacks.data(),
      state.second_registered_callbacks.data() +
          state.second_registered_callbacks.size());
  if (third == 0U) {
    state.exit_initialized = 1U;
    (void)hooks.exit_process(code);
  }
}

}  // namespace caocao::native
