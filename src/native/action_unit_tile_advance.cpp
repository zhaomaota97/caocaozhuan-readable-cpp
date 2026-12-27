#include <caocao/native/action_unit_tile_advance.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_candidates.hpp>
#include <caocao/native/action_form_tile.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/action_range.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_tile_sound.hpp>
#include <caocao/native/action_unit_frame_animation.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_card_overlay.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/tile_lookup.hpp>
#include <caocao/native/unit_sprite_render.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kCameraObject = 0x004B4250U;
constexpr std::uintptr_t kTimingObject = 0x004B1B18U;
constexpr std::uintptr_t kFrameSelectionState = 0x004B0770U;
constexpr std::uintptr_t kTextureContainer = 0x004AAB80U;
constexpr std::uintptr_t kSurfaceContainer = 0x004AE4C8U;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t cell_byte(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(signed_value(value) / 0x30);
}

std::uint32_t __cdecl default_unit_class_code(
    std::uint32_t unit_index) noexcept {
  return unit_class_code(unit_index);
}

std::uint32_t __fastcall default_camera_x(
    const void* object, void*) noexcept {
  return field_u32_handle_window_size_message_slot_1(object);
}

std::uint32_t __fastcall default_camera_y(
    const void* object, void*) noexcept {
  return field_u32_handle_window_size_message_slot_2(object);
}

std::uint32_t __fastcall default_viewport_width(
    const void* object, void*) noexcept {
  return field_u32_default_width(object);
}

std::uint32_t __fastcall default_viewport_height(
    const void* object, void*) noexcept {
  return field_u32_default_height(object);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

std::uint8_t __cdecl default_frame_step_selector() noexcept {
  return field_u8_default_source_target_index(
      reinterpret_cast<const void*>(kFrameSelectionState));
}

const std::uint8_t* __cdecl default_neighbor(
    const std::uint8_t* coordinates, std::uint32_t direction) noexcept {
  return action_neighbor_coordinates(coordinates, direction);
}

void __fastcall default_refresh_image(
    void* unit, void* unused_edx, std::uint32_t requested_state) noexcept {
  refresh_action_image(unit, unused_edx, requested_state);
}

std::uint32_t __fastcall default_container(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  (void)unused_edx;
  return container_extent_pointer(object, offset, first_index, count);
}

std::uint32_t __fastcall default_surface(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return container_initial_probe(object);
}

void __fastcall default_move_camera(
    void* camera, void* unused_edx, std::int32_t x, std::int32_t y,
    std::uint8_t mode) noexcept {
  move_map_camera(camera, unused_edx, x, y, mode);
}

void __cdecl default_render_unit(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels) noexcept {
  render_unit_image(x, y, width, height, unit_index, pixels);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap,
    std::uint32_t surface_state) noexcept {
  draw_map_offset_bitmap(x, y, width, height, bitmap, surface_state);
}

constexpr ActionUnitTileAdvanceDependencies kDefaultDependencies = {
    &default_camera_x,
    &default_camera_y,
    &default_viewport_width,
    &default_viewport_height,
    &default_neighbor,
    &action_occupant_at_tile,
    &default_unit_class_code,
    &default_refresh_image,
    &default_container,
    &default_surface,
    &capture_surface_bitmap,
    &default_move_camera,
    &set_timing_deadline_default_set_deadline,
    &retain_render_frame,
    &draw_action_form_tile,
    &draw_map_unit,
    &default_render_unit,
    &default_draw_bitmap,
    &release_render_frame,
    &wait_for_timing,
    &default_map_width,
    &default_map_height,
    &default_frame_step_selector,
    &action_class_is_in_physical_set,
    &action_class_default_action_class,
    &play_action_tile_sound,
};

ActionUnitTileAdvanceDependencies dependencies = kDefaultDependencies;

std::int32_t surface_x(std::uint8_t cell) noexcept {
  return static_cast<std::int32_t>(cell) * 0x30;
}

std::int32_t surface_y(std::uint8_t cell) noexcept {
  return static_cast<std::int32_t>(cell) * 0x30 + 0x38;
}

}  // namespace

ActionUnitTileAdvanceDependencies&
action_unit_tile_advance_dependencies() noexcept {
  return dependencies;
}

void reset_action_unit_tile_advance_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall advance_action_unit_tile(
    void* unit, void*, std::uint8_t direction) noexcept {
  auto& hooks = action_unit_tile_advance_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(unit);
  auto* const camera = reinterpret_cast<void*>(kCameraObject);

  const auto camera_x = cell_byte(hooks.camera_x(camera, nullptr));
  const auto camera_y = cell_byte(hooks.camera_y(camera, nullptr));
  const auto camera_right = static_cast<std::uint8_t>(
      camera_x + cell_byte(hooks.viewport_width(camera, nullptr)));
  const auto camera_bottom = static_cast<std::uint8_t>(
      camera_y + cell_byte(hooks.viewport_height(camera, nullptr)));
  const auto unit_offset_x = static_cast<std::uint8_t>(
      bytes[6] - cell_byte(hooks.camera_x(camera, nullptr)));
  const auto unit_offset_y = static_cast<std::uint8_t>(
      bytes[7] - cell_byte(hooks.camera_y(camera, nullptr)));

  auto first_x = unit_offset_x;
  auto first_y = unit_offset_y;
  auto second_x = unit_offset_x;
  auto second_y = unit_offset_y;

  const auto* const next = hooks.neighbor(bytes + 6U, direction);
  const std::uint8_t destination[2] = {next[0], next[1]};
  const auto source_occupant = hooks.occupant(bytes + 6U);
  const auto destination_occupant = hooks.occupant(destination);
  std::uint32_t frame_offset = 0U;

  switch (direction) {
    case 0:
      bytes[0x0F] = 0U;
      frame_offset = hooks.unit_class_code(bytes[4]) * 0x1200U;
      if (static_cast<std::int32_t>(camera_y) <
              static_cast<std::int32_t>(bytes[7]) - 1 ||
          camera_y == 0U) {
        --first_y;
      } else {
        hooks.move_camera(
            camera, nullptr, camera_x,
            static_cast<std::int32_t>(camera_y) - 1, 0U);
        second_y = static_cast<std::uint8_t>(unit_offset_y + 1U);
      }
      break;
    case 1:
      bytes[0x0F] = 1U;
      frame_offset = hooks.unit_class_code(bytes[4]) * 0x1200U;
      hooks.refresh_image(unit, nullptr, 1U);
      if (static_cast<std::uint32_t>(bytes[6]) + 1U <
              camera_right ||
          hooks.map_width() <= camera_right) {
        ++first_x;
      } else {
        hooks.move_camera(
            camera, nullptr, static_cast<std::int32_t>(camera_x) + 1,
            camera_y, 0U);
        second_x = static_cast<std::uint8_t>(unit_offset_x - 1U);
      }
      break;
    case 2:
      bytes[0x0F] = 2U;
      frame_offset = hooks.unit_class_code(bytes[4]) * 0x1200U;
      if (static_cast<std::uint32_t>(bytes[7]) + 1U <
              camera_bottom ||
          hooks.map_height() <= camera_bottom) {
        ++first_y;
      } else {
        hooks.move_camera(
            camera, nullptr, camera_x,
            static_cast<std::int32_t>(camera_y) + 1, 0U);
        second_y = static_cast<std::uint8_t>(unit_offset_y - 1U);
      }
      break;
    case 3:
      bytes[0x0F] = 3U;
      frame_offset = hooks.unit_class_code(bytes[4]) * 0x1200U;
      hooks.refresh_image(unit, nullptr, 0U);
      if (static_cast<std::int32_t>(camera_x) <
              static_cast<std::int32_t>(bytes[6]) - 1 ||
          camera_x == 0U) {
        --first_x;
      } else {
        hooks.move_camera(
            camera, nullptr, static_cast<std::int32_t>(camera_x) - 1,
            camera_y, 0U);
        second_x = static_cast<std::uint8_t>(unit_offset_x + 1U);
      }
      break;
    default:
      break;
  }

  static constexpr std::uint8_t kUnavailableSteps[3] = {0x30U, 0x0CU, 6U};
  static constexpr std::uint8_t kPhysicalSteps[3] = {0x30U, 0x18U, 0x0CU};
  const auto* const frame_steps =
      hooks.uses_physical_steps(unit, nullptr) == 0U
          ? kUnavailableSteps
          : kPhysicalSteps;
  const auto frame_step = frame_steps[hooks.frame_step_selector()];

  const auto second_surface_x = surface_x(second_x);
  const auto second_surface_y = surface_y(second_y);
  const auto sprite_base = hooks.container(
      reinterpret_cast<void*>(kTextureContainer), nullptr, 0U, 0U, 4U) +
      static_cast<std::uint32_t>(bytes[4]) * 0x6300U + frame_offset;
  const auto first_surface_x = surface_x(first_x);
  const auto first_surface_y = surface_y(first_y);
  auto* surface = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(hooks.surface(
          reinterpret_cast<void*>(kSurfaceContainer), nullptr)));

  hooks.capture(
      first_surface_x, first_surface_y, 0x30U, 0x30, surface);

  for (std::uint32_t frame = frame_step; frame <= 0x30U;
       frame += frame_step) {
    hooks.set_deadline(
        reinterpret_cast<void*>(kTimingObject), nullptr, 1U);
    hooks.retain_frame();
    hooks.draw_tile(second_x, second_y);

    if (source_occupant != 0xFFU && bytes[0x0F] != 0U) {
      hooks.draw_unit(
          second_surface_x, second_surface_y, source_occupant);
    }

    surface = reinterpret_cast<std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.surface(
            reinterpret_cast<void*>(kSurfaceContainer), nullptr)));
    hooks.draw_bitmap(
        first_surface_x, first_surface_y, 0x30U, 0x30, surface, 0U);
    const auto render_x =
        second_surface_x +
        (static_cast<std::int32_t>(first_x) -
         static_cast<std::int32_t>(second_x)) *
            static_cast<std::int32_t>(frame);
    const auto render_y =
        second_surface_y +
        (static_cast<std::int32_t>(first_y) -
         static_cast<std::int32_t>(second_y)) *
            static_cast<std::int32_t>(frame);
    if (readable_runtime_trace_enabled()) {
      std::fprintf(
          stderr,
          "advance-unit-frame unit=%lu direction=%u frame=%lu x=%ld y=%ld\n",
          static_cast<unsigned long>(bytes[4]),
          static_cast<unsigned int>(direction),
          static_cast<unsigned long>(frame),
          static_cast<long>(render_x), static_cast<long>(render_y));
      std::fflush(stderr);
    }
    hooks.render_unit(
        render_x, render_y,
        0x30U, 0x30U, bytes[4],
        reinterpret_cast<const std::uint8_t*>(
            static_cast<std::uintptr_t>(sprite_base) +
            ((frame - 1U) / 0x18U) * 0x900U));

    if (destination_occupant != 0xFFU && bytes[0x0F] == 2U) {
      hooks.draw_unit(
          first_surface_x, first_surface_y, destination_occupant);
    }
    if (source_occupant != 0xFFU && bytes[0x0F] == 0U) {
      hooks.draw_unit(
          second_surface_x, second_surface_y, source_occupant);
    }
    hooks.release_frame();
    hooks.wait();
  }

  const auto packed_destination =
      static_cast<std::uint32_t>(destination[0]) |
      (static_cast<std::uint32_t>(destination[1]) << 8U);
  hooks.play_sound(
      hooks.action_class(unit, nullptr), packed_destination);
}

}  // namespace caocao::native
