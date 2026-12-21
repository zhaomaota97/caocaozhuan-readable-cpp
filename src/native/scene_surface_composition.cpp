#include <caocao/native/scene_surface_composition.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/palette_blend.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_dialog_ui.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_i32(void* object, std::size_t offset, std::int32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::uint8_t* pointer_field(void* object, std::size_t offset) noexcept {
  return reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

const std::uint8_t* const_pointer_field(
    const void* object, std::size_t offset) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(load_u32(object, offset)));
}

std::uint8_t map_rgb(const std::uint8_t* palette,
                     std::uint8_t color) noexcept {
  const auto* const lookup = palette_blend_state().lookup_4b1b28.data();
  const auto offset = static_cast<std::size_t>(color) * 3U;
  const auto index = static_cast<std::uint32_t>(palette[offset]) * 0x100U +
                     static_cast<std::uint32_t>(palette[offset + 1U]) * 0x10U +
                     palette[offset + 2U];
  return lookup[index & 0xfffU];
}

std::uint32_t __fastcall default_advance(
    void* object, std::uint32_t amount) noexcept {
  return increment_and_read_402544(object, amount);
}

constexpr SceneSurfaceCompositionDependencies kDefaultDependencies = {
    &configure_selected_primary_surface_47d1f1,
    &update_surface_frame_counter_47eba5,
    &draw_surface_bitmap_47e09b,
    &capture_surface_bitmap_47e251,
    &default_advance,
    &render_shaded_bitmap_43030e,
    &draw_layered_bitmap_430369,
    &blend_layered_bitmaps_4300c8,
};

SceneSurfaceCompositionDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneSurfaceCompositionDependencies&
scene_surface_composition_dependencies() noexcept {
  return dependencies;
}

void reset_scene_surface_composition_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void blend_layered_bitmaps_4300c8(
    std::int32_t width, std::int32_t height,
    const std::uint8_t* mask, const std::uint8_t* blend_mask,
    const std::uint8_t* source, std::uint8_t* destination,
    const std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept {
  const auto pixel_count = static_cast<std::uint32_t>(width) *
                           static_cast<std::uint32_t>(height);
  const auto& state = palette_blend_state();
  const auto* const mask_palette = optional_palette != nullptr
                                       ? optional_palette
                                       : state.palette_497770.data();

  for (std::uint32_t index = 0; index < pixel_count; ++index) {
    const auto mask_index = static_cast<std::size_t>(mask[index]);
    if (mask_index == 0U) {
      destination[index] = source[index];
      continue;
    }
    const auto alpha = static_cast<std::uint32_t>(blend_mask[index]);
    if (alpha == 0U && factor == 0U) {
      destination[index] = source[index];
      continue;
    }

    const auto palette_offset = mask_index * 3U;
    const auto mask_sum =
        static_cast<std::uint32_t>(mask_palette[palette_offset]) +
        static_cast<std::uint32_t>(mask_palette[palette_offset + 1U]) +
        static_cast<std::uint32_t>(mask_palette[palette_offset + 2U]);
    const auto source_weight = static_cast<std::uint32_t>(0x100U - alpha);
    const auto mask_weight = static_cast<std::uint32_t>(0x100U) -
                             static_cast<std::uint32_t>(
                                 (mask_sum / 3U) *
                                 static_cast<std::uint32_t>(factor));
    const auto blended_weight = (source_weight * mask_weight) >> 8U;

    if (alpha == 0xffU) {
      destination[index] = map_rgb(mask_palette, mask[index]);
      continue;
    }

    const auto source_offset =
        static_cast<std::size_t>(source[index]) * 3U;
    const auto source_blend = static_cast<std::uint32_t>(0x100U) -
        ((blended_weight *
          (static_cast<std::uint32_t>(0x10U) -
           static_cast<std::uint32_t>(factor))) >> 4U);
    std::uint8_t rgb[3]{};
    for (std::size_t channel = 0; channel < 3U; ++channel) {
      const auto mixed =
          (static_cast<std::uint32_t>(
               state.palette_497770[source_offset + channel]) *
               blended_weight +
           static_cast<std::uint32_t>(mask_palette[palette_offset + channel]) *
               source_blend) >> 8U;
      const auto narrowed = static_cast<std::uint8_t>(mixed);
      rgb[channel] = narrowed > 0x0fU ? 0x0fU : narrowed;
    }
    const auto lookup_index = static_cast<std::uint32_t>(rgb[0]) * 0x100U +
                              static_cast<std::uint32_t>(rgb[1]) * 0x10U +
                              rgb[2];
    destination[index] = state.lookup_4b1b28[lookup_index & 0xfffU];
  }
}

void draw_layered_bitmap_430369(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* mask,
    const std::uint8_t* blend_mask, const std::uint8_t* source,
    std::uint8_t* destination, std::uint32_t ignored_mode,
    const std::uint8_t* optional_palette,
    std::uint8_t factor) noexcept {
  (void)ignored_mode;
  dependencies.blend_layers(
      static_cast<std::int32_t>(width), height, mask, blend_mask, source,
      destination, optional_palette, factor);
  dependencies.configure_surface(0U, 0U, 0U);
  dependencies.draw_bitmap(x, y, width, height, destination);
}

void __fastcall render_scene_surface_402cb5(
    void* object, void* unused_edx, std::int32_t center_x, std::int32_t center_y,
    std::uint32_t force_redraw) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto width = load_i32(object, 0x24);
  const auto height = load_i32(object, 0x28);
  const auto target_x = center_x - width / 2;
  const auto target_y = center_y - height / 2;

  hooks.configure_surface(0U, 0U, 0U);
  (void)hooks.advance_frame(0);

  const auto screen_x = target_x + load_i32(object, 0x38);
  const auto screen_y = target_y + load_i32(object, 0x3c);
  if (force_redraw != 0U || load_i32(object, 0x5c) != screen_x ||
      load_i32(object, 0x60) != load_i32(object, 0x3c)) {
    if (force_redraw == 0U) {
      hooks.draw_bitmap(
          load_i32(object, 0x5c), load_i32(object, 0x60),
          static_cast<std::uint32_t>(width), height,
          const_pointer_field(object, 0x50));
    }
    store_i32(object, 0x5c, screen_x);
    store_i32(object, 0x60, screen_y);
    hooks.capture_bitmap(
        screen_x, screen_y, static_cast<std::uint32_t>(width), height,
        pointer_field(object, 0x50));
  }

  if (load_u32(object, 0x0cU) == 0U) {
    store_i32(object, 0x54, load_i32(object, 0x44));
  } else if (load_u32(object, 0x54U) == 0U) {
    const auto product = product_fields_4036c0(object);
    store_i32(object, 0x54, static_cast<std::int32_t>(hooks.advance(
                                  object, product)));
  }

  const auto* const local_mask =
      static_cast<const std::uint8_t*>(object)[0x31U] < 0x28U
          ? const_pointer_field(object, 0x4c)
          : nullptr;
  if (load_u32(object, 0x34U) == 0U) {
    if (static_cast<const std::uint8_t*>(object)[0x32U] == 0U &&
        local_mask == nullptr) {
      hooks.draw_bitmap(
          screen_x, screen_y, static_cast<std::uint32_t>(width), height,
          const_pointer_field(object, 0x50));
      hooks.configure_surface(4U, 0U, 0U);
      hooks.draw_bitmap(
          screen_x, screen_y, static_cast<std::uint32_t>(width), height,
          const_pointer_field(object, 0x44));
    } else {
      hooks.shade_layers(
          screen_x, screen_y, static_cast<std::uint32_t>(width), height,
          const_pointer_field(object, 0x44), pointer_field(object, 0x50),
          pointer_field(object, 0x54), 4U,
          static_cast<const std::uint8_t*>(object)[0x32U], 0,
          const_cast<std::uint8_t*>(local_mask),
          static_cast<const std::uint8_t*>(object)[0x33U]);
    }
  } else {
    hooks.draw_layers(
        screen_x, screen_y, static_cast<std::uint32_t>(width), height,
        const_pointer_field(object, 0x44),
        const_pointer_field(object, 0x48),
        const_pointer_field(object, 0x50), pointer_field(object, 0x54), 4U,
        local_mask,
        static_cast<const std::uint8_t*>(object)[0x33U]);
  }
  (void)hooks.advance_frame(1);
}

}  // namespace caocao::native
