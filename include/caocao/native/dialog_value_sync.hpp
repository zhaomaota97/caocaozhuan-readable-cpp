#pragma once

#include <cstdint>

namespace caocao::native {

using DialogGetItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept;
using DialogSetItemIntEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using DialogGetWindowTextEntry = std::int32_t (__stdcall*)(
    void* window, char* text, std::int32_t capacity) noexcept;
using DialogSetWindowTextEntry = std::int32_t (__stdcall*)(
    void* window, const char* text) noexcept;
using DialogGetCaptureEntry = void* (__stdcall*)() noexcept;
using DialogReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;

struct DialogValueSyncDependencies {
  DialogGetItemIntEntry get_dialog_item_int;
  DialogSetItemIntEntry set_dialog_item_int;
  DialogGetWindowTextEntry get_window_text;
  DialogSetWindowTextEntry set_window_text;
  DialogGetCaptureEntry get_capture;
  DialogReleaseCaptureEntry release_capture;
};

DialogValueSyncDependencies& dialog_value_sync_dependencies() noexcept;
void reset_dialog_value_sync_dependencies() noexcept;

// Native function 0x00468E1A. Read and compare a dialog integer; write it only
// when the value differs or the successful-translation flag is zero.
std::int32_t __cdecl sync_dialog_uint_468e1a(
    void* dialog, std::int32_t control, std::uint32_t expected,
    std::int32_t signed_value) noexcept;

// Native function 0x00468E67. Compare the exact 64-byte-capacity window-text
// read, writing through SetWindowTextA only when length or content differs.
std::int32_t __cdecl sync_window_text_468e67(
    void* window, const std::uint8_t* text) noexcept;

// Native function 0x0046A72E. Increment object field 0x2C and release capture
// only when it is currently held by the window at object offset four.
void __fastcall increment_and_release_capture_46a72e(void* object) noexcept;

}  // namespace caocao::native
