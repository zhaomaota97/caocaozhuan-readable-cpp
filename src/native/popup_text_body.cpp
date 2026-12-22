#include <caocao/native/popup_text_body.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <bit>

namespace caocao::native {
namespace {

void __cdecl move_fixed_text_cursor(
    TextLayoutCursor& cursor, std::uint32_t x,
    std::uint32_t y) noexcept {
  move_text_to(cursor, x, y);
}

void __cdecl set_fixed_text_color(
    TextSurfaceColorState& state, std::uint8_t color) noexcept {
  set_text_surface_color_40ec84(state, color);
}

void __cdecl set_fixed_text_tail_color(
    TextSurfaceColorState& state, std::uint8_t color) noexcept {
  set_text_surface_tail_color_40ecbc(state, color);
}

void __cdecl draw_fixed_formatted_text(
    void* cursor, const std::uint8_t* text) noexcept {
  draw_formatted_text_40faa0(cursor, text);
}

PopupTextBodyDependencies make_default_dependencies() noexcept {
  return {
      &select_surface_draw_base_47cae3,
      &set_selected_surface_mode_47d1ca,
      &retain_render_frame_41e5db,
      &move_fixed_text_cursor,
      &set_fixed_text_color,
      &set_fixed_text_tail_color,
      &draw_fixed_formatted_text,
      &fill_dialog_rectangle_41e6a3,
      &release_render_frame_41e5f6,
      0,
      0,
      0,
  };
}

PopupTextBodyDependencies dependencies = make_default_dependencies();

}  // namespace

PopupTextBodyDependencies& popup_text_body_dependencies() noexcept {
  return dependencies;
}

void reset_popup_text_body_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

std::int32_t __cdecl draw_popup_text_body(
    const std::uint8_t* text, std::int32_t text_length) noexcept {
  auto& current = popup_text_body_dependencies();
  current.select_surface(9);
  current.set_surface_mode(7U);
  current.retain_frame();

  auto& cursor = fixed_text_layout_cursor_492f38();
  current.move_text_cursor(cursor, 1U, 2U);
  current.set_text_color(cursor.surface, 0x1FU);
  current.set_text_tail_color(cursor.surface, 0x12U);
  current.draw_formatted_text(&cursor, text);

  const std::uint32_t wrapped_width =
      static_cast<std::uint32_t>(text_length) * 8U + 0x10U;
  const auto width = std::bit_cast<std::int32_t>(wrapped_width);
  current.fill_rectangle(
      current.frame_x_486870, current.frame_y_486874, width,
      current.frame_height_48687c, 1, 0x3AU);

  current.release_frame();
  current.select_surface(0);
  return width;
}

}  // namespace caocao::native
