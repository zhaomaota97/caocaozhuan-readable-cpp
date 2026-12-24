#pragma once

#include <caocao/native/startup_io_handles.hpp>

#include <cstdint>

namespace caocao::native {

using RuntimeErrorStandardHandleEntry = std::uint32_t(__stdcall*)(
    std::uint32_t selector) noexcept;
using RuntimeErrorWriteEntry = std::int32_t(__stdcall*)(
    std::uint32_t handle, const char* bytes, std::uint32_t count,
    std::uint32_t* written, void* overlapped) noexcept;
using RuntimeErrorModuleNameEntry = std::uint32_t(__stdcall*)(
    std::uint32_t module, char* path, std::uint32_t capacity) noexcept;
using RuntimeErrorMessageBoxEntry = std::int32_t(__cdecl*)(
    const char* text, const char* caption, std::uint32_t type) noexcept;
using RuntimeErrorStderrEntry = const StartupIoHandle*(*)() noexcept;

struct RuntimeErrorReportDependencies {
  std::uint32_t* shutdown_mode;
  std::uint32_t* diagnostic_mode;
  RuntimeErrorStandardHandleEntry get_standard_handle;
  RuntimeErrorWriteEntry write_file;
  RuntimeErrorModuleNameEntry get_module_file_name;
  RuntimeErrorMessageBoxEntry message_box;
  RuntimeErrorStderrEntry standard_error_entry;
};

RuntimeErrorReportDependencies& runtime_error_report_dependencies() noexcept;
void reset_runtime_error_report_dependencies() noexcept;

// Look up a CRT runtime error identifier in the recovered 18-entry table. In
// direct diagnostic mode, write the table text to the inherited standard error
// handle (falling back to selector -12). Otherwise, identifiers other than 0xFC
// show a message box containing the executable path and table text; identifier
// 0xFC is intentionally silent in the graphical branch.
void __cdecl report_runtime_error(std::uint32_t identifier) noexcept;

}  // namespace caocao::native
