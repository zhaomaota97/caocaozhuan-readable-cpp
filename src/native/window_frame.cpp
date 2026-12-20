#include <caocao/native/window_frame.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstring>

namespace caocao::native {
namespace {

WindowFrameDependencies dependencies = {
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_rectangle_47dbc3,
};

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_i32(void* object, std::size_t offset, std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t add_i32(std::int32_t first, std::int32_t second) noexcept {
  std::uint32_t value = static_cast<std::uint32_t>(first) +
                        static_cast<std::uint32_t>(second);
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

}  // namespace

WindowFrameDependencies& window_frame_dependencies() noexcept {
  return dependencies;
}

void reset_window_frame_dependencies() noexcept {
  dependencies = {
      &select_surface_draw_base_47cae3,
      &retain_render_frame_41e5db,
      &release_render_frame_41e5f6,
      &configure_selected_primary_surface_47d1f1,
      &draw_surface_rectangle_47dbc3,
  };
}

void __fastcall draw_window_tint_473ae5(
    void* object, void*, std::uint32_t mode) noexcept {
  auto& current = window_frame_dependencies();
  const auto x = load_i32(object, 0x00U);
  auto y = load_i32(object, 0x04U);
  const auto mode_byte = static_cast<std::uint8_t>(mode);
  if (mode_byte == 0U) {
    y = add_i32(y, static_cast<std::int32_t>(
                       progress_position_474290(object)));
  } else if (mode_byte > 2U && mode_byte < 5U) {
    y = add_i32(add_i32(y, -0x10), load_i32(object, 0x08U));
  }

  current.select_surface(0);
  current.retain_frame();
  current.configure_surface(4U, 0x12U, 0U);
  current.draw_rectangle(x, y, add_i32(x, 0x10), add_i32(y, 0x10), 0);
  current.configure_surface(4U, 0x1FU, 0U);
  current.draw_rectangle(add_i32(x, 2), add_i32(y, 2), add_i32(x, 0x10),
                         add_i32(y, 0x10), 0);
  current.configure_surface(4U, 0x18U, 0U);
  current.draw_rectangle(add_i32(x, 2), add_i32(y, 2), add_i32(x, 0x0E),
                         add_i32(y, 0x0E), 0);
  current.release_frame();
}

void __fastcall draw_window_edge_473bef(void* object, void*) noexcept {
  auto& current = window_frame_dependencies();
  const auto x = load_i32(object, 0x00U);
  const auto y = load_i32(object, 0x04U);
  current.select_surface(0);
  current.retain_frame();
  current.configure_surface(4U, 0x15U, 0U);
  current.draw_rectangle(
      x, add_i32(y, 0x10), add_i32(x, 0x10),
      add_i32(add_i32(y, -0x10), load_i32(object, 0x08U)), 0);
  current.release_frame();
}

void __fastcall refresh_window_thumb_473a5b(
    void* object, void*, std::int32_t position) noexcept {
  if (load_i32(object, 0x14U) == position) return;

  auto& current = window_frame_dependencies();
  current.select_surface(0);
  current.retain_frame();
  current.configure_surface(4U, 0x15U, 0U);
  const auto progress = static_cast<std::int32_t>(
      progress_position_474290(object));
  const auto x = load_i32(object, 0x00U);
  const auto y = load_i32(object, 0x04U);
  current.draw_rectangle(
      x, add_i32(y, progress), add_i32(x, 0x10),
      add_i32(add_i32(y, 0x10), progress), 0);
  current.release_frame();

  store_i32(object, 0x14U, position);
  draw_window_tint_473ae5(object, nullptr, 0U);
}

void __fastcall set_window_span_473a30(
    void* object, void*, std::int32_t width) noexcept {
  if (load_i32(object, 0x10U) == width) return;
  refresh_window_thumb_473a5b(object, nullptr, 0);
  store_i32(object, 0x10U, width);
}

void __fastcall redraw_window_frame_4736ec(void* object, void*) noexcept {
  draw_window_tint_473ae5(object, nullptr, 1U);
  draw_window_tint_473ae5(object, nullptr, 3U);
  draw_window_edge_473bef(object, nullptr);
  draw_window_tint_473ae5(object, nullptr, 0U);
}

}  // namespace caocao::native
