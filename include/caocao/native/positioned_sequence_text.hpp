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

struct PositionedSequenceTextDependencies {
  PositionedSequenceTextSelectorEntry read_selector;
  PositionedSequenceTextCopyEntry copy_text;
  PositionedSequenceTextDrawEntry draw_text;
};

PositionedSequenceTextDependencies&
positioned_sequence_text_dependencies() noexcept;
void reset_positioned_sequence_text_dependencies() noexcept;

// Read selector-5 text, rejecting sentinel
// 0x80000000, then read three selector-0x26 words and reject every low-word
// 0x8000. Normalize each 0xFFFF word to zero, copy through the shared text-copy
// helper into a 0x404-byte buffer, and draw the fixed receiver through the
// recovered positioned-text renderer.
std::uint32_t __cdecl dispatch_positioned_sequence_text(
    void* command_stream) noexcept;

}  // namespace caocao::native
