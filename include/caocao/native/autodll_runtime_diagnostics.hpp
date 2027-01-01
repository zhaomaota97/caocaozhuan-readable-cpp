#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct AutoDllExceptionRecord {
  std::uint32_t primary;
  std::uint32_t secondary;
  std::uint32_t payload;
};

static_assert(sizeof(AutoDllExceptionRecord) == 0x0cU);

struct AutoDllRuntimeThreadRecord {
  std::array<std::uint8_t, 0x54> opaque_prefix;
  AutoDllExceptionRecord* records;
  std::uint32_t exception_pointers;
  std::uint32_t floating_point_selector;
};

static_assert(offsetof(AutoDllRuntimeThreadRecord, records) == 0x54U);
static_assert(offsetof(AutoDllRuntimeThreadRecord, exception_pointers) == 0x58U);
static_assert(offsetof(AutoDllRuntimeThreadRecord,
                       floating_point_selector) == 0x5cU);

struct AutoDllRuntimeDiagnosticsState {
  std::uint32_t shutdown_mode;
  std::uint32_t diagnostic_mode;
  std::uint32_t heap_type;
  std::uint32_t runtime_version;
  std::uintptr_t cached_message_box;
  std::uintptr_t cached_get_active_window;
  std::uintptr_t cached_get_last_active_popup;
  std::uintptr_t cached_get_process_window_station;
  std::uintptr_t cached_get_user_object_information;
  std::uintptr_t security_handler;
  std::uint32_t registered_record_count;
  std::uint32_t floating_clear_first;
  std::uint32_t floating_clear_count;
};

using AutoDllDiagnosticsLoadLibraryEntry =
    std::uintptr_t(__stdcall*)(const char*) noexcept;
using AutoDllDiagnosticsGetProcAddressEntry =
    std::uintptr_t(__stdcall*)(std::uintptr_t, const char*) noexcept;
using AutoDllDiagnosticsGetActiveWindowDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
using AutoDllDiagnosticsGetLastActivePopupDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t, std::uintptr_t) noexcept;
using AutoDllDiagnosticsGetWindowStationDispatch =
    std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
using AutoDllDiagnosticsGetUserObjectInformationDispatch =
    int(__stdcall*)(std::uintptr_t, std::uintptr_t, int, void*,
                    std::uint32_t, std::uint32_t*) noexcept;
using AutoDllDiagnosticsMessageBoxDispatch = std::int32_t(__stdcall*)(
    std::uintptr_t, std::uintptr_t, const char*, const char*,
    std::uint32_t) noexcept;
using AutoDllDiagnosticsStandardHandleEntry =
    std::uint32_t(__stdcall*)(std::uint32_t) noexcept;
using AutoDllDiagnosticsWriteFileEntry = std::int32_t(__stdcall*)(
    std::uint32_t, const char*, std::uint32_t, std::uint32_t*,
    void*) noexcept;
using AutoDllDiagnosticsModuleNameEntry = std::uint32_t(__stdcall*)(
    std::uint32_t, char*, std::uint32_t) noexcept;
using AutoDllDiagnosticsMessageBoxEntry = std::int32_t(__cdecl*)(
    const char*, const char*, std::uint32_t) noexcept;
using AutoDllDiagnosticsExitEntry =
    void(__cdecl*)(std::uint32_t) noexcept;
using AutoDllDiagnosticsThreadRecordEntry =
    AutoDllRuntimeThreadRecord*(__cdecl*)() noexcept;
using AutoDllDiagnosticsUnhandledFilterEntry =
    std::int32_t(__stdcall*)(void*) noexcept;

struct AutoDllRuntimeDiagnosticsDependencies {
  AutoDllRuntimeDiagnosticsState* state;
  AutoDllDiagnosticsLoadLibraryEntry load_library;
  AutoDllDiagnosticsGetProcAddressEntry get_proc_address;
  AutoDllDiagnosticsGetActiveWindowDispatch get_active_window;
  AutoDllDiagnosticsGetLastActivePopupDispatch get_last_active_popup;
  AutoDllDiagnosticsGetWindowStationDispatch get_process_window_station;
  AutoDllDiagnosticsGetUserObjectInformationDispatch
      get_user_object_information;
  AutoDllDiagnosticsMessageBoxDispatch message_box_dispatch;
  AutoDllDiagnosticsStandardHandleEntry get_standard_handle;
  AutoDllDiagnosticsWriteFileEntry write_file;
  AutoDllDiagnosticsModuleNameEntry get_module_file_name;
  AutoDllDiagnosticsMessageBoxEntry message_box;
  AutoDllDiagnosticsExitEntry exit_process;
  AutoDllDiagnosticsThreadRecordEntry get_thread_record;
  AutoDllDiagnosticsUnhandledFilterEntry unhandled_exception_filter;
};

AutoDllRuntimeDiagnosticsDependencies&
autodll_runtime_diagnostics_dependencies() noexcept;
void reset_autodll_runtime_diagnostics_dependencies() noexcept;
std::uint32_t& autodll_shutdown_mode_fallback() noexcept;
std::uint32_t& autodll_diagnostic_mode_fallback() noexcept;

// Native entry 0x10004657. Resolve MessageBoxA lazily, select the currently
// active popup owner for an interactive window station, or add the native
// service-notification bit while preserving every caller-supplied type bit.
std::int32_t __cdecl show_autodll_crt_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept;

// Native entry 0x10002691. Unknown identifiers have no side effects. Diagnostic
// modes write the exact table bytes to inherited standard error; otherwise
// identifier 0xFC is suppressed and the remaining messages are displayed with
// the shipped path truncation and runtime-error framing.
void __cdecl write_autodll_runtime_message(
    std::uint32_t identifier) noexcept;

// Native entry 0x100058F3. Invoke the configured security handler and exit
// with code three, or compose and display the original buffer-overrun/unknown
// security diagnostic before exiting with the same code.
void __cdecl handle_autodll_security_error(
    std::uint32_t code, std::uint32_t argument) noexcept;

// Native entry 0x100023BD. Search the thread's fixed exception-record table,
// preserve payload sentinels 5 and 1, publish exception pointers at thread
// offset 0x58, and dispatch one-argument or floating-point callbacks with the
// native selector and cleanup order.
std::int32_t __cdecl filter_autodll_structured_exception(
    std::uint32_t exception_code, void* exception_pointers) noexcept;

// Native entry 0x10002206 iterates a zero-length runtime-check descriptor
// range, so the shipped function has no observable side effects.
void __cdecl initialize_autodll_runtime_checks() noexcept;

}  // namespace caocao::native
