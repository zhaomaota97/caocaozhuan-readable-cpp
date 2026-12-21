#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/window_state.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace caocao::native {

namespace {

constexpr std::size_t kWindowLayoutObjectSize4b4250 = 0x1b90U;
std::array<std::uint8_t, kWindowLayoutObjectSize4b4250>
    window_rectangle_4b4250{};
std::uint32_t window_width_48e858 = 0x280U;
std::uint32_t window_height_48e85c = 0x1e0U;
std::uint32_t game_window_4b6a68 = 0;
NativeWindowRectangle window_rectangle_4b7548{};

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

std::int32_t wrapping_add(std::int32_t left,
                          std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) +
                      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(std::int32_t left,
                               std::int32_t right) noexcept {
  return signed_value(static_cast<std::uint32_t>(left) -
                      static_cast<std::uint32_t>(right));
}

std::int32_t clamp_minimum(std::int32_t value,
                           std::int32_t minimum) noexcept {
  return value < minimum ? minimum : value;
}

std::int32_t signed_minimum(std::int32_t first,
                            std::int32_t second) noexcept {
  return first < second ? first : second;
}

std::int32_t grid_floor(std::int32_t value) noexcept {
  return signed_value(static_cast<std::uint32_t>((value / 0x30) * 0x30));
}

std::int32_t centered_offset(std::int32_t available,
                             std::int32_t adjusted_start,
                             std::int32_t adjusted_end) noexcept {
  const auto difference = wrapping_add(
      wrapping_subtract(available, adjusted_end), adjusted_start);
  return difference / 2;
}

}  // namespace

void set_window_layout_state(const WindowLayoutSnapshot& state) noexcept {
  std::copy(state.rectangle_4b4250.begin(), state.rectangle_4b4250.end(),
            window_rectangle_4b4250.begin());
  window_width_48e858 = state.width_48e858;
  window_height_48e85c = state.height_48e85c;
  game_window_4b6a68 = state.game_window_4b6a68;
  set_active_window_handle_4b6a8c(state.size_window_4b6a8c);
  window_rectangle_4b7548 = {
      state.rectangle_4b7548.left, state.rectangle_4b7548.top,
      state.rectangle_4b7548.right, state.rectangle_4b7548.bottom};
}

WindowLayoutSnapshot window_layout_snapshot() noexcept {
  WindowLayoutSnapshot result{};
  std::copy_n(window_rectangle_4b4250.begin(), 0x54U,
              result.rectangle_4b4250.begin());
  result.width_48e858 = window_width_48e858;
  result.height_48e85c = window_height_48e85c;
  result.game_window_4b6a68 = game_window_4b6a68;
  result.size_window_4b6a8c =
      static_cast<std::uint32_t>(active_window_handle_4b6a8c());
  result.rectangle_4b7548 = {
      window_rectangle_4b7548.left, window_rectangle_4b7548.top,
      window_rectangle_4b7548.right, window_rectangle_4b7548.bottom};
  return result;
}

void* window_layout_object_4b4250() noexcept {
  return window_rectangle_4b4250.data();
}

void set_window_layout_origin_47b739(std::int32_t x,
                                     std::int32_t y) noexcept {
  auto* rectangle = window_rectangle_4b4250.data();
  store_u32_455f3f(rectangle, static_cast<std::uint32_t>(x));
  store_u32_455f66(rectangle, static_cast<std::uint32_t>(y));
}

NativeWindowRectangle* window_frame_bounds_47b75a(
    NativeWindowRectangle* output) noexcept {
  const auto first_metric = get_get_system_metrics_entry()(0x37);
  const auto second_metric = get_get_system_metrics_entry()(4);
  const auto frame_extra = wrapping_add(
      wrapping_add(first_metric, second_metric),
      signed_value(field_u32_451a60(window_rectangle_4b4250.data())));

  NativeWindowRectangle work_area{};
  get_system_parameters_info_entry()(0x30, 0, &work_area, 0);

  const auto work_width = wrapping_subtract(work_area.right, work_area.left);
  const auto work_height = wrapping_subtract(work_area.bottom, work_area.top);
  const auto horizontal_limit = clamp_minimum(work_width, 0x280);
  const auto vertical_limit = clamp_minimum(work_height, 0x1e0);

  const auto configured_width = signed_value(
      field_u32_455f2e(window_rectangle_4b4250.data()));
  const auto configured_height = signed_value(
      field_u32_455f55(window_rectangle_4b4250.data()));
  const auto layout_width = signed_minimum(
      signed_minimum(configured_width, horizontal_limit), 0x500);
  const auto layout_height = signed_minimum(
      signed_minimum(configured_height, vertical_limit), 0x400);

  const auto grid_width = signed_minimum(
      signed_value(field_u32_455f7c(window_rectangle_4b4250.data())),
      grid_floor(layout_width));
  const auto available_height = wrapping_subtract(layout_height, frame_extra);
  const auto grid_height = wrapping_add(
      frame_extra,
      signed_minimum(
          signed_value(field_u32_455fa3(window_rectangle_4b4250.data())),
          grid_floor(available_height)));

  NativeWindowRectangle adjusted{};
  adjusted.right = grid_width;
  adjusted.bottom = grid_height;
  get_adjust_window_rect_entry()(&adjusted, 0x023f0000U, 0);

  auto horizontal_offset = centered_offset(
      layout_width, adjusted.left, adjusted.right);
  auto vertical_offset = centered_offset(
      layout_height, adjusted.top, adjusted.bottom);
  if (horizontal_offset < 0) horizontal_offset = 0;
  if (vertical_offset < 0) vertical_offset = 0;

  output->left = wrapping_add(
      wrapping_add(work_area.left, adjusted.left), horizontal_offset);
  output->top = wrapping_add(work_area.top, vertical_offset);
  output->right = wrapping_add(
      wrapping_add(work_area.left, adjusted.right), horizontal_offset);
  output->bottom = wrapping_add(
      adjusted.bottom,
      wrapping_subtract(output->top, adjusted.top));
  return output;
}

NativeWindowRectangle* auxiliary_frame_bounds_47bac7(
    NativeWindowRectangle* output) noexcept {
  const auto first_metric = get_get_system_metrics_entry()(0x37);
  const auto second_metric = get_get_system_metrics_entry()(4);
  auto frame_extra = wrapping_add(
      wrapping_add(first_metric, second_metric),
      signed_value(field_u32_451a60(window_rectangle_4b4250.data())));
  const auto screen_height = get_get_system_metrics_entry()(1);
  const auto available_height = wrapping_subtract(screen_height, frame_extra);
  frame_extra = wrapping_add(
      frame_extra, signed_minimum(0x180, grid_floor(available_height)));

  NativeWindowRectangle adjusted{};
  adjusted.right = 0x270;
  adjusted.bottom = frame_extra;
  get_adjust_window_rect_entry()(&adjusted, 0x023f0000U, 0);
  if (output != nullptr) *output = adjusted;
  return output;
}

void restore_window_frame_47bb9f() noexcept {
  NativeWindowRectangle auxiliary{};
  auxiliary_frame_bounds_47bac7(&auxiliary);
  const auto game_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_4b6a68));
  const auto size_window = reinterpret_cast<void*>(
      active_window_handle_4b6a8c());
  if (get_is_iconic_entry()(game_window) != 0) {
    get_show_window_entry()(game_window, 9);
  }
  const auto width = wrapping_subtract(auxiliary.right, auxiliary.left);
  const auto message_height =
      wrapping_subtract(auxiliary.bottom, auxiliary.top);
  const auto window_height = wrapping_add(message_height, 1);
  get_set_window_position_entry()(
      game_window, nullptr, 0, 0, width, window_height, 0x62U);
  get_send_message_entry()(size_window, 5U, 0,
                          static_cast<std::intptr_t>(
                              static_cast<std::uint32_t>(
                                  low_word_pair(width, message_height))));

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

void maximize_game_window_47bc6b() noexcept {
  get_show_window_entry()(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(game_window_4b6a68)),
      3);
}

void set_game_window_border_47bc88(std::int32_t enabled) noexcept {
  const auto game_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_4b6a68));
  auto style = get_get_window_long_entry()(game_window, -16);
  if (enabled == 0) {
    style = static_cast<std::int32_t>(static_cast<std::uint32_t>(style) &
                                      0xfffcffffU);
  } else {
    style = static_cast<std::int32_t>(static_cast<std::uint32_t>(style) |
                                      0x00030000U);
  }
  get_set_window_long_entry()(game_window, -16, style);
  if (get_is_iconic_entry()(game_window) == 0) {
    get_window_geometry_rectangle_entry()(game_window,
                                          &window_rectangle_4b7548);
  }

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

void preserve_window_layout_extents_47bd6e() noexcept {
  auto* rectangle = window_rectangle_4b4250.data();
  store_u32_455ea3(rectangle, field_u32_455e44(rectangle));
  store_u32_455eca(rectangle, field_u32_455e6b(rectangle));
}

void* choose_window_placement_47bde5(void* window,
                                     void* placement) noexcept {
  auto* output = static_cast<std::int32_t*>(placement);
  if (field_u32_455d83(window_rectangle_4b4250.data()) == 0) {
    NativeWindowRectangle adjusted{};
    adjusted.right = static_cast<std::int32_t>(
        field_u32_455e44(window_rectangle_4b4250.data()) - 1U);
    adjusted.bottom = static_cast<std::int32_t>(
        field_u32_455e6b(window_rectangle_4b4250.data()) - 1U);
    const auto style = get_get_window_long_entry()(window, -16);
    get_adjust_window_rect_entry()(&adjusted, static_cast<std::uint32_t>(style),
                                   1);
    output[6] = wrapping_add(wrapping_subtract(adjusted.right, adjusted.left), 1);
    output[7] = wrapping_add(wrapping_subtract(adjusted.bottom, adjusted.top), 1);
    output[2] = output[6];
    output[3] = output[7];
    output[8] = output[2];
    output[9] = output[3];
    return placement;
  }

  NativeWindowRectangle bounds{};
  window_frame_bounds_47b75a(&bounds);
  NativeWindowRectangle auxiliary{};
  auxiliary_frame_bounds_47bac7(&auxiliary);

  output[6] = wrapping_subtract(auxiliary.right, auxiliary.left);
  output[7] = wrapping_add(
      wrapping_subtract(auxiliary.bottom, auxiliary.top), 1);
  output[2] = wrapping_subtract(bounds.right, bounds.left);
  output[3] = wrapping_add(wrapping_subtract(bounds.bottom, bounds.top), 1);
  output[4] = bounds.left;
  output[5] = bounds.top;
  output[8] = output[2];
  output[9] = output[3];
  return placement;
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
      reinterpret_cast<void*>(active_window_handle_4b6a8c()),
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
