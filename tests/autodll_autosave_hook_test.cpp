#include "support/autodll_autosave_hook_fixture.hpp"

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
constexpr std::uintptr_t kNativeState = 0x10009038U;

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

std::string bytes_hex(const std::uint8_t* data, std::size_t size) {
  static constexpr char digits[] = "0123456789abcdef";
  std::string result;
  for (std::size_t index = 0; index < size; ++index) {
    result.push_back(digits[data[index] >> 4U]);
    result.push_back(digits[data[index] & 0x0FU]);
  }
  return result;
}

void __stdcall mapped_callback(std::uint32_t slot) noexcept {
  mapped_trace += "callback:" + std::to_string(slot) + ';';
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
  std::array<std::uint8_t, 0x20> first{};
  std::array<std::uint8_t, 8> second{};
  first.fill(0xEEU);
  second.fill(0xEEU);

  write_mapped_value<std::uint8_t>(kNativeState + 0x00U, 1U);
  write_mapped_value<std::int32_t>(kNativeState + 0x04U, 8);
  write_mapped_value<void*>(
      kNativeState + 0x08U,
      reinterpret_cast<void*>(&mapped_callback));
  write_mapped_value<std::uint32_t>(kNativeState + 0x0CU, 0x11223344U);
  write_mapped_value<std::uint8_t>(kNativeState + 0x10U, 0x0AU);
  write_mapped_value<std::uint32_t>(kNativeState + 0x14U, 0x55667788U);
  write_mapped_value<std::uint8_t>(kNativeState + 0x18U, 0x0BU);
  write_mapped_value<std::uint8_t>(kNativeState + 0x19U, 0x0CU);
  write_mapped_value<std::uint8_t>(kNativeState + 0x1AU, 0x0DU);
  write_mapped_value<std::uint32_t>(kNativeState + 0x1CU, 0x12223344U);
  write_mapped_value<std::uint8_t>(kNativeState + 0x20U, 0x0FU);
  write_mapped_value<std::uint32_t>(kNativeState + 0x24U, 0x56667788U);
  write_mapped_value<std::uint8_t>(kNativeState + 0x28U, 0x0EU);

  caocao::native::reset_autodll_autosave_hook_dependencies();
  auto& hooks = caocao::native::autodll_autosave_hook_dependencies();
  hooks.memory = {first.data(), second.data()};
  caocao::native::set_native_image_mapped(true);
  mapped_trace.clear();
  const auto continuation =
      caocao::native::run_autodll_autosave_hook(false);
  const auto matched =
      continuation == caocao::native::AutoDllAutoSaveContinuation::
                          kPatchedPathTarget &&
      mapped_trace == "callback:8;" &&
      bytes_hex(first.data(), 0x10U) == "443322110aeeeeeeeeee0ceeeeeeeeee" &&
      bytes_hex(second.data(), 5U) == "443322120f";
  if (!matched) {
    std::cerr << "mapped autosave failed: continuation="
              << static_cast<int>(continuation) << " trace=" << mapped_trace
              << " first=" << bytes_hex(first.data(), 0x10U)
              << " second=" << bytes_hex(second.data(), 5U) << '\n';
  }

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_autosave_hook_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_state_is_wired()) return 1;
  using namespace autodll_autosave_hook_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 4U) return 3;
  if (run(vectors[0]).find("continuation=0 trace= first=eeee") == std::string::npos) return 4;
  if (run(vectors[1]).find("continuation=1 trace= first=eeee") == std::string::npos) return 5;
  if (run(vectors[2]).find("continuation=1 trace=callback:8:556677880beeeeeeeeee0deeeeeeeeee:566677880f; first=112233440aeeeeeeeeee0ceeeeeeeeee second=122233440e") == std::string::npos) return 6;
  if (run(vectors[3]).find("continuation=1 trace=callback:4294967295:2000000002eeeeeeeeee04eeeeeeeeee:6000000006; first=1000000001eeeeeeeeee03eeeeeeeeee second=5000000005") == std::string::npos) return 7;
  std::cout << "AutoDLL autosave hook tests passed\n";
  return 0;
}
