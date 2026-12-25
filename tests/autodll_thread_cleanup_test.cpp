#include "support/autodll_thread_cleanup_fixture.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <array>
#include <caocao/native/autodll_thread_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <string>

namespace {

int released_records = 0;
std::string mapped_trace;

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeFlsIndex = 0x10009068U;

void __cdecl record_free(void*) noexcept {
  ++released_records;
}

void __cdecl ignore_lock(int) noexcept {}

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

void* __stdcall mapped_get_value(std::uint32_t index) noexcept {
  mapped_trace += "get:" + std::to_string(index) + ';';
  return reinterpret_cast<void*>(std::uintptr_t{0x10004000U});
}

void __stdcall mapped_cleanup(void* data) noexcept {
  mapped_trace += data == reinterpret_cast<void*>(std::uintptr_t{0x10004000U})
                      ? "cleanup:value;"
                      : "cleanup:other;";
}

std::uint32_t __stdcall mapped_set_value(
    std::uint32_t index, void* value) noexcept {
  mapped_trace += "set:" + std::to_string(index) + ':' +
                  (value == nullptr ? "null;" : "other;");
  return 1U;
}

bool mapped_cleanup_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  write_mapped_value<std::int32_t>(kNativeFlsIndex, 7);
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  auto& hooks = caocao::native::autodll_thread_cleanup_dependencies();
  hooks.get_value = &mapped_get_value;
  hooks.cleanup = &mapped_cleanup;
  hooks.set_value = &mapped_set_value;
  caocao::native::set_native_image_mapped(true);

  mapped_trace.clear();
  caocao::native::cleanup_autodll_thread_data(nullptr);
  const auto matched =
      mapped_trace == "get:7;cleanup:value;set:7:null;" &&
      read_mapped_value<std::int32_t>(kNativeFlsIndex) == 7;

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

bool production_cleanup_is_wired() {
  using namespace caocao::native;

  const auto index = ::FlsAlloc(nullptr);
  if (index == FLS_OUT_OF_INDEXES) return false;
  auto* const record = static_cast<AutoDllThreadRecord*>(
      std::calloc(1U, sizeof(AutoDllThreadRecord)));
  if (record == nullptr || ::FlsSetValue(index, record) == FALSE) {
    std::free(record);
    ::FlsFree(index);
    return false;
  }

  reset_autodll_thread_cleanup_dependencies();
  auto& cleanup = autodll_thread_cleanup_dependencies();
  std::int32_t cleanup_index = static_cast<std::int32_t>(index);
  cleanup.fls_index = &cleanup_index;

  reset_autodll_thread_record_release_dependencies();
  auto& release = autodll_thread_record_release_dependencies();
  release.free_memory = &record_free;
  release.lock = &ignore_lock;
  release.unlock = &ignore_lock;

  released_records = 0;
  cleanup_autodll_thread_data(record);
  const bool cleared = ::FlsGetValue(index) == nullptr;
  std::free(record);
  ::FlsFree(index);
  reset_autodll_thread_cleanup_dependencies();
  reset_autodll_thread_record_release_dependencies();
  return cleared && released_records != 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_cleanup_is_wired()) return 5;
  using namespace autodll_thread_cleanup_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 5U) return 3;
  const std::array<std::string, 5> expected = {
      "name=disabled trace= index=-1",
      "name=implicit-current trace=get:4;cleanup:implicit;set:4:null; index=4",
      "name=explicit-current trace=cleanup:explicit;set:9:null; index=9",
      "name=implicit-empty trace=get:2;cleanup:null;set:2:null; index=2",
      "name=disabled-explicit trace= index=-1",
  };
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual != expected[index]) {
      std::cerr << "vector " << vectors[index].name << "\nexpected: "
                << expected[index] << "\nactual:   " << actual << '\n';
      return 4;
    }
  }
  if (!production_cleanup_is_wired()) return 5;
  return 0;
}
