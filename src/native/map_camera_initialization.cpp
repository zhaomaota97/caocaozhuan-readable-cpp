#include <caocao/native/map_camera_initialization.hpp>

#include <caocao/native/game_globals.hpp>

#include <bit>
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

void store_u32(void* object, std::size_t offset,
               std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

void store_u8(void* object, std::size_t offset,
              std::uint8_t value) noexcept {
  static_cast<std::uint8_t*>(object)[offset] = value;
}

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::uint8_t __cdecl default_map_width() noexcept {
  return global_state_snapshot().value_default_map_width;
}

std::uint8_t __cdecl default_map_height() noexcept {
  return global_state_snapshot().value_default_map_height;
}

constexpr MapCameraStateInitializationDependencies kDefaultDependencies = {
    &default_map_width,
    &default_map_height,
};

MapCameraStateInitializationDependencies dependencies = kDefaultDependencies;

std::uint32_t signed_minimum(std::uint32_t left,
                             std::uint32_t right) noexcept {
  return signed_value(left) < signed_value(right) ? left : right;
}

}  // namespace

MapCameraStateInitializationDependencies&
map_camera_state_initialization_dependencies() noexcept {
  return dependencies;
}

void reset_map_camera_state_initialization_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall initialize_map_camera(
    void* object, void* unused_edx, std::uint32_t field_3c,
    std::uint32_t field_40, std::uint32_t extent_14,
    std::uint32_t extent_18) noexcept {
  initialize_map_camera_451ab5_with_dependencies(
      object, unused_edx, field_3c, field_40, extent_14, extent_18,
      dependencies);
}

void __fastcall initialize_map_camera_451ab5_with_dependencies(
    void* object, void*, std::uint32_t field_3c,
    std::uint32_t field_40, std::uint32_t extent_14,
    std::uint32_t extent_18,
    MapCameraStateInitializationDependencies& hooks) noexcept {
  store_u32(object, 0x3C, field_3c);
  store_u32(object, 0x40, field_40);
  store_u32(object, 0x14, extent_14);
  store_u32(object, 0x18, extent_18);
  store_u32(object, 0x04, 0U);
  store_u32(object, 0x08, 0U);
  store_u32(object, 0x48, 0U);
  store_u32(object, 0x4C, 0U);
  store_u32(object, 0x50, 0U);
  store_u8(object, 0x54, 0xFFU);
  store_u8(object, 0x55, 0xFFU);
  store_u32(object, 0x58, 0x0000FFFFU);
  store_u32(object, 0x5C, 0x0000FFFFU);
  store_u8(object, 0x60, 0U);
  store_u8(object, 0x61, 0U);
  store_u32(object, 0x00, 1U);
  store_u32(object, 0x64, 0U);
  store_u32(object, 0x68, 0U);
  store_u8(object, 0x6C, 0xFFU);
  store_u8(object, 0x6D, 0xFFU);
  store_u8(object, 0x6E, 0xFFU);

  const auto width_pixels =
      static_cast<std::uint32_t>(hooks.map_width()) * 0x30U;
  store_u32(object, 0x34, width_pixels);
  const auto height_pixels =
      static_cast<std::uint32_t>(hooks.map_height()) * 0x30U;
  store_u32(object, 0x38, height_pixels);

  store_u32(object, 0x24,
            signed_minimum(load_u32(object, 0x2C), width_pixels));
  store_u32(object, 0x28,
            signed_minimum(load_u32(object, 0x30),
                           height_pixels + 0x38U));
  store_u8(object, 0x1B85, 0xFFU);
}

}  // namespace caocao::native
