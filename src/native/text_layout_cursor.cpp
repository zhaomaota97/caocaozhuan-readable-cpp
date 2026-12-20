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

std::uint32_t __fastcall unavailable_character_render(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept {
  return 0;
}

void __cdecl unavailable_parser_notice(std::uint32_t) noexcept {}

constexpr TextCharacterParserDependencies kDefaultParserDependencies = {
    &unavailable_character_render,
    &unavailable_parser_notice,
};

TextCharacterParserDependencies parser_dependencies =
    kDefaultParserDependencies;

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
      fixed_text_layout_state_492f38.data());
}

TextCharacterParserDependencies&
text_character_parser_dependencies() noexcept {
  return parser_dependencies;
}

void reset_text_character_parser_dependencies() noexcept {
  parser_dependencies = kDefaultParserDependencies;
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

std::uint32_t process_text_character_40edc0(
    TextLayoutCursor& cursor, std::uint8_t character,
    std::uint32_t render_mode) noexcept {
  std::uint32_t result = 0;
  switch (cursor.parser_state) {
    case 1:
      switch (character) {
        case 0x3DU: cursor.parser_state = 2; break;
        case 0x42U: cursor.parser_state = 8; break;
        case 0x43U: cursor.parser_state = 4; break;
        case 0x46U: cursor.parser_state = 9; break;
        case 0x47U: cursor.parser_state = 10; break;
        case 0x4DU: cursor.parser_state = 6; break;
        case 0x52U: cursor.parser_state = 5; break;
        case 0x57U:
          text_character_parser_dependencies().notice_w_42c540(1U);
          cursor.parser_state = 0;
          break;
        default: break;
      }
      return 0;

    case 2:
      move_text_y(cursor,
                  static_cast<std::uint32_t>(character) * 8U - 0x100U);
      cursor.parser_state = 3;
      return 0;

    case 3:
      move_text_x(cursor, static_cast<std::uint32_t>(character) - 0x20U);
      break;

    case 4:
    case 8:
    case 9: {
      std::uint8_t value = 0;
      if (ascii_digit_40fac0(character) != 0U) {
        value = static_cast<std::uint8_t>(character - 0x30U);
      } else {
        value = static_cast<std::uint8_t>(
            uppercase_ascii_40fb00(character) - 0x37U);
      }
      if (cursor.parser_state == 4U) {
        set_text_surface_color_40ec84(cursor.surface, value);
      } else if (cursor.parser_state == 8U) {
        set_text_surface_tail_color_40ecbc(cursor.surface, value);
      } else {
        set_text_shadow_index(cursor, value);
      }
      break;
    }

    case 5:
      move_text_line_start_x(
          cursor, static_cast<std::uint32_t>(character) - 0x20U);
      break;

    case 6:
      set_text_surface_state_40ed36(
          cursor.surface, static_cast<std::uint8_t>(character - 0x30U));
      break;

    case 10:
      set_text_shadow_enabled(
          cursor, static_cast<std::uint32_t>(character) - 0x30U);
      break;

    default: {
      std::uint32_t character_code = 0;
      if (cursor.pending_character != 0U) {
        character_code =
            static_cast<std::uint32_t>(cursor.pending_character) * 0x100U +
            character;
        cursor.pending_character = 0;
      } else {
        if (render_mode != 2U && character >= 0x80U &&
            character <= 0xFEU) {
          cursor.pending_character = character;
          return 0;
        }
        if (character == 0x1BU) {
          cursor.parser_state = 1;
          return 0;
        }
        if (character < 0x20U) {
          if (character == 0x0AU) {
            advance_text_line(cursor);
          } else if (character == 0x0DU) {
            cursor.cursor_x = cursor.line_start_x;
          }
          return 0;
        }
        character_code = character;
      }

      const bool narrow = character_code < 0x200U;
      const std::uint32_t maximum_x =
          narrow ? cursor.right : cursor.right - 1U;
      if (cursor.cursor_x > maximum_x &&
          (cursor.right == 0x9FU || character_code < 0x2122U ||
           character_code > 0x2125U)) {
        advance_text_line(cursor);
      }

      result = text_character_parser_dependencies().render_character_40f548(
          &cursor, nullptr, cursor.cursor_x, cursor.cursor_y,
          character_code, render_mode);

      if ((cursor.surface.surface_state & 0x20U) != 0U) {
        std::uint32_t advance = cursor.line_height;
        if ((cursor.surface.surface_state & 0xC0U) != 0U) advance += 0x10U;
        cursor.cursor_y += advance;
        if (cursor.cursor_y > cursor.bottom) cursor.cursor_y = 0;
      } else if (render_mode == 1U) {
        cursor.cursor_x += 4U;
      } else {
        const std::uint32_t width =
            (narrow ? 1U : 2U) *
            ((cursor.surface.surface_state & 0x40U) != 0U ? 2U : 1U);
        cursor.cursor_x += width;
      }
      return result;
    }
  }

  cursor.parser_state = 0;
  return 0;
}

}  // namespace caocao::native
