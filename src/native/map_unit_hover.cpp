#include <caocao/native/map_unit_hover.hpp>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_cursor_scroll.hpp>
#include <caocao/native/map_region_configure.hpp>
#include <caocao/native/map_region_render.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer4ae4c8 = 0x004AE4C8U;
constexpr std::uintptr_t kTextureContainer4aeb50 = 0x004AEB50U;
constexpr std::uintptr_t kUnitNameTable48bdb0 = 0x0048BDB0U;
constexpr std::uintptr_t kRecordFormat48e360 = 0x0048E360U;
constexpr std::uintptr_t kPlayerTypeFormat48e364 = 0x0048E364U;
constexpr std::uintptr_t kCommandTypeFormat48e370 = 0x0048E370U;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t signed_u32(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint32_t wrapping_add(std::uint32_t left, std::uint32_t right) noexcept {
  return left + right;
}

const std::uint8_t* native_bytes(std::uintptr_t address) noexcept {
  return reinterpret_cast<const std::uint8_t*>(address);
}

void* __fastcall default_probe_image(void* container, void*) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      container_initial_probe_40e090(container)));
}

std::uint8_t* __fastcall default_lookup_container(
    void* container, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept {
  return reinterpret_cast<std::uint8_t*>(static_cast<std::uintptr_t>(
      container_extent_pointer_47fa40(container, offset, first, count)));
}

void __fastcall default_set_text_state(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_color(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_text_tail(
    void* cursor, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      static_cast<TextLayoutCursor*>(cursor)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    void* cursor, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(cursor), x, y);
}

std::uint32_t __cdecl default_first_range(std::uint32_t value) noexcept {
  return first_range_is_enabled_420ab6(value);
}

std::uint32_t __cdecl default_second_range(std::uint32_t value) noexcept {
  return second_range_is_enabled_420b42(value);
}

void __fastcall default_store_state(
    void* object, void*, std::uint32_t value) noexcept {
  store_u32_453e81(object, value);
}

MapUnitHoverDependencies kDefaultDependencies = {
    &action_code_at_tile_435991,
    &prepare_map_origin_motion_45461c,
    &render_map_region_45218f,
    &default_probe_image,
    &capture_surface_bitmap_47e251,
    &resolve_map_cursor_4544d3,
    &retain_render_frame_41e5db,
    &configure_map_region_453c17,
    &draw_map_offset_bitmap_451913,
    &default_set_text_state,
    &default_set_text_color,
    &default_set_text_tail,
    &default_move_text,
    &draw_formatted_text_40faa0,
    &byte_in_12_16_435182,
    &command_is_five_or_six_455c3a,
    &default_first_range,
    &editable_key_420b17,
    &selection_key_420b98,
    &default_second_range,
    &default_lookup_container,
    &copy_bytes_47fcfd,
    &grayscale_palette_bitmap_43087a,
    &wait_for_cursor_interaction_end_42c600,
    &scroll_map_cursor_455cb2,
    &default_store_state,
    &refresh_map_state_453e32,
    &release_render_frame_41e5f6,
    reinterpret_cast<void*>(kImageContainer4ae4c8),
    reinterpret_cast<void*>(kTextureContainer4aeb50),
    nullptr,
    reinterpret_cast<const std::uint32_t*>(kUnitNameTable48bdb0),
    native_bytes(kRecordFormat48e360),
    native_bytes(kPlayerTypeFormat48e364),
    native_bytes(kCommandTypeFormat48e370),
};

MapUnitHoverDependencies dependencies = kDefaultDependencies;

}  // namespace

MapUnitHoverDependencies& map_unit_hover_dependencies() noexcept {
  if (dependencies.text_cursor_492f38 == nullptr) {
    dependencies.text_cursor_492f38 = &fixed_text_layout_cursor_492f38();
  }
  return dependencies;
}

void reset_map_unit_hover_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_map_unit_hover_45576d(
    void* object, void*, const std::uint8_t* position,
    std::int32_t scroll_interaction) noexcept {
  auto& hooks = map_unit_hover_dependencies();

  auto cell_x = static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(position[0]) -
      static_cast<std::uint8_t>(signed_u32(load_u32(object, 0x04)) / 0x30));
  auto cell_y = static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(position[1]) -
      static_cast<std::uint8_t>(signed_u32(load_u32(object, 0x08)) / 0x30));
  const auto half_extent = static_cast<std::uint8_t>(
      (signed_u32(load_u32(object, 0x14)) / 0x30) / 2);
  auto pixel_x = wrapping_add(static_cast<std::uint32_t>(cell_x) * 0x30U,
                              load_u32(object, 0x3CU));
  auto pixel_y = wrapping_add(static_cast<std::uint32_t>(cell_y) * 0x30U,
                              load_u32(object, 0x40U));

  const auto unit = hooks.action_code_435991(position);
  if (position[0] == 0xFFU && position[1] == 0xFFU) return;

  hooks.prepare_camera_45461c(object, nullptr);
  hooks.render_region_45218f(object, nullptr, cell_x, cell_y, 1U, 1U);
  auto* const hover_image = static_cast<std::uint8_t*>(
      hooks.probe_image_40e090(hooks.image_container_4ae4c8, nullptr));
  hooks.capture_47e251(signed_u32(pixel_x), signed_u32(pixel_y), 0x30U, 0x30,
                       hover_image);
  hooks.resolve_cursor_4544d3(object, nullptr, position);

  cell_x = static_cast<std::uint8_t>(
      cell_x + (cell_x >= half_extent ? -3 : 1));
  cell_y = static_cast<std::uint8_t>(
      cell_y + (cell_y < half_extent ? 0 : -1));
  pixel_x = wrapping_add(static_cast<std::uint32_t>(cell_x) * 0x30U,
                         load_u32(object, 0x3CU));
  pixel_y = wrapping_add(static_cast<std::uint32_t>(cell_y) * 0x30U,
                         load_u32(object, 0x40U));

  hooks.retain_frame_41e5db();
  hooks.configure_region_453c17(
      object, nullptr, cell_x, cell_y, 3U, 2U);
  hooks.draw_bitmap_451913(
      signed_u32(pixel_x + 8U), signed_u32(pixel_y + 8U), 0x30U, 0x30,
      static_cast<const std::uint8_t*>(
          hooks.probe_image_40e090(hooks.image_container_4ae4c8, nullptr)),
      0U);

  hooks.set_text_state_40ed36(hooks.text_cursor_492f38, nullptr, 4U);
  hooks.set_text_color_40ec84(hooks.text_cursor_492f38, nullptr, 0x12U);
  hooks.set_text_tail_40ecbc(hooks.text_cursor_492f38, nullptr, 0U);
  const auto text_x = static_cast<std::uint32_t>(
      signed_u32(pixel_x + 0x40U) / 8);
  hooks.move_text_40ebd7(hooks.text_cursor_492f38, nullptr, text_x,
                        pixel_y + 0x0CU);
  const auto* const unit_name = reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.unit_names_48bdb0[unit]));
  hooks.draw_text_40faa0(hooks.text_cursor_492f38, hooks.record_format_48e360,
                        unit_name);
  hooks.move_text_40ebd7(hooks.text_cursor_492f38, nullptr, text_x,
                        pixel_y + 0x28U);

  if (hooks.type_range_435182(unit) != 0U) {
    hooks.set_text_color_40ec84(hooks.text_cursor_492f38, nullptr, 0x35U);
    hooks.draw_text_40faa0(hooks.text_cursor_492f38,
                          hooks.player_type_format_48e364);
  } else if (hooks.command_type_455c3a(unit) != 0U) {
    hooks.set_text_color_40ec84(hooks.text_cursor_492f38, nullptr, 0x15U);
    hooks.draw_text_40faa0(hooks.text_cursor_492f38,
                          hooks.command_type_format_48e370);
  }
  hooks.set_text_color_40ec84(hooks.text_cursor_492f38, nullptr, 0x12U);

  std::array<std::uint8_t, 0x100> icon_pixels{};
  for (std::uint32_t index = 0; index < 4U; ++index) {
    const auto offset = index * 0x100U + 0x1A5C0U;
    const auto* const source = hooks.lookup_container_47fa40(
        hooks.texture_container_4aeb50, nullptr, offset, 0U, 4U);
    hooks.copy_47fcfd(source, icon_pixels.data(), 0x100U);
    hooks.grayscale_43087a(icon_pixels.data(), 0x10, 0x10);
    hooks.draw_bitmap_451913(
        signed_u32(pixel_x + index * 0x20U + 0x10U),
        signed_u32(pixel_y + 0x44U), 0x10U, 0x10, icon_pixels.data(), 4U);
  }

  if (hooks.first_icon_range_420ab6(unit) != 0U) {
    hooks.draw_bitmap_451913(
        signed_u32(pixel_x + 0x10U), signed_u32(pixel_y + 0x44U), 0x10U,
        0x10, hooks.lookup_container_47fa40(
                   hooks.texture_container_4aeb50, nullptr, 0x1A5C0U, 0U, 4U),
        4U);
  }
  if (hooks.editable_key_420b17(unit) != 0U) {
    hooks.draw_bitmap_451913(
        signed_u32(pixel_x + 0x30U), signed_u32(pixel_y + 0x44U), 0x10U,
        0x10, hooks.lookup_container_47fa40(
                   hooks.texture_container_4aeb50, nullptr, 0x1A6C0U, 0U, 4U),
        4U);
  }
  if (hooks.selection_key_420b98(unit) != 0U) {
    hooks.draw_bitmap_451913(
        signed_u32(pixel_x + 0x50U), signed_u32(pixel_y + 0x44U), 0x10U,
        0x10, hooks.lookup_container_47fa40(
                   hooks.texture_container_4aeb50, nullptr, 0x1A7C0U, 0U, 4U),
        4U);
  }
  if (hooks.fourth_icon_range_420b42(unit) != 0U) {
    hooks.draw_bitmap_451913(
        signed_u32(pixel_x + 0x70U), signed_u32(pixel_y + 0x44U), 0x10U,
        0x10, hooks.lookup_container_47fa40(
                   hooks.texture_container_4aeb50, nullptr, 0x1A8C0U, 0U, 4U),
        4U);
  }

  hooks.release_frame_41e5f6();
  if (scroll_interaction != 0) {
    hooks.pump_interaction_42c600();
    hooks.scroll_cursor_455cb2(object, nullptr);
    hooks.pump_interaction_42c600();
    hooks.store_camera_state_453e81(object, nullptr, 1U);
    hooks.refresh_camera_state_453e32(object, nullptr);
  }
}

}  // namespace caocao::native
