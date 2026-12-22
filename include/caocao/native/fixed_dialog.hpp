#pragma once

#include <cstdint>

namespace caocao::native {

using NativeErrorFormatEntry = int(__cdecl*)(
    char* destination, const char* format, const char* message) noexcept;
using NativeMessageBoxEntry = int(__stdcall*)(
    void* parent, const char* text, const char* caption,
    std::uint32_t flags) noexcept;
using NativeErrorAfterEntry = void(__cdecl*)() noexcept;

struct NativeErrorDependencies {
  NativeErrorFormatEntry format_message;
  NativeMessageBoxEntry message_box;
  NativeErrorAfterEntry after_message;
};

NativeErrorDependencies& native_error_dependencies() noexcept;
void reset_native_error_dependencies() noexcept;

// Format the supplied C string through the native
// "%s" pattern into a 128-byte stack buffer, show the fixed execution-error
// caption with flags 0x2030, and then invoke the native exit request.
void __cdecl show_execution_error(const char* message) noexcept;

// Initialize a 24-byte stack receiver, then open
// dialog resource 0x0153 with the caller's two value fields and final field.
// The native call leaves the second value argument in EDX when dispatching.
void __cdecl show_fixed_dialog(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;

// Forward the three fixed dialog fields to
// show_fixed_dialog with the current main game window as the parent.
void __cdecl show_main_window_dialog(
    std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;

// Initialize the fixed dialog receiver and open
// resource 0x0154, substituting the default text address when field 14 is null.
// The native function returns true exactly when the dialog result is 6.
bool __cdecl confirm_fixed_dialog(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;

// Forward the three fixed text/field arguments to
// confirm_fixed_dialog using the current main game window.
bool __cdecl show_exit_confirmation(
    std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept;

struct ProgramExitDependencies {
  bool(__cdecl* confirm)(std::uint32_t first, std::uint32_t second,
                         std::uint32_t third) noexcept;
  void(__cdecl* hide_auxiliary_windows)() noexcept;
  std::uint32_t(__cdecl* destroy_runtime)() noexcept;
};

ProgramExitDependencies& program_exit_dependencies() noexcept;
void reset_program_exit_dependencies() noexcept;

// When the program-exit state is zero, show the
// fixed exit confirmation; if accepted, hide the auxiliary windows and invoke
// the fixed runtime teardown path.
void __cdecl request_program_exit() noexcept;

}  // namespace caocao::native
