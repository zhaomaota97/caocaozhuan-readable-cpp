#pragma once

#include <caocao/native/character_glyph.hpp>

#include <cstdint>

namespace caocao::native {

using ActionTextGlobalModeEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionTextGetColorEntry = std::uint32_t(__stdcall*)(
    void* device_context) noexcept;
using ActionTextVirtualQueryEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t argument) noexcept;
using ActionTextDrawEntry = void(__cdecl*)(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept;

struct ActionTextRenderDependencies {
  ActionTextGlobalModeEntry global_mode_is_one;
  ActionTextGetColorEntry get_text_color;
  ActionTextVirtualQueryEntry virtual_query;
  ActionTextDrawEntry draw_text;
};

ActionTextRenderDependencies& action_text_render_dependencies() noexcept;
void reset_action_text_render_dependencies() noexcept;

// Native function 0x00464D62. Select the action-list text shadow from the
// native global mode and virtual row query, then draw the text with count -1.
void __fastcall draw_action_text_464d62(
    void* owner, void* unused_edx, void* action_row, char* text,
    NativeTextRectangle* rectangle, std::uint32_t flags) noexcept;

}  // namespace caocao::native
