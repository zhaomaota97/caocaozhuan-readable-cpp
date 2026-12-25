#include "support/autodll_dll_entry_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <iostream>
#include <string>

namespace {

bool run_mapped_state_test() {
  using namespace autodll_dll_entry_test_support;
  constexpr std::uintptr_t kImageBase = 0x10000000U;
  constexpr std::uintptr_t kImageSize = 0x20000U;
  constexpr std::uintptr_t kNativeStartupCount = 0x1000A120U;
  constexpr std::uintptr_t kNativeCallback = 0x1000A958U;
  auto* const image = ::VirtualAlloc(reinterpret_cast<void*>(kImageBase),
                                     kImageSize, MEM_RESERVE | MEM_COMMIT,
                                     PAGE_READWRITE);
  if (image == nullptr) return false;

  Vector vector{};
  vector.name = "mapped";
  vector.reason = 1U;
  vector.startup_count = 1;
  vector.callback_result = 1U;
  vector.init_result = 1U;
  vector.process_result = 1U;
  active = &vector;
  trace.clear();
  initialization_count = 0U;
  *reinterpret_cast<std::int32_t*>(kNativeStartupCount) = 1;
  *reinterpret_cast<caocao::native::AutoDllDllMainCallback*>(kNativeCallback) =
      &registered_callback;

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_dll_entry_dependencies();
  auto& hooks = caocao::native::autodll_dll_entry_dependencies();
  hooks.initialize_runtime = &initialize_runtime;
  hooks.process_notification = &process_notification;
  const auto result =
      caocao::native::run_autodll_dll_entry(nullptr, 1U, nullptr);
  const bool passed =
      result == 1 &&
      trace == "callback:1;init:1;process:1;" &&
      *reinterpret_cast<std::int32_t*>(kNativeStartupCount) == 1;

  caocao::native::reset_autodll_dll_entry_dependencies();
  const bool preserved =
      *reinterpret_cast<caocao::native::AutoDllDllMainCallback*>(
          kNativeCallback) == &registered_callback;
  if (!passed || !preserved) {
    std::cerr << "mapped dll entry failed: result=" << result
              << " trace=" << trace << " startup="
              << *reinterpret_cast<std::int32_t*>(kNativeStartupCount)
              << " preserved=" << preserved << '\n';
  }
  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_dll_entry_dependencies();
  active = nullptr;
  ::VirtualFree(image, 0U, MEM_RELEASE);
  return passed && preserved;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_dll_entry_test_support;
  if (!run_mapped_state_test()) return 9;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 14U) return 3;
  if (run(vectors[0]).find("result=0 ref=0 trace=") == std::string::npos) return 4;
  if (run(vectors[1]).find("trace=process:0;init:0;callback:0;") == std::string::npos) return 5;
  if (run(vectors[7]).find("trace=callback:1;init:1;process:1;init:0;") == std::string::npos) return 6;
  if (run(vectors[11]).find("trace=process:3;init:3;") == std::string::npos) return 7;
  if (run(vectors[12]).find("trace=process:4;") == std::string::npos) return 8;
  std::cout << "AutoDLL DLL entry tests passed\n";
  return 0;
}
