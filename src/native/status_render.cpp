#include <caocao/native/status_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>

namespace caocao::native {
namespace {

const StatusRenderDependencies kDefaultDependencies = {
    &select_surface_draw_base_47cae3,
    &configure_selected_primary_surface_47d1f1,
    &copy_word_pair_42b040,
    &store_word_pair_42ae60,
    &nested_record_offset_42b010,
    &draw_surface_bitmap_47e09b,
    &clip_and_mark_viewport_42789d,
};

StatusRenderDependencies dependencies = kDefaultDependencies;

std::uint32_t default_tile_source(std::uint32_t offset) noexcept {
  return container_extent_pointer_47fa40(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004aab80U)),
      offset, 0U, 4U);
}

const StatusMapRenderDependencies kDefaultMapDependencies = {
    &select_status_objects_427e77,
    &sort_status_objects_427c37,
    &calculate_selected_surface_clip_47d281,
    &map_grid_flag_word,
    &map_grid_word_from_current_pointer,
    &map_tile_draw_origin_x_49cef0,
    &map_grid_row_advance_49ceb0,
    &default_tile_source,
};

StatusMapRenderDependencies map_dependencies = kDefaultMapDependencies;

const StatusMapResetDependencies kDefaultResetDependencies = {
    &reduce_status_word_table_427f8e,
    &draw_status_map_layer_427ff2,
};

const StatusMapFrameDependencies kDefaultFrameDependencies = {
    &retain_render_frame_41e5db,
    &redraw_status_map_flags_428160,
    &release_render_frame_41e5f6,
};

StatusMapResetDependencies reset_dependencies = kDefaultResetDependencies;
StatusMapFrameDependencies frame_dependencies = kDefaultFrameDependencies;

const StatusMapReturnDependencies kDefaultReturnDependencies = {
    &render_status_map_frame_4281b3,
    &restore_loaded_palette_41e405,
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

void draw_status_object_42a2c4(
    void* object, std::uint16_t x, std::uint16_t y) noexcept {
  const auto raised_y = static_cast<std::uint16_t>(y - 0x40U);
  dependencies.copy_word_pair_42b040(object);
  dependencies.store_word_pair_42ae60(object, x, raised_y);

  std::int32_t draw_x = static_cast<std::int32_t>(x);
  if ((x & 0x8000U) != 0U) {
    draw_x = std::bit_cast<std::int32_t>(
        static_cast<std::uint32_t>(x) - 0xffffU);
  }

  const auto bitmap_address = dependencies.nested_record_offset_42b010(object);
  dependencies.draw_bitmap_47e09b(
      draw_x, static_cast<std::int32_t>(raised_y), 0x30U, 0x40,
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(bitmap_address)));
  (void)dependencies.clip_footprint_42789d(
      x, raised_y, 0x30U, 0x40U);
}

void draw_status_objects_427a94() noexcept {
  dependencies.select_surface_47cae3(0);
  dependencies.configure_surface_47d1f1(4U, 0U, 0U);

  const auto count = selected_status_object_count_498074();
  for (std::uint16_t index = 0;
       static_cast<std::int32_t>(index) <
       static_cast<std::int32_t>(count);
       ++index) {
    void* const object = selected_status_object(index);
    auto x = static_cast<std::uint16_t>(field_u16_42aa20(object));
    auto y = static_cast<std::uint16_t>(field_u16_42add0(object));
    transform_map_coordinates_4272c5(
        &x, &y, static_cast<std::uint32_t>(field_u16_42adf0(object)));
    y = static_cast<std::uint16_t>(y + 0x28U);
    draw_status_object_42a2c4(object, x, y);
  }

  dependencies.configure_surface_47d1f1(0U, 0U, 0U);
}

void draw_status_map_layer_427ff2() noexcept {
  map_dependencies.select_status_objects_427e77();
  map_dependencies.sort_status_objects_427c37();
  map_dependencies.configure_clip_47d281(0, 0x28, 0x280, 0x1b8);

  const auto draw_origin_x =
      map_dependencies.map_tile_draw_origin_x_49cef0();
  const auto row_advance =
      map_dependencies.map_grid_row_advance_49ceb0();
  auto draw_x = draw_origin_x;
  auto draw_y = static_cast<std::uint16_t>(0x28U);
  std::size_t flag_index = 0;
  std::size_t row_word_offset = 0;

  dependencies.select_surface_47cae3(0);
  dependencies.configure_surface_47d1f1(0U, 0U, 0U);
  for (std::uint16_t row = 0;
       static_cast<std::int32_t>(row) < 0x32; ++row) {
    for (std::uint16_t column = 0;
         static_cast<std::int32_t>(column) < 0x50; ++column) {
      const auto flags =
          map_dependencies.map_grid_flag_word_49f1c0(flag_index++);
      if ((flags & 3U) != 0U) {
        const auto tile =
            map_dependencies.map_grid_word_from_current_pointer(
                row_word_offset + column);
        const auto bitmap = map_dependencies.tile_source_4aab80(
            static_cast<std::uint32_t>(tile) << 6U);
        dependencies.draw_bitmap_47e09b(
            draw_x, draw_y, 8U, 8,
            reinterpret_cast<const std::uint8_t*>(
                static_cast<std::uintptr_t>(bitmap)));
      }
      draw_x = static_cast<std::uint16_t>(draw_x + 8U);
    }
    draw_x = draw_origin_x;
    draw_y = static_cast<std::uint16_t>(draw_y + 8U);
    // The original advances the map pointer by DAT_0049CEB0 only after
    // consuming one complete 80-word row; it does not also add the row width.
    row_word_offset += row_advance;
  }

  draw_status_objects_427a94();
  map_dependencies.configure_clip_47d281(0, 0x28, 0x280, 0x1b8);
}

void redraw_status_map_flags_428160() noexcept {
  reset_dependencies.reduce_status_word_table_427f8e();
  fill_map_grid_flags_49f1c0(9U);
  reset_dependencies.draw_status_map_layer_427ff2();
}

void render_status_map_frame_4281b3() noexcept {
  frame_dependencies.retain_render_frame_41e5db();
  frame_dependencies.redraw_status_map_flags_428160();
  frame_dependencies.release_render_frame_41e5f6();
}

std::uint32_t render_status_map_428b05() noexcept {
  return_dependencies.render_status_map_frame_4281b3();
  return 0U;
}

std::uint32_t render_status_map_and_restore_palette_428b11() noexcept {
  return_dependencies.render_status_map_frame_4281b3();
  return_dependencies.restore_loaded_palette_41e405();
  return 0U;
}

}  // namespace caocao::native
