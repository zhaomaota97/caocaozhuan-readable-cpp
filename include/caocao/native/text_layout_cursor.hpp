#pragma once

#include <cstdint>

namespace caocao::native {

// State used by the native text layout routines around Ekd5.exe 0x0040EB54.
// Offsets are intentionally documented because native differential traces will
// eventually compare this object byte-for-byte with the original process.
struct TextLayoutCursor {
  // +0x04
  std::uint32_t cursor_x{0};
  // +0x08
  std::uint32_t cursor_y{0};
  // +0x0C
  std::uint32_t left{0};
  // +0x10 (inclusive)
  std::uint32_t right{0};
  // +0x14
  std::uint32_t top{0};
  // +0x18
  std::uint32_t bottom{0};
  // +0x1C
  std::uint32_t line_start_x{0};
  // +0x24
  std::uint8_t line_height{0};
};

// Native function 0x0040EB54. The original subtracts an unsigned inclusive
// width until the coordinate is smaller than that width, then adds the left
// bound with 32-bit wraparound.
void move_text_x(TextLayoutCursor& cursor, std::uint32_t x) noexcept;

// Native function 0x0040EB97. Both the addition and comparison are unsigned.
void move_text_y(TextLayoutCursor& cursor, std::uint32_t y) noexcept;

// Native function 0x0040EBD7. X is committed before Y.
void move_text_to(TextLayoutCursor& cursor, std::uint32_t x,
                  std::uint32_t y) noexcept;

// Native function 0x0040EBFC. Applies the horizontal wrapping rule to the
// saved start-of-line coordinate instead of the current coordinate.
void move_text_line_start_x(TextLayoutCursor& cursor,
                            std::uint32_t x) noexcept;

// Native function 0x0040EC3F. Commits the line-start X and advances Y by the
// unsigned byte at +0x24 only when the result does not exceed the bottom.
void advance_text_line(TextLayoutCursor& cursor) noexcept;

}  // namespace caocao::native
