#pragma once

#include <cstdint>

namespace caocao::native {

struct ProcessStartupInformation {
  std::uint32_t size;
  char* reserved;
  char* desktop;
  char* title;
  std::uint32_t window_x;
  std::uint32_t window_y;
  std::uint32_t window_width;
  std::uint32_t window_height;
  std::uint32_t character_width;
  std::uint32_t character_height;
  std::uint32_t fill_attribute;
  std::uint32_t flags;
  std::uint16_t show_window;
  std::uint16_t reserved_count;
  std::uint8_t* reserved_data;
  void* standard_input;
  void* standard_output;
  void* standard_error;
};

struct ProcessVersionSnapshot {
  std::uint32_t major_version;
  std::uint32_t minor_version;
  std::uint32_t combined_version;
  std::uint32_t build_number;
};

using WindowsVersionEntry = std::uint32_t(__stdcall*)() noexcept;
using ProcessCommandLineEntry = char*(__stdcall*)() noexcept;
using ProcessStartupInformationEntry = void(__stdcall*)(
    ProcessStartupInformation* information) noexcept;
using ProcessModuleEntry = void*(__stdcall*)(const char* name) noexcept;
using StartupHeapEntry = std::uint32_t(__cdecl*)() noexcept;
using StartupInitializationEntry = void(__cdecl*)() noexcept;
using StartupEnvironmentEntry = char*(__cdecl*)() noexcept;
using StartupExitEntry = std::uint32_t(__cdecl*)(std::uint32_t code) noexcept;
using StartupMessageExitEntry = void(__cdecl*)(std::uint32_t message) noexcept;
using StartupLeadByteEntry = bool(__cdecl*)(
    std::uint32_t encoded_byte, std::uint32_t mask,
    std::uint32_t required_bits) noexcept;
using ProcessApplicationEntry = std::uint32_t(__stdcall*)(
    void* instance, std::uint32_t show_command,
    std::uint32_t command_tail, std::uint32_t startup_information) noexcept;

struct ProcessStartupDependencies {
  WindowsVersionEntry get_windows_version;
  ProcessCommandLineEntry get_command_line;
  ProcessStartupInformationEntry get_startup_information;
  ProcessModuleEntry get_module;
  StartupHeapEntry initialize_heap;
  StartupMessageExitEntry report_runtime_message;
  StartupInitializationEntry initialize_io_handles;
  StartupInitializationEntry initialize_code_page;
  StartupEnvironmentEntry convert_environment_strings;
  StartupExitEntry exit_with_status;
  StartupInitializationEntry initialize_command_line;
  StartupInitializationEntry build_environment_table;
  StartupInitializationEntry initialize_application;
  StartupLeadByteEntry test_lead_byte;
  ProcessApplicationEntry run_application;
  StartupExitEntry exit_after_exception;
};

ProcessStartupDependencies& process_startup_dependencies() noexcept;
void reset_process_startup_dependencies() noexcept;
ProcessVersionSnapshot process_version_snapshot() noexcept;
char* process_command_line() noexcept;

// Implements the native WinMain CRT entry. Cache the four GetVersion fields,
// initialize the private heap, startup handles and ANSI code page, then install
// the process command line and converted environment strings. Missing heap,
// command-line or environment results follow the native runtime-message paths.
// Initialize command-line tokens, the environment argument table and application
// initializers in native order, skip the executable token while honoring double
// quotes, byte tables and DBCS lead-byte pairs, obtain STARTUPINFOA and pass the
// remaining command line plus USESHOWWINDOW value into the main application.
// The function-level exception filter and unwind exit path preserve the native
// CRT contract. The returned dword is the main application result on success.
std::uint32_t __cdecl run_process_startup() noexcept;

}  // namespace caocao::native
