#include <caocao/native/map_region_render.hpp>
#include <caocao/native/map_region_helpers.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/input_queue.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include <windows.h>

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

bool source_range_is_committed(std::uintptr_t source,
                               std::uintptr_t length) noexcept {
  MEMORY_BASIC_INFORMATION memory{};
  if (::VirtualQuery(reinterpret_cast<const void*>(source), &memory,
                     sizeof(memory)) == 0) {
    return false;
  }
  const auto offset = source - reinterpret_cast<std::uintptr_t>(
      memory.BaseAddress);
  return memory.State == MEM_COMMIT &&
      (memory.Protect & (PAGE_NOACCESS | PAGE_GUARD)) == 0 &&
      offset <= memory.RegionSize && length <= memory.RegionSize - offset;
}

std::uintptr_t advance(std::uintptr_t address,
                       std::int32_t offset) noexcept {
  return static_cast<std::uintptr_t>(
      static_cast<std::uint32_t>(address) +
      static_cast<std::uint32_t>(offset));
}

std::uintptr_t __fastcall default_lookup_container_map_camera_slot_1(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      object, offset, first_index, count));
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __cdecl default_pump_message() noexcept {
  pump_window_message();
}

std::uint32_t __fastcall default_occupied(
    void* object, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept {
  (void)unused_edx;
  return point_in_tile_rectangle(object, x, y);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(
      x, y, width, height, bitmap, surface_state);
}

void __fastcall default_draw_marker(
    void* object, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t marker) noexcept {
  draw_map_marker(object, unused_edx, x, y, marker);
}

std::uint32_t __fastcall default_selection(
    void* object, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept {
  return select_map_cursor(object, unused_edx, x, y);
}

void __cdecl default_draw_overlay(
    std::int32_t x, std::int32_t y, std::uint8_t overlay) noexcept {
  draw_map_overlay(x, y, overlay);
}

constexpr std::size_t kTraceUnitCapacity = 0x73U;
std::array<std::int32_t, kTraceUnitCapacity> traced_unit_x{};
std::array<std::int32_t, kTraceUnitCapacity> traced_unit_y{};
std::array<bool, kTraceUnitCapacity> traced_unit_seen{};
std::size_t render_trace_region_count = 0U;
bool trace_full_render_region = true;

void __cdecl default_draw_unit(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  if (readable_runtime_trace_enabled() && unit_index < kTraceUnitCapacity) {
    const bool changed = !traced_unit_seen[unit_index] ||
        traced_unit_x[unit_index] != x || traced_unit_y[unit_index] != y;
    if (changed || trace_full_render_region) {
      std::fprintf(stderr,
                   "render-map-unit x=%ld y=%ld unit=%lu\n",
                   static_cast<long>(x), static_cast<long>(y),
                   static_cast<unsigned long>(unit_index));
      traced_unit_x[unit_index] = x;
      traced_unit_y[unit_index] = y;
      traced_unit_seen[unit_index] = true;
    }
  }
  draw_map_unit(x, y, unit_index);
}

constexpr MapRegionRenderDependencies kDefaultDependencies = {
    &default_lookup_container_map_camera_slot_1,
    &default_map_width,
    &default_retain_frame,
    &default_pump_message,
    &default_occupied,
    &default_draw_bitmap,
    &default_draw_marker,
    &default_selection,
    &default_draw_overlay,
    &default_draw_unit,
    &release_render_frame,
};

MapRegionRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

MapRegionRenderDependencies& map_region_render_dependencies() noexcept {
  return dependencies;
}

void reset_map_region_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_map_region(
    void* object, void* unused_edx, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  auto& hooks = dependencies;
  if (readable_runtime_trace_enabled()) {
    static unsigned long call_count = 0;
    if (call_count++ < 64UL) {
      std::fprintf(stderr,
                   "render-map-region x=%lu y=%lu width=%lu height=%lu "
                   "origin=%08lx,%08lx flags=%02x,%02x\n",
                   static_cast<unsigned long>(x),
                   static_cast<unsigned long>(y),
                   static_cast<unsigned long>(width),
                   static_cast<unsigned long>(height),
                   static_cast<unsigned long>(load_u32(object, 0x04U)),
                   static_cast<unsigned long>(load_u32(object, 0x08U)),
                   static_cast<unsigned>(load_u8(object, 0x6cU)),
                   static_cast<unsigned>(load_u8(object, 0x6dU)));
    }
  }
  // A complete render block is needed periodically so the acceptance driver
  // can observe removals and camera changes. Between those heartbeats, emit
  // only units whose on-screen position changed. This preserves position
  // evidence while avoiding hundreds of thousands of duplicate frame lines.
  trace_full_render_region =
      render_trace_region_count++ % 600U == 0U;
  const auto x_byte = static_cast<std::uint8_t>(x);
  const auto y_byte = static_cast<std::uint8_t>(y);
  const auto width_byte = static_cast<std::uint8_t>(width);
  const auto height_byte = static_cast<std::uint8_t>(height);
  const auto map_width = hooks.map_width();
  const auto map_height = global_state_snapshot().value_default_map_height;

  const auto base_column = static_cast<std::uint8_t>(
      signed_value(load_u32(object, 0x04U)) / 0x30 + x_byte);
  const auto base_row = static_cast<std::uint8_t>(
      signed_value(load_u32(object, 0x08U)) / 0x30 + y_byte);

  const auto cell_index = static_cast<std::uint32_t>(base_column) +
      static_cast<std::uint32_t>(base_row) *
          static_cast<std::uint32_t>(map_width);

  auto map_bitmap = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kMapBitmapContainer), unused_edx,
      0U, 0U, 4U) + static_cast<std::uintptr_t>(cell_index) * 0x900U;
  if (readable_runtime_trace_enabled() &&
      (cell_index >= static_cast<std::uint32_t>(map_width) *
                        static_cast<std::uint32_t>(map_height) ||
       !source_range_is_committed(map_bitmap, 0x900U))) {
    MEMORY_BASIC_INFORMATION memory{};
    (void)::VirtualQuery(reinterpret_cast<const void*>(map_bitmap), &memory,
                         sizeof(memory));
    std::fprintf(stderr,
                 "map-region-source-overrun object=%08lx base=%08lx "
                 "cell=%lu column=%u row=%u x=%u y=%u width=%u height=%u "
                 "origin-px=%ld,%ld origin-cell=%u,%u viewport-px=%ld,%ld "
                 "map=%u,%u source=%08lx allocation=%p region=%08lx "
                 "protect=%08lx\n",
                 static_cast<unsigned long>(
                     reinterpret_cast<std::uintptr_t>(object)),
                 static_cast<unsigned long>(map_bitmap -
                     static_cast<std::uintptr_t>(cell_index) * 0x900U),
                 static_cast<unsigned long>(cell_index),
                 static_cast<unsigned>(base_column),
                 static_cast<unsigned>(base_row),
                 static_cast<unsigned>(x_byte),
                 static_cast<unsigned>(y_byte),
                 static_cast<unsigned>(width_byte),
                 static_cast<unsigned>(height_byte),
                 static_cast<long>(signed_value(load_u32(object, 0x04U))),
                 static_cast<long>(signed_value(load_u32(object, 0x08U))),
                 static_cast<unsigned>(signed_value(
                     load_u32(object, 0x04U)) / 0x30),
                 static_cast<unsigned>(signed_value(
                     load_u32(object, 0x08U)) / 0x30),
                 static_cast<long>(signed_value(load_u32(object, 0x14U))),
                 static_cast<long>(signed_value(load_u32(object, 0x18U))),
                 static_cast<unsigned>(map_width),
                 static_cast<unsigned>(map_height),
                 static_cast<unsigned long>(map_bitmap),
                 memory.AllocationBase,
                 static_cast<unsigned long>(memory.RegionSize),
                 static_cast<unsigned long>(memory.Protect));
    std::fflush(stderr);
  }
  auto occupied_layer = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0xc80U + cell_index;
  auto marker_layer = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0x12c0U + cell_index;
  auto overlay_layer = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kMapLayerContainer), unused_edx,
      0U, 0U, 4U) + 0x1f40U + cell_index;
  auto fixed_marker = hooks.lookup_container_render_map_region(
      reinterpret_cast<void*>(kMapMarkerContainer), unused_edx,
      0U, 0U, 4U) + cell_index;

  auto local_y = signed_value(static_cast<std::uint32_t>(y_byte) * 0x30U);
  const auto end_y = signed_value(
      static_cast<std::uint32_t>(local_y) +
      static_cast<std::uint32_t>(height_byte) * 0x30U);
  hooks.retain_frame();

  while (local_y < end_y) {
    hooks.pump_message();
    auto local_x = signed_value(
        static_cast<std::uint32_t>(x_byte) * 0x30U);
    const auto end_x = signed_value(
        static_cast<std::uint32_t>(local_x) +
        static_cast<std::uint32_t>(width_byte) * 0x30U);
    while (local_x < end_x) {
      hooks.pump_message();
      if (hooks.occupied(
              object, unused_edx, local_x, local_y) == 0U) {
        if (load_u32(object, 0x64U) == 0U &&
            load_u32(object, 0x68U) == 0U) {
          hooks.draw_bitmap_render_map_region(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              reinterpret_cast<const std::uint8_t*>(map_bitmap), 0U);
          if (load_u8(object, 0x1b85U) != 0xffU &&
              byte_at(fixed_marker) != 0U) {
            hooks.draw_marker(
                object, unused_edx,
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)),
                static_cast<std::uint8_t>('('));
          }
        } else {
          hooks.draw_bitmap_render_map_region(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              reinterpret_cast<const std::uint8_t*>(map_bitmap), 0U);
          if (byte_at(marker_layer) != 0xffU) {
            const auto marker = load_u32(object, 0x64U) != 0U
                ? std::uint8_t{0x3c} : std::uint8_t{0x5a};
            hooks.draw_marker(
                object, unused_edx,
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)), marker);
          }
          if (load_u8(object, 0x1b85U) != 0xffU &&
              byte_at(fixed_marker) != 0U) {
            const auto bitmap = hooks.lookup_container_render_map_region(
                reinterpret_cast<void*>(kTextureContainer), unused_edx,
                0xcc0U, 0U, 4U);
            hooks.draw_bitmap_render_map_region(
                signed_value(static_cast<std::uint32_t>(local_x) +
                             load_u32(object, 0x3cU)),
                signed_value(static_cast<std::uint32_t>(local_y) +
                             load_u32(object, 0x40U)),
                0x30U, 0x30,
                reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
          }
        }

        if (byte_at(overlay_layer) != 0xffU) {
          hooks.draw_overlay(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              byte_at(overlay_layer));
        }
        if (load_u8(object, 0x6cU) != 0xffU) {
          hooks.draw_bitmap_render_map_region(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)),
              0x30U, 0x30,
              static_cast<const std::uint8_t*>(object) + 0x6fU, 4U);
        }
        if (hooks.selection_map_region_render_dependencies(
                object, unused_edx, static_cast<std::uint32_t>(local_x),
                static_cast<std::uint32_t>(local_y)) != 0U) {
          const auto selected = static_cast<std::uint32_t>(local_x / 0x30) ==
                  load_u8(object, 0x54U) &&
              static_cast<std::uint32_t>(local_y / 0x30) ==
                  load_u8(object, 0x55U);
          const auto bitmap = hooks.lookup_container_render_map_region(
              reinterpret_cast<void*>(kTextureContainer), unused_edx,
              selected ? 0x1ec0U : 0x15c0U, 0U, 4U);
          hooks.draw_bitmap_render_map_region(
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
          hooks.draw_unit(
              signed_value(static_cast<std::uint32_t>(local_x) +
                           load_u32(object, 0x3cU)),
              signed_value(static_cast<std::uint32_t>(local_y) +
                           load_u32(object, 0x40U)), unit_index);
        }
        if (load_u8(object, 0x6dU) != 0xffU) {
          hooks.draw_bitmap_render_map_region(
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

  hooks.release_frame();
  trace_full_render_region = false;
}

}  // namespace caocao::native
