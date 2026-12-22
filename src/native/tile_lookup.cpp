#include <caocao/native/tile_lookup.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kMapWidth = 0x004B422CU;
constexpr std::uintptr_t kMapHeight = 0x004B422DU;
constexpr std::uintptr_t kMapContainer = 0x004AEB38U;
constexpr std::uint32_t kMapHeaderSize = 0x640U;
constexpr std::uint32_t kOccupantTableOffset = 0xC80U;

std::uint8_t default_width() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kMapWidth);
}

std::uint8_t default_height() noexcept {
  return *reinterpret_cast<const std::uint8_t*>(kMapHeight);
}

std::uintptr_t default_map_base() noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      reinterpret_cast<void*>(kMapContainer), 0, 0, 4));
}

std::uintptr_t default_occupant_map_base() noexcept {
  return static_cast<std::uintptr_t>(container_extent_pointer(
      reinterpret_cast<void*>(kMapContainer), kOccupantTableOffset, 0, 4));
}

constexpr TileLookupDependencies kDefaultDependencies = {
    &default_width,
    &default_height,
    &default_map_base,
    &default_occupant_map_base,
};

TileLookupDependencies dependencies = kDefaultDependencies;

}  // namespace

TileLookupDependencies& tile_lookup_dependencies() noexcept {
  return dependencies;
}

void reset_tile_lookup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __cdecl action_code_at_tile(
    const std::uint8_t* coordinates) noexcept {
  auto& hooks = tile_lookup_dependencies();
  const auto width = hooks.width();
  const auto x = coordinates[0];
  const auto height = hooks.height();
  const auto y = coordinates[1];
  if (x >= width || y >= height) return 0xFFU;

  const auto linear_index =
      static_cast<std::uint32_t>(x) +
      static_cast<std::uint32_t>(y) * static_cast<std::uint32_t>(width);
  const auto address = hooks.map_base() + kMapHeaderSize + linear_index;
  return *reinterpret_cast<const std::uint8_t*>(address);
}

std::uint8_t __cdecl action_occupant_at_tile(
    const std::uint8_t* coordinates) noexcept {
  auto& hooks = tile_lookup_dependencies();
  const auto width = hooks.width();
  const auto x = coordinates[0];
  const auto height = hooks.height();
  const auto y = coordinates[1];
  if (x >= width || y >= height) return 0xFFU;

  const auto linear_index =
      static_cast<std::uint32_t>(x) +
      static_cast<std::uint32_t>(y) * static_cast<std::uint32_t>(width);
  const auto address = hooks.occupant_map_base() + linear_index;
  const auto value = *reinterpret_cast<const std::uint8_t*>(address);
  return value > 0x72U ? 0xFFU : value;
}

std::uint64_t __cdecl tile_origin_pixels(
    std::uint16_t coordinates) noexcept {
  std::size_t byte_count = 0;
  const auto* const camera = differential_global_object_default_camera(byte_count);
  if (camera == nullptr || byte_count < 0x0C) return 0U;

  const auto camera_x = static_cast<std::int32_t>(field_u32_default_camera_x_slot_2(camera));
  const auto camera_y = static_cast<std::int32_t>(field_u32_default_camera_y_slot_2(camera));
  const auto cell_x = static_cast<std::uint32_t>(coordinates & 0xFFU);
  const auto cell_y = static_cast<std::uint32_t>(coordinates >> 8U);
  const auto quotient_x = static_cast<std::int64_t>(camera_x) / 0x30;
  const auto quotient_y = static_cast<std::int64_t>(camera_y) / 0x30;
  const auto x = static_cast<std::uint32_t>(
      (static_cast<std::int64_t>(cell_x) - quotient_x) * 0x30);
  const auto y = static_cast<std::uint32_t>(
      (static_cast<std::int64_t>(cell_y) - quotient_y) * 0x30 + 0x38);
  return static_cast<std::uint64_t>(x) |
      (static_cast<std::uint64_t>(y) << 32U);
}

std::uint16_t* __cdecl camera_relative_tile(
    std::uint16_t* output, std::uint32_t packed_coordinates) noexcept {
  std::size_t byte_count = 0;
  const auto* const camera = differential_global_object_default_camera(byte_count);
  if (camera == nullptr || byte_count < 0x0C) return output;

  const auto camera_x = static_cast<std::int32_t>(field_u32_default_camera_x_slot_2(camera));
  const auto camera_y = static_cast<std::int32_t>(field_u32_default_camera_y_slot_2(camera));
  const auto cell_x = static_cast<std::uint8_t>(packed_coordinates);
  const auto cell_y = static_cast<std::uint8_t>(packed_coordinates >> 8U);
  const auto quotient_x = static_cast<std::int64_t>(camera_x) / 0x30;
  const auto quotient_y = static_cast<std::int64_t>(camera_y) / 0x30;
  const auto relative_x = static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(cell_x) -
      static_cast<std::uint32_t>(quotient_x));
  const auto relative_y = static_cast<std::uint8_t>(
      static_cast<std::uint32_t>(cell_y) -
      static_cast<std::uint32_t>(quotient_y));
  *output = static_cast<std::uint16_t>(
      relative_x | static_cast<std::uint16_t>(relative_y << 8U));
  return output;
}

}  // namespace caocao::native
