#include <caocao/native/map_selection_clamp.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kWindowLayout4b4250 = 0x004B4250U;

std::uint32_t __fastcall default_camera_x(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_x_slot_2(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void*) noexcept {
  return field_u32_default_camera_y_slot_2(camera);
}

std::uint32_t __fastcall default_extent_x(
    const void* camera, void*) noexcept {
  return field_u32_default_width(camera);
}

std::uint32_t __fastcall default_extent_y(
    const void* camera, void*) noexcept {
  return field_u32_default_height(camera);
}

std::uint8_t* __fastcall default_record_coordinates(
    void* record, void*) noexcept {
  return reinterpret_cast<std::uint8_t*>(pointer_offset_default_coordinates(record));
}

constexpr MapSelectionClampDependencies kDefaultDependencies = {
    &default_camera_x,
    &default_camera_y,
    &default_extent_x,
    &default_extent_y,
    &default_record_coordinates,
};

MapSelectionClampDependencies dependencies = kDefaultDependencies;

std::uint8_t byte(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(value);
}

std::uint8_t add_byte(std::uint8_t left, std::uint8_t right) noexcept {
  return static_cast<std::uint8_t>(left + right);
}

std::uint8_t subtract_byte(std::uint8_t left,
                           std::uint8_t right) noexcept {
  return static_cast<std::uint8_t>(left - right);
}

}  // namespace

MapSelectionClampDependencies& map_selection_clamp_dependencies() noexcept {
  return dependencies;
}

void reset_map_selection_clamp_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint16_t* __cdecl clamp_map_selection(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t width_value, std::uint8_t height,
    std::uint8_t selected_record) noexcept {
  auto& access = map_selection_clamp_dependencies();
  const auto* const camera = reinterpret_cast<const void*>(kWindowLayout4b4250);
  const auto camera_x = byte(access.camera_x_animate_action_unit_frames(camera, nullptr) / 0x30U);
  const auto camera_y = byte(access.camera_y_animate_action_unit_frames(camera, nullptr) / 0x30U);
  const auto extent_x_tiles =
      byte(access.extent_x(camera, nullptr) / 0x60U);
  const auto extent_y_tiles =
      byte(access.extent_y(camera, nullptr) / 0x60U);

  const auto original_x = subtract_byte(byte(packed_coordinate), camera_x);
  const auto original_y = subtract_byte(byte(packed_coordinate >> 8U), camera_y);
  const auto width = byte(width_value);
  auto local_x = original_x;
  auto local_y = original_y;

  if (selected_record == 0xFFU) {
    local_x = add_byte(
        local_x, original_x < extent_x_tiles
                      ? std::uint8_t{1}
                      : static_cast<std::uint8_t>(-width));
    local_y = add_byte(
        local_y, original_y < extent_y_tiles
                      ? std::uint8_t{0}
                      : static_cast<std::uint8_t>(-(height - 1)));
  } else {
    const auto coordinates = access.record_coordinates(
        differential_unit_record(selected_record), nullptr);
    const auto selected_camera_x = byte(
        access.camera_x_animate_action_unit_frames(camera, nullptr) / 0x30U);
    const auto selected_camera_y = byte(
        access.camera_y_animate_action_unit_frames(camera, nullptr) / 0x30U);
    const auto selected_x = subtract_byte(coordinates[0], selected_camera_x);
    const auto selected_y = subtract_byte(coordinates[1], selected_camera_y);
    const auto adjusted_x = add_byte(
        local_x, original_x < extent_x_tiles
                      ? std::uint8_t{1}
                      : static_cast<std::uint8_t>(-width));
    const auto adjusted_y = add_byte(
        local_y, original_y < extent_y_tiles
                      ? std::uint8_t{0}
                      : static_cast<std::uint8_t>(-(height - 1)));
    local_x = adjusted_x;
    local_y = adjusted_y;

    const bool selected_inside =
        selected_x >= adjusted_x &&
        static_cast<std::uint32_t>(selected_x) <
            static_cast<std::uint32_t>(adjusted_x) + width &&
        selected_y >= adjusted_y &&
        static_cast<std::uint32_t>(selected_y) <
            static_cast<std::uint32_t>(adjusted_y) + height;
    if (selected_inside) {
      if (original_x < extent_x_tiles && width <= original_x) {
        local_x = static_cast<std::uint8_t>(
            adjusted_x - static_cast<std::uint8_t>(width + 1U));
      } else if (extent_x_tiles <= original_x) {
        const auto full_x_tiles = byte(
            access.extent_x(camera, nullptr) / 0x30U);
        if (static_cast<std::int32_t>(width) <
            static_cast<std::int32_t>(full_x_tiles) -
                static_cast<std::int32_t>(original_x)) {
          local_x = static_cast<std::uint8_t>(
              local_x + static_cast<std::uint8_t>(width + 1U));
        }
      }

      for (;;) {
        while (true) {
          const bool outside =
              selected_x < local_x ||
              static_cast<std::uint32_t>(local_x) + width <= selected_x ||
              selected_y < local_y ||
              static_cast<std::uint32_t>(local_y) + height <= selected_y;
          if (outside) {
            output[0] = static_cast<std::uint16_t>(
                static_cast<std::uint16_t>(local_y) << 8U | local_x);
            return output;
          }
          if (extent_y_tiles <= original_y) break;
          ++local_y;
          const auto full_x_tiles = byte(
              access.extent_x(camera, nullptr) / 0x30U);
          if (static_cast<std::uint32_t>(full_x_tiles) <=
              static_cast<std::uint32_t>(local_y) + height) {
            output[0] = static_cast<std::uint16_t>(
                static_cast<std::uint16_t>(local_y) << 8U | local_x);
            return output;
          }
        }
        --local_y;
        if (local_y == 0) break;
      }
    }
  }

  output[0] = static_cast<std::uint16_t>(
      static_cast<std::uint16_t>(local_y) << 8U | local_x);
  return output;
}

}  // namespace caocao::native
