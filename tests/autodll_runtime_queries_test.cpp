#include "support/autodll_runtime_queries_fixture.hpp"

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
constexpr std::uintptr_t kNativeStartupMode = 0x1000A138U;
constexpr std::uintptr_t kNativeRuntimeVersion = 0x1000A144U;
constexpr std::uintptr_t kNativeRecordCount = 0x1000A5CCU;
constexpr std::uintptr_t kNativeRecords = 0x1000A5D0U;
constexpr std::uintptr_t kNativeExpectedCookie = 0x10009580U;

int cookie_failures = 0;

void __cdecl mapped_cookie_failure() noexcept {
  ++cookie_failures;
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

  std::array<caocao::native::AutoDllRuntimeRecord, 2> records{};
  records[0].base_address = 0x1000U;
  records[1].base_address = 0x2000U;
  std::array<std::uint8_t, 0x60> object{};
  object.fill(0xA5);

  write_mapped_value<std::uint32_t>(kNativeStartupMode, 2U);
  write_mapped_value<std::uint32_t>(kNativeRuntimeVersion, 5U);
  write_mapped_value<std::uint32_t>(kNativeRecordCount, 2U);
  write_mapped_value<caocao::native::AutoDllRuntimeRecord*>(
      kNativeRecords, records.data());
  write_mapped_value<std::uint32_t>(kNativeExpectedCookie, 0x12345678U);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_runtime_query_dependencies();
  caocao::native::autodll_runtime_query_dependencies()
      .report_cookie_failure = &mapped_cookie_failure;
  cookie_failures = 0;

  caocao::native::initialize_autodll_object(object.data());
  const bool mode_matched =
      caocao::native::select_autodll_startup_mode() == 1U;
  const bool object_matched =
      *reinterpret_cast<std::uint32_t*>(object.data() + 0x14) == 1U &&
      *reinterpret_cast<std::uint32_t*>(object.data() + 0x54) == 0x100090A0U &&
      object[0] == 0xA5U && object[0x58] == 0xA5U;
  const bool records_matched =
      caocao::native::find_autodll_containing_record(0x100FU) == &records[0] &&
      caocao::native::find_autodll_containing_record(0x101FFFU) == &records[1] &&
      caocao::native::find_autodll_containing_record(0x200000U) == nullptr;

  caocao::native::verify_autodll_security_cookie(
      reinterpret_cast<const void*>(0x12345678U));
  const bool cookie_match_was_silent = cookie_failures == 0;
  caocao::native::verify_autodll_security_cookie(
      reinterpret_cast<const void*>(0x87654321U));
  const bool cookie_mismatch_was_reported = cookie_failures == 1;

  caocao::native::reset_autodll_runtime_query_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return mode_matched && object_matched && records_matched &&
         cookie_match_was_silent && cookie_mismatch_was_reported;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_runtime_queries_test_support;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL runtime query tests passed\n";
  if (!mapped_state_is_wired()) return 1;
  return 0;
}
