#include <caocao/native/map_camera_alignment.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/scalar_fields.hpp>

#include <bit>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uint32_t kCellPixels = 0x30U;

std::uint8_t* __fastcall default_record_coordinates_403360(
    void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<std::uint8_t*>(pointer_offset_403360(record));
}

constexpr MapCameraAlignmentDependencies kDefaultDependencies = {
    &animate_map_origin_454cef,
    &default_record_coordinates_403360,
    &byte_saturating_subtract_47fad0,
};

MapCameraAlignmentDependencies dependencies = kDefaultDependencies;

std::int32_t signed_value(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

std::int32_t signed_byte(std::uint8_t value) noexcept {
  return std::bit_cast<std::int8_t>(value);
}

std::uint8_t pixel_origin_byte(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(
      signed_value(value) / static_cast<std::int32_t>(kCellPixels));
}

std::uint8_t signed_extent_byte(std::uint32_t value) noexcept {
  return static_cast<std::uint8_t>(
      signed_value(value) / static_cast<std::int32_t>(kCellPixels));
}

std::uint16_t load_u16(const void* object, std::size_t offset) noexcept {
  std::uint16_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

MapCameraAlignmentDependencies&
map_camera_alignment_dependencies() noexcept {
  return dependencies;
}

void reset_map_camera_alignment_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall align_camera_to_unit_454f10(
    void* object, void* unused_edx, std::uint32_t unit_index,
    std::uint32_t mode) noexcept {
  (void)unused_edx;
  auto* const record = differential_unit_record_4b2c50(
      unit_index & 0xFFU);
  const auto packed = load_u16(record, 6U);
  const auto unit_x = static_cast<std::uint8_t>(packed);
  const auto unit_y = static_cast<std::uint8_t>(packed >> 8U);

  const auto original_x = pixel_origin_byte(field_u32_455da8(object));
  const auto original_y = pixel_origin_byte(field_u32_455dcf(object));
  auto x = original_x;
  auto y = original_y;

  while (signed_byte(unit_x) - signed_byte(x) < 0) {
    x = static_cast<std::uint8_t>(x - 1U);
  }
  const auto width_cells = signed_extent_byte(field_u32_455e44(object));
  while (static_cast<std::int32_t>(width_cells) <=
         signed_byte(unit_x) - signed_byte(x)) {
    x = static_cast<std::uint8_t>(x + 1U);
  }

  while (signed_byte(unit_y) - signed_byte(y) < 0) {
    y = static_cast<std::uint8_t>(y - 1U);
  }
  const auto height_cells = signed_extent_byte(field_u32_455e6b(object));
  while (static_cast<std::int32_t>(height_cells) <=
         signed_byte(unit_y) - signed_byte(y)) {
    y = static_cast<std::uint8_t>(y + 1U);
  }

  if (x == original_x && y == original_y) return;
  if (mode == 0U) {
    dependencies.set_origin_454cef(object, nullptr, x, y);
  } else {
    set_map_origin_45503f(object, nullptr, unit_x, unit_y);
  }
}

void __fastcall set_map_origin_45503f(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept {
  (void)unused_edx;
  const auto width_cells = signed_extent_byte(field_u32_455e44(object));
  const auto height_cells = signed_extent_byte(field_u32_455e6b(object));
  const auto half_width = static_cast<std::uint8_t>(width_cells / 2U);
  const auto half_height = static_cast<std::uint8_t>(height_cells / 2U);
  auto target_x = byte_saturating_subtract_47fad0(x, half_width);
  auto target_y = byte_saturating_subtract_47fad0(y, half_height);
  const auto dimensions = global_state_snapshot();

  if (static_cast<std::uint32_t>(target_x) + width_cells >
      dimensions.value_4b422c) {
    target_x = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_4b422c) -
        static_cast<std::uint32_t>(width_cells));
  }
  if (static_cast<std::uint32_t>(target_y) + height_cells >
      dimensions.value_4b422d) {
    target_y = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_4b422d) -
        static_cast<std::uint32_t>(height_cells));
  }

  dependencies.set_origin_454cef(
      object, nullptr, target_x, target_y);
}

void __fastcall follow_map_unit_455123(
    void* object, void* unused_edx, std::uint8_t pixel_x,
    std::uint8_t pixel_y, std::uint32_t unit_index) noexcept {
  (void)unused_edx;
  const auto width_cells = signed_extent_byte(field_u32_455e44(object));
  const auto height_cells = signed_extent_byte(field_u32_455e6b(object));
  auto* const record = differential_unit_record_4b2c50(
      unit_index & 0xFFU);
  const auto packed = load_u16(
      dependencies.record_coordinates_403360(record, nullptr), 0U);
  const auto unit_x = static_cast<std::uint8_t>(packed);
  const auto unit_y = static_cast<std::uint8_t>(packed >> 8U);

  auto x = dependencies.subtract_47fad0(
      pixel_x, static_cast<std::uint8_t>(width_cells / 2U));
  auto y = dependencies.subtract_47fad0(
      pixel_y, static_cast<std::uint8_t>(height_cells / 2U));
  const auto dimensions = global_state_snapshot();

  if (static_cast<std::uint32_t>(x) + width_cells >
      dimensions.value_4b422c) {
    x = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_4b422c) -
        static_cast<std::uint32_t>(width_cells));
  }
  if (static_cast<std::uint32_t>(y) + height_cells >
      dimensions.value_4b422d) {
    y = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_4b422d) -
        static_cast<std::uint32_t>(height_cells));
  }

  while (signed_byte(unit_x) - signed_byte(x) < 0) {
    x = static_cast<std::uint8_t>(x - 1U);
  }
  while (signed_byte(unit_x) - signed_byte(x) >=
         static_cast<std::int32_t>(width_cells)) {
    x = static_cast<std::uint8_t>(x + 1U);
  }
  while (signed_byte(unit_y) - signed_byte(y) < 0) {
    y = static_cast<std::uint8_t>(y - 1U);
  }
  while (signed_byte(unit_y) - signed_byte(y) >=
         static_cast<std::int32_t>(height_cells)) {
    y = static_cast<std::uint8_t>(y + 1U);
  }

  dependencies.set_origin_454cef(object, nullptr, x, y);
}

}  // namespace caocao::native
