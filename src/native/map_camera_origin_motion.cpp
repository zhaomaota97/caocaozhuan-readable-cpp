#include <caocao/native/map_camera_origin_motion.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <algorithm>
#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kCellPixels = 0x30U;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t pixel_origin_byte(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(
      signed_value(value) / static_cast<std::int32_t>(kCellPixels));
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void __fastcall default_prepare(void* object, void* unused_edx) noexcept {
  prepare_map_origin_motion(object, unused_edx);
}

void __fastcall default_move(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  move_map_camera(object, unused_edx, x, y, mode);
}

void __fastcall default_refresh(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  refresh_map_subregion(
      object, unused_edx, x, y, width, height);
}

std::uint32_t __cdecl default_wait() noexcept {
  return invoke_fixed_default_wait();
}

void __fastcall default_animate(
    void* object, void* unused_edx, std::uint32_t target_x,
    std::uint32_t target_y) noexcept {
  animate_map_origin(object, unused_edx, target_x, target_y);
}

constexpr MapCameraOriginMotionDependencies kDefaultDependencies = {
    &default_prepare,
    &default_move,
    &default_refresh,
    &default_wait,
    &default_animate,
};

MapCameraOriginMotionDependencies dependencies = kDefaultDependencies;

std::uint8_t movement_step(
    std::uint8_t current, std::uint8_t target) noexcept {
  if (current >= target) {
    return static_cast<std::uint8_t>(current - target);
  }
  return static_cast<std::uint8_t>(target - current);
}

std::uint8_t step_size(std::uint8_t difference) noexcept {
  return static_cast<std::uint8_t>(std::min<std::uint32_t>(
      4U, (static_cast<std::uint32_t>(difference) >> 2U) + 1U));
}

}  // namespace

MapCameraOriginMotionDependencies&
map_camera_origin_motion_dependencies() noexcept {
  return dependencies;
}

void reset_map_camera_origin_motion_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_map_origin_motion(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  auto* const bytes = static_cast<std::uint8_t*>(object);
  auto x = bytes[0x54U];
  auto y = bytes[0x55U];
  bytes[0x54U] = 0xFFU;
  bytes[0x55U] = 0xFFU;

  const auto state = bytes[0x61U];
  std::uint8_t extent = 1U;
  if (state != 0U && state <= 2U) {
    x = byte_saturating_subtract(x, 1U);
    y = byte_saturating_subtract(y, 1U);
    extent = 3U;
  } else if (state == 3U) {
    x = byte_saturating_subtract(x, 2U);
    y = byte_saturating_subtract(y, 2U);
    extent = 5U;
  }

  auto& hooks = map_camera_origin_motion_dependencies();
  if (x != 0xFFU && y != 0xFFU) {
    hooks.refresh_campaign_transition_tile_dependencies(object, nullptr, x, y, extent, extent);
  }
  (void)hooks.wait_map_camera_origin_motion_dependencies();
}

void __fastcall animate_map_origin(
    void* object, void* unused_edx, std::uint32_t target_x,
    std::uint32_t target_y) noexcept {
  (void)unused_edx;
  auto x = pixel_origin_byte(field_u32_handle_window_size_message_slot_1(object));
  auto y = pixel_origin_byte(field_u32_handle_window_size_message_slot_2(object));
  const auto requested_x = static_cast<std::uint8_t>(target_x);
  const auto requested_y = static_cast<std::uint8_t>(target_y);
  auto& hooks = map_camera_origin_motion_dependencies();
  hooks.prepare_map_camera_origin_motion_dependencies(object, nullptr);

  while (x != requested_x || y != requested_y) {
    const auto x_step = step_size(movement_step(x, requested_x));
    const auto y_step = step_size(movement_step(y, requested_y));
    if (x < requested_x) x = static_cast<std::uint8_t>(x + x_step);
    if (requested_x < x) x = static_cast<std::uint8_t>(x - x_step);
    if (y < requested_y) y = static_cast<std::uint8_t>(y + y_step);
    if (requested_y < y) y = static_cast<std::uint8_t>(y - y_step);
    hooks.move(object, nullptr, x, y, 0U);
  }
}

void __fastcall recenter_map_origin(
    void* object, void* unused_edx) noexcept {
  const auto target_y = static_cast<std::uint32_t>(
      signed_value(load_u32(object, 0x4CU)) /
      static_cast<std::int32_t>(kCellPixels));
  const auto target_x = static_cast<std::uint32_t>(
      signed_value(load_u32(object, 0x48U)) /
      static_cast<std::int32_t>(kCellPixels));
  map_camera_origin_motion_dependencies().animate_map_camera_origin_motion_dependencies(
      object, unused_edx, target_x, target_y);
}

}  // namespace caocao::native
