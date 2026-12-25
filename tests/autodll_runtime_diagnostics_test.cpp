#include "support/autodll_runtime_diagnostics_fixture.hpp"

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
constexpr std::uintptr_t kNativeShutdownMode = 0x1000A12CU;
constexpr std::uintptr_t kNativeDiagnosticMode = 0x1000A130U;
constexpr std::uintptr_t kNativeHeapType = 0x1000A138U;
constexpr std::uintptr_t kNativeRuntimeVersion = 0x1000A144U;
constexpr std::uintptr_t kNativeCachedMessageBox = 0x1000A45CU;
constexpr std::uintptr_t kNativeCachedGetActiveWindow = 0x1000A460U;
constexpr std::uintptr_t kNativeCachedGetLastActivePopup = 0x1000A464U;
constexpr std::uintptr_t kNativeCachedGetWindowStation = 0x1000A468U;
constexpr std::uintptr_t kNativeCachedGetUserObjectInformation =
    0x1000A46CU;
constexpr std::uintptr_t kNativeSecurityHandler = 0x1000A4ECU;
constexpr std::uintptr_t kNativeRegisteredRecordCount = 0x10009124U;
constexpr std::uintptr_t kNativeFloatingClearFirst = 0x10009118U;
constexpr std::uintptr_t kNativeFloatingClearCount = 0x1000911CU;

std::uint32_t dispatched_type = 0;
std::uint32_t dispatched_owner = 0;
std::uint32_t security_code = 0;
std::uint32_t security_argument = 0;
std::uint32_t exited_code = 0;
std::uint32_t context_selector = 0;
std::uint32_t context_value = 0;
std::uint32_t written_length = 0;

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

caocao::native::AutoDllRuntimeThreadRecord mapped_thread{};
caocao::native::AutoDllExceptionRecord mapped_records[10]{};

std::uintptr_t __stdcall mapped_load_library(const char*) noexcept {
  return 0x400000U;
}

std::uintptr_t __stdcall mapped_get_proc_address(
    std::uintptr_t, const char* name) noexcept {
  if (std::strcmp(name, "MessageBoxA") == 0) return 0x5000U;
  if (std::strcmp(name, "GetActiveWindow") == 0) return 0x5001U;
  if (std::strcmp(name, "GetLastActivePopup") == 0) return 0x5002U;
  if (std::strcmp(name, "GetUserObjectInformationA") == 0) return 0x5003U;
  if (std::strcmp(name, "GetProcessWindowStation") == 0) return 0x5004U;
  return 0;
}

std::uintptr_t __stdcall mapped_active_window(std::uintptr_t) noexcept {
  return 0;
}

std::uintptr_t __stdcall mapped_last_popup(
    std::uintptr_t, std::uintptr_t owner) noexcept {
  return owner;
}

std::uintptr_t __stdcall mapped_window_station(std::uintptr_t) noexcept {
  return 0x7000U;
}

int __stdcall mapped_user_object(
    std::uintptr_t, std::uintptr_t, int, void* information,
    std::uint32_t, std::uint32_t*) noexcept {
  std::memset(information, 0, 0x0CU);
  *reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(information) + 8U) = 1U;
  return 1;
}

std::int32_t __stdcall mapped_message_dispatch(
    std::uintptr_t, std::uintptr_t owner, const char*,
    const char*, std::uint32_t type) noexcept {
  dispatched_owner = static_cast<std::uint32_t>(owner);
  dispatched_type = type;
  return 77;
}

std::uint32_t __stdcall mapped_standard_handle(std::uint32_t) noexcept {
  return 0x8000U;
}

std::int32_t __stdcall mapped_write_file(
    std::uint32_t, const char*, std::uint32_t count, std::uint32_t* written,
    void*) noexcept {
  written_length = count;
  if (written != nullptr) *written = count;
  return 1;
}

std::uint32_t __stdcall mapped_module_name(
    std::uint32_t, char*, std::uint32_t) noexcept {
  return 0;
}

std::int32_t __cdecl mapped_message_box(
    const char*, const char*, std::uint32_t) noexcept {
  return 0;
}

void __cdecl mapped_exit_process(std::uint32_t code) noexcept {
  exited_code = code;
}

void __cdecl mapped_security_handler(
    std::uint32_t code, std::uint32_t argument) noexcept {
  security_code = code;
  security_argument = argument;
}

caocao::native::AutoDllRuntimeThreadRecord* __cdecl mapped_get_thread() noexcept {
  return &mapped_thread;
}

std::int32_t __stdcall mapped_unhandled(void*) noexcept {
  return 99;
}

std::uint32_t __cdecl mapped_context_handler(
    std::uint32_t selector, std::uint32_t value) noexcept {
  context_selector = selector;
  context_value = value;
  return 0;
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
  write_mapped_value<std::uint32_t>(kNativeShutdownMode, 1U);
  write_mapped_value<std::uint32_t>(kNativeDiagnosticMode, 1U);
  write_mapped_value<std::uint32_t>(kNativeHeapType, 2U);
  write_mapped_value<std::uint32_t>(kNativeRuntimeVersion, 4U);
  write_mapped_value<std::uintptr_t>(
      kNativeSecurityHandler,
      reinterpret_cast<std::uintptr_t>(&mapped_security_handler));
  write_mapped_value<std::uint32_t>(kNativeRegisteredRecordCount, 10U);
  write_mapped_value<std::uint32_t>(kNativeFloatingClearFirst, 1U);
  write_mapped_value<std::uint32_t>(kNativeFloatingClearCount, 2U);

  caocao::native::set_native_image_mapped(true);
  caocao::native::reset_autodll_runtime_diagnostics_dependencies();
  auto& hooks = caocao::native::autodll_runtime_diagnostics_dependencies();
  hooks.load_library = &mapped_load_library;
  hooks.get_proc_address = &mapped_get_proc_address;
  hooks.get_active_window = &mapped_active_window;
  hooks.get_last_active_popup = &mapped_last_popup;
  hooks.get_process_window_station = &mapped_window_station;
  hooks.get_user_object_information = &mapped_user_object;
  hooks.message_box_dispatch = &mapped_message_dispatch;
  hooks.get_standard_handle = &mapped_standard_handle;
  hooks.write_file = &mapped_write_file;
  hooks.get_module_file_name = &mapped_module_name;
  hooks.message_box = &mapped_message_box;
  hooks.exit_process = &mapped_exit_process;
  hooks.get_thread_record = &mapped_get_thread;
  hooks.unhandled_exception_filter = &mapped_unhandled;

  const auto box_result = caocao::native::show_autodll_crt_message_box(
      "runtime text", "runtime caption", 0x10U);
  bool matched = box_result == 77 && dispatched_owner == 0U &&
      dispatched_type == 0x10U &&
      read_mapped_value<std::uintptr_t>(kNativeCachedMessageBox) == 0x5000U &&
      read_mapped_value<std::uintptr_t>(kNativeCachedGetActiveWindow) ==
          0x5001U &&
      read_mapped_value<std::uintptr_t>(kNativeCachedGetLastActivePopup) ==
          0x5002U &&
      read_mapped_value<std::uintptr_t>(kNativeCachedGetWindowStation) ==
          0x5004U &&
      read_mapped_value<std::uintptr_t>(
          kNativeCachedGetUserObjectInformation) == 0x5003U;

  written_length = 0;
  caocao::native::write_autodll_runtime_message(0x02U);
  matched = matched && written_length != 0U;

  exited_code = 0;
  caocao::native::handle_autodll_security_error(7U, 9U);
  matched = matched && security_code == 7U && security_argument == 9U &&
      exited_code == 3U;

  std::memset(&mapped_thread, 0, sizeof(mapped_thread));
  std::memset(mapped_records, 0, sizeof(mapped_records));
  mapped_thread.records = mapped_records;
  mapped_thread.exception_pointers = 0x1234U;
  mapped_thread.floating_point_selector = 0x55U;
  mapped_records[0] = {
      0xc0000090U, 8U,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(
          &mapped_context_handler))};
  mapped_records[1].payload = 5U;
  mapped_records[2].payload = 1U;
  mapped_records[3].payload = 7U;
  const auto filter_result =
      caocao::native::filter_autodll_structured_exception(
          0xc0000090U, nullptr);
  matched = matched && filter_result == -1 && context_selector == 8U &&
      context_value == 0x81U && mapped_records[1].payload == 0U &&
      mapped_records[2].payload == 0U && mapped_records[3].payload == 7U &&
      mapped_thread.exception_pointers == 0x1234U &&
      mapped_thread.floating_point_selector == 0x55U;

  caocao::native::reset_autodll_runtime_diagnostics_dependencies();
  caocao::native::set_native_image_mapped(false);
  ::VirtualFree(memory, 0, MEM_RELEASE);
  return matched;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  using namespace autodll_runtime_diagnostics_test_support;
  if (!mapped_state_is_wired()) return 1;
  for (const auto& vector : load_vectors(argv[1])) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << '\n';
      std::cerr << "actual: " << actual << '\n';
      std::cerr << "expected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL runtime diagnostics tests passed\n";
  return 0;
}
