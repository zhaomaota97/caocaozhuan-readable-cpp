#pragma once

#include <cstdarg>
#include <cstdint>

namespace caocao::native {

// The two native dialogs share a 128-byte stack buffer and forward the first
// variadic argument block to wvsprintfA before calling MessageBoxA.
struct NativeMessageDialogDependencies {
  int(__cdecl* format_message)(char* destination, const char* format,
                               va_list arguments) noexcept;
  int(__stdcall* message_box)(void* window, const char* text,
                              const char* caption,
                              std::uint32_t type) noexcept;
};

NativeMessageDialogDependencies& native_message_dialog_dependencies() noexcept;
void reset_native_message_dialog_dependencies() noexcept;

// Native function 0x00474BD7. Format into a 128-byte stack buffer and show an
// MB_ICONERROR message box with type 0x2030 for the main game window.
void __cdecl show_native_error_message_474bd7(
    const char* format, ...) noexcept;

// Native function 0x00474C11. Use the same formatting path and show the
// 0x2035 confirmation message box, returning true only for IDYES.
bool __cdecl confirm_native_message_474c11(
    const char* format, ...) noexcept;

}  // namespace caocao::native
