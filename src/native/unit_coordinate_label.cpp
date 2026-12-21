#include <caocao/native/unit_coordinate_label.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_title_text.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kWindowLayout4b4250 = 0x004B4250U;
constexpr char kUnsignedFormat48e270[] = {'%', 'u', '\0'};

std::uint8_t* __fastcall default_record_coordinates(
    void* record, void*) noexcept {
  return reinterpret_cast<std::uint8_t*>(pointer_offset_403360(record));
}

std::uint32_t __cdecl default_string_length(const char* text) noexcept {
  return string_length_47fc5a(text);
}

std::uint32_t __fastcall default_camera_x(
    const void* camera, void*) noexcept {
  return field_u32_451a93(camera);
}

std::uint32_t __fastcall default_camera_y(
    const void* camera, void*) noexcept {
  return field_u32_451aa4(camera);
}

std::uint32_t __fastcall default_extent_x(
    const void* camera, void*) noexcept {
  return field_u32_455e44(camera);
}

std::uint32_t __fastcall default_extent_y(
    const void* camera, void*) noexcept {
  return field_u32_455e6b(camera);
}

void __cdecl default_set_surface_state(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      cursor->surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_set_color(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      cursor->surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_set_tail_color(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      cursor->surface, static_cast<std::uint8_t>(value));
}

void __cdecl default_set_shadow_enabled(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*cursor, value);
}

void __cdecl default_set_shadow_index(
    TextLayoutCursor* cursor, std::uint32_t value) noexcept {
  set_text_shadow_index(*cursor, value);
}

void __cdecl default_move_to(
    TextLayoutCursor* cursor, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*cursor, x, y);
}

void __cdecl default_draw_formatted(
    const void* ignored, const char* format, std::uint32_t value) noexcept {
  draw_formatted_text_40faa0(
      ignored, reinterpret_cast<const std::uint8_t*>(format), value);
}

constexpr UnitCoordinateLabelDependencies kDefaultDependencies = {
    &default_record_coordinates,
    &default_string_length,
    &default_camera_x,
    &default_camera_y,
    &default_extent_x,
    &default_extent_y,
    &format_fullwidth_decimal_42f114,
    &default_set_surface_state,
    &default_set_color,
    &default_set_tail_color,
    &default_set_shadow_enabled,
    &default_set_shadow_index,
    &default_move_to,
    &retain_render_frame_41e5db,
    &default_draw_formatted,
    &release_render_frame_41e5f6,
};

UnitCoordinateLabelDependencies dependencies = kDefaultDependencies;

std::uint32_t subtract_pixels(std::uint32_t value,
                              std::uint32_t origin) noexcept {
  return value - origin;
}

}  // namespace

UnitCoordinateLabelDependencies&
unit_coordinate_label_dependencies() noexcept {
  return dependencies;
}

void reset_unit_coordinate_label_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_unit_coordinate_label_44faf1(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index) noexcept {
  auto& access = unit_coordinate_label_dependencies();
  const auto index = static_cast<std::uint8_t>(unit_index);
  auto* const unit = differential_unit_record_4b2c50(index);
  const auto* const coordinates =
      access.record_coordinates_403360(unit, nullptr);
  const auto packed_x = coordinates[0];
  const auto packed_y = coordinates[1];

  std::array<char, 24> buffer{};
  (void)access.string_length_47fc5a(buffer.data());
  if (value == 0U) return;

  const auto* const camera = reinterpret_cast<const void*>(kWindowLayout4b4250);
  const auto pixel_x = static_cast<std::int32_t>(subtract_pixels(
      static_cast<std::uint32_t>(packed_x) * 0x30U,
      access.camera_x_451a93(camera, nullptr)));
  const auto pixel_y = static_cast<std::int32_t>(subtract_pixels(
      static_cast<std::uint32_t>(packed_y) * 0x30U,
      access.camera_y_451aa4(camera, nullptr)));

  access.format_fullwidth_42f114(buffer.data(), value);
  if (pixel_x < 0 ||
      pixel_x >= static_cast<std::int32_t>(
                      access.extent_x_455e44(camera, nullptr)) ||
      pixel_y < 0 ||
      pixel_y >= static_cast<std::int32_t>(
                      access.extent_y_455e6b(camera, nullptr))) {
    return;
  }

  auto* const cursor = &fixed_text_layout_cursor_492f38();
  const auto text_y = static_cast<std::uint32_t>(pixel_y + 0x38);
  access.set_surface_state_40ed36(cursor, 4U);
  access.set_color_40ec84(cursor, color);
  access.set_tail_color_40ecbc(cursor, 0U);
  access.set_shadow_enabled_40ed0a(cursor, 1U);
  access.set_shadow_index_40ecf4(cursor, shadow_index);
  access.move_to_40ebd7(
      cursor, static_cast<std::uint32_t>(pixel_x / 8), text_y);
  access.retain_frame_41e5db();
  access.draw_formatted_40faa0(cursor, kUnsignedFormat48e270, value);
  access.release_frame_41e5f6();
  access.set_shadow_enabled_40ed0a(cursor, 0U);
}

}  // namespace caocao::native
