#include <caocao/native/dialog_text.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/timing_wait.hpp>

#include <array>

namespace caocao::native {
namespace {

std::uint32_t __cdecl default_interaction() noexcept {
  return cursor_interaction_code();
}

void __cdecl default_dialog_text_draw(
    std::uint32_t, std::int32_t, std::uint16_t text) noexcept {
  std::array<std::uint8_t, 3> characters{
      static_cast<std::uint8_t>(text & 0xffU),
      static_cast<std::uint8_t>(text >> 8U),
      0U,
  };
  constexpr std::array<std::uint8_t, 3> format{'%', 's', 0U};
  draw_formatted_text(&fixed_text_layout_cursor(), format.data(),
                      characters.data());
}

void __cdecl default_dialog_mode_action() noexcept {
  update_selected_game_menu_state_menu_state_slot_2();
}

DialogTextDependencies dependencies = {
    &default_interaction,
    &default_dialog_text_draw,
    &default_dialog_mode_action,
};

void wait_one_text_tick() noexcept {
  set_timing_deadline_default_set_deadline(
      timing_deadline_object(), nullptr, 1U);
  wait_for_timing();
}

void wait_six_text_ticks() noexcept {
  set_timing_deadline_default_set_deadline(
      timing_deadline_object(), nullptr, 6U);
  wait_for_timing();
}

}  // namespace

DialogTextDependencies& dialog_text_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_text_dependencies() noexcept {
  dependencies = {
      &default_interaction,
      &default_dialog_text_draw,
      &default_dialog_mode_action,
  };
}

std::uint32_t __cdecl set_dialog_action_word(
    std::uint16_t action) noexcept {
  write_global_word(action);
  if (read_global_byte_render_status_in_mode_two() == 2U) {
    dialog_text_dependencies().mode_action();
  }
  return 0U;
}

std::int32_t __cdecl render_dialog_text(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  const auto& current = dialog_text_dependencies();
  auto* cursor = text;
  std::uint32_t draw_x = x;
  std::int32_t count = 0;

  while (*cursor != 0x0AU && *cursor != 0U) {
    if (interactive != 0 && current.interaction() != 0U) {
      interactive = 0;
    }
    if (interactive != 0) wait_one_text_tick();

    const bool double_byte = extended_ascii_range(*cursor) != 0U;
    std::array<std::uint8_t, 2> unit{*cursor, 0U};
    if (double_byte) unit[1] = cursor[1];

    move_text_to(fixed_text_layout_cursor(), draw_x,
                 static_cast<std::uint32_t>(y));
    current.draw(draw_x, y,
                 static_cast<std::uint16_t>(unit[0] | (unit[1] << 8U)));

    if (!double_byte) {
      ++cursor;
      ++count;
      ++draw_x;
      continue;
    }

    const std::uint8_t first = unit[0];
    const std::uint8_t second = unit[1];
    cursor += 2;
    count += 2;
    draw_x += 2;

    if (interactive == 0 || first != 0xA1U || *cursor == 0U) continue;
    switch (second) {
      case 0x42U:
      case 0xA2U:
        wait_one_text_tick();
        break;
      case 0x43U:
      case 0x53U:
      case 0x54U:
        if (*cursor != 0xA3U || cursor[1] != 0xA9U) {
          wait_six_text_ticks();
        }
        break;
      case 0x7EU:
        wait_six_text_ticks();
        break;
      default:
        break;
    }
  }

  if (*cursor == 0x0AU) ++count;
  if (*cursor == 0x0DU) count += 2;
  return count;
}

}  // namespace caocao::native
