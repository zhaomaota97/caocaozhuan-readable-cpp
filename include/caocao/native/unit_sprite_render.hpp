#pragma once

#include <cstdint>

namespace caocao::native {

using UnitSpriteMaskEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using UnitSpriteFieldEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using UnitSpriteClassEntry = std::uint32_t(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using UnitSpriteSelectEntry = std::uintptr_t(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using UnitSpriteModeEntry = std::uint8_t(__cdecl*)() noexcept;
using UnitSpriteLookupEntry = std::uintptr_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using UnitSpriteCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t bytes) noexcept;
using UnitSpriteMaskedCopyEntry = void(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source,
    std::uint32_t width, std::uint32_t rows,
    std::uint32_t replacement) noexcept;
using UnitSpriteReverseEntry = void(__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept;
using UnitSpriteBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept;
using UnitSpriteTintEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t shade) noexcept;
using UnitSpriteAdjustEntry = void(__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t blue, std::uint8_t green, std::uint8_t red) noexcept;
using UnitSpriteRecordEntry = std::uint8_t*(__cdecl*)(
    std::uint32_t unit_index) noexcept;
using UnitSpriteRecordMaskEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using UnitSpriteRecordFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitSpriteRecordByteEntry = std::uint8_t(__cdecl*)(
    const void* record) noexcept;
using UnitSpriteRecordPointerEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitSpriteByteFromPointerEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* object) noexcept;
using UnitSpriteCompositeEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;

struct UnitSpriteSelectionDependencies {
  UnitSpriteMaskEntry block_mask_425af0;
  UnitSpriteFieldEntry field_predicate_44015a;
  UnitSpriteClassEntry unit_class_43e515;
  UnitSpriteModeEntry condition_mode_41c2d0;
  UnitSpriteMaskEntry record_mask_4066e0;
  UnitSpriteLookupEntry lookup_container_47fa40;
};

struct UnitImageRenderDependencies {
  UnitSpriteRecordPointerEntry record_coordinates_403360;
  UnitSpriteByteFromPointerEntry action_code_435991;
  UnitSpriteRecordByteEntry class_byte_43e320;
  UnitSpriteModeEntry condition_mode_41c2d0;
  UnitSpriteLookupEntry lookup_container_47fa40;
  UnitSpriteCopyEntry copy_47fcfd;
  UnitSpriteMaskedCopyEntry masked_copy_430a07;
  UnitSpriteReverseEntry reverse_rows_41ee53;
  UnitSpriteBitmapEntry draw_bitmap_451913;
};

struct MapUnitDrawDependencies {
  UnitSpriteSelectEntry select_sprite_43e572;
  UnitSpriteRecordEntry unit_record_4b2c50;
  UnitSpriteCopyEntry copy_47fcfd;
  UnitSpriteMaskEntry block_mask_425af0;
  UnitSpriteFieldEntry field_472c90;
  UnitSpriteTintEntry tint_430480;
  UnitSpriteRecordMaskEntry record_mask_4066e0;
  UnitSpriteModeEntry condition_mode_41c2d0;
  UnitSpriteAdjustEntry adjust_43053e;
  UnitSpriteCompositeEntry render_image_45137c;
  UnitSpriteLookupEntry lookup_container_47fa40;
  UnitSpriteBitmapEntry draw_bitmap_451913;
};

UnitSpriteSelectionDependencies& unit_sprite_selection_dependencies() noexcept;
void reset_unit_sprite_selection_dependencies() noexcept;
UnitImageRenderDependencies& unit_image_render_dependencies() noexcept;
void reset_unit_image_render_dependencies() noexcept;
MapUnitDrawDependencies& map_unit_draw_dependencies() noexcept;
void reset_map_unit_draw_dependencies() noexcept;

// Native function 0x0043E572. Select the decoded 48-by-48 sprite block from
// fixed container 0x004AAB80 using unit index, state masks, action predicate,
// unit class and condition-mode bits.
std::uintptr_t __cdecl select_unit_sprite_43e572(
    std::uint32_t unit_index) noexcept;

// Native function 0x0045137C. Copy the supplied unit pixels, apply terrain
// masks for actions 1, 2, 7, 9 and 10, compose class-dependent action-13
// overlays, draw the result, then draw the centered action-13 status icon.
void __cdecl render_unit_image_45137c(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept;

// Native function 0x0043EB1F. Decode and shade one unit sprite, delegate its
// class-specific terrain composition, then draw the native status-icon branch
// selected by record byte 0x1E and the condition-mode parity.
void __cdecl draw_map_unit_43eb1f(
    std::int32_t x, std::int32_t y, std::uint32_t unit_index) noexcept;

}  // namespace caocao::native
