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
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

constexpr MapRegionConfigureDependencies kDefaultDependencies = {
    &retain_render_frame_41e5db,
    &configure_selected_primary_surface_47d1f1,
    &default_lookup,
    &capture_surface_bitmap_47e251,
    &tint_session_image_430480,
    &draw_surface_bitmap_47e09b,
    &draw_surface_clipped_line_47d4be,
    &release_render_frame_41e5f6,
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

void __fastcall configure_map_region_453c17(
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
      field_u32_451a4f(camera), (x & 0xffU) * kTileExtent);
  const auto pixel_y = add_u32(
      field_u32_451a60(camera), (y & 0xffU) * kTileExtent);

  hooks.retain_frame_41e5db();
  hooks.configure_surface_47d1f1(4U, 0x1fU, 0U);

  void* const container = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(kTileTextureContainer));
  auto* const capture_buffer = static_cast<std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_47fa40(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.capture_bitmap_47e251(
      narrow_i32(pixel_x), narrow_i32(pixel_y), pixel_width,
      narrow_i32(pixel_height), capture_buffer);

  auto* const tinted_buffer = static_cast<std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_47fa40(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.tint_image_430480(
      tinted_buffer, narrow_i32(pixel_width),
      narrow_i32(pixel_height), 4U);

  auto* const draw_buffer = static_cast<const std::uint8_t*>(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          hooks.lookup_container_47fa40(
              container, kTileTextureOffset, 0U, 4U))));
  hooks.draw_bitmap_47e09b(
      narrow_i32(pixel_x), narrow_i32(pixel_y), pixel_width,
      narrow_i32(pixel_height), draw_buffer);

  const auto right = add_u32(pixel_x, pixel_width - 1U);
  const auto bottom = add_u32(pixel_y, pixel_height - 1U);
  for (std::uint32_t pass = 0; pass < 3U; ++pass) {
    hooks.configure_surface_47d1f1(4U, 0x1dU + pass, 0U);

    const auto inner_bottom = add_u32(pixel_y, pixel_height + pass - 3U);
    hooks.draw_line_47d4be(
        narrow_i32(pixel_x), narrow_i32(inner_bottom),
        narrow_i32(right), narrow_i32(inner_bottom), 0xffffU);

    const auto inner_right = add_u32(pixel_x, pixel_width + pass - 3U);
    hooks.draw_line_47d4be(
        narrow_i32(inner_right), narrow_i32(pixel_y),
        narrow_i32(inner_right), narrow_i32(bottom), 0xffffU);

    if (pass == 0U) {
      hooks.configure_surface_47d1f1(4U, 0x18U, 0U);
      hooks.draw_line_47d4be(
          narrow_i32(pixel_x), narrow_i32(pixel_y),
          narrow_i32(right), narrow_i32(pixel_y), 0xffffU);
      hooks.draw_line_47d4be(
          narrow_i32(pixel_x), narrow_i32(pixel_y),
          narrow_i32(pixel_x), narrow_i32(bottom), 0xffffU);
    }
  }

  hooks.release_frame_41e5f6();
}

}  // namespace caocao::native
