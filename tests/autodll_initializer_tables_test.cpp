#include "support/autodll_initializer_tables_fixture.hpp"

#include <caocao/native/native_object_lifecycle.hpp>
#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeArgumentInitializer = 0x1000A950U;
constexpr std::uintptr_t kNativeFirstInitializers = 0x1000900CU;
constexpr std::uintptr_t kNativeSecondInitializers = 0x10009000U;

std::array<int, 7> calls{};
std::size_t call_count = 0;
std::uint32_t status_token = 0;

std::uint32_t __cdecl mapped_argument(std::uint32_t) noexcept {
  calls[call_count++] = 0;
  return 0xFFFFFFFFU;
}

template <std::size_t Slot>
std::uint32_t __cdecl mapped_first() noexcept {
  calls[call_count++] = static_cast<int>(Slot + 1);
  return 0U;
}

template <std::size_t Slot>
std::uint32_t __cdecl mapped_second() noexcept {
  calls[call_count++] = static_cast<int>(Slot + 4);
  return 0xFFFFFFFFU;
}

std::uint32_t __cdecl mapped_status(std::uint32_t token) noexcept {
  status_token = token;
  calls[call_count++] = 6;
  return 0xFFFFFFFFU;
}

template <typename T>
void write_mapped_value(std::uintptr_t address, T value) noexcept {
  *reinterpret_cast<T*>(address) = value;
}

bool mapped_tables_are_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);

  write_mapped_value<caocao::native::AutoDllArgumentInitializer>(
      kNativeArgumentInitializer, &mapped_argument);
  write_mapped_value<caocao::native::AutoDllInitializer>(
      kNativeFirstInitializers, &mapped_first<0>);
  write_mapped_value<caocao::native::AutoDllInitializer>(
      kNativeFirstInitializers + sizeof(void*), &mapped_first<1>);
  write_mapped_value<caocao::native::AutoDllInitializer>(
      kNativeFirstInitializers + 2U * sizeof(void*), &mapped_first<2>);
  write_mapped_value<caocao::native::AutoDllInitializer>(
      kNativeSecondInitializers, &mapped_second<0>);
  write_mapped_value<caocao::native::AutoDllInitializer>(
      kNativeSecondInitializers + sizeof(void*), &mapped_second<1>);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_initializer_table_dependencies();
  caocao::native::autodll_initializer_table_dependencies()
      .convert_exception_status = &mapped_status;
  calls.fill(-1);
  call_count = 0;
  status_token = 0;

  const auto result =
      caocao::native::run_autodll_initializer_tables(0x12345678U);
  const std::array<int, 7> expected = {0, 1, 2, 3, 6, 4, 5};
  const bool matched = result == 0U && call_count == expected.size() &&
                       calls == expected && status_token == 0x1000224AU;

  caocao::native::reset_autodll_initializer_table_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_initializer_tables_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL initializer table tests passed\n";
  if (!mapped_tables_are_wired()) return 1;
  return 0;
}
