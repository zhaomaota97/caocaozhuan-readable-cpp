#pragma once

#include <caocao/native/action_text_render.hpp>

#include <cstdint>

namespace caocao::native {

using ActionResourceGridPrepareEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* action_row) noexcept;
using ActionResourceGridSendEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionResourceGridFormatEntry = int(__cdecl*)(
    char* output, const char* format, ...) noexcept;
using ActionResourceGridDrawEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* action_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept;

struct ActionResourceGridDependencies {
  ActionResourceGridPrepareEntry prepare;
  ActionResourceGridSendEntry send_message;
  ActionResourceGridFormatEntry format;
  ActionResourceGridDrawEntry draw;
};

ActionResourceGridDependencies& action_resource_grid_dependencies() noexcept;
void reset_action_resource_grid_dependencies() noexcept;

// Native function 0x0041AA4D. Copy the row rectangle, invoke virtual slot
// +0x18 once, then render every item announced by the unsigned byte at object
// +0x14. Item status is read through message 0x1019 and selects draw flags
// 0x8024/0x8026/0x8025 for low bits 0/1/2. Message 0x101D supplies each item
// width. Kinds 0/1/2 format respectively a one-based row number, a positive
// row level or "--", and the fixed 50-byte text block at object +0x78.
void __fastcall render_action_resource_grid_41aa4d(
    void* object, void* unused_edx, void* action_row) noexcept;

}  // namespace caocao::native
