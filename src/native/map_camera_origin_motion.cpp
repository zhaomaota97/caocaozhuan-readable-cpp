#include <caocao/native/map_camera_origin_motion.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_passthrough_wrappers.hpp>

#include <algorithm>
#include <bit>
#include <cstdint>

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

void __fastcall default_prepare(void* object, void* unused_edx) noexcept {
  prepare_map_origin_motion_45461c(object, unused_edx);
}

void __fastcall default_move(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  move_map_camera_454b7e(object, unused_edx, x, y, mode);
}

void __fastcall default_refresh(
    void* object, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint8_t width, std::uint8_t height) noexcept {
  refresh_map_subregion_453b48(
      object, unused_edx, x, y, width, height);
}

std::uint32_t __cdecl default_wait() noexcept {
  return invoke_fixed_4b7518_476882();
}

constexpr MapCameraOriginMotionDependencies kDefaultDependencies = {
    &default_prepare,
    &default_move,
    &default_refresh,
    &default_wait,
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

void __fastcall prepare_map_origin_motion_45461c(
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
    x = byte_saturating_subtract_47fad0(x, 1U);
    y = byte_saturating_subtract_47fad0(y, 1U);
    extent = 3U;
  } else if (state == 3U) {
    x = byte_saturating_subtract_47fad0(x, 2U);
    y = byte_saturating_subtract_47fad0(y, 2U);
    extent = 5U;
  }

  auto& hooks = map_camera_origin_motion_dependencies();
  if (x != 0xFFU && y != 0xFFU) {
    hooks.refresh_453b48(object, nullptr, x, y, extent, extent);
  }
  (void)hooks.wait_476882();
}

void __fastcall animate_map_origin_454cef(
    void* object, void* unused_edx, std::uint32_t target_x,
    std::uint32_t target_y) noexcept {
  (void)unused_edx;
  auto x = pixel_origin_byte(field_u32_455da8(object));
  auto y = pixel_origin_byte(field_u32_455dcf(object));
  const auto requested_x = static_cast<std::uint8_t>(target_x);
  const auto requested_y = static_cast<std::uint8_t>(target_y);
  auto& hooks = map_camera_origin_motion_dependencies();
  hooks.prepare_45461c(object, nullptr);

  while (x != requested_x || y != requested_y) {
    const auto x_step = step_size(movement_step(x, requested_x));
    const auto y_step = step_size(movement_step(y, requested_y));
    if (x < requested_x) x = static_cast<std::uint8_t>(x + x_step);
    if (requested_x < x) x = static_cast<std::uint8_t>(x - x_step);
    if (y < requested_y) y = static_cast<std::uint8_t>(y + y_step);
    if (requested_y < y) y = static_cast<std::uint8_t>(y - y_step);
    hooks.move_454b7e(object, nullptr, x, y, 0U);
  }
}

}  // namespace caocao::native
