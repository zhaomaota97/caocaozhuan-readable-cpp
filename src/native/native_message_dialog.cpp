#include <caocao/native/native_message_dialog.hpp>

#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

// Exact ANSI bytes stored at 0x0048E894 and 0x0048E8AC respectively. Keeping
// separate arrays preserves the original pair of fixed caption objects.
constexpr char kErrorCaption[] =
    "\xC8\xFD\xB9\xFA\xD6\xBE\xB2\xDC\xB2\xD9\xB4\xAB"
    "\x20\xD6\xB4\xD0\xD0\xB4\xED\xCE\xF3";
constexpr char kConfirmationCaption[] =
    "\xC8\xFD\xB9\xFA\xD6\xBE\xB2\xDC\xB2\xD9\xB4\xAB"
    "\x20\xD6\xB4\xD0\xD0\xB4\xED\xCE\xF3";

int __cdecl system_format_message(char* destination, const char* format,
                                  va_list arguments) noexcept {
  return ::wvsprintfA(destination, format, arguments);
}

int __stdcall system_message_box(void* window, const char* text,
                                 const char* caption,
                                 std::uint32_t type) noexcept {
  return ::MessageBoxA(static_cast<HWND>(window), text, caption, type);
}

constexpr NativeMessageDialogDependencies kDefaultDependencies = {
    &system_format_message,
    &system_message_box,
};

NativeMessageDialogDependencies dependencies = kDefaultDependencies;

int format_and_show(const char* format, va_list arguments,
                    const char* caption, std::uint32_t type) noexcept {
  char buffer[0x80];
  auto& hooks = native_message_dialog_dependencies();
  (void)hooks.format_message(buffer, format, arguments);
  return hooks.message_box(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), buffer, caption,
      type);
}

}  // namespace

NativeMessageDialogDependencies&
native_message_dialog_dependencies() noexcept {
  return dependencies;
}

void reset_native_message_dialog_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl show_native_error_message_474bd7(
    const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  (void)format_and_show(format, arguments, kErrorCaption, 0x2030U);
  va_end(arguments);
}

bool __cdecl confirm_native_message_474c11(
    const char* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto result = format_and_show(
      format, arguments, kConfirmationCaption, 0x2035U);
  va_end(arguments);
  // The shipped 0x00474C11 compares MessageBoxA's result with the literal 4,
  // not with the IDYES constant (6). Preserve that native behavior exactly.
  return result == 4;
}

}  // namespace caocao::native
