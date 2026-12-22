#include <caocao/native/action_form_tile.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/render_frame_counter.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCamera = 0x004B4250U;
constexpr std::uintptr_t kTileContainer = 0x004AE4A8U;

std::uint32_t __fastcall default_camera_x(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_x_slot_2(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_y_slot_2(camera);
}

std::uintptr_t __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      container, offset, first_index, count));
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(
      x, y, width, height, pixels, surface_state);
}

constexpr ActionFormTileDependencies kDefaultDependencies = {
    &default_camera_x,
    &default_camera_y,
    &default_lookup_container,
    &retain_render_frame,
    &default_draw_bitmap,
    &release_render_frame,
};

ActionFormTileDependencies dependencies = kDefaultDependencies;

std::uint32_t signed_origin_cell(std::uint32_t origin) noexcept {
  return static_cast<std::uint32_t>(
      static_cast<std::int32_t>(origin) / 0x30);
}

}  // namespace

ActionFormTileDependencies& action_form_tile_dependencies() noexcept {
  return dependencies;
}

void reset_action_form_tile_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_action_form_tile_with_dependencies(
    std::int32_t x, std::int32_t y, std::uint8_t map_width,
    ActionFormTileDependencies& hooks) noexcept {
  const auto* const camera = reinterpret_cast<const void*>(kCamera);
  const auto camera_cell_x = signed_origin_cell(
      hooks.camera_x_animate_action_unit_frames(camera, nullptr));
  const auto camera_cell_y = signed_origin_cell(
      hooks.camera_y_animate_action_unit_frames(camera, nullptr));
  const auto cell_x = static_cast<std::uint32_t>(x) + camera_cell_x;
  const auto cell_y = static_cast<std::uint32_t>(y) + camera_cell_y;
  const auto index = (cell_y * static_cast<std::uint32_t>(map_width) +
                      cell_x) * 0x900U;
  const auto draw_x = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(x) * 0x30U);
  const auto draw_y = static_cast<std::int32_t>(
      static_cast<std::uint32_t>(y) * 0x30U + 0x38U);

  hooks.retain_frame();
  const auto pixels = reinterpret_cast<const std::uint8_t*>(
      hooks.lookup_container_render_map_region(
          reinterpret_cast<void*>(kTileContainer), nullptr,
          index, 0U, 4U));
  hooks.draw_bitmap_render_map_region(
      draw_x, draw_y, 0x30U, 0x30U, pixels, 0U);
  hooks.release_frame();
}

void __cdecl draw_action_form_tile(
    std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile_with_dependencies(
      x, y, global_state_snapshot().value_default_map_width, dependencies);
}

}  // namespace caocao::native
