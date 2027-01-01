#include <caocao/native/autodll_runtime_doexit.hpp>
#include <caocao/native/native_module_addresses.hpp>

#include <caocao/native/autodll_crt_startup.hpp>
#include <caocao/native/autodll_locks.hpp>
#include <caocao/native/autodll_runtime_dispatch.hpp>
#include <caocao/native/autodll_runtime_exit.hpp>
#include <caocao/native/autodll_onexit.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

AutoDllExitState state{};

constexpr std::uintptr_t kNativeRetainCallerPreferredAddress = 0x1000A170U;
constexpr std::uintptr_t kNativeProcessTerminationStartedPreferredAddress = 0x1000A174U;
constexpr std::uintptr_t kNativeAlreadyExitingPreferredAddress = 0x1000A178U;
constexpr std::uintptr_t kNativeHandlerCursorPreferredAddress = 0x1000A944U;
constexpr std::uintptr_t kNativeHandlerBeginPreferredAddress = 0x1000A948U;
bool uses_native_state(const AutoDllExitState* configured) noexcept {
  return configured == &state && native_image_is_mapped();
}

template <typename T>
T& state_value(AutoDllExitState* configured,
               T AutoDllExitState::*member,
               std::uintptr_t native_address) noexcept {
  return uses_native_state(configured)
             ? *reinterpret_cast<T*>(native_address)
             : configured->*member;
}

AutoDllExitHandlerEntry*& handler_cursor_value(
    AutoDllExitState* configured) noexcept {
  if (uses_native_state(configured)) {
    return *reinterpret_cast<AutoDllExitHandlerEntry**>(
        autodll_native_address(kNativeHandlerCursorPreferredAddress));
  }
  if (configured == &state) {
    return reinterpret_cast<AutoDllExitHandlerEntry*&>(
        autodll_onexit_cursor_fallback());
  }
  return configured->handler_cursor;
}

AutoDllExitHandlerEntry*& handler_begin_value(
    AutoDllExitState* configured) noexcept {
  if (uses_native_state(configured)) {
    return *reinterpret_cast<AutoDllExitHandlerEntry**>(
        autodll_native_address(kNativeHandlerBeginPreferredAddress));
  }
  if (configured == &state) {
    return reinterpret_cast<AutoDllExitHandlerEntry*&>(
        autodll_onexit_allocation_fallback());
  }
  return configured->handler_begin;
}

std::int32_t& already_exiting_value(
    AutoDllExitState* configured) noexcept {
  return state_value(configured, &AutoDllExitState::already_exiting,
                     autodll_native_address(kNativeAlreadyExitingPreferredAddress));
}

std::int32_t& process_termination_started_value(
    AutoDllExitState* configured) noexcept {
  if (configured == &state) {
    if (native_image_is_mapped()) {
      return *reinterpret_cast<std::int32_t*>(
          autodll_native_address(kNativeProcessTerminationStartedPreferredAddress));
    }
    return reinterpret_cast<std::int32_t&>(
        autodll_process_termination_started_fallback());
  }
  return configured->process_termination_started;
}

std::uint8_t& retain_caller_value(AutoDllExitState* configured) noexcept {
  return state_value(configured, &AutoDllExitState::retain_caller,
                     autodll_native_address(kNativeRetainCallerPreferredAddress));
}

void __cdecl default_terminate_current_process(std::int32_t code) noexcept {
  ::TerminateProcess(::GetCurrentProcess(), static_cast<UINT>(code));
}

void __cdecl default_lock(std::int32_t index) noexcept {
  acquire_autodll_lock(static_cast<std::uint32_t>(index));
}

std::uint32_t __cdecl default_run_callback_table(
    AutoDllExitHandlerEntry* begin,
    AutoDllExitHandlerEntry* end) noexcept {
  return invoke_autodll_callback_range(
      reinterpret_cast<AutoDllCallback*>(begin),
      reinterpret_cast<AutoDllCallback*>(end));
}

void __cdecl default_unlock(std::int32_t index) noexcept {
  release_autodll_lock(static_cast<std::uint32_t>(index));
}

AutoDllExitHandlerEntry* address_handler(std::uintptr_t address) noexcept {
  return reinterpret_cast<AutoDllExitHandlerEntry*>(address);
}

AutoDllRuntimeDoexitDependencies make_default_dependencies() noexcept {
  return {
      &state,
      &default_lock,
      &default_terminate_current_process,
      &default_run_callback_table,
      &default_unlock,
      &exit_autodll_process_through_runtime,
      nullptr,
      nullptr,
      nullptr,
      nullptr,
  };
}

AutoDllRuntimeDoexitDependencies dependencies = make_default_dependencies();

AutoDllExitHandlerEntry* table_entry(
    AutoDllExitHandlerEntry* configured, std::uintptr_t preferred) noexcept {
  if (configured == nullptr && native_image_is_mapped()) {
    return address_handler(autodll_native_address(preferred));
  }
  return configured;
}

}  // namespace

AutoDllRuntimeDoexitDependencies&
autodll_runtime_doexit_dependencies() noexcept {
  return dependencies;
}

void reset_autodll_runtime_doexit_dependencies() noexcept {
  if (!native_image_is_mapped()) state = {};
  dependencies = make_default_dependencies();
}

void __cdecl do_exit_autodll_runtime(
    std::int32_t code, std::int32_t terminate_quickly,
    std::int32_t retain_caller) noexcept {
  auto& hooks = dependencies;
  auto* const exit_state = hooks.state;
  hooks.lock(8);
  if (already_exiting_value(exit_state) == 1) {
    hooks.terminate_current_process(code);
  }

  process_termination_started_value(exit_state) = 1;
  retain_caller_value(exit_state) =
      static_cast<std::uint8_t>(retain_caller);
  if (terminate_quickly == 0) {
    auto* cursor = handler_cursor_value(exit_state);
    auto* begin = handler_begin_value(exit_state);
    while (true) {
      --cursor;
      handler_cursor_value(exit_state) = cursor;
      if (cursor < begin) break;
      if (*cursor != nullptr) (*cursor)();
    }
    hooks.run_callback_table(
        table_entry(hooks.first_table_begin, 0x1000901CU),
        table_entry(hooks.first_table_end, 0x10009020U));
  }

  hooks.run_callback_table(
      table_entry(hooks.second_table_begin, 0x10009024U),
      table_entry(hooks.second_table_end, 0x10009028U));

  if (retain_caller != 0) {
    hooks.unlock(8);
  } else {
    already_exiting_value(exit_state) = 1;
    hooks.exit_process(static_cast<std::uint32_t>(code));
  }
}

}  // namespace caocao::native
