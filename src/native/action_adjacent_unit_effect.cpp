#include <caocao/native/action_adjacent_unit_effect.hpp>

#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/lzss.hpp>
#include <caocao/native/map_camera_alignment.hpp>
#include <caocao/native/memory_copy.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/session_initialization.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/unit_sprite_render.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kImageContainer = 0x004AE4C8U;
constexpr std::uintptr_t kMapState = 0x004B4250U;
constexpr std::uintptr_t kTimingState = 0x004B1B18U;
constexpr const char* kUnitSpecialResource = "UNIT_SPC.E5";
constexpr std::uint32_t kFrameBytes = 0x900U;

std::uintptr_t __fastcall default_record_coordinates(
    const void* record, void*) noexcept {
  return pointer_offset_default_coordinates(record);
}

std::uint8_t* __fastcall default_set_coordinates(
    std::uint8_t* coordinates, void*, std::uint32_t first,
    std::uint32_t second) noexcept {
  return set_configuration_pair(coordinates, first, second);
}

std::uint8_t* __fastcall default_copy_coordinates(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_record_prefix(destination, source);
}

std::uint8_t* __cdecl default_unit_record(std::uint32_t index) noexcept {
  return differential_unit_record(index & 0xFFU);
}

bool __fastcall default_same_group(const void* record, void*) noexcept {
  return record_byte_04_is_below_23(
      static_cast<const std::uint8_t*>(record));
}

std::uint8_t __fastcall default_configuration_type(
    const void* record, void*) noexcept {
  return configuration_byte_0c(static_cast<const std::uint8_t*>(record));
}

void __fastcall default_reset_resource(void* resource, void*) noexcept {
  (void)clear_first_u32_and_return(resource);
}

bool __fastcall default_open_resource(
    void* resource, void*, const char* path) noexcept {
  return read_lzss_resource(resource, path);
}

std::uint32_t __fastcall default_image_container_extent(
    void* container, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer(container, offset, first_index, count);
}

std::uint32_t __fastcall default_decode_resource(
    void* resource, void*, std::int32_t index, void* output) noexcept {
  return decompress_lzss_resource(
      resource, index, static_cast<std::uint8_t*>(output));
}

std::uint8_t __fastcall default_unit_class_byte(
    const void* record, void*) noexcept {
  return field_u8_default_unit_is_friendly(record);
}

std::uint8_t __fastcall default_action_icon(
    const std::uint32_t* record, void*, std::uint32_t unit_class) noexcept {
  return record_action_icon(record, nullptr, unit_class);
}

std::uint32_t __fastcall default_close_resource(
    std::uint32_t* resource) noexcept {
  return close_owned_handle(resource);
}

void __cdecl default_reverse_rows(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination) noexcept {
  reverse_dialog_rows(width, rows, source, destination);
}

void __fastcall default_set_map_origin(
    void* map, void*, std::uint8_t x, std::uint8_t y) noexcept {
  set_map_origin(map, nullptr, x, y);
}

std::uint64_t __cdecl default_tile_origin(
    std::uint16_t coordinates) noexcept {
  return tile_origin_pixels(coordinates);
}

std::uint16_t* __cdecl default_relative_tile(
    std::uint16_t* output, std::uint32_t coordinates) noexcept {
  return camera_relative_tile(output, coordinates);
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

void __fastcall default_set_deadline(
    void* timing, void*, std::uint32_t amount) noexcept {
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __cdecl default_wait_for_timing() noexcept {
  wait_for_timing();
}

std::uint32_t __fastcall default_destroy_resource(
    std::uint32_t* resource) noexcept {
  return destroy_action_record(resource);
}

constexpr ActionAdjacentUnitEffectDependencies kDefaultDependencies = {
    &default_record_coordinates,
    &default_set_coordinates,
    &action_neighbor_coordinates,
    &default_copy_coordinates,
    &action_occupant_at_tile,
    &default_unit_record,
    &action_class_default_action_class,
    &default_same_group,
    &default_configuration_type,
    &default_reset_resource,
    &default_open_resource,
    &default_image_container_extent,
    &default_decode_resource,
    &default_unit_class_byte,
    &default_action_icon,
    &default_close_resource,
    &default_reverse_rows,
    &copy_bytes,
    &default_set_map_origin,
    &default_tile_origin,
    &default_relative_tile,
    &retain_render_frame,
    &default_draw_tile,
    &default_render_image,
    &release_render_frame,
    &default_set_deadline,
    &default_wait_for_timing,
    &default_destroy_resource,
};

ActionAdjacentUnitEffectDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionAdjacentUnitEffectDependencies&
action_adjacent_unit_effect_dependencies() noexcept {
  return dependencies;
}

void reset_action_adjacent_unit_effect_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall animate_action_adjacent_unit_effect(
    void* source_unit, void*) noexcept {
  auto& hooks = dependencies;
  const auto* const source_coordinates = reinterpret_cast<const std::uint8_t*>(
      hooks.record_coordinates(source_unit, nullptr));

  std::uint8_t coordinates[2]{};
  (void)hooks.set_coordinates(coordinates, nullptr, 0xFFU, 0xFFU);
  std::uint32_t matched = 0U;
  std::array<std::uint32_t, 0x41> resource{};
  hooks.reset_resource(resource.data(), nullptr);

  for (std::uint32_t direction = 0U; direction < 8U; ++direction) {
    (void)hooks.copy_coordinates(
        coordinates, nullptr,
        hooks.neighbor_coordinates(source_coordinates, direction));
    if (coordinates[0] == 0xFFU) continue;

    const auto occupant = hooks.tile_occupant(coordinates);
    if (occupant == 0xFFU) continue;

    auto* const target = hooks.unit_record(occupant);
    if (hooks.action_class(target, nullptr) != 0x0CU) continue;
    const auto target_group = hooks.same_group(target, nullptr);
    const auto source_group = hooks.same_group(source_unit, nullptr);
    if (target_group != source_group) continue;
    if (hooks.configuration_type(target, nullptr) != 2U) continue;

    (void)hooks.open_resource(resource.data(), nullptr, kUnitSpecialResource);
    const auto image_6900 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
    const auto icon = hooks.action_icon(
        reinterpret_cast<const std::uint32_t*>(target), nullptr,
        hooks.unit_class_byte(target, nullptr));
    (void)hooks.decode_resource(
        resource.data(), nullptr, icon,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(image_6900)));
    (void)hooks.close_resource(resource.data());

    const auto image_0 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0U, 0U, 4U);
    const auto image_6900_second = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x6900U, 0U, 4U);
    hooks.copy_image_bytes(
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(image_6900_second)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(image_0)),
        kFrameBytes);

    const auto image_1000 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x1000U, 0U, 4U);
    const auto image_7b00_second = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x7B00U, 0U, 4U);
    hooks.copy_image_bytes(
        reinterpret_cast<const void*>(
            static_cast<std::uintptr_t>(image_7b00_second)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(image_1000)),
        kFrameBytes);

    const auto image_2000 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x2000U, 0U, 4U);
    const auto image_7200 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x7200U, 0U, 4U);
    hooks.copy_image_bytes(
        reinterpret_cast<const void*>(static_cast<std::uintptr_t>(image_7200)),
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(image_2000)),
        kFrameBytes);

    const auto image_3000 = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x3000U, 0U, 4U);
    const auto image_7b00_fourth = hooks.image_container_extent(
        reinterpret_cast<void*>(kImageContainer), nullptr, 0x7B00U, 0U, 4U);
    hooks.reverse_rows(
        0x30U, 0x30,
        static_cast<std::uintptr_t>(image_7b00_fourth),
        static_cast<std::uintptr_t>(image_3000));

    hooks.set_map_origin(
        reinterpret_cast<void*>(kMapState), nullptr,
        coordinates[0], coordinates[1]);
    const auto packed_coordinates = static_cast<std::uint32_t>(
        coordinates[0] |
        (static_cast<std::uint32_t>(coordinates[1]) << 8U));
    const auto origin = hooks.tile_origin(
        static_cast<std::uint16_t>(packed_coordinates));
    const auto origin_x = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin));
    const auto origin_y = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(origin >> 32U));
    std::uint16_t relative = 0U;
    (void)hooks.camera_relative_tile(&relative, packed_coordinates);

    for (std::uint32_t frame = 0U; frame < 5U; ++frame) {
      hooks.retain_frame();
      hooks.draw_tile(
          static_cast<std::int32_t>(relative & 0xFFU),
          static_cast<std::int32_t>(relative >> 8U));
      const auto frame_image = hooks.image_container_extent(
          reinterpret_cast<void*>(kImageContainer), nullptr,
          (frame % 4U) << 12U, 0U, 4U);
      hooks.render_image(
          origin_x, origin_y, 0x30U, 0x30U, occupant,
          reinterpret_cast<const std::uint8_t*>(
              static_cast<std::uintptr_t>(frame_image)));
      hooks.release_frame();
      hooks.set_deadline(
          reinterpret_cast<void*>(kTimingState), nullptr, 2U);
      hooks.wait_for_timing();
    }
    matched = 1U;
  }

  (void)hooks.destroy_resource(resource.data());
  return matched;
}

}  // namespace caocao::native
