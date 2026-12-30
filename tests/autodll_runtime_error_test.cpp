#include "support/autodll_runtime_error_fixture.hpp"

#include <caocao/native/autodll_runtime_banner.hpp>
#include <caocao/native/autodll_runtime_diagnostics.hpp>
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
constexpr std::uintptr_t kNativeShutdownMode = 0x1000A12CU;
constexpr std::uintptr_t kNativeDiagnosticMode = 0x1000A130U;

std::string mapped_trace;

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

void __cdecl mapped_display_banner() noexcept {
  mapped_trace += "banner;";
}

void __cdecl mapped_write_message(std::uint32_t message) noexcept {
  mapped_trace += "message:" + std::to_string(message) + ';';
}

void __cdecl mapped_exit_process(std::uint32_t code) noexcept {
  mapped_trace += "exit:" + std::to_string(code) + ';';
}

std::string run_mapped(std::uint32_t shutdown_mode,
                       std::uint32_t diagnostic_mode,
                       std::uint32_t message) {
  mapped_trace.clear();
  write_mapped_value<std::uint32_t>(kNativeShutdownMode, shutdown_mode);
  write_mapped_value<std::uint32_t>(kNativeDiagnosticMode, diagnostic_mode);
  caocao::native::terminate_autodll_with_runtime_error(message);
  return mapped_trace;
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
  caocao::native::reset_autodll_runtime_error_dependencies();
  auto& hooks = caocao::native::autodll_runtime_error_dependencies();
  hooks.display_banner = &mapped_display_banner;
  hooks.write_message = &mapped_write_message;
  hooks.exit_process = &mapped_exit_process;
  caocao::native::set_native_image_mapped(true);

  const auto shutdown = run_mapped(1U, 0U, 0x42U);
  const auto diagnostic = run_mapped(0U, 1U, 0xFFFFFFFFU);
  const auto disabled = run_mapped(0U, 0U, 0x12345678U);
  const auto matched =
      shutdown == "banner;message:66;exit:255;" &&
      diagnostic == "banner;message:4294967295;exit:255;" &&
      disabled == "message:305419896;exit:255;";

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_runtime_error_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  caocao::native::reset_autodll_runtime_error_dependencies();
  const auto& production =
      caocao::native::autodll_runtime_error_dependencies();
  if (production.state == nullptr ||
      production.display_banner !=
          &caocao::native::display_autodll_runtime_banner ||
      production.write_message !=
          &caocao::native::write_autodll_runtime_message ||
      production.exit_process == nullptr) {
    return 5;
  }
  if (!mapped_state_is_wired()) return 1;
  using namespace autodll_runtime_error_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 4U) return 3;
  const std::array<std::string, 4> expected = {
      "name=shutdown-one trace=banner;message:42;exit:255;",
      "name=diagnostic-one trace=banner;message:4294967295;exit:255;",
      "name=disabled trace=message:305419896;exit:255;",
      "name=other-mode trace=message:0;exit:255;",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  return 0;
}
