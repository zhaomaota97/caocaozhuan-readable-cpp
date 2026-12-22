#include <caocao/native/map_region_center.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t low_byte(std::int32_t value) noexcept {
  return static_cast<std::uint8_t>(static_cast<std::uint32_t>(value));
}

void __fastcall default_set_fixed_origin(
    void* camera, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  (void)unused_edx;
  const auto origin_x = low_byte(
      signed_value(field_u32_default_width(camera)) / 0x30);
  const auto origin_y = low_byte(
      signed_value(field_u32_default_height(camera)) / 0x30);

  auto target_x = byte_saturating_subtract(
      x, static_cast<std::uint8_t>(origin_x / 2U));
  auto target_y = byte_saturating_subtract(
      y, static_cast<std::uint8_t>(origin_y / 2U));
  const auto dimensions = global_state_snapshot();
  if (static_cast<std::uint32_t>(dimensions.value_default_map_width) <
      static_cast<std::uint32_t>(target_x) + origin_x) {
    target_x = static_cast<std::uint8_t>(
        dimensions.value_default_map_width - origin_x);
  }
  if (static_cast<std::uint32_t>(dimensions.value_default_map_height) <
      static_cast<std::uint32_t>(target_y) + origin_y) {
    target_y = static_cast<std::uint8_t>(
        dimensions.value_default_map_height - origin_y);
  }

  auto current_x = low_byte(
      signed_value(field_u32_default_camera_x_slot_2(camera)) / 0x30);
  auto current_y = low_byte(
      signed_value(field_u32_default_camera_y_slot_2(camera)) / 0x30);
  const auto old_selected_x =
      static_cast<const std::uint8_t*>(camera)[0x54];
  const auto old_selected_y =
      static_cast<const std::uint8_t*>(camera)[0x55];
  static_cast<std::uint8_t*>(camera)[0x54] = 0xffU;
  static_cast<std::uint8_t*>(camera)[0x55] = 0xffU;
  auto refresh_x = old_selected_x;
  auto refresh_y = old_selected_y;
  auto refresh_width = std::uint8_t{1};
  auto refresh_height = std::uint8_t{1};
  const auto style = static_cast<const std::uint8_t*>(camera)[0x61];
  if (style != 0U && style < 3U) {
    refresh_x = byte_saturating_subtract(refresh_x, 1U);
    refresh_y = byte_saturating_subtract(refresh_y, 1U);
    refresh_width = 3U;
    refresh_height = 3U;
  } else if (style == 3U) {
    refresh_x = byte_saturating_subtract(refresh_x, 2U);
    refresh_y = byte_saturating_subtract(refresh_y, 2U);
    refresh_width = 5U;
    refresh_height = 5U;
  }
  if (refresh_x != 0xffU && refresh_y != 0xffU) {
    refresh_map_subregion(
        camera, nullptr, refresh_x, refresh_y, refresh_width,
        refresh_height);
  }
  (void)invoke_fixed_default_wait();

  while (current_x != target_x || current_y != target_y) {
    const auto delta_x = static_cast<std::uint8_t>(
        current_x < target_x ? target_x - current_x
                             : current_x - target_x);
    const auto delta_y = static_cast<std::uint8_t>(
        current_y < target_y ? target_y - current_y
                             : current_y - target_y);
    const auto step_x = static_cast<std::uint8_t>(
        (delta_x >> 2U) + 1U < 5U ? (delta_x >> 2U) + 1U : 4U);
    const auto step_y = static_cast<std::uint8_t>(
        (delta_y >> 2U) + 1U < 5U ? (delta_y >> 2U) + 1U : 4U);
    if (current_x < target_x) current_x += step_x;
    if (target_x < current_x) current_x -= step_x;
    if (current_y < target_y) current_y += step_y;
    if (target_y < current_y) current_y -= step_y;
    move_map_camera(camera, nullptr, current_x, current_y, 0U);
  }
}

std::uint32_t __fastcall default_read_camera_x(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_x_slot_2(camera);
}

std::uint32_t __fastcall default_read_camera_y(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_y_slot_2(camera);
}

void __fastcall default_initialize_checkerboard(
    void* camera, void*, std::uint32_t value) noexcept {
  initialize_primary_checkerboard(camera, value);
}

void __fastcall default_render_region(
    void* camera, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  map_camera_region_dependencies().render_region(
      camera, unused_edx, x, y, width, height);
}

void __fastcall default_set_deadline(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, unused_edx, amount);
}

void __cdecl default_wait() noexcept {
  wait_for_timing();
}

void __fastcall default_clear_checkerboard(
    void* camera, void*) noexcept {
  set_byte_ff_default_clear_checkerboard(camera);
}

constexpr MapRegionCenterDependencies kDefaultDependencies = {
    &default_set_fixed_origin,
    &default_read_camera_x,
    &default_read_camera_y,
    &default_initialize_checkerboard,
    &default_render_region,
    &default_set_deadline,
    &default_wait,
    &default_clear_checkerboard,
};

MapRegionCenterDependencies dependencies = kDefaultDependencies;

std::uint32_t load_u32(const std::uint8_t* bytes,
                       std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, bytes + offset, sizeof(value));
  return value;
}

std::uint8_t clamp_coordinate(std::uint8_t coordinate,
                              std::uint8_t dimension) noexcept {
  const auto limit = static_cast<std::int32_t>(dimension) - 1;
  return static_cast<std::int32_t>(coordinate) >= limit
      ? static_cast<std::uint8_t>(limit)
      : coordinate;
}

std::uint8_t centered_coordinate(std::uint8_t first,
                                 std::uint8_t last) noexcept {
  if (static_cast<std::uint32_t>(last) - first <= 2U) return first;
  const auto difference =
      static_cast<std::uint32_t>(last) - first;
  return static_cast<std::uint8_t>(
      first + difference / 2U + difference % 2U);
}

}  // namespace

MapRegionCenterDependencies& map_region_center_dependencies() noexcept {
  return dependencies;
}

void reset_map_region_center_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl center_fixed_map_region(
    std::uint32_t force) noexcept {
  auto* const state = fixed_condition_state();
  const auto flag = load_u32(state, 0x08U);
  auto x1 = state[0x0cU];
  auto y1 = state[0x0dU];
  auto x2 = state[0x0eU];
  auto y2 = state[0x0fU];
  if (flag == 0U && force == 0U) return;

  const auto dimensions = global_state_snapshot();
  x1 = clamp_coordinate(x1, dimensions.value_default_map_width);
  y1 = clamp_coordinate(y1, dimensions.value_default_map_height);
  x2 = clamp_coordinate(x2, dimensions.value_default_map_width);
  y2 = clamp_coordinate(y2, dimensions.value_default_map_height);
  if (x1 > x2 || y1 > y2) return;

  std::size_t camera_size = 0U;
  auto* const camera = differential_global_object_default_camera(camera_size);
  if (camera == nullptr || camera_size == 0U) return;
  auto& hooks = dependencies;
  hooks.set_fixed_origin(
      camera, nullptr, centered_coordinate(x1, x2),
      centered_coordinate(y1, y2));

  x1 = byte_saturating_subtract(
      x1, low_byte(signed_value(hooks.read_camera_x(camera, nullptr)) /
                   0x30));
  y1 = byte_saturating_subtract(
      y1, low_byte(signed_value(hooks.read_camera_y(camera, nullptr)) /
                   0x30));
  x2 = byte_saturating_subtract(
      x2, low_byte(signed_value(hooks.read_camera_x(camera, nullptr)) /
                   0x30));
  y2 = byte_saturating_subtract(
      y2, low_byte(signed_value(hooks.read_camera_y(camera, nullptr)) /
                   0x30));
  const auto width = static_cast<std::uint32_t>(x2) - x1 + 1U;
  const auto height = static_cast<std::uint32_t>(y2) - y1 + 1U;
  void* const deadline = timing_deadline_object();
  for (std::uint8_t iteration = 0U; iteration < 3U; ++iteration) {
    hooks.initialize_checkerboard(camera, nullptr, 0x28U);
    hooks.render_region(camera, nullptr, x1, y1, width, height);
    hooks.set_deadline(deadline, nullptr, 10U);
    hooks.wait();
    hooks.clear_checkerboard(camera, nullptr);
    hooks.render_region(camera, nullptr, x1, y1, width, height);
    hooks.set_deadline(deadline, nullptr, 10U);
    hooks.wait();
  }
}

}  // namespace caocao::native
