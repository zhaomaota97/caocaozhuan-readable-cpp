#include <caocao/native/status_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

const StatusRenderDependencies kDefaultDependencies = {
    &select_surface_draw_base,
    &configure_selected_primary_surface,
    &copy_word_pair_status_render_dependencies,
    &store_word_pair_status_render_dependencies,
    &nested_record_offset,
    &draw_surface_bitmap,
    &clip_and_mark_viewport,
};

StatusRenderDependencies dependencies = kDefaultDependencies;

std::uint32_t default_tile_source(std::uint32_t offset) noexcept {
  return container_extent_pointer(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004aab80U)),
      offset, 0U, 4U);
}

const StatusMapRenderDependencies kDefaultMapDependencies = {
    &select_status_objects,
    &sort_status_objects,
    &calculate_selected_surface_clip,
    &map_grid_flag_word,
    &map_grid_word_from_current_pointer,
    &map_tile_draw_origin_x,
    &map_grid_row_advance,
    &default_tile_source,
};

StatusMapRenderDependencies map_dependencies = kDefaultMapDependencies;

const StatusMapResetDependencies kDefaultResetDependencies = {
    &reduce_status_word_table,
    &draw_status_map_layer,
};

const StatusMapFrameDependencies kDefaultFrameDependencies = {
    &retain_render_frame,
    &redraw_status_map_flags,
    &release_render_frame,
};

StatusMapResetDependencies reset_dependencies = kDefaultResetDependencies;
StatusMapFrameDependencies frame_dependencies = kDefaultFrameDependencies;

const StatusMapReturnDependencies kDefaultReturnDependencies = {
    &render_status_map_frame,
    &restore_loaded_palette,
};

StatusMapReturnDependencies return_dependencies = kDefaultReturnDependencies;

}  // namespace

StatusRenderDependencies& status_render_dependencies() noexcept {
  return dependencies;
}

void reset_status_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

StatusMapRenderDependencies& status_map_render_dependencies() noexcept {
  return map_dependencies;
}

void reset_status_map_render_dependencies() noexcept {
  map_dependencies = kDefaultMapDependencies;
}

StatusMapResetDependencies& status_map_reset_dependencies() noexcept {
  return reset_dependencies;
}

void reset_status_map_reset_dependencies() noexcept {
  reset_dependencies = kDefaultResetDependencies;
}

StatusMapFrameDependencies& status_map_frame_dependencies() noexcept {
  return frame_dependencies;
}

void reset_status_map_frame_dependencies() noexcept {
  frame_dependencies = kDefaultFrameDependencies;
}

StatusMapReturnDependencies& status_map_return_dependencies() noexcept {
  return return_dependencies;
}

void reset_status_map_return_dependencies() noexcept {
  return_dependencies = kDefaultReturnDependencies;
}

void draw_status_object(
    void* object, std::uint16_t x, std::uint16_t y) noexcept {
  const auto raised_y = static_cast<std::uint16_t>(y - 0x40U);
  dependencies.copy_word_pair_status_render_dependencies(object);
  dependencies.store_word_pair_status_render_dependencies(object, x, raised_y);

  std::int32_t draw_x = static_cast<std::int32_t>(x);
  if ((x & 0x8000U) != 0U) {
    draw_x = std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(x) - 0xffffU);
  }

  const auto bitmap_address = dependencies.nested_record_offset(object);
  dependencies.draw_bitmap_draw_map_viewport_border(
      draw_x, static_cast<std::int32_t>(raised_y), 0x30U, 0x40,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(bitmap_address)));
  (void)dependencies.clip_footprint(
      x, raised_y, 0x30U, 0x40U);
}

void draw_status_objects() noexcept {
  dependencies.select_surface(0);
  dependencies.configure_surface_render_title_list_row(4U, 0U, 0U);

  const auto count = selected_status_object_count();
  if (readable_native_diagnostic_enabled()) {
    static unsigned long trace_count = 0UL;
    if (trace_count++ < 128UL) {
      std::fprintf(stderr, "draw-status-objects count=%u\n",
                   static_cast<unsigned>(count));
    }
  }
  for (std::uint16_t index = 0;
       static_cast<std::int32_t>(index) <
       static_cast<std::int32_t>(count);
       ++index) {
    void* const object = selected_status_object(index);
    auto x = static_cast<std::uint16_t>(field_u16_sort_status_objects_slot_1(object));
    auto y = static_cast<std::uint16_t>(field_u16_sort_status_objects_slot_3(object));
    transform_map_coordinates(
        &x, &y, static_cast<std::uint32_t>(field_u16_sort_status_objects_slot_4(object)));
    y = static_cast<std::uint16_t>(y + 0x28U);
    if (readable_native_diagnostic_enabled()) {
      static unsigned long trace_count = 0UL;
      if (trace_count++ < 128UL) {
        std::fprintf(stderr,
                     "draw-status-object index=%u record=%u x=%u y=%u\n",
                     static_cast<unsigned>(index),
                     static_cast<unsigned>(status_record_index(object)),
                     static_cast<unsigned>(x), static_cast<unsigned>(y));
      }
    }
    draw_status_object(object, x, y);
  }

  dependencies.configure_surface_render_title_list_row(0U, 0U, 0U);
}

void draw_status_map_layer() noexcept {
  map_dependencies.select_status_objects();
  map_dependencies.sort_status_objects();
  map_dependencies.configure_clip(0, 0x28, 0x280, 0x1b8);

  const auto draw_origin_x =
      map_dependencies.map_tile_draw_origin_x();
  const auto row_advance =
      map_dependencies.map_grid_row_advance();
  auto draw_x = draw_origin_x;
  auto draw_y = static_cast<std::uint16_t>(0x28U);
  std::size_t flag_index = 0;
  std::size_t row_word_offset = 0;

  dependencies.select_surface(0);
  dependencies.configure_surface_render_title_list_row(0U, 0U, 0U);
  for (std::uint16_t row = 0;
       static_cast<std::int32_t>(row) < 0x32; ++row) {
    for (std::uint16_t column = 0;
         static_cast<std::int32_t>(column) < 0x50; ++column) {
      const auto flags =
          map_dependencies.map_grid_flag_word(flag_index++);
      if ((flags & 3U) != 0U) {
        const auto tile =
            map_dependencies.map_grid_word_from_current_pointer(
                row_word_offset + column);
        const auto bitmap = map_dependencies.tile_source(
            static_cast<std::uint32_t>(tile) << 6U);
        dependencies.draw_bitmap_draw_map_viewport_border(
            draw_x, draw_y, 8U, 8,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(bitmap)));
      }
      draw_x = static_cast<std::uint16_t>(draw_x + 8U);
    }
    draw_x = draw_origin_x;
    draw_y = static_cast<std::uint16_t>(draw_y + 8U);
    // The original advances the map pointer by native_data_draw_status_map_layer only after
    // consuming one complete 80-word row; it does not also add the row width.
    row_word_offset += row_advance;
  }

  draw_status_objects();
  map_dependencies.configure_clip(0, 0x28, 0x280, 0x1b8);
}

void redraw_status_map_flags() noexcept {
  reset_dependencies.reduce_status_word_table();
  fill_map_grid_flags(9U);
  reset_dependencies.draw_status_map_layer();
}

void render_status_map_frame() noexcept {
  frame_dependencies.retain_render_frame();
  frame_dependencies.redraw_status_map_flags();
  frame_dependencies.release_render_frame();
}

std::uint32_t render_status_map_status_record_dependencies() noexcept {
  return_dependencies.render_status_map_frame();
  return 0U;
}

std::uint32_t render_status_map_and_restore_palette() noexcept {
  return_dependencies.render_status_map_frame();
  return_dependencies.restore_loaded_palette();
  return 0U;
}

}  // namespace caocao::native
