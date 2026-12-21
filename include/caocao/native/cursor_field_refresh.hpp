#pragma once

#include <cstdint>

namespace caocao::native {

using CursorPollEntry = void(__fastcall*)(
    void* tracker, void* unused_edx) noexcept;
using CursorFieldEntry = std::uint32_t(__fastcall*)(
    const void* tracker, void* unused_edx) noexcept;

struct CursorFieldRefreshDependencies {
  CursorPollEntry poll;
  CursorFieldEntry x;
  CursorFieldEntry y;
};

CursorFieldRefreshDependencies&
cursor_field_refresh_dependencies() noexcept;
void reset_cursor_field_refresh_dependencies() noexcept;

// Native function 0x00453EA8. Poll fixed tracker 0x00497FB0, read its dword
// +0x18, store it at receiver +0x1B70, read dword +0x1C, then store it at
// receiver +0x1B74.
void __fastcall refresh_cursor_fields_453ea8(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
