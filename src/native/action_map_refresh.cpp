#include <caocao/native/action_map_refresh.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/map_region_render.hpp>

#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCamera = 0x004B4250U;

std::uint8_t __fastcall default_record_state(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

std::uint32_t __fastcall default_camera_x(
    const void* camera, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_x_slot_2(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_camera_y_slot_2(camera);
}

void __fastcall default_render(
    void* camera, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  render_map_region(camera, unused_edx, x, y, width, height);
}

constexpr ActionMapRefreshDependencies kDefaultDependencies = {
    &default_record_state,
    &default_camera_x,
    &default_camera_y,
    &default_render,
};

ActionMapRefreshDependencies dependencies = kDefaultDependencies;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t camera_relative(std::uint8_t coordinate,
                             std::uint32_t camera_value) noexcept {
  return static_cast<std::int32_t>(coordinate) -
      signed_value(camera_value) / 0x30;
}

}  // namespace

ActionMapRefreshDependencies& action_map_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_map_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_map(
    const void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = action_map_refresh_dependencies();
  if (hooks.record_state(record, nullptr) != 2U) return;

  auto* const camera = reinterpret_cast<void*>(kCamera);
  const auto y = camera_relative(
      static_cast<const std::uint8_t*>(record)[7],
      hooks.camera_y(camera, nullptr));
  const auto x = camera_relative(
      static_cast<const std::uint8_t*>(record)[6],
      hooks.camera_x(camera, nullptr));
  hooks.render_region(
      camera, nullptr, static_cast<std::uint32_t>(x),
      static_cast<std::uint32_t>(y), 1U, 1U);
}

}  // namespace caocao::native
