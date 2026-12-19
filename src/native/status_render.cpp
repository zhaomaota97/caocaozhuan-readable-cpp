#include <caocao/native/status_render.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/grid_tables.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <bit>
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

}  // namespace

StatusRenderDependencies& status_render_dependencies() noexcept {
  return dependencies;
}

void reset_status_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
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

}  // namespace caocao::native
