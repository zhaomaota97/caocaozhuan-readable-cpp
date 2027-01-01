#include <caocao/native/exit_dispatch.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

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

constexpr std::uintptr_t kNativeInitialized = 0x004BCC94U;
constexpr std::uintptr_t kNativeStarted = 0x004BCC90U;
constexpr std::uintptr_t kNativeMode = 0x004BCC8CU;
constexpr std::uintptr_t kNativeDynamicBegin = 0x004BD890U;
constexpr std::uintptr_t kNativeDynamicEnd = 0x004BD88CU;
constexpr std::uintptr_t kNativeFirstCallbacks = 0x0048B130U;
constexpr std::uintptr_t kNativeSecondCallbacks = 0x0048B138U;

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
  if (!native_image_is_mapped()) dispatch_state = {};
}

std::uint32_t& exit_dispatch_initialized() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeInitialized);
  }
  return dispatch_state.exit_initialized;
}

std::uint32_t& exit_dispatch_started() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeStarted);
  }
  return dispatch_state.shutdown_started;
}

std::uint8_t& exit_dispatch_shutdown_mode() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint8_t*>(kNativeMode);
  }
  return dispatch_state.shutdown_mode;
}

std::uintptr_t& exit_dispatch_dynamic_begin() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(kNativeDynamicBegin);
  }
  return dispatch_state.dynamic_storage_begin;
}

std::uintptr_t& exit_dispatch_dynamic_end() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(kNativeDynamicEnd);
  }
  return dispatch_state.dynamic_storage_end;
}

std::array<std::uintptr_t, 1>& exit_dispatch_first_callbacks() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uintptr_t, 1>*>(
        kNativeFirstCallbacks);
  }
  return dispatch_state.first_registered_callbacks;
}

std::array<std::uintptr_t, 2>& exit_dispatch_second_callbacks() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::array<std::uintptr_t, 2>*>(
        kNativeSecondCallbacks);
  }
  return dispatch_state.second_registered_callbacks;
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
  auto& hooks = dependencies;
  if (exit_dispatch_initialized() == 1U) {
    const auto process = hooks.get_current_process();
    (void)hooks.terminate_process(process, code);
  }

  exit_dispatch_started() = 1U;
  exit_dispatch_shutdown_mode() = static_cast<std::uint8_t>(third);
  if (second == 0U) {
    auto storage_begin = exit_dispatch_dynamic_begin();
    if (storage_begin != 0U) {
      auto cursor = exit_dispatch_dynamic_end() - sizeof(std::uintptr_t);
      while (cursor >= storage_begin) {
        const auto callback = *reinterpret_cast<const std::uintptr_t*>(cursor);
        invoke_callback(callback);
        storage_begin = exit_dispatch_dynamic_begin();
        cursor -= sizeof(std::uintptr_t);
      }
    }
    auto& first = exit_dispatch_first_callbacks();
    call_exit_callback_range(
        first.data(), first.data() + first.size());
  }
  auto& second_callbacks = exit_dispatch_second_callbacks();
  call_exit_callback_range(
      second_callbacks.data(),
      second_callbacks.data() + second_callbacks.size());
  if (third == 0U) {
    exit_dispatch_initialized() = 1U;
    (void)hooks.exit_process(code);
  }
}

}  // namespace caocao::native
