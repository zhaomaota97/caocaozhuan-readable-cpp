#pragma once

#include <cstdint>

namespace caocao::native {

using PositionedSequenceTextSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using PositionedSequenceTextCopyEntry = std::uint8_t* (*)(
    std::uint8_t* output, const std::uint8_t* source) noexcept;
using PositionedSequenceTextDrawEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, const std::uint16_t* text,
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using PositionedSequenceTextSurfaceEntry = void (*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using PositionedSequenceTextLookupEntry = std::uint32_t (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using PositionedSequenceTextBitmapDrawEntry = void (*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using PositionedSequenceTextBitmapCaptureEntry = void (*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using PositionedSequenceTextMemoryCopyEntry = void (*)(
    const void* source, void* destination, std::uint32_t size) noexcept;
using PositionedSequenceTextTintEntry = void (*)(
    std::uint8_t* pixels, int width, int height,
    std::uint8_t shade) noexcept;
using PositionedSequenceTextDeadlineEntry = void (__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept;
using PositionedSequenceTextWaitEntry = void (*)() noexcept;
using PositionedSequenceTextCursorEntry = void (__fastcall*)(
    void* cursor, void* unused_edx) noexcept;
using PositionedSequenceTextByteEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t value) noexcept;
using PositionedSequenceTextWordReadEntry = std::uint16_t (__fastcall*)(
    const void* state, void* unused_edx) noexcept;
using PositionedSequenceTextModeReadEntry = std::uint8_t (__fastcall*)(
    const void* state, void* unused_edx) noexcept;
using PositionedSequenceTextRenderEntry = std::int32_t (*)(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept;
using PositionedSequenceTextHoldEntry = void (*)(
    std::int32_t iterations) noexcept;
using PositionedSequenceTextHoverEntry = void (*)() noexcept;

struct PositionedSequenceTextDependencies {
  PositionedSequenceTextSelectorEntry read_selector;
  PositionedSequenceTextCopyEntry copy_text;
  PositionedSequenceTextDrawEntry draw_text;
};

struct PositionedSequenceTextDrawDependencies {
  PositionedSequenceTextSurfaceEntry configure_surface;
  PositionedSequenceTextLookupEntry lookup;
  PositionedSequenceTextBitmapDrawEntry draw_bitmap;
  PositionedSequenceTextBitmapCaptureEntry capture_bitmap;
  PositionedSequenceTextMemoryCopyEntry copy_bytes;
  PositionedSequenceTextTintEntry tint;
  PositionedSequenceTextDeadlineEntry set_deadline;
  PositionedSequenceTextWaitEntry wait;
  PositionedSequenceTextCursorEntry show_cursor;
  PositionedSequenceTextByteEntry set_text_state;
  PositionedSequenceTextByteEntry set_shadow_enabled;
  PositionedSequenceTextByteEntry set_text_color;
  PositionedSequenceTextByteEntry set_text_tail_color;
  PositionedSequenceTextWordReadEntry read_unit_word;
  PositionedSequenceTextModeReadEntry read_action_mode;
  PositionedSequenceTextRenderEntry render_text;
  PositionedSequenceTextHoldEntry run_cursor_hold;
  PositionedSequenceTextHoverEntry begin_hover_wait;
};

PositionedSequenceTextDependencies&
positioned_sequence_text_dependencies() noexcept;
void reset_positioned_sequence_text_dependencies() noexcept;

PositionedSequenceTextDrawDependencies&
positioned_sequence_text_draw_dependencies() noexcept;
void reset_positioned_sequence_text_draw_dependencies() noexcept;

// Draw positioned sequence text at the fixed native text receiver. A pending
// five-frame surface transition is drained first; optional row advancement and
// wrapping are then applied before the native text renderer runs. The final
// interaction delay follows the fixed unit word bit 0x0800 and action-mode
// path exactly.
void __fastcall draw_positioned_sequence_text(
    void* receiver, void* unused_edx, const std::uint16_t* text,
    std::int32_t first, std::int32_t second,
    std::int32_t third) noexcept;

// Read selector-5 text, rejecting sentinel
// 0x80000000, then read three selector-0x26 words and reject every low-word
// 0x8000. Normalize each 0xFFFF word to zero, copy through the shared text-copy
// helper into a 0x404-byte buffer, and draw the fixed receiver through the
// recovered positioned-text renderer.
std::uint32_t __cdecl dispatch_positioned_sequence_text(
    void* command_stream) noexcept;

}  // namespace caocao::native
