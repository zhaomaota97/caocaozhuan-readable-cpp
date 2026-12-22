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

std::uint8_t* __fastcall default_record_coordinates(
    void* record, void* unused_edx) noexcept {
  (void)unused_edx;
  return reinterpret_cast<std::uint8_t*>(pointer_offset_default_coordinates(record));
}

constexpr MapCameraAlignmentDependencies kDefaultDependencies = {
    &animate_map_origin,
    &default_record_coordinates,
    &byte_saturating_subtract,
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

void __fastcall align_camera_to_unit(
    void* object, void* unused_edx, std::uint32_t unit_index,
    std::uint32_t mode) noexcept {
  (void)unused_edx;
  auto* const record = differential_unit_record(
      unit_index & 0xFFU);
  const auto packed = load_u16(record, 6U);
  const auto unit_x = static_cast<std::uint8_t>(packed);
  const auto unit_y = static_cast<std::uint8_t>(packed >> 8U);

  const auto original_x = pixel_origin_byte(field_u32_handle_window_size_message_slot_1(object));
  const auto original_y = pixel_origin_byte(field_u32_handle_window_size_message_slot_2(object));
  auto x = original_x;
  auto y = original_y;

  while (signed_byte(unit_x) - signed_byte(x) < 0) {
    x = static_cast<std::uint8_t>(x - 1U);
  }
  const auto width_cells = signed_extent_byte(field_u32_default_width(object));
  while (static_cast<std::int32_t>(width_cells) <=
         signed_byte(unit_x) - signed_byte(x)) {
    x = static_cast<std::uint8_t>(x + 1U);
  }

  while (signed_byte(unit_y) - signed_byte(y) < 0) {
    y = static_cast<std::uint8_t>(y - 1U);
  }
  const auto height_cells = signed_extent_byte(field_u32_default_height(object));
  while (static_cast<std::int32_t>(height_cells) <=
         signed_byte(unit_y) - signed_byte(y)) {
    y = static_cast<std::uint8_t>(y + 1U);
  }

  if (x == original_x && y == original_y) return;
  if (mode == 0U) {
    dependencies.set_origin(object, nullptr, x, y);
  } else {
    set_map_origin(object, nullptr, unit_x, unit_y);
  }
}

void __fastcall set_map_origin(
    void* object, void* unused_edx, std::uint8_t x,
    std::uint8_t y) noexcept {
  (void)unused_edx;
  const auto width_cells = signed_extent_byte(field_u32_default_width(object));
  const auto height_cells = signed_extent_byte(field_u32_default_height(object));
  const auto half_width = static_cast<std::uint8_t>(width_cells / 2U);
  const auto half_height = static_cast<std::uint8_t>(height_cells / 2U);
  auto target_x = byte_saturating_subtract(x, half_width);
  auto target_y = byte_saturating_subtract(y, half_height);
  const auto dimensions = global_state_snapshot();

  if (static_cast<std::uint32_t>(target_x) + width_cells >
      dimensions.value_default_map_width) {
    target_x = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_default_map_width) -
        static_cast<std::uint32_t>(width_cells));
  }
  if (static_cast<std::uint32_t>(target_y) + height_cells >
      dimensions.value_default_map_height) {
    target_y = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_default_map_height) -
        static_cast<std::uint32_t>(height_cells));
  }

  dependencies.set_origin(
      object, nullptr, target_x, target_y);
}

void __fastcall follow_map_unit(
    void* object, void* unused_edx, std::uint8_t pixel_x,
    std::uint8_t pixel_y, std::uint32_t unit_index) noexcept {
  (void)unused_edx;
  const auto width_cells = signed_extent_byte(field_u32_default_width(object));
  const auto height_cells = signed_extent_byte(field_u32_default_height(object));
  auto* const record = differential_unit_record(
      unit_index & 0xFFU);
  const auto packed = load_u16(
      dependencies.record_coordinates(record, nullptr), 0U);
  const auto unit_x = static_cast<std::uint8_t>(packed);
  const auto unit_y = static_cast<std::uint8_t>(packed >> 8U);

  auto x = dependencies.subtract_resolve_map_cursor(
      pixel_x, static_cast<std::uint8_t>(width_cells / 2U));
  auto y = dependencies.subtract_resolve_map_cursor(
      pixel_y, static_cast<std::uint8_t>(height_cells / 2U));
  const auto dimensions = global_state_snapshot();

  if (static_cast<std::uint32_t>(x) + width_cells >
      dimensions.value_default_map_width) {
    x = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_default_map_width) -
        static_cast<std::uint32_t>(width_cells));
  }
  if (static_cast<std::uint32_t>(y) + height_cells >
      dimensions.value_default_map_height) {
    y = static_cast<std::uint8_t>(
        static_cast<std::uint32_t>(dimensions.value_default_map_height) -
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

  dependencies.set_origin(object, nullptr, x, y);
}

}  // namespace caocao::native
