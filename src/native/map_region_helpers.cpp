#include <caocao/native/map_region_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextureContainer = 0x004AEB50U;

std::uintptr_t __fastcall default_lookup_container_47fa40(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      object, offset, first_index, count));
}

std::uint8_t __cdecl default_condition_mode_41c2d0() noexcept {
  return fixed_condition_state_4b3d08()[5U];
}

void __cdecl default_draw_bitmap_451913(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap_451913(
      x, y, width, height, bitmap, surface_state);
}

void __cdecl default_configure_surface_47d1f1(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_draw_surface_bitmap_47e09b(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

constexpr MapMarkerDependencies kDefaultMarkerDependencies = {
    &default_configure_surface_47d1f1,
    &default_draw_surface_bitmap_47e09b};

constexpr MapOverlayDependencies kDefaultOverlayDependencies = {
    &default_lookup_container_47fa40,
    &default_condition_mode_41c2d0,
    &default_draw_bitmap_451913};

MapMarkerDependencies marker_dependencies = kDefaultMarkerDependencies;
MapOverlayDependencies overlay_dependencies = kDefaultOverlayDependencies;

}  // namespace

MapMarkerDependencies& map_marker_dependencies() noexcept {
  return marker_dependencies;
}

void reset_map_marker_dependencies() noexcept {
  marker_dependencies = kDefaultMarkerDependencies;
}

MapOverlayDependencies& map_overlay_dependencies() noexcept {
  return overlay_dependencies;
}

void reset_map_overlay_dependencies() noexcept {
  overlay_dependencies = kDefaultOverlayDependencies;
}

void __fastcall draw_map_marker_451dbd(
    void* object, void*, std::int32_t x, std::int32_t y,
    std::uint8_t marker) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  if (bytes[0x6eU] != marker) {
    bytes[0x6eU] = marker;
    std::memset(bytes + 0x126fU, 0, 0x900U);
    for (std::uint32_t row = 0U; row < 0x30U; ++row) {
      for (std::uint32_t column = 0U; column < 0x30U; ++column) {
        if ((row & 1U) == (column & 1U)) {
          bytes[0x126fU + row * 0x30U + column] = marker;
        }
      }
    }
  }
  auto& hooks = map_marker_dependencies();
  hooks.configure_surface_47d1f1(4U, 0x1fU, 0U);
  hooks.draw_bitmap_47e09b(
      x, y, 0x30U, 0x30, bytes + 0x126fU);
}

std::uint32_t __fastcall select_map_cursor_451ecd(
    void* object, void*, std::uint32_t x, std::uint32_t y) noexcept {
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  const auto selected_x = static_cast<std::int32_t>(bytes[0x54U]);
  const auto selected_y = static_cast<std::int32_t>(bytes[0x55U]);
  const auto column = static_cast<std::int32_t>(x / 0x30U);
  const auto row = static_cast<std::int32_t>(y / 0x30U);
  switch (bytes[0x61U]) {
    case 1:
      return (column == selected_x &&
              row >= selected_y - 1 && row <= selected_y + 1) ||
             (row == selected_y &&
              column >= selected_x - 1 && column <= selected_x + 1);
    case 2:
      return row >= selected_y - 1 && row <= selected_y + 1 &&
             column >= selected_x - 1 && column <= selected_x + 1;
    case 3:
      return (column == selected_x &&
              row >= selected_y - 2 && row <= selected_y + 2) ||
             (row == selected_y &&
              column >= selected_x - 2 && column <= selected_x + 2) ||
             (row >= selected_y - 1 && row <= selected_y + 1 &&
              column >= selected_x - 1 && column <= selected_x + 1);
    default:
      return column == selected_x && row == selected_y;
  }
}

void __cdecl draw_map_overlay_452744(
    std::int32_t x, std::int32_t y, std::uint8_t overlay) noexcept {
  auto& hooks = map_overlay_dependencies();
  const auto mode = hooks.condition_mode_41c2d0();
  std::uint32_t offset = 0U;
  switch (overlay) {
    case 0:
      offset = (static_cast<std::uint32_t>(mode) & 3U) * 0x900U + 0x8bc0U;
      break;
    case 1:
      offset = (static_cast<std::uint32_t>(mode) & 1U) * 0x900U + 0xafc0U;
      break;
    case 2:
      offset = (static_cast<std::uint32_t>(mode) & 1U) * 0x900U + 0x1b5e0U;
      break;
    case 3:
      offset = 0x1ec0U;
      break;
    default:
      return;
  }
  const auto bitmap = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kTextureContainer), nullptr,
      offset, 0U, 4U);
  hooks.draw_bitmap_451913(
      x, y, 0x30U, 0x30,
      reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
}

}  // namespace caocao::native
