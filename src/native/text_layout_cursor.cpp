#include <caocao/native/text_layout_cursor.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

void store_u32_le(std::uint8_t* bytes, std::size_t offset,
                  std::uint32_t value) noexcept {
  for (unsigned shift = 0; shift != 32; shift += 8) {
    bytes[offset++] = static_cast<std::uint8_t>(value >> shift);
  }
}

alignas(TextLayoutCursor)
std::array<std::uint8_t, 0x4A> fixed_text_layout_state_492f38{};

// Precondition retained from the native object: right >= left, so the
// inclusive width is non-zero. A malformed range makes the original loop
// non-terminating; callers must not manufacture that invalid state.
[[nodiscard]] std::uint32_t wrap_x(const TextLayoutCursor& cursor,
                                  std::uint32_t x) noexcept {
  const std::uint32_t width = cursor.right - cursor.left + 1U;
  while (width <= x) {
    x -= width;
  }
  return x;
}

}  // namespace

void* initialize_text_layout_40eab7(void* object) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(object);
  store_u32_le(bytes, 0x04, 0);
  store_u32_le(bytes, 0x08, 0);
  store_u32_le(bytes, 0x0C, 0);
  store_u32_le(bytes, 0x10, 0x9F);
  store_u32_le(bytes, 0x14, 0);
  store_u32_le(bytes, 0x18, 0x3D8);
  store_u32_le(bytes, 0x1C, 8);
  store_u32_le(bytes, 0x20, 0);
  bytes[0x24] = 0x12;
  bytes[0x25] = 0;
  store_u32_le(bytes, 0x34, 0);
  store_u32_le(bytes, 0x38, 0);
  store_u32_le(bytes, 0x3C, 0);
  fill_u32_47fd13(bytes + 0x40, 10, 0);
  return object;
}

void initialize_fixed_text_layout_40e48a() noexcept {
  (void)initialize_text_layout_40eab7(fixed_text_layout_state_492f38.data());
}

void initialize_fixed_text_layout_40e480() noexcept {
  initialize_fixed_text_layout_40e48a();
}

std::array<std::uint8_t, 0x4A> fixed_text_layout_state_snapshot() noexcept {
  return fixed_text_layout_state_492f38;
}

TextLayoutCursor& fixed_text_layout_cursor_492f38() noexcept {
  return *reinterpret_cast<TextLayoutCursor*>(
      fixed_text_layout_state_492f38.data() + sizeof(std::uint32_t));
}

void set_differential_fixed_text_layout_value(
    std::uint32_t address, std::uint32_t value) noexcept {
  constexpr std::uint32_t base = 0x00492f38U;
  if (address < base ||
      address - base > fixed_text_layout_state_492f38.size() - sizeof(value)) {
    return;
  }
  std::memcpy(fixed_text_layout_state_492f38.data() + (address - base),
              &value, sizeof(value));
}

void set_text_surface_color_40ec84(
    TextSurfaceColorState& state, std::uint8_t color) noexcept {
  state.color = color;
  configure_selected_secondary_surface_47d239(
      state.surface_state, state.color, state.tail_color);
}

void set_text_surface_tail_color_40ecbc(
    TextSurfaceColorState& state, std::uint8_t tail_color) noexcept {
  state.tail_color = tail_color;
  configure_selected_secondary_surface_47d239(
      state.surface_state, state.color, state.tail_color);
}

void set_text_surface_state_40ed36(
    TextSurfaceColorState& state, std::uint8_t surface_state) noexcept {
  state.surface_state = surface_state;
  configure_selected_secondary_surface_47d239(
      state.surface_state, state.color, state.tail_color);
}

std::uint32_t write_signed_decimal_digits_40e499(
    std::uint8_t** cursor, std::int32_t value) noexcept {
  if (value < 10) {
    **cursor = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(value) + 0x30U);
    ++*cursor;
    return 1;
  }
  const std::int32_t quotient = value / 10;
  const std::int32_t remainder = value % 10;
  const auto count = write_signed_decimal_digits_40e499(cursor, quotient);
  (void)write_signed_decimal_digits_40e499(cursor, remainder);
  return count + 1U;
}

std::uint32_t write_unsigned_decimal_digits_40e501(
    std::uint8_t** cursor, std::uint32_t value) noexcept {
  if (value < 10U) {
    **cursor = static_cast<std::uint8_t>(value + 0x30U);
    ++*cursor;
    return 1;
  }
  const std::uint32_t quotient = value / 10U;
  const std::uint32_t remainder = value % 10U;
  const auto count = write_unsigned_decimal_digits_40e501(cursor, quotient);
  (void)write_unsigned_decimal_digits_40e501(cursor, remainder);
  return count + 1U;
}

void move_text_x(TextLayoutCursor& cursor, std::uint32_t x) noexcept {
  cursor.cursor_x = wrap_x(cursor, x) + cursor.left;
}

void move_text_y(TextLayoutCursor& cursor, std::uint32_t y) noexcept {
  const std::uint32_t candidate = y + cursor.top;
  cursor.cursor_y = candidate < cursor.bottom ? candidate : cursor.bottom;
}

void move_text_to(TextLayoutCursor& cursor, std::uint32_t x,
                  std::uint32_t y) noexcept {
  move_text_x(cursor, x);
  move_text_y(cursor, y);
}

void move_text_line_start_x(TextLayoutCursor& cursor,
                            std::uint32_t x) noexcept {
  cursor.line_start_x = wrap_x(cursor, x) + cursor.left;
}

void advance_text_line(TextLayoutCursor& cursor) noexcept {
  cursor.cursor_x = cursor.line_start_x;
  const std::uint32_t candidate =
      cursor.cursor_y + static_cast<std::uint32_t>(cursor.line_height);
  if (candidate <= cursor.bottom) {
    cursor.cursor_y = candidate;
  }
}

void set_text_shadow_index(TextLayoutCursor& cursor,
                           std::uint32_t index) noexcept {
  cursor.shadow_index = index;
}

void set_text_shadow_enabled(TextLayoutCursor& cursor,
                             std::uint32_t enabled) noexcept {
  cursor.shadow_enabled = enabled;
}

void set_text_render_mode(TextLayoutCursor& cursor,
                          std::uint32_t mode) noexcept {
  cursor.render_mode = mode;
}

void set_text_line_height(TextLayoutCursor& cursor,
                          std::uint32_t height) noexcept {
  if (height <= 0x3C8U) {
    cursor.line_height = static_cast<std::uint8_t>(height);
  }
}

void set_text_right_limit(TextLayoutCursor& cursor,
                          std::uint32_t right) noexcept {
  if (right < 0xA0U) {
    cursor.right = right;
  }
}

void reset_text_right_limit(TextLayoutCursor& cursor) noexcept {
  cursor.right = 0x9FU;
}

}  // namespace caocao::native
