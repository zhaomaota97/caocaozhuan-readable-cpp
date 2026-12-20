#include <caocao/native/dialog_window.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDialogWindowContainer = 0x004AAB68U;
constexpr std::size_t kLayerSlots = 6;
constexpr std::size_t kLayerCountOffset = 0x78;
constexpr std::size_t kLayerTupleSize = 0x18;
constexpr std::size_t kLayerAreaOffset = 0x60;

std::uint32_t add_wrap(std::uint32_t first, std::uint32_t second) noexcept {
  return first + second;
}

std::int32_t signed_bits(std::uint32_t value) noexcept {
  std::int32_t result = 0;
  std::memcpy(&result, &value, sizeof(result));
  return result;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_direct_u32(std::uint8_t* destination,
                      std::uint32_t value) noexcept {
  std::memcpy(destination, &value, sizeof(value));
}

std::uint8_t* layer_pointer(void* object, std::size_t slot,
                            std::size_t tuple_offset) noexcept {
  return static_cast<std::uint8_t*>(object) + slot * 4U + tuple_offset;
}

std::uint32_t __fastcall default_container(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      object, offset, first_index, count);
}

void __cdecl default_prepare_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  set_selected_surface_mode_47d1ca(7U);
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

DialogWindowDependencies dependencies = {
    &unsigned_saturating_subtract_47fa9e,
    &default_container,
    &default_prepare_bitmap,
    &draw_surface_bitmap_47e09b,
    &retain_render_frame_41e5db,
    &release_render_frame_41e5f6,
    &select_surface_draw_base_47cae3,
    &set_selected_surface_mode_47d1ca,
    &configure_selected_primary_surface_47d1f1,
    &draw_surface_clipped_line_47d4be,
};

}  // namespace

DialogWindowDependencies& dialog_window_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_window_dependencies() noexcept {
  dependencies = {
      &unsigned_saturating_subtract_47fa9e,
      &default_container,
      &default_prepare_bitmap,
      &draw_surface_bitmap_47e09b,
      &retain_render_frame_41e5db,
      &release_render_frame_41e5f6,
      &select_surface_draw_base_47cae3,
      &set_selected_surface_mode_47d1ca,
      &configure_selected_primary_surface_47d1f1,
      &draw_surface_clipped_line_47d4be,
  };
}

void __fastcall prepare_dialog_window_47349c(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept {
  auto& current = dialog_window_dependencies();
  x = current.subtract(x, 1U);
  y = current.subtract(y, 1U);
  width = add_wrap(width, 4U);
  height = add_wrap(height, 4U);

  auto* count_byte = static_cast<std::uint8_t*>(object) +
                     kLayerCountOffset;
  const std::size_t slot = *count_byte;
  store_direct_u32(layer_pointer(object, slot, 0x00U), x);
  store_direct_u32(layer_pointer(object, slot, 0x18U), y);
  store_direct_u32(layer_pointer(object, slot, 0x30U), width);
  store_direct_u32(layer_pointer(object, slot, 0x48U), height);
  store_direct_u32(layer_pointer(object, slot, kLayerAreaOffset),
                   width * height);

  std::uint32_t total = 0;
  for (std::uint32_t index = 0; index < slot; ++index) {
    total = add_wrap(total, load_u32(layer_pointer(object, index,
                                                   kLayerAreaOffset), 0U));
  }
  if (slot < kLayerSlots) {
    *count_byte = static_cast<std::uint8_t>(slot + 1U);
  }

  const auto bitmap = current.container(
      reinterpret_cast<void*>(kDialogWindowContainer), nullptr, total, 0U,
      4U);
  current.prepare_bitmap(signed_bits(x), signed_bits(y), width,
                         signed_bits(height),
                         reinterpret_cast<const std::uint8_t*>(
                             static_cast<std::uintptr_t>(bitmap)));
}

void __fastcall draw_dialog_window_background_473202(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept {
  (void)object;
  auto& current = dialog_window_dependencies();
  const std::uint32_t style_mask = style != 0U ? 0xFFFFFFFFU : 0U;
  const std::uint32_t tile_offset = (style_mask & 0x1E00U) + 0x18DC0U;
  const std::uint32_t top_color = (style_mask & 0xFFFFFF95U) + 0x83U;
  const std::uint32_t border_color = (style_mask & 0xFFFFFF93U) + 0x80U;

  current.retain_frame();
  current.select_surface(signed_bits(mode));
  current.set_surface_mode(7U);
  current.configure_surface(4U, 0x1FU, 0U);

  const std::uint32_t x_end = add_wrap(x, width);
  const std::uint32_t y_end = add_wrap(y, height);
  for (std::uint32_t row = y; row < y_end; row = add_wrap(row, 0x30U)) {
    for (std::uint32_t column = x; column < x_end;
         column = add_wrap(column, 0x30U)) {
      const auto bitmap = current.container(
          reinterpret_cast<void*>(0x004AEB50U), nullptr, tile_offset, 0U,
          4U);
      current.draw_bitmap(
          signed_bits(column), signed_bits(row), 0x30U, 0x30,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(bitmap)));
    }
  }

  for (std::uint32_t index = 0; index < 3U; ++index) {
    current.configure_surface(4U, top_color + index * 2U, 0U);
    if (mode == 0U) {
      const std::uint32_t bottom = add_wrap(add_wrap(y, height), index);
      current.draw_line(
          signed_bits(add_wrap(x, index)), signed_bits(bottom),
          signed_bits(x_end), signed_bits(bottom), 0xFFFFU);
      const std::uint32_t right = add_wrap(add_wrap(x, index), width);
      current.draw_line(
          signed_bits(right), signed_bits(add_wrap(y, index)),
          signed_bits(right), signed_bits(add_wrap(add_wrap(y, height), 2U)),
          0xFFFFU);
    } else {
      const std::uint32_t bottom = add_wrap(add_wrap(y, height), index);
      current.draw_line(
          signed_bits(x), signed_bits(bottom), signed_bits(x_end),
          signed_bits(bottom), 0xFFFFU);
      const std::uint32_t right = add_wrap(add_wrap(x, index), width);
      current.draw_line(
          signed_bits(right), signed_bits(y), signed_bits(right),
          signed_bits(add_wrap(add_wrap(y, height), 2U)), 0xFFFFU);
    }
  }

  current.configure_surface(4U, border_color, 0U);
  const std::uint32_t top = add_wrap(y, 0xFFFFFFFFU);
  current.draw_line(signed_bits(x), signed_bits(top), signed_bits(x_end),
                    signed_bits(top), 0xFFFFU);
  const std::uint32_t left = add_wrap(x, 0xFFFFFFFFU);
  current.draw_line(signed_bits(left), signed_bits(top), signed_bits(left),
                    signed_bits(y_end), 0xFFFFU);
  current.configure_surface(4U, 0x1FU, 0U);
  current.select_surface(0U);
  current.release_frame();
}

void __fastcall draw_dialog_window_top_layer_473623(
    void* object, void*) noexcept {
  auto& current = dialog_window_dependencies();
  decrement_nonzero_u8_4735fe(object);

  const std::size_t slot =
      static_cast<const std::uint8_t*>(object)[kLayerCountOffset];
  std::uint32_t total = 0;
  for (std::uint32_t index = 0; index < slot; ++index) {
    total = add_wrap(total, load_u32(layer_pointer(object, index,
                                                   kLayerAreaOffset), 0U));
  }

  current.select_surface(0);
  current.configure_surface(4U, 0x1FU, 0U);
  current.retain_frame();
  const auto bitmap = current.container(
      reinterpret_cast<void*>(kDialogWindowContainer), nullptr, total, 0U,
      4U);
  current.draw_bitmap(
      signed_bits(load_u32(layer_pointer(object, slot, 0x00U), 0U)),
      signed_bits(load_u32(layer_pointer(object, slot, 0x18U), 0U)),
      load_u32(layer_pointer(object, slot, 0x30U), 0U),
      signed_bits(load_u32(layer_pointer(object, slot, 0x48U), 0U)),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(bitmap)));
  current.release_frame();
}

}  // namespace caocao::native
