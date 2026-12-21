#include <caocao/native/map_region_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapBitmapContainer = 0x004AE4A8U;
constexpr std::uintptr_t kMapLayerContainer = 0x004AEB38U;
constexpr std::uintptr_t kMapMarkerContainer = 0x004AF4A8U;
constexpr std::uintptr_t kTextureContainer = 0x004AEB50U;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t byte_at(std::uintptr_t address,
                     std::uintptr_t offset = 0U) noexcept {
  return *reinterpret_cast<const std::uint8_t*>(address + offset);
}

std::uintptr_t advance(std::uintptr_t address,
                       std::int32_t offset) noexcept {
  return static_cast<std::uintptr_t>(
      static_cast<std::uint32_t>(address) +
      static_cast<std::uint32_t>(offset));
}

std::uintptr_t lookup_container(
    std::uintptr_t object, std::uint32_t offset) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      reinterpret_cast<void*>(object), offset, 0U, 4U));
}

std::uintptr_t __fastcall default_lookup_container_47fa40(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      object, offset, first_index, count));
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_4b422c;
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame_41e5db();
}

void __cdecl default_pump_message() noexcept {
  pump_window_message_47eac4();
}

std::uint32_t __fastcall default_occupied_453b6d(
    void* object, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept {
  (void)unused_edx;
  return point_in_tile_rectangle_453b6d(object, x, y);
}

void __cdecl default_draw_bitmap_451913(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap_451913(
      x, y, width, height, bitmap, surface_state);
}

void __fastcall default_draw_marker_451dbd(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t marker) noexcept {
  (void)unused_edx;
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
  draw_map_offset_bitmap_451913(
      x, y, 0x30U, 0x30, bytes + 0x126fU, 4U);
}

std::uint32_t __fastcall default_selection_451ecd(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  (void)unused_edx;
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

std::uint8_t current_condition_mode() noexcept {
  const auto* const state = fixed_condition_state_4b3d08();
  return state[5U];
}

void __cdecl default_draw_overlay_452744(
    std::int32_t x, std::int32_t y, std::uint8_t overlay) noexcept {
  const auto mode = current_condition_mode();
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
  const auto bitmap = lookup_container(kTextureContainer, offset);
  draw_map_offset_bitmap_451913(
      x, y, 0x30U, 0x30,
      reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
}

void __cdecl default_draw_unit_43eb1f(
    std::int32_t, std::int32_t, std::uint32_t) noexcept {
  // Native function 0x0043EB1F is reconstructed as a separate unit-sprite
  // dependency. The region renderer preserves its exact invocation point and
  // arguments, while the mandatory cell, overlay and selection paths remain
  // active in the default runtime.
}

constexpr MapRegionRenderDependencies kDefaultDependencies = {
    &default_lookup_container_47fa40,
    &default_map_width,
    &default_retain_frame,
    &default_pump_message,
    &default_occupied_453b6d,
    &default_draw_bitmap_451913,
    &default_draw_marker_451dbd,
    &default_selection_451ecd,
    &default_draw_overlay_452744,
    &default_draw_unit_43eb1f,
    &release_render_frame_41e5f6,
};

MapRegionRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

MapRegionRenderDependencies& map_region_render_dependencies() noexcept {
  return dependencies;
}

void reset_map_region_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_map_region_45218f(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  auto& hooks = dependencies;
  const auto x_byte = static_cast<std::uint8_t>(x);
  const auto y_byte = static_cast<std::uint8_t>(y);
  const auto width_byte = static_cast<std::uint8_t>(width);
  const auto height_byte = static_cast<std::uint8_t>(height);
  const auto map_width = hooks.map_width();

  const auto base_column = static_cast<std::uint8_t>(
      signed_value(load_u32(object, 0x04U)) / 0x30 + x_byte);
  const auto base_row = static_cast<std::uint8_t>(
      signed_value(load_u32(object, 0x08U)) / 0x30 + y_byte);

  const auto cell_index = static_cast<std::uint32_t>(base_column) +
      static_cast<std::uint32_t>(base_row) *
          static_cast<std::uint32_t>(map_width);

  auto map_bitmap = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kMapBitmapContainer), unused_edx,
      0U, 0U, 4U) + static_cast<std::uintptr_t>(cell_index) * 0x900U;
  auto occupied_layer = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0xc80U + cell_index;
  auto marker_layer = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0x12c0U + cell_index;
  auto overlay_layer = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0x1f40U + cell_index;
  auto fixed_marker = hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kMapMarkerContainer), unused_edx,
      0U, 0U, 4U) + cell_index;

  auto local_y = signed_value(static_cast<std::uint32_t>(y_byte) * 0x30U);
  const auto end_y = signed_value(
      static_cast<std::uint32_t>(local_y) +
      static_cast<std::uint32_t>(height_byte) * 0x30U);
  hooks.retain_frame_41e5db();

  while (local_y < end_y) {
    hooks.pump_message_47eac4();
    auto local_x = signed_value(
        static_cast<std::uint32_t>(x_byte) * 0x30U);
    const auto end_x = signed_value(
        static_cast<std::uint32_t>(local_x) +
        static_cast<std::uint32_t>(width_byte) * 0x30U);
    while (local_x < end_x) {
      hooks.pump_message_47eac4();
      if (hooks.occupied_453b6d(
              object, unused_edx, local_x, local_y) == 0U) {
        if (load_u32(object, 0x64U) == 0U &&
            load_u32(object, 0x68U) == 0U) {
          hooks.draw_bitmap_451913(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              reinterpret_cast<const std::uint8_t*>(map_bitmap), 0U);
          if (load_u8(object, 0x1b85U) != 0xffU &&
              byte_at(fixed_marker) != 0U) {
            hooks.draw_marker_451dbd(
                object, unused_edx,
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)),
                static_cast<std::uint8_t>('('));
          }
        } else {
          hooks.draw_bitmap_451913(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              reinterpret_cast<const std::uint8_t*>(map_bitmap), 0U);
          if (byte_at(marker_layer) != 0xffU) {
            const auto marker = load_u32(object, 0x64U) != 0U
                ? std::uint8_t{0x3c} : std::uint8_t{0x5a};
            hooks.draw_marker_451dbd(
                object, unused_edx,
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)), marker);
          }
          if (load_u8(object, 0x1b85U) != 0xffU &&
              byte_at(fixed_marker) != 0U) {
            const auto bitmap = hooks.lookup_container_47fa40(
                reinterpret_cast<void*>(kTextureContainer), unused_edx,
                0xcc0U, 0U, 4U);
            hooks.draw_bitmap_451913(
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)),
                0x30U, 0x30,
                reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
          }
        }

        if (byte_at(overlay_layer) != 0xffU) {
          hooks.draw_overlay_452744(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              byte_at(overlay_layer));
        }
        if (load_u8(object, 0x6cU) != 0xffU) {
          hooks.draw_bitmap_451913(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              static_cast<const std::uint8_t*>(object) + 0x6fU, 4U);
        }
        if (hooks.selection_451ecd(
                object, unused_edx, static_cast<std::uint32_t>(local_x),
                static_cast<std::uint32_t>(local_y)) != 0U) {
          const auto selected = static_cast<std::uint32_t>(local_x / 0x30) ==
                  load_u8(object, 0x54U) &&
              static_cast<std::uint32_t>(local_y / 0x30) ==
                  load_u8(object, 0x55U);
          const auto bitmap = hooks.lookup_container_47fa40(
              reinterpret_cast<void*>(kTextureContainer), unused_edx,
              selected ? 0x1ec0U : 0x15c0U, 0U, 4U);
          hooks.draw_bitmap_451913(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
        }
        const auto unit_index = byte_at(occupied_layer);
        if (unit_index != 0xffU && unit_index < 0x73U &&
            load_u8(object, 0x6dU) != 0U) {
          hooks.draw_unit_43eb1f(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)), unit_index);
        }
        if (load_u8(object, 0x6dU) != 0xffU) {
          hooks.draw_bitmap_451913(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              static_cast<const std::uint8_t*>(object) + 0x96fU, 4U);
        }
      }

      map_bitmap = advance(map_bitmap, 0x900);
      ++occupied_layer;
      ++marker_layer;
      ++fixed_marker;
      ++overlay_layer;
      local_x = signed_value(static_cast<std::uint32_t>(local_x) + 0x30U);
    }

    const auto remaining_columns = signed_value(
        static_cast<std::uint32_t>(map_width) -
        static_cast<std::uint32_t>(width_byte));
    map_bitmap = advance(map_bitmap,
                         static_cast<std::int32_t>(
                             static_cast<std::uint32_t>(remaining_columns) *
                             0x900U));
    occupied_layer = advance(occupied_layer, remaining_columns);
    marker_layer = advance(marker_layer, remaining_columns);
    fixed_marker = advance(fixed_marker, remaining_columns);
    overlay_layer = advance(overlay_layer, remaining_columns);
    local_y = signed_value(static_cast<std::uint32_t>(local_y) + 0x30U);
  }

  hooks.release_frame_41e5f6();
}

}  // namespace caocao::native
