#pragma once

#include <cstdint>

namespace caocao::native {

using DialogTextInteractionEntry = std::uint32_t (__cdecl*)() noexcept;
using DialogTextDrawEntry = void (__cdecl*)(
    std::uint32_t x, std::int32_t y, std::uint16_t text) noexcept;
using DialogTextModeActionEntry = void (__cdecl*)() noexcept;

struct DialogTextDependencies {
  DialogTextInteractionEntry interaction;
  DialogTextDrawEntry draw;
  DialogTextModeActionEntry mode_action;
};

DialogTextDependencies& dialog_text_dependencies() noexcept;
void reset_dialog_text_dependencies() noexcept;

// Native function 0x0042C858. Store the low 16 bits at the action object's
// +2 word (0x004B0772) and invoke the mode-two action hook. The native routine
// returns zero.
std::uint32_t __cdecl set_dialog_action_word_42c858(
    std::uint16_t action) noexcept;

// Native function 0x0042C8B0. Render one dialog fragment from a byte stream,
// stopping at either NUL or line feed. Interactive output polls the cursor
// state before each unit and applies the native control-code delays after a
// two-byte glyph when subsequent text remains.
std::int32_t __cdecl render_dialog_text_42c8b0(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept;

}  // namespace caocao::native
