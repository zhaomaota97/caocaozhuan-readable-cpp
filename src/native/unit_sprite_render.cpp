#include <caocao/native/unit_sprite_render.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSpriteContainer = 0x004AAB80U;
constexpr std::uintptr_t kTextureContainer = 0x004AEB50U;

std::uint32_t __fastcall default_block_mask(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  return byte_mask_is_set_425af0(object, mask) == 0U ? 0U : 1U;
}

std::uint32_t __fastcall default_field_predicate(
    const void* object, void* unused_edx) noexcept {
  return action_field_meets_fifth_44015a(object, unused_edx, 0U);
}

std::uint32_t __cdecl default_unit_class(
    std::uint32_t unit_index) noexcept {
  return unit_class_code_43e515(unit_index);
}

std::uint8_t __cdecl default_mode() noexcept {
  return fixed_condition_state_4b3d08()[5U];
}

std::uint32_t __fastcall default_record_mask(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept {
  (void)unused_edx;
  return test_record_bits_1e(static_cast<const std::uint8_t*>(record), mask);
}

std::uintptr_t __fastcall default_lookup(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer_47fa40(
      object, offset, first_index, count));
}

std::uint32_t __fastcall default_record_field(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_472c90(object);
}

std::uintptr_t __fastcall default_record_coordinates(
    const void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return pointer_offset_403360(object);
}

constexpr UnitSpriteSelectionDependencies kDefaultSelectionDependencies = {
    &default_block_mask,
    &default_field_predicate,
    &default_unit_class,
    &default_mode,
    &default_record_mask,
    &default_lookup,
};

constexpr UnitImageRenderDependencies kDefaultImageDependencies = {
    &default_record_coordinates,
    &action_code_at_tile_435991,
    &field_u8_43e320,
    &default_mode,
    &default_lookup,
    &copy_bytes_47fcfd,
    &masked_byte_copy_430a07,
    &reverse_dialog_rows_41ee53,
    &draw_map_offset_bitmap_451913,
};

constexpr MapUnitDrawDependencies kDefaultDrawDependencies = {
    &select_unit_sprite_43e572,
    &differential_unit_record_4b2c50,
    &copy_bytes_47fcfd,
    &default_block_mask,
    &default_record_field,
    &tint_session_image_430480,
    &default_record_mask,
    &default_mode,
    &adjust_palette_bitmap_43053e,
    &render_unit_image_45137c,
    &default_lookup,
    &draw_map_offset_bitmap_451913,
};

UnitSpriteSelectionDependencies selection_dependencies =
    kDefaultSelectionDependencies;
UnitImageRenderDependencies image_dependencies = kDefaultImageDependencies;
MapUnitDrawDependencies draw_dependencies = kDefaultDrawDependencies;

std::uint32_t texture_offset(bool width_is_64, std::uint32_t offset_64,
                             std::uint32_t subtraction) noexcept {
  return width_is_64 ? offset_64 : offset_64 - subtraction;
}

void draw_status_icon(
    MapUnitDrawDependencies& hooks, std::int32_t x, std::int32_t y,
    std::uint32_t mask) noexcept {
  const auto mode = hooks.condition_mode_41c2d0();
  const auto odd = (mode & 1U) != 0U;
  const auto draw = [&](std::uint32_t texture_offset_45218f,
                        std::int32_t offset_x) {
    const auto bitmap = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kTextureContainer), nullptr,
        texture_offset_45218f, 0U, 4U);
    hooks.draw_bitmap_451913(
        x + offset_x, y, 0x10U, 0x10,
        reinterpret_cast<const std::uint8_t*>(bitmap), 4U);
  };

  const auto bit2 = (mask & 2U) != 0U;
  const auto bit4 = (mask & 4U) != 0U;
  const auto bit8 = (mask & 8U) != 0U;
  // Preserve the native decision tree. The combined cases put the even
  // frame on the right and the odd frame on the left; a lone bit 4 is the
  // opposite. Collapsing these branches changes both texture and position.
  if (bit8 && bit4 && bit2) {
    draw(odd ? 0x1a2c0U : 0x1a4c0U, odd ? 4 : 0x1c);
  } else if (bit8 && bit2) {
    draw(odd ? 0x1a2c0U : 0x1a4c0U, odd ? 4 : 0x1c);
  } else if (bit8 && bit4) {
    draw(odd ? 0x1a2c0U : 0x1a3c0U, odd ? 4 : 0x1c);
  } else if (bit2 && bit4) {
    draw(odd ? 0x1a4c0U : 0x1a3c0U, odd ? 4 : 0x1c);
  } else if (bit8) {
    draw(0x1a2c0U, 4 + (odd ? 0x18 : 0));
  } else if (bit2) {
    draw(0x1a4c0U, 4 + (odd ? 0x18 : 0));
  } else if (bit4) {
    draw(0x1a3c0U, 4 + (odd ? 0x18 : 0));
  }
}

}  // namespace

UnitSpriteSelectionDependencies&
unit_sprite_selection_dependencies() noexcept {
  return selection_dependencies;
}

void reset_unit_sprite_selection_dependencies() noexcept {
  selection_dependencies = kDefaultSelectionDependencies;
}

UnitImageRenderDependencies& unit_image_render_dependencies() noexcept {
  return image_dependencies;
}

void reset_unit_image_render_dependencies() noexcept {
  image_dependencies = kDefaultImageDependencies;
}

MapUnitDrawDependencies& map_unit_draw_dependencies() noexcept {
  return draw_dependencies;
}

void reset_map_unit_draw_dependencies() noexcept {
  draw_dependencies = kDefaultDrawDependencies;
}

std::uintptr_t __cdecl select_unit_sprite_43e572(
    std::uint32_t unit_index) noexcept {
  auto& hooks = selection_dependencies;
  auto* const record = differential_unit_record_4b2c50(unit_index);
  const auto has_24 = hooks.block_mask_425af0(record, nullptr, 2U) != 0U ||
      hooks.block_mask_425af0(record, nullptr, 4U) != 0U;
  const auto predicate = hooks.field_predicate_44015a(record, nullptr) != 0U;
  std::uint32_t sprite_class = 9U;
  if (!predicate) {
    const auto unit_class = hooks.unit_class_43e515(unit_index);
    sprite_class = has_24 ? unit_class + 6U : unit_class << 1U;
  }
  if (!has_24) {
    if (hooks.record_mask_4066e0(record, nullptr, 2U) == 0U) {
      if ((hooks.condition_mode_41c2d0() & 1U) != 0U) ++sprite_class;
    } else if ((hooks.condition_mode_41c2d0() >> 2U) != 0U) {
      ++sprite_class;
    }
  }
  const auto offset = unit_index * 0x6300U + sprite_class * 0x900U;
  return hooks.lookup_container_47fa40(
      reinterpret_cast<void*>(kSpriteContainer), nullptr,
      offset, 0U, 4U);
}

void __cdecl render_unit_image_45137c(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  auto& hooks = image_dependencies;
  alignas(4) std::array<std::uint8_t, 0x1000> foreground{};
  alignas(4) std::array<std::uint8_t, 0x1000> overlay{};
  hooks.copy_47fcfd(pixels, foreground.data(), width * height);

  auto* const record = differential_unit_record_4b2c50(unit_index & 0xffU);
  const auto coordinates = hooks.record_coordinates_403360(record, nullptr);
  const auto action = hooks.action_code_435991(
      reinterpret_cast<const std::uint8_t*>(coordinates));

  const auto width_is_64 = width == 0x40U;
  std::uint32_t terrain_offset = 0U;
  switch (action) {
    case 9:
    case 10:
      terrain_offset = texture_offset(width_is_64, 0x4bc0U, 0x2400U);
      break;
    case 2:
      terrain_offset = texture_offset(width_is_64, 0x5bc0U, 0x2b00U);
      break;
    case 1:
      terrain_offset = texture_offset(width_is_64, 0x6bc0U, 0x3200U);
      break;
    case 7:
      terrain_offset = texture_offset(width_is_64, 0x7bc0U, 0x3900U);
      break;
    default:
      break;
  }
  if (terrain_offset != 0U) {
    const auto texture = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kTextureContainer), nullptr,
        terrain_offset, 0U, 4U);
    hooks.masked_copy_430a07(
        foreground.data(),
        reinterpret_cast<const std::uint8_t*>(texture),
        width, height, 0U);
  }

  if (action == 13U) {
    const auto unit_class = hooks.class_byte_43e320(record);
    const auto parity = static_cast<std::uint32_t>(
        hooks.condition_mode_41c2d0() & 1U) * width * height;
    std::uint32_t offset = 0U;
    switch (unit_class) {
      case 0:
        offset = texture_offset(width_is_64, 0x14dc0U, 0x4400U) + parity;
        break;
      case 1:
        offset = texture_offset(width_is_64, 0x16dc0U, 0x5200U) + parity;
        break;
      case 2:
        offset = texture_offset(width_is_64, 0x12dc0U, 0x3600U) + parity;
        break;
      case 3:
        offset = texture_offset(width_is_64, 0x16dc0U, 0x5200U) + parity;
        break;
      default:
        break;
    }
    const auto source = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kTextureContainer), nullptr,
        offset, 0U, 4U);
    if (unit_class == 1U) {
      hooks.reverse_rows_41ee53(
          static_cast<std::uint16_t>(width), static_cast<std::int32_t>(height),
          source, reinterpret_cast<std::uintptr_t>(overlay.data()));
    } else {
      hooks.copy_47fcfd(reinterpret_cast<const void*>(source),
                        overlay.data(), width * height);
    }
    hooks.masked_copy_430a07(
        foreground.data(), overlay.data(), width, height, 0U);
  }

  hooks.draw_bitmap_451913(
      x, y, width, static_cast<std::int32_t>(height),
      foreground.data(), 4U);

  if (action == 13U) {
    const auto unit_class = hooks.class_byte_43e320(record);
    const auto parity = static_cast<std::uint32_t>(
        hooks.condition_mode_41c2d0() & 1U) * 0x900U;
    std::uint32_t offset = 0U;
    switch (unit_class) {
      case 0: offset = 0xd3c0U + parity; break;
      case 1: offset = 0xe5c0U + parity; break;
      case 2: offset = 0xc1c0U + parity; break;
      case 3: offset = 0xe5c0U + parity; break;
      default: break;
    }
    const auto source = hooks.lookup_container_47fa40(
        reinterpret_cast<void*>(kTextureContainer), nullptr,
        offset, 0U, 4U);
    if (unit_class == 1U) {
      hooks.reverse_rows_41ee53(
          0x30U, 0x30, source,
          reinterpret_cast<std::uintptr_t>(foreground.data()));
    } else {
      hooks.copy_47fcfd(reinterpret_cast<const void*>(source),
                        foreground.data(), 0x900U);
    }
    hooks.draw_bitmap_451913(
        static_cast<std::int32_t>(x + ((width - 0x30U) >> 1U)),
        static_cast<std::int32_t>(y + ((height - 0x30U) >> 1U)),
        0x30U, 0x30, foreground.data(), 4U);
  }
}

void __cdecl draw_map_unit_43eb1f(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept {
  auto& hooks = map_unit_draw_dependencies();
  alignas(4) std::array<std::uint8_t, 0x900> pixels{};
  auto* const record = hooks.unit_record_4b2c50(unit_index & 0xffU);
  const auto source = static_cast<std::uintptr_t>(
      hooks.select_sprite_43e572(unit_index));
  hooks.copy_47fcfd(reinterpret_cast<const void*>(source),
                    pixels.data(), 0x900U);

  if (hooks.block_mask_425af0(record, nullptr, 2U) != 0U &&
      hooks.block_mask_425af0(record, nullptr, 4U) != 0U &&
      hooks.field_472c90(record, nullptr) != 0U) {
    hooks.tint_430480(pixels.data(), 0x30, 0x30, 4U);
  }
  if (hooks.record_mask_4066e0(record, nullptr, 0x10U) != 0U &&
      (hooks.condition_mode_41c2d0() & 3U) > 1U) {
    hooks.adjust_43053e(pixels.data(), 0x30, 0x30, 4U, 8U, 4U);
  }

  hooks.render_image_45137c(x, y, 0x30U, 0x30, unit_index, pixels.data());
  draw_status_icon(
      hooks, x, y,
      hooks.record_mask_4066e0(record, nullptr, 0xffU));
}

}  // namespace caocao::native
