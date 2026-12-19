#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <bit>
#include <cstdint>

namespace caocao::native {

namespace {

std::array<std::uint8_t, 0x3C> window_rectangle_4b4250{};
std::uint32_t window_width_48e858 = 0x280U;
std::uint32_t window_height_48e85c = 0x1e0U;
std::uint32_t game_window_4b6a68 = 0;
std::uint32_t size_window_4b6a8c = 0;

constexpr std::array<char, 8> window_title_48e848{
    '\xc8', '\xfd', '\xb9', '\xfa', '\xd6', '\xbe', '\xb2', '\xdc'};
constexpr std::array<char, 5> window_title_tail_48e850{
    '\xb2', '\xd9', '\xb4', '\xab', '\0'};

std::uint32_t low_word_pair(std::int32_t first, std::int32_t second) noexcept {
  return static_cast<std::uint32_t>(first) |
         (static_cast<std::uint32_t>(second) << 8U);
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

}  // namespace

void set_window_layout_state(const WindowLayoutSnapshot& state) noexcept {
  window_rectangle_4b4250 = state.rectangle_4b4250;
  window_width_48e858 = state.width_48e858;
  window_height_48e85c = state.height_48e85c;
  game_window_4b6a68 = state.game_window_4b6a68;
  size_window_4b6a8c = state.size_window_4b6a8c;
}

WindowLayoutSnapshot window_layout_snapshot() noexcept {
  return {window_rectangle_4b4250, window_width_48e858,
          window_height_48e85c, game_window_4b6a68,
          size_window_4b6a8c};
}

void constrain_window_layout_47b410(std::int32_t x,
                                    std::int32_t y) noexcept {
  auto* rectangle = window_rectangle_4b4250.data();
  const auto left = static_cast<std::int32_t>((x / 0x30) * 0x30);
  const auto wrapped_y = std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(y) - 0x28U);
  const auto bottom = static_cast<std::int32_t>(
      (wrapped_y / 0x30) * 0x30 + 0x28);

  store_u32_455f3f(rectangle, static_cast<std::uint32_t>(left));
  store_u32_455ef1(rectangle, static_cast<std::uint32_t>(left));
  store_u32_455f8d(rectangle, static_cast<std::uint32_t>(left));
  store_u32_455f66(rectangle, static_cast<std::uint32_t>(bottom));
  store_u32_455f18(rectangle, static_cast<std::uint32_t>(bottom));
  store_u32_455fb4(rectangle, static_cast<std::uint32_t>(bottom));
  store_u32_455e07(rectangle, 0U);
  store_u32_455e2e(rectangle, 0U);
  store_u32_455d93(rectangle, 0U);
  store_u32_455e55(rectangle, window_width_48e858);

  const auto limited_bottom = signed_value(window_height_48e85c) < y
                                  ? window_height_48e85c
                                  : static_cast<std::uint32_t>(y);
  store_u32_455e7c(rectangle, limited_bottom - 0x28U);
}

void reset_window_layout_47b4f7() noexcept {
  const auto game_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_4b6a68));
  if (get_is_iconic_entry()(game_window) != 0) {
    get_show_window_entry()(game_window, 9);
  }
  if (get_is_zoomed_entry()(game_window) != 0) {
    get_send_message_entry()(game_window, 0x112U, 0xf120U, 0);
  }

  auto* rectangle = window_rectangle_4b4250.data();
  store_u32_455db9(rectangle, 0U);
  store_u32_455de0(rectangle, 0U);
  const auto initial_width = field_u32_455f2e(rectangle);
  store_u32_455ef1(
      rectangle, signed_value(window_width_48e858) < signed_value(initial_width)
                     ? window_width_48e858
                     : initial_width);
  const auto initial_height = field_u32_455f55(rectangle);
  store_u32_455f18(
      rectangle,
      signed_value(window_height_48e85c) < signed_value(initial_height)
          ? window_height_48e85c
          : initial_height);
  store_u32_455f8d(rectangle, window_width_48e858);
  store_u32_455fb4(rectangle, window_height_48e85c);
  store_u32_455e55(rectangle, window_width_48e858);
  store_u32_455e7c(rectangle, window_height_48e85c - 0x28U);
  store_u32_455d93(rectangle, 0U);

  const auto style = get_get_window_long_entry()(game_window, -16);
  get_set_window_long_entry()(game_window, -16,
                              (style & static_cast<std::int32_t>(0xffcaffffU)) |
                                  static_cast<std::int32_t>(0x00020000U));

  NativeWindowRectangle adjusted{};
  adjusted.right = field_u32_455ee0(rectangle) - 1U;
  adjusted.bottom = field_u32_455f07(rectangle) - 0x29U;
  get_adjust_window_rect_entry()(&adjusted, 0x023f0000U, 0);

  const auto outer_width = adjusted.right - adjusted.left + 1;
  const auto outer_height = adjusted.bottom - adjusted.top + 1;
  get_select_surface_draw_base_entry()(0);
  get_resize_game_window_entry()(outer_width, outer_height, 0U);

  calculate_selected_surface_clip_47d281(
      0, 0, static_cast<std::int32_t>(field_u32_455e44(rectangle)),
      static_cast<std::int32_t>(field_u32_455e6b(rectangle)));
  get_send_message_entry()(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(size_window_4b6a8c)),
      5U, 0,
      static_cast<std::intptr_t>(
          low_word_pair(outer_width, outer_height)));

  char title[13]{};
  for (std::size_t index = 0; index < window_title_48e848.size(); ++index) {
    title[index] = window_title_48e848[index];
  }
  for (std::size_t index = 0; index < window_title_tail_48e850.size(); ++index) {
    title[window_title_48e848.size() + index] =
        window_title_tail_48e850[index];
  }
  get_set_window_text_entry()(game_window, title);
  get_repaint_window_entry()(game_window);
}

}  // namespace caocao::native
