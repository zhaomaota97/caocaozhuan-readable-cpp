#include "support/autodll_hook_worker_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeFastKey = 0x10009030U;
constexpr std::uintptr_t kNativeDelayTime = 0x10009034U;
constexpr std::uintptr_t kNativeHookEnabled = 0x10009039U;
constexpr std::uintptr_t kNativeModuleHandle = 0x10009940U;
constexpr std::uintptr_t kNativeHookHandle = 0x10009944U;
constexpr std::uintptr_t kNativeFastKeyActive = 0x10009948U;
constexpr std::uintptr_t kNativeShutdownRequested = 0x10009949U;

std::string callback_trace;
std::uintptr_t callback_window = 0;
std::uint32_t callback_sleep_limit = 0;
std::uint32_t callback_sleep_count = 0;
std::string mapped_trace;

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

template <typename T>
T read_mapped_value(std::uintptr_t address) noexcept {
  T value{};
  std::memcpy(&value, reinterpret_cast<const void*>(address), sizeof(value));
  return value;
}

std::uint32_t __stdcall mapped_get_thread_id() noexcept {
  mapped_trace += "thread-id;";
  return 0x1234U;
}

std::uintptr_t __stdcall mapped_set_hook(
    std::int32_t hook_type, caocao::native::AutoDllCbtHookCallback callback,
    std::uintptr_t module, std::uint32_t thread_id) noexcept {
  mapped_trace += "set-hook:" + std::to_string(hook_type) + ':' +
                  (callback == &caocao::native::run_autodll_cbt_hook
                       ? "callback" : "other") +
                  ':' + std::to_string(module) + ':' +
                  std::to_string(thread_id) + ';';
  return 0x1111U;
}

std::uintptr_t __stdcall mapped_create_thread(
    void* attributes, std::uintptr_t stack_size,
    caocao::native::AutoDllWorkerThreadCallback callback, void* parameter,
    std::uint32_t flags, std::uint32_t* thread_id) noexcept {
  mapped_trace += "create:" +
                  std::string(attributes == nullptr ? "null" : "other") +
                  ':' + std::to_string(stack_size) + ':' +
                  (callback == &caocao::native::run_autodll_hook_worker
                       ? "worker" : "other") +
                  ':' + (parameter == nullptr ? "null" : "other") + ':' +
                  std::to_string(flags) + ':' +
                  (thread_id == nullptr ? "null;" : "other;");
  return 0x2222U;
}

std::uint32_t __stdcall mapped_close_handle(std::uint32_t handle) noexcept {
  mapped_trace += "close:" + std::to_string(handle) + ';';
  return 1U;
}

std::intptr_t __stdcall mapped_next_hook(
    std::uintptr_t hook, std::int32_t code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  mapped_trace += "next:" + std::to_string(hook) + ':' +
                  std::to_string(code) + ':' + std::to_string(w_param) + ':' +
                  std::to_string(l_param) + ';';
  return 77;
}

void __stdcall mapped_sleep(std::uint32_t) noexcept {
  mapped_trace += "sleep;";
}

void __stdcall mapped_exit_thread(std::uint32_t code) noexcept {
  mapped_trace += "exit:" + std::to_string(code) + ';';
}

bool mapped_state_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  caocao::native::reset_autodll_hook_worker_dependencies();
  auto& hooks = caocao::native::autodll_hook_worker_dependencies();
  hooks.get_current_thread_id = &mapped_get_thread_id;
  hooks.set_hook = &mapped_set_hook;
  hooks.create_thread = &mapped_create_thread;
  hooks.close_handle = &mapped_close_handle;
  hooks.call_next_hook = &mapped_next_hook;
  hooks.sleep = &mapped_sleep;
  hooks.exit_thread = &mapped_exit_thread;
  caocao::native::set_native_image_mapped(true);

  write_mapped_value<std::uint8_t>(kNativeHookEnabled, 1U);
  write_mapped_value<std::uint32_t>(kNativeModuleHandle, 0x33445566U);
  write_mapped_value<std::uint32_t>(kNativeHookHandle, 0U);
  mapped_trace.clear();
  caocao::native::install_autodll_cbt_hook_and_worker();
  const auto expected_install =
      "thread-id;set-hook:2:callback:" +
      std::to_string(0x33445566U) +
      ":4660;create:null:0:worker:null:0:null;close:8738;";
  bool matched = mapped_trace == expected_install &&
      read_mapped_value<std::uint32_t>(kNativeHookHandle) == 0x1111U;
  if (!matched) {
    std::cerr << "mapped install trace=" << mapped_trace << " hook=" << std::hex
              << read_mapped_value<std::uint32_t>(kNativeHookHandle)
              << std::dec << '\n';
  }

  write_mapped_value<std::uint32_t>(kNativeFastKey, 0x20U);
  write_mapped_value<std::uint32_t>(kNativeHookHandle, 0x4444U);
  write_mapped_value<std::uint8_t>(kNativeFastKeyActive, 0U);
  mapped_trace.clear();
  matched = matched &&
      caocao::native::run_autodll_cbt_hook(0, 0x20U, 0) == 1 &&
      read_mapped_value<std::uint8_t>(kNativeFastKeyActive) == 1U &&
      caocao::native::run_autodll_cbt_hook(0, 0x20U, 0) == 1 &&
      read_mapped_value<std::uint8_t>(kNativeFastKeyActive) == 0U &&
      caocao::native::run_autodll_cbt_hook(-1, 0x20U, 0) == 77 &&
      mapped_trace == "next:17476:-1:32:0;";
  if (!matched) std::cerr << "mapped callback trace=" << mapped_trace << '\n';

  write_mapped_value<std::uint8_t>(kNativeShutdownRequested, 1U);
  write_mapped_value<std::uint32_t>(kNativeDelayTime, 7U);
  mapped_trace.clear();
  caocao::native::run_autodll_hook_worker();
  matched = matched && mapped_trace == "exit:0;";
  if (!matched) std::cerr << "mapped worker trace=" << mapped_trace << '\n';

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_hook_worker_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

std::intptr_t __stdcall call_next_hook(
    std::uintptr_t hook, std::int32_t code, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  callback_trace += "next:" + std::to_string(hook) + ':' +
                    std::to_string(code) + ':' + std::to_string(w_param) +
                    ':' + std::to_string(l_param) + ';';
  return 100 + code;
}

void __stdcall record_sleep(std::uint32_t milliseconds) noexcept {
  callback_trace += "sleep:" + std::to_string(milliseconds) + ';';
  ++callback_sleep_count;
  if (callback_sleep_count == callback_sleep_limit) {
    caocao::native::autodll_hook_worker_dependencies()
        .state->shutdown_requested = 1U;
  }
}

std::uintptr_t __stdcall find_worker_window(
    const char* class_name, const char* window_name) noexcept {
  constexpr char expected_class_name[] =
      "\xC8\xFD\xB9\xFA\xD6\xBE\xB2\xDC\xB2\xD9\xB4\xAB";
  const bool title_matches =
      class_name != nullptr && window_name == nullptr &&
      std::strcmp(class_name, expected_class_name) == 0;
  callback_trace += title_matches ? "find; " : "find-bad; ";
  return callback_window;
}

std::uint32_t __stdcall record_post(
    std::uintptr_t window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  callback_trace += "post:" + std::to_string(window) + ':' +
                    std::to_string(message) + ':' + std::to_string(w_param) +
                    ':' + std::to_string(l_param) + ';';
  return 1U;
}

void __stdcall record_exit(std::uint32_t code) noexcept {
  callback_trace += "exit:" + std::to_string(code) + ';';
}

bool default_callbacks_are_installed() {
  using namespace caocao::native;
  reset_autodll_hook_worker_dependencies();
  const auto& hooks = autodll_hook_worker_dependencies();
  const bool installed =
      hooks.hook_callback == &run_autodll_cbt_hook &&
      hooks.thread_callback == &run_autodll_hook_worker;
  reset_autodll_hook_worker_dependencies();
  return installed;
}

bool cbt_callback_matches_recovered_branching() {
  using namespace caocao::native;
  reset_autodll_hook_worker_dependencies();
  auto& hooks = autodll_hook_worker_dependencies();
  AutoDllHookWorkerState state{1U, 0U, 0x4444U, 0x20U, 10U, 0U, 0U};
  hooks.state = &state;
  hooks.call_next_hook = &call_next_hook;
  callback_trace.clear();

  const auto first = run_autodll_cbt_hook(0, 0x20U, 0);
  const auto second = run_autodll_cbt_hook(0, 0x20U, 0);
  const auto negative_code = run_autodll_cbt_hook(-1, 0x20U, 0);
  const auto other_key = run_autodll_cbt_hook(0, 0x21U, 0);
  const auto negative_data = run_autodll_cbt_hook(0, 0x20U, -1);
  const bool matched =
      first == 1 && second == 1 && state.fast_key_active == 0U &&
      negative_code == 99 && other_key == 100 && negative_data == 100 &&
      callback_trace ==
          "next:17476:-1:32:0;next:17476:0:33:0;"
          "next:17476:0:32:-1;";
  reset_autodll_hook_worker_dependencies();
  return matched;
}

bool worker_matches_recovered_loop() {
  using namespace caocao::native;
  auto& hooks = autodll_hook_worker_dependencies();

  reset_autodll_hook_worker_dependencies();
  AutoDllHookWorkerState stopped{1U, 0U, 0U, 0x20U, 7U, 0U, 1U};
  hooks.state = &stopped;
  hooks.sleep = &record_sleep;
  hooks.find_window = &find_worker_window;
  hooks.post_message = &record_post;
  hooks.exit_thread = &record_exit;
  callback_trace.clear();
  callback_sleep_limit = 0;
  callback_sleep_count = 0;
  run_autodll_hook_worker();
  const bool initial_shutdown = callback_trace == "exit:0;";

  reset_autodll_hook_worker_dependencies();
  AutoDllHookWorkerState inactive{1U, 0U, 0U, 0x20U, 7U, 0U, 0U};
  hooks.state = &inactive;
  hooks.sleep = &record_sleep;
  hooks.find_window = &find_worker_window;
  hooks.post_message = &record_post;
  hooks.exit_thread = &record_exit;
  callback_trace.clear();
  callback_sleep_limit = 1;
  callback_sleep_count = 0;
  callback_window = 0x1234U;
  run_autodll_hook_worker();
  const bool inactive_waits = callback_trace == "sleep:7;exit:0;";

  reset_autodll_hook_worker_dependencies();
  AutoDllHookWorkerState active{1U, 0U, 0U, 0x20U, 7U, 1U, 0U};
  hooks.state = &active;
  hooks.sleep = &record_sleep;
  hooks.find_window = &find_worker_window;
  hooks.post_message = &record_post;
  hooks.exit_thread = &record_exit;
  callback_trace.clear();
  callback_sleep_limit = 2;
  callback_sleep_count = 0;
  callback_window = 0x1234U;
  run_autodll_hook_worker();
  const bool clicks =
      callback_trace ==
      "sleep:7;find; post:4660:513:1:1;sleep:10;post:4660:514:1:1;"
      "exit:0;";

  reset_autodll_hook_worker_dependencies();
  return initial_shutdown && inactive_waits && clicks;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_state_is_wired()) return 1;
  using namespace autodll_hook_worker_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=disabled trace= hook=0",
      "name=hook-failure trace=thread-id;hook:2:cbt:305419896:4660; hook=0",
      "name=thread-failure trace=thread-id;hook:2:cbt:305419896:4660;"
      "thread:null:0:worker:null:0:null; hook=4369",
      "name=success trace=thread-id;hook:2:cbt:2309737967:4660;"
      "thread:null:0:worker:null:0:null;close:8738; hook=4369",
      "name=disabled-null trace= hook=0",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  if (!default_callbacks_are_installed()) return 5;
  if (!cbt_callback_matches_recovered_branching()) return 6;
  if (!worker_matches_recovered_loop()) return 7;
  return 0;
}
