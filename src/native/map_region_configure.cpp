#include <caocao/native/map_region_configure.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTileTextureContainer = 0x004AE4C8U;
constexpr std::uint32_t kTileTextureOffset = 0x6900U;
constexpr std::uint32_t kTileExtent = 0x30U;

std::int32_t narrow_i32(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uint32_t add_u32(std::uint32_t first, std::uint32_t second) noexcept {
  return first + second;
}

std::uint32_t default_lookup(void* object, std::uint32_t offset,
                             std::uint32_t first_index,
                             std::uint32_t count) noexcept {
  return container_extent_pointer(
      object, offset, first_index, count);
}

constexpr MapRegionConfigureDependencies kDefaultDependencies = {
    &retain_render_frame,
    &configure_selected_primary_surface,
    &default_lookup,
    &capture_surface_bitmap,
    &tint_session_image,
    &draw_surface_bitmap,
    &draw_surface_clipped_line,
    &release_render_frame,
};

MapRegionConfigureDependencies dependencies = kDefaultDependencies;

void store_byte(void* camera, std::uint32_t offset,
                std::uint32_t value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(camera);
  bytes[offset] = static_cast<std::uint8_t>(value);
}

}  // namespace

MapRegionConfigureDependencies&
map_region_configure_dependencies() noexcept {
  return dependencies;
}

void reset_map_region_configure_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall configure_map_region(
    void* camera, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  auto& hooks = map_region_configure_dependencies();

  store_byte(camera, 0x44U, x);
  store_byte(camera, 0x45U, y);
  store_byte(camera, 0x46U, width);
  store_byte(camera, 0x47U, height);

  const auto pixel_width = (width & 0xffU) * kTileExtent;
  const auto pixel_height = (height & 0xffU) * kTileExtent;
  const auto pixel_x = add_u32(
      field_u32_default_camera_x_slot_1(camera), (x & 0xffU) * kTileExtent);
  const auto pixel_y = add_u32(
      field_u32_default_camera_y_slot_1(camera), (y & 0xffU) * kTileExtent);

  hooks.retain_frame();
  hooks.configure_surface_render_title_list_row(4U, 0x1fU, 0U);

  void* const container = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(kTileTextureContainer));
  auto* const capture_buffer = static_cast<std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_render_map_region(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.capture_bitmap(
      narrow_i32(pixel_x), narrow_i32(pixel_y), pixel_width,
      narrow_i32(pixel_height), capture_buffer);

  auto* const tinted_buffer = static_cast<std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_render_map_region(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.tint_image(
      tinted_buffer, narrow_i32(pixel_width),
      narrow_i32(pixel_height), 4U);

  auto* const draw_buffer = static_cast<const std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_render_map_region(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.draw_bitmap_draw_map_viewport_border(
      narrow_i32(pixel_x), narrow_i32(pixel_y), pixel_width,
      narrow_i32(pixel_height), draw_buffer);

  const auto right = add_u32(pixel_x, pixel_width - 1U);
  const auto bottom = add_u32(pixel_y, pixel_height - 1U);
  for (std::uint32_t pass = 0; pass < 3U; ++pass) {
    hooks.configure_surface_render_title_list_row(4U, 0x1dU + pass, 0U);

    const auto inner_bottom = add_u32(pixel_y, pixel_height + pass - 3U);
    hooks.draw_line(
        narrow_i32(pixel_x), narrow_i32(inner_bottom),
        narrow_i32(right), narrow_i32(inner_bottom), 0xffffU);

    const auto inner_right = add_u32(pixel_x, pixel_width + pass - 3U);
    hooks.draw_line(
        narrow_i32(inner_right), narrow_i32(pixel_y),
        narrow_i32(inner_right), narrow_i32(bottom), 0xffffU);

    if (pass == 0U) {
      hooks.configure_surface_render_title_list_row(4U, 0x18U, 0U);
      hooks.draw_line(
          narrow_i32(pixel_x), narrow_i32(pixel_y),
          narrow_i32(right), narrow_i32(pixel_y), 0xffffU);
      hooks.draw_line(
          narrow_i32(pixel_x), narrow_i32(pixel_y),
          narrow_i32(pixel_x), narrow_i32(bottom), 0xffffU);
    }
  }

  hooks.release_frame();
}

}  // namespace caocao::native
