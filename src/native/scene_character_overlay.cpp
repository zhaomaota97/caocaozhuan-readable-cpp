#include <caocao/native/scene_character_overlay.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_coordinate_label.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/action_form_tile.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr const char* kUnitSpecialResource = "UNIT_SPC.E5";
constexpr std::size_t kLinkTableOffset = 0x0dU;
constexpr std::size_t kCoordinateOffsetBase = 0x84U;
constexpr std::size_t kSelectedUnitOffset = 0x254U;
constexpr std::size_t kUnitFlagsOffset = 0x255U;
constexpr std::size_t kMaximumUnits = 0x74U;
constexpr std::size_t kResourceSlotSize = 0x900U;
constexpr std::size_t kResourceSecondarySlot = 0x1200U;
constexpr std::size_t kResourceSelectedSlot = 0x1b00U;
constexpr std::size_t kResourceAlternateSelectedSlot = 0x2400U;
constexpr std::size_t kResourceRecordSize = 0x104U;

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  std::int32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* __fastcall default_reset_resource(
    void* resource, void*) noexcept {
  return clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_close_resource(
    void* resource, void*) noexcept {
  return close_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint32_t __fastcall default_release_resource(
    void* resource, void*) noexcept {
  return release_owned_handle(static_cast<std::uint32_t*>(resource));
}

std::uint8_t __fastcall default_action_icon(
    const void* record, void*, std::uint32_t selector) noexcept {
  return record_action_icon(
      static_cast<const std::uint32_t*>(record), nullptr, selector);
}

std::uint8_t __fastcall default_record_state(
    const void* record, void*) noexcept {
  return field_u8_default_state(record);
}

std::uint32_t __fastcall default_record_mask(
    const void* record, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set(record, mask);
}

std::uint8_t* __fastcall default_copy_prefix(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

void __cdecl default_draw_tile(std::int32_t x, std::int32_t y) noexcept {
  draw_action_form_tile(x, y);
}

void __cdecl default_render_image(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  render_unit_image(x, y, width, height, unit_index, pixels);
}

void __cdecl default_draw_coordinate(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept {
  draw_unit_coordinate_label(unit_index, value, color, shadow_index);
}

const SceneCharacterOverlayDependencies kDefaultDependencies = {
    &default_reset_resource,
    &default_open_resource,
    &decode_lzss_resource,
    &default_close_resource,
    &default_release_resource,
    &default_action_icon,
    &default_record_state,
    &default_record_mask,
    &tint_session_image,
    &default_copy_prefix,
    &tile_origin_pixels,
    &camera_relative_tile,
    &retain_render_frame,
    &default_draw_tile,
    &default_render_image,
    &default_draw_coordinate,
    &release_render_frame,
    &reverse_dialog_rows,
};

SceneCharacterOverlayDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneCharacterOverlayDependencies&
scene_character_overlay_dependencies() noexcept {
  return dependencies;
}

void reset_scene_character_overlay_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_scene_character_overlay(
    void* object, void* unused_edx, std::int32_t character, void* frame,
    std::int32_t frame_selector,
    const SceneCharacterOverlayDependencies& hooks) noexcept {
  (void)unused_edx;
  (void)frame_selector;
  if (character != 1) return;

  std::array<std::uint8_t, kResourceRecordSize> resource{};
  (void)hooks.reset_resource(resource.data(), nullptr);
  (void)hooks.open_resource(resource.data(), nullptr, kUnitSpecialResource);

  for (std::size_t index = 0U; index < kMaximumUnits; ++index) {
    const auto linked_unit = load_u8(object, kLinkTableOffset + index);
    if (linked_unit == 0xffU) break;

    auto* const record = differential_unit_record(linked_unit);
    const auto icon = static_cast<std::int32_t>(hooks.action_icon(
        record, nullptr, static_cast<std::uint32_t>(linked_unit)));
    auto resource_slot = static_cast<std::size_t>(hooks.decode_resource(
        resource.data(), nullptr, icon, static_cast<std::uint8_t*>(frame)));

    const auto flags = load_u8(object, kUnitFlagsOffset + index);
    const auto selected = load_u8(object, kSelectedUnitOffset);
    bool draw = true;
    if ((flags & 0xc0U) == 0x40U && flags == selected) {
      resource_slot = kResourceSelectedSlot;
    } else if ((flags & 0xc0U) == 0x80U && flags == selected) {
      resource_slot = kResourceAlternateSelectedSlot;
    } else if (flags == 0U) {
      switch (hooks.record_state(record, nullptr)) {
        case 0U:
          resource_slot = kResourceSlotSize;
          break;
        case 1U:
          resource_slot = kResourceSecondarySlot;
          hooks.reverse_rows(
              0x30U, 0x30,
              reinterpret_cast<std::uintptr_t>(frame) + kResourceSecondarySlot,
              reinterpret_cast<std::uintptr_t>(frame) + kResourceSelectedSlot);
          resource_slot += kResourceSlotSize;
          break;
        case 2U:
          resource_slot = 0U;
          break;
        case 3U:
          resource_slot = kResourceSecondarySlot;
          break;
        default:
          break;
      }
    } else {
      draw = false;
    }

    if (!draw) continue;

    auto* const pixels = static_cast<std::uint8_t*>(frame) + resource_slot;
    if (hooks.record_mask(record, nullptr, 2U) != 0U &&
        hooks.record_mask(record, nullptr, 4U) != 0U) {
      hooks.shade(pixels, 0x30, 0x30, 4U);
    }

    std::uint16_t coordinates = 0U;
    (void)hooks.copy_prefix(
        reinterpret_cast<std::uint8_t*>(&coordinates),
        nullptr, static_cast<const std::uint8_t*>(record) + 6U);
    const auto origin = hooks.tile_origin(coordinates);
    const auto x = static_cast<std::int32_t>(origin & 0xffffffffU);
    const auto y = static_cast<std::int32_t>(origin >> 32U);

    std::uint16_t relative_coordinates = 0U;
    (void)hooks.copy_prefix(
        reinterpret_cast<std::uint8_t*>(&coordinates),
        nullptr,
        reinterpret_cast<const std::uint8_t*>(
            hooks.relative_tile(&relative_coordinates, coordinates)));

    hooks.retain_frame();
    hooks.draw_tile(
        static_cast<std::uint8_t>(coordinates),
        static_cast<std::uint8_t>(coordinates >> 8U));
    const auto image_unit = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(pixels) & 0xffffff00U) | linked_unit;
    hooks.render_image(x, y, 0x30U, 0x30U, image_unit, pixels);

    const auto offset = load_i32(
        object, kCoordinateOffsetBase + index * sizeof(std::int32_t));
    if (offset < 0) {
      hooks.draw_coordinate(
          linked_unit, static_cast<std::uint32_t>(0U - offset),
          flags == 0x90U ? 0x45U : 0x12U, 0x18U);
    } else if (offset > 0) {
      hooks.draw_coordinate(
          linked_unit, static_cast<std::uint32_t>(offset),
          flags == 0x50U ? 0x45U : 0x12U, 0x18U);
    }
    hooks.release_frame();
  }

  (void)hooks.close_resource(resource.data(), nullptr);
  (void)hooks.release_resource(resource.data(), nullptr);
}

}  // namespace caocao::native
