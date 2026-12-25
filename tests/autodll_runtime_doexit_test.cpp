#include "support/autodll_runtime_doexit_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <iostream>

namespace {

bool run_mapped_state_test() {
  using namespace autodll_runtime_doexit_test_support;
  constexpr std::uintptr_t kImageBase = 0x10000000U;
  constexpr std::uintptr_t kImageSize = 0x20000U;
  constexpr std::uintptr_t kNativeRetainCaller = 0x1000A170U;
  constexpr std::uintptr_t kNativeProcessTermination = 0x1000A174U;
  constexpr std::uintptr_t kNativeAlreadyExiting = 0x1000A178U;
  constexpr std::uintptr_t kNativeHandlerCursor = 0x1000A944U;
  constexpr std::uintptr_t kNativeHandlerBegin = 0x1000A948U;
  auto* const image = ::VirtualAlloc(reinterpret_cast<void*>(kImageBase),
                                     kImageSize, MEM_RESERVE | MEM_COMMIT,
                                     PAGE_READWRITE);
  if (image == nullptr) return false;

  *reinterpret_cast<std::uint8_t*>(kNativeRetainCaller) = 0U;
  *reinterpret_cast<std::uint32_t*>(kNativeProcessTermination) = 0U;
  *reinterpret_cast<std::uint32_t*>(kNativeAlreadyExiting) = 0U;
  handlers = {&handler0, &handler1, &handler2, &handler3};
  first_table = {&table_first0, &table_first1};
  second_table = {&table_second0, &table_second1};
  *reinterpret_cast<caocao::native::AutoDllExitHandlerEntry**>(
      kNativeHandlerBegin) = handlers.data();
  *reinterpret_cast<caocao::native::AutoDllExitHandlerEntry**>(
      kNativeHandlerCursor) = handlers.data() + handlers.size();
  trace.clear();

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_runtime_doexit_dependencies();
  auto& hooks = caocao::native::autodll_runtime_doexit_dependencies();
  hooks.lock = &record_lock;
  hooks.terminate_current_process = &terminate_current_process;
  hooks.run_callback_table = &run_table;
  hooks.unlock = &unlock;
  hooks.exit_process = &exit_process;
  hooks.first_table_begin = first_table.data();
  hooks.first_table_end = first_table.data() + first_table.size();
  hooks.second_table_begin = second_table.data();
  hooks.second_table_end = second_table.data() + second_table.size();
  caocao::native::do_exit_autodll_runtime(7, 0, 1);

  const bool passed =
      trace ==
          "lock:8;handler3;handler2;handler1;handler0;table1;final0;final1;"
          "table2;flush0;flush1;unlock:8;" &&
      *reinterpret_cast<std::uint8_t*>(kNativeRetainCaller) == 1U &&
      *reinterpret_cast<std::uint32_t*>(kNativeProcessTermination) == 1U &&
      *reinterpret_cast<std::uint32_t*>(kNativeAlreadyExiting) == 0U &&
      reinterpret_cast<std::uintptr_t>(
          *reinterpret_cast<caocao::native::AutoDllExitHandlerEntry**>(
              kNativeHandlerCursor)) ==
          reinterpret_cast<std::uintptr_t>(handlers.data()) - sizeof(void*);
  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_runtime_doexit_dependencies();
  ::VirtualFree(image, 0U, MEM_RELEASE);
  return passed;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!run_mapped_state_test()) return 3;
  for (const auto& vector :
       autodll_runtime_doexit_test_support::load_vectors(argv[1])) {
    std::cout << autodll_runtime_doexit_test_support::run(vector) << '\n';
  }
  return 0;
}
