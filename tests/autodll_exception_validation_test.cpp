#include "support/autodll_exception_validation_fixture.hpp"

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
constexpr std::uintptr_t kNativeCount = 0x1000A410U;
constexpr std::uintptr_t kNativePageBases = 0x1000A418U;
constexpr std::uintptr_t kNativeLock = 0x1000A458U;
constexpr std::uintptr_t kFunctionPage = 0x10001000U;

void __cdecl mapped_thread_context(
    caocao::native::AutoDllThreadContext* context) noexcept {
  context->exception_registration = nullptr;
  context->stack_limit = reinterpret_cast<void*>(0x70000000U);
  context->stack_base = reinterpret_cast<void*>(0x80000000U);
}

std::size_t __stdcall mapped_virtual_query(
    const void*, void* information, std::size_t size) noexcept {
  std::memset(information, 0, size);
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(information) + 0x18U) = 0x01000000U;
  return size;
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
  write_mapped_value<std::uint32_t>(kFunctionPage, 0xFFFFFFFFU);
  write_mapped_value<std::uint32_t>(kFunctionPage + 4U, 0U);

  std::array<std::uint32_t, 8> registration{};
  registration[2] = static_cast<std::uint32_t>(kFunctionPage);
  registration[3] = 0U;

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_exception_validation_dependencies();
  auto& hooks = caocao::native::autodll_exception_validation_dependencies();
  hooks.get_thread_context = &mapped_thread_context;
  hooks.virtual_query = &mapped_virtual_query;

  const auto result =
      caocao::native::validate_autodll_exception_registration(
          registration.data());
  const auto state = caocao::native::autodll_exception_validation_state();
  const bool matched =
      result == 1U && state.count == 1U &&
      state.page_bases[0] == static_cast<std::uint32_t>(kFunctionPage) &&
      state.lock == 0 &&
      *reinterpret_cast<std::uint32_t*>(kNativeCount) == 1U &&
      *reinterpret_cast<std::uint32_t*>(kNativePageBases) ==
          static_cast<std::uint32_t>(kFunctionPage) &&
      *reinterpret_cast<std::int32_t*>(kNativeLock) == 0;

  caocao::native::reset_autodll_exception_validation_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_exception_validation_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 15U) return 3;
  if (run(vectors[0]).find("trace= result=0") == std::string::npos) return 4;
  if (run(vectors[2]).find("trace=ctx; result=1") == std::string::npos) return 5;
  if (run(vectors[6]).find("trace=ctx; result=1 cache=0 count=1") ==
      std::string::npos) return 6;
  if (run(vectors[7]).find("trace=ctx;exchange;exchange; result=1 "
                           "cache=0,1000 count=2") == std::string::npos) return 7;
  if (run(vectors[11]).find("result=0 cache= count=0") == std::string::npos) {
    return 8;
  }
  if (run(vectors[13]).find("result=1 cache=0 count=1") ==
      std::string::npos) return 9;
  std::cout << "AutoDLL exception validation tests passed\n";
  if (!mapped_state_is_wired()) return 10;
  return 0;
}
