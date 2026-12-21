#include <caocao/native/map_interaction_state.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_cursor_position.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kLeftMobileOffset = 0x03CU;
constexpr std::size_t kTopMobileOffset = 0x040U;
constexpr std::size_t kViewportWidthOffset = 0x014U;
constexpr std::size_t kViewportHeightOffset = 0x018U;
constexpr std::size_t kMouseXOffset = 0x1B70U;
constexpr std::size_t kMouseYOffset = 0x1B74U;

struct Rectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_multiply(
    std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) * static_cast<std::uint32_t>(right));
}

std::uintptr_t __fastcall default_initialize_pair(void* object) noexcept {
  return pointer_self_45f710(object);
}

const std::uint8_t* __fastcall default_update_cursor(void* object) noexcept {
  return update_map_cursor_position_454003(object);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::int32_t __stdcall default_get_client_rectangle(
    void* window, void* rectangle) noexcept {
  return get_get_client_rectangle_entry()(window, rectangle);
}

std::int32_t __cdecl default_cursor_hit_test() noexcept {
  return cursor_inside_game_windows_47c156();
}

void __cdecl default_update_cursor_style(std::int32_t style) noexcept {
  update_game_window_cursor_42b81b(style);
}

void* __stdcall default_get_active_window() noexcept {
  return get_get_active_window_entry()();
}

std::uint32_t __cdecl default_interaction_code() noexcept {
  return cursor_interaction_code_42c56b();
}

void __fastcall default_set_timing_deadline(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  set_timing_deadline_403340(timing, unused_edx, amount);
}

void __fastcall default_refresh_map_state(
    void* object, void* unused_edx) noexcept {
  refresh_map_state_453e32(object, unused_edx);
}

void __fastcall default_move_map_camera(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  move_map_camera_454b7e(object, unused_edx, x, y, mode);
}

void __cdecl default_wait_for_timing() noexcept {
  wait_for_timing_42c4e0();
}

constexpr MapInteractionStateDependencies kDefaultDependencies = {
    &default_initialize_pair,
    &default_update_cursor,
    &default_copy_coordinates,
    &default_get_client_rectangle,
    &default_cursor_hit_test,
    &default_update_cursor_style,
    &default_get_active_window,
    &default_interaction_code,
    &default_set_timing_deadline,
    &default_refresh_map_state,
    &default_move_map_camera,
    &default_wait_for_timing,
};

MapInteractionStateDependencies dependencies = kDefaultDependencies;

}  // namespace

MapInteractionStateDependencies&
map_interaction_state_dependencies() noexcept {
  return dependencies;
}

void reset_map_interaction_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __fastcall update_map_interaction_state_454709(
    void* object, void* unused_edx) noexcept {
  auto& hooks = map_interaction_state_dependencies();
  std::array<std::uint8_t, 2> cursor{};
  (void)hooks.initialize_pair_45f710(cursor.data());
  const auto* const updated = hooks.update_cursor_454003(object);
  (void)hooks.copy_coordinates_4065a0(
      cursor.data(), unused_edx, updated);

  Rectangle client{};
  const auto game_window = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(game_window_handle_4b6a68()));
  (void)hooks.get_client_rectangle(game_window, &client);

  if (hooks.cursor_hit_test_47c156() != 0) {
    hooks.update_cursor_style_42b81b(0x0CU);
    return 0;
  }

  const auto mouse_x = load_i32(object, kMouseXOffset);
  const auto mouse_y = load_i32(object, kMouseYOffset);
  const auto mobile_left = load_i32(object, kLeftMobileOffset);
  const auto mobile_top = load_i32(object, kTopMobileOffset);
  const auto viewport_width = load_i32(object, kViewportWidthOffset);
  const auto viewport_height = load_i32(object, kViewportHeightOffset);

  if (client.left < mouse_x && mouse_x < client.right &&
      mouse_y >= 4 && mouse_y < mobile_top) {
    hooks.update_cursor_style_42b81b(0x0CU);
    return 0;
  }

  if (game_window != hooks.get_active_window()) return 0;

  const auto map = global_state_snapshot();
  const auto map_pixel_width =
      static_cast<std::int32_t>(map.value_4b422c) * 0x30;
  const auto map_pixel_height =
      static_cast<std::int32_t>(map.value_4b422d) * 0x30;

  std::uint8_t horizontal = 0;
  std::uint8_t vertical = 0;
  if (mobile_left <= mouse_x &&
      mouse_x < wrapping_add(mobile_left, 0x30) &&
      mobile_top <= mouse_y &&
      mouse_y < wrapping_add(mobile_top, viewport_height) &&
      load_i32(object, 0x04U) > 0) {
    horizontal = 6;
  }
  if (mobile_top <= mouse_y &&
      mouse_y < wrapping_add(mobile_top, 0x30) &&
      mobile_left <= mouse_x &&
      mouse_x < wrapping_add(mobile_left, viewport_width) &&
      load_i32(object, 0x08U) > 0) {
    vertical = 4;
  }
  if (wrapping_add(wrapping_subtract(mobile_left, 0x30), viewport_width) <= mouse_x &&
      mouse_x < wrapping_add(mobile_left, viewport_width) &&
      mobile_top <= mouse_y &&
      mouse_y < wrapping_add(mobile_top, viewport_height) &&
      load_i32(object, 0x04U) <
          wrapping_subtract(map_pixel_width, viewport_width)) {
    horizontal = 2;
  }
  if (wrapping_add(wrapping_subtract(mobile_top, 0x30), viewport_height) <= mouse_y &&
      mouse_y < wrapping_add(mobile_top, viewport_height) &&
      mobile_left <= mouse_x &&
      mouse_x < wrapping_add(mobile_left, viewport_width) &&
      load_i32(object, 0x08U) <
          wrapping_subtract(map_pixel_height, viewport_height)) {
    vertical = 8;
  }

  std::uint8_t edge_state = 0;
  if (horizontal == 0) {
    edge_state = vertical;
  } else if (vertical == 0) {
    edge_state = horizontal;
  } else if (vertical == 8 && horizontal == 2) {
    edge_state = 9;
  } else {
    edge_state = static_cast<std::uint8_t>(
        (static_cast<std::uint32_t>(horizontal) + vertical) / 2U);
  }

  hooks.update_cursor_style_42b81b(edge_state);
  set_map_selection_edge_state_4b4234(edge_state);

  auto camera_x = load_i32(object, 0x04U) / 0x30;
  auto camera_y = load_i32(object, 0x08U) / 0x30;
  const auto step = hooks.interaction_code_42c56b() == 1U ? 8 : 1;
  if (edge_state != 0) {
    if (horizontal == 2) {
      camera_x = wrapping_add(camera_x, step);
      const auto limit = wrapping_subtract(
          static_cast<std::int32_t>(map.value_4b422c),
          viewport_width / 0x30);
      if (camera_x > limit) camera_x = limit;
    } else if (horizontal == 6) {
      camera_x = wrapping_subtract(camera_x, step);
      if (camera_x < 0) camera_x = 0;
    }

    if (vertical == 8) {
      camera_y = wrapping_add(camera_y, step);
      const auto limit = wrapping_subtract(
          static_cast<std::int32_t>(map.value_4b422d),
          viewport_height / 0x30);
      if (camera_y > limit) camera_y = limit;
    } else if (vertical == 4) {
      camera_y = wrapping_subtract(camera_y, step);
      if (camera_y < 0) camera_y = 0;
    }

    hooks.set_timing_deadline_403340(
        timing_deadline_object_4b1b18(), nullptr, 2U);
    hooks.refresh_map_state_453e32(object, unused_edx);
    hooks.move_map_camera_454b7e(object, unused_edx, camera_x, camera_y, 0U);
    hooks.wait_for_timing_42c4e0();
    return 1;
  }

  return 0;
}

}  // namespace caocao::native
