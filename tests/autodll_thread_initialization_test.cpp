#include "support/autodll_thread_initialization_fixture.hpp"

#include <caocao/native/autodll_thread_cleanup.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#include <array>
#include <cstdint>
#include <cstring>

#include <windows.h>

#include <iostream>
#include <string>

namespace {

constexpr std::uintptr_t kMappedStateBase = 0x10000000U;
constexpr std::uintptr_t kMappedStateSize = 0x20000U;
constexpr std::uintptr_t kNativeFlsIndex = 0x10009068U;

std::array<std::uint8_t, 0x8C> mapped_record{};
std::uint32_t mapped_thread_id = 0;
bool mapped_terminated = false;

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

std::uint32_t __cdecl mapped_initialize_locks() noexcept {
  return 1U;
}

void __cdecl mapped_terminate_thread_state() noexcept {
  mapped_terminated = true;
}

std::uintptr_t __stdcall mapped_load_library(const char*) noexcept {
  return 0x400000U;
}

std::uint32_t __stdcall mapped_fls_alloc(
    caocao::native::AutoDllThreadCleanupEntry callback) noexcept {
  return callback == nullptr ? 0U : 5U;
}

void* __stdcall mapped_fls_get(std::uint32_t) noexcept {
  return mapped_record.data();
}

std::uint32_t __stdcall mapped_fls_set(
    std::uint32_t index, void* value) noexcept {
  return index == 5U && value == mapped_record.data() ? 1U : 0U;
}

void __stdcall mapped_fls_free(std::uint32_t) noexcept {}

std::uintptr_t __stdcall mapped_get_proc_address(
    std::uintptr_t, const char* name) noexcept {
  if (std::strcmp(name, "FlsAlloc") == 0) {
    return reinterpret_cast<std::uintptr_t>(&mapped_fls_alloc);
  }
  if (std::strcmp(name, "FlsGetValue") == 0) {
    return reinterpret_cast<std::uintptr_t>(&mapped_fls_get);
  }
  if (std::strcmp(name, "FlsSetValue") == 0) {
    return reinterpret_cast<std::uintptr_t>(&mapped_fls_set);
  }
  if (std::strcmp(name, "FlsFree") == 0) {
    return reinterpret_cast<std::uintptr_t>(&mapped_fls_free);
  }
  return 0;
}

void* __cdecl mapped_allocate_record(
    std::uint32_t count, std::uint32_t size) noexcept {
  if (count != 1U || size != 0x8CU) return nullptr;
  mapped_record.fill(0);
  return mapped_record.data();
}

std::uint32_t __stdcall mapped_get_current_thread_id() noexcept {
  return mapped_thread_id;
}

bool mapped_initialization_is_wired() {
  auto* const memory = ::VirtualAlloc(
      reinterpret_cast<void*>(kMappedStateBase), kMappedStateSize,
      MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
  if (memory != reinterpret_cast<void*>(kMappedStateBase)) {
    if (memory != nullptr) ::VirtualFree(memory, 0, MEM_RELEASE);
    return false;
  }
  std::memset(memory, 0, kMappedStateSize);
  write_mapped_value<std::int32_t>(kNativeFlsIndex, -1);
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  caocao::native::reset_autodll_thread_initialization_dependencies();
  auto& hooks =
      caocao::native::autodll_thread_initialization_dependencies();
  hooks.initialize_lock_table = &mapped_initialize_locks;
  hooks.terminate_thread_state = &mapped_terminate_thread_state;
  hooks.load_library = &mapped_load_library;
  hooks.get_proc_address = &mapped_get_proc_address;
  hooks.allocate_record = &mapped_allocate_record;
  hooks.get_current_thread_id = &mapped_get_current_thread_id;
  caocao::native::set_native_image_mapped(true);

  mapped_thread_id = 0x12345678U;
  mapped_terminated = false;
  const auto result = caocao::native::initialize_autodll_thread_runtime();
  const auto matched =
      result == 1U && !mapped_terminated &&
      read_mapped_value<std::int32_t>(kNativeFlsIndex) == 5 &&
      read_mapped_value<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x00U) ==
          mapped_thread_id &&
      read_mapped_value<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x04U) ==
          0xFFFFFFFFU &&
      read_mapped_value<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x14U) ==
          1U &&
      read_mapped_value<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x54U) ==
          0x100090A0U;
  if (!matched) {
    std::cerr << "mapped thread initialization failed: result=" << std::hex
              << result << " terminated=" << mapped_terminated << " index="
              << read_mapped_value<std::int32_t>(kNativeFlsIndex) << " rec0="
              << read_mapped_value<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(mapped_record.data())) << " rec4="
              << read_mapped_value<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 4U)
              << " rec14="
              << read_mapped_value<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x14U)
              << " rec54="
              << read_mapped_value<std::uint32_t>(
                     reinterpret_cast<std::uintptr_t>(mapped_record.data()) + 0x54U)
              << std::dec << '\n';
  }

  caocao::native::set_native_image_mapped(false);
  caocao::native::reset_autodll_thread_initialization_dependencies();
  caocao::native::reset_autodll_thread_cleanup_dependencies();
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  if (!mapped_initialization_is_wired()) return 1;
  using namespace autodll_thread_initialization_test_support;
  const auto vectors = load_vectors(argv[1]);
  if (vectors.size() != 7U) {
    std::cerr << "unexpected vector count: " << vectors.size() << '\n';
    return 3;
  }

  const auto lock_failure = run(vectors[0]);
  if (lock_failure.find("locks=00000000;result=00000000;") ==
          std::string::npos ||
      lock_failure.find("index=ffffffff;") == std::string::npos) {
    return 4;
  }

  const auto success = run(vectors[1]);
  if (success.find(
          "resolve=FlsAlloc:fls-alloc;resolve=FlsGetValue:fls-get;"
          "resolve=FlsSetValue:fls-set;resolve=FlsFree:fls-free;") ==
          std::string::npos ||
      success.find("fls-alloc:record-release;calloc=00000001:0000008c;"
                   "fls-set:00000005:record;thread-id;result=00000001;") ==
          std::string::npos) {
    return 5;
  }

  const auto fallback = run(vectors[2]);
  if (fallback.find("resolve=FlsGetValue:null;") == std::string::npos ||
      fallback.find("fls-free;tls-alloc;calloc=00000001:0000008c;"
                    "tls-set:00000006:record;") == std::string::npos ||
      fallback.find("slots=tls-alloc:tls-get:tls-set:tls-free;") ==
          std::string::npos) {
    return 6;
  }

  const auto module_missing = run(vectors[3]);
  if (module_missing.find("module=kernel32.dll:absent;fls-alloc:") ==
          std::string::npos ||
      module_missing.find("resolve=") != std::string::npos ||
      module_missing.find("result=00000001;index=00000007;") ==
          std::string::npos) {
    return 7;
  }

  if (run(vectors[4]).find(
          "fls-alloc:record-release;result=00000000;"
          "index=ffffffff;") == std::string::npos) {
    return 8;
  }
  if (run(vectors[5]).find(
          "calloc=00000001:0000008c;fls-free:00000009;"
          "result=00000000;") ==
      std::string::npos) {
    return 9;
  }
  if (run(vectors[6]).find(
          "fls-set:0000000a:record;fls-free:0000000a;"
          "result=00000000;") ==
      std::string::npos) {
    return 10;
  }

  run(vectors[1]);
  const auto& record = detail::record_storage;
  if (record[0x00] != 0x78 || record[0x01] != 0x56 ||
      record[0x02] != 0x34 || record[0x03] != 0x12 ||
      record[0x04] != 0xFF || record[0x07] != 0xFF ||
      record[0x14] != 0x01 || record[0x17] != 0x00 ||
      record[0x54] != 0xA0 || record[0x55] != 0x90 ||
      record[0x56] != 0x00 || record[0x57] != 0x10) {
    return 11;
  }
  for (std::size_t index = 0; index < record.size(); ++index) {
    if ((index >= 0x00 && index < 0x08) ||
        (index >= 0x14 && index < 0x18) ||
        (index >= 0x54 && index < 0x58)) {
      continue;
    }
    if (record[index] != 0) return 12;
  }
  caocao::native::reset_autodll_thread_initialization_dependencies();
  if (caocao::native::autodll_thread_initialization_dependencies()
          .record_release_callback == nullptr) {
    return 13;
  }
  const auto fallback_index =
      caocao::native::allocate_autodll_thread_local_storage(
          caocao::native::autodll_thread_initialization_dependencies()
              .record_release_callback);
  if (fallback_index == 0xFFFFFFFFU) return 14;
  if (::TlsFree(fallback_index) == 0) return 15;
  caocao::native::reset_autodll_thread_initialization_dependencies();
  return 0;
}
