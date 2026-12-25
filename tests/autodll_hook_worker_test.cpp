#include "support/autodll_hook_worker_fixture.hpp"

#include <array>
#include <cstring>
#include <iostream>
#include <string>

namespace {

std::string callback_trace;
std::uintptr_t callback_window = 0;
std::uint32_t callback_sleep_limit = 0;
std::uint32_t callback_sleep_count = 0;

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
