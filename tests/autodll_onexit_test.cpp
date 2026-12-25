#include "support/autodll_onexit_fixture.hpp"

#include <iostream>
#include <string>

#include <caocao/native/native_object_lifecycle.hpp>
#include <array>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeCursor = 0x1000A944U;
constexpr std::uintptr_t kNativeAllocation = 0x1000A948U;

std::uint32_t __cdecl mapped_memory_size(const void*) noexcept {
  return 0x20U;
}

void* __cdecl mapped_reallocate(void*, std::uint32_t) noexcept {
  return nullptr;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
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

  std::array<std::uint8_t, 0x40> allocation{};
  write_mapped_value<void*>(kNativeAllocation, allocation.data());
  write_mapped_value<void*>(kNativeCursor, allocation.data() + 4U);
  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_onexit_dependencies();
  auto& hooks = caocao::native::autodll_onexit_dependencies();
  hooks.memory_size = &mapped_memory_size;
  hooks.reallocate = &mapped_reallocate;

  const auto result = caocao::native::append_autodll_onexit_handler(
      0xDEADBEEFU);
  const auto written =
      *reinterpret_cast<std::uint32_t*>(allocation.data() + 4U);
  const auto* const cursor =
      *reinterpret_cast<void**>(kNativeCursor);
  const auto* const stored_allocation =
      *reinterpret_cast<void**>(kNativeAllocation);
  const bool matched = result == 0xDEADBEEFU &&
                       written == 0xDEADBEEFU &&
                       cursor == allocation.data() + 8U &&
                       stored_allocation == allocation.data();

  caocao::native::reset_autodll_onexit_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = autodll_onexit_test_support::load_vectors(argv[1]);
  if (vectors.size() != 12U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 12;
  }

  if (autodll_onexit_test_support::run(vectors[0]).find(
          "memory-size=allocation:00000008;write=allocation:deadbeef;"
          "state=allocation:00000004;result=deadbeef;") == std::string::npos) {
    return 13;
  }
  if (autodll_onexit_test_support::run(vectors[3]).find(
          "realloc=allocation:00000008:replacement-1;"
          "write=replacement-1+00000004:12345678;"
          "state=replacement-1:00000008;") ==
      std::string::npos) return 14;
  if (autodll_onexit_test_support::run(vectors[4]).find(
          "realloc=allocation:00000080:null;"
          "realloc=allocation:00000050:replacement-2;"
          "write=replacement-2+00000040:23456789;"
          "state=replacement-2:00000044;") ==
      std::string::npos) return 15;
  if (autodll_onexit_test_support::run(vectors[5]).find(
          "realloc=allocation:00000000:null;"
          "realloc=allocation:00000010:replacement-2;") == std::string::npos) {
    return 16;
  }
  if (autodll_onexit_test_support::run(vectors[7]).find(
          "realloc=allocation:00000080:null;"
          "realloc=allocation:00000050:null;write=none;"
          "state=allocation:00000040;result=00000000;") == std::string::npos) {
    return 17;
  }
  if (autodll_onexit_test_support::run(vectors[8]).find(
          "write=replacement-1+00000008:6789abcd;"
          "state=replacement-1:0000000c;") ==
      std::string::npos) return 18;
  if (!mapped_state_is_wired()) return 19;
  return 0;
}
