#include <caocao/native/styled_text_renderer.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstring>

#include <caocao/native/bitmap_surface.hpp>
#include <caocao/native/character_output.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTextureContainer4aeb50 = 0x004AEB50U;
constexpr char kFontFace[] = "\xCB\xCE\xCC\xE5";

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t load_i32(const void* object, std::size_t offset) noexcept {
  return std::bit_cast<std::int32_t>(load_u32(object, offset));
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) -
      static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_multiply(
    std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) *
      static_cast<std::uint32_t>(right));
}

std::int32_t native_quotient(std::int32_t numerator,
                             std::int32_t denominator) noexcept {
  const auto quotient = static_cast<std::int64_t>(numerator) / denominator;
  return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(quotient));
}

std::int32_t proportional_edge(std::int32_t left, std::int32_t right,
                               std::int32_t numerator,
                               std::int32_t denominator) noexcept {
  return native_quotient(
      wrapping_add(left,
                   wrapping_multiply(wrapping_subtract(right, left),
                                     numerator)),
      denominator);
}

std::uint32_t __stdcall system_get_sys_color(std::int32_t index) noexcept {
  return ::GetSysColor(index);
}

void* __stdcall system_create_solid_brush(std::uint32_t color) noexcept {
  return ::CreateSolidBrush(color);
}

std::int32_t __stdcall system_fill_rect(
    void* device_context, const StyledTextRectangle* rectangle,
    void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    reinterpret_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(object);
}

void* __stdcall system_create_rectangle_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  return ::CreateRectRgn(left, top, right, bottom);
}

std::int32_t __stdcall system_select_clip_region(
    void* device_context, void* region) noexcept {
  return ::SelectClipRgn(static_cast<HDC>(device_context),
                         static_cast<HRGN>(region));
}

std::int32_t __stdcall system_set_rectangle_region(
    void* region, std::int32_t left, std::int32_t top,
    std::int32_t right, std::int32_t bottom) noexcept {
  return ::SetRectRgn(static_cast<HRGN>(region), left, top, right, bottom);
}

std::int32_t __stdcall system_set_background_mode(
    void* device_context, std::int32_t mode) noexcept {
  return ::SetBkMode(static_cast<HDC>(device_context), mode);
}

std::int32_t __stdcall system_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall system_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

void* __stdcall system_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return ::CreateFontA(height, width, escapement, orientation, weight,
                       italic, underline, strike_out, character_set,
                       output_precision, clip_precision, quality,
                       pitch_and_family, face_name);
}

void* __stdcall system_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context), object);
}

std::uint32_t __stdcall system_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

std::int32_t __stdcall system_draw_text(
    void* device_context, const char* text, std::int32_t length,
    StyledTextRectangle* rectangle, std::uint32_t flags) noexcept {
  return ::DrawTextA(static_cast<HDC>(device_context), text, length,
                     reinterpret_cast<RECT*>(rectangle), flags);
}

std::uint32_t __cdecl default_resolve_image(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      container, offset, first_index, count);
}

void __fastcall default_destroy_surface(
    void* surface, void* unused_edx) noexcept {
  destroy_surface_40b890(surface, unused_edx);
}

StyledTextDependencies current_dependencies = {
    &system_get_sys_color,
    &system_create_solid_brush,
    &system_fill_rect,
    &system_delete_object,
    &system_create_rectangle_region,
    &system_select_clip_region,
    &system_set_rectangle_region,
    &system_set_background_mode,
    &system_get_device_caps,
    &system_mul_div,
    &system_create_font,
    &system_select_object,
    &system_set_text_color,
    &system_draw_text,
    &format_into_buffer_480422,
    &string_length_47fc5a,
    &default_resolve_image,
    &initialize_raw_surface_40979d,
    &render_surface_40a154,
    &initialize_seven_dwords_40b830,
    &default_destroy_surface,
};

struct RenderStyle {
  std::int32_t primary_image;
  std::uint32_t lower_color;
  std::int32_t initial_image;
  std::uint32_t upper_color;
};

RenderStyle select_style(
    const void* render_block, std::uint32_t mode,
    const StyledTextDependencies& dependencies) noexcept {
  switch (mode) {
    case 1:
      return {0x80, 0x02FF0000U, -1,
              dependencies.get_sys_color(0x12)};
    case 2:
    case 4:
      return {0x140, 0x02FF0000U, -1,
              dependencies.get_sys_color(0x12)};
    case 3:
      return {0x40, 0x02FF0000U, -1,
              dependencies.get_sys_color(0x12)};
    case 5:
      return {0x140, 0x02FF0000U, -1,
              dependencies.get_sys_color(0x12)};
    case 6:
      return {0xC0, 0x0200FFFFU, -1,
              dependencies.get_sys_color(0x12)};
    case 7:
      return {0xC0, 0x0200FFFFU, 0, 0x0200FFFFU};
    case 8:
      return {0xC0, 0x0200FFFFU, 0x100, 0x02000080U};
    case 9:
      return {0x40, 0x02FF0000U, 0, 0x0200FFFFU};
    default:
      return {
          load_i32(render_block, 0x10U),
          load_u32(render_block, 0x14U),
          load_i32(render_block, 0x18U),
          load_u32(render_block, 0x1CU),
      };
  }
}

void draw_texture(
    std::int32_t texture_id, void* surface, void* device_context,
    const StyledTextRectangle& rectangle,
    const StyledTextDependencies& dependencies) noexcept {
  if (texture_id < 0) return;
  const auto source = dependencies.resolve_image(
      reinterpret_cast<void*>(kTextureContainer4aeb50),
      static_cast<std::uint32_t>(texture_id), 0U, 4U);
  (void)dependencies.initialize_surface(
      surface, reinterpret_cast<const void*>(
                   static_cast<std::uintptr_t>(source)),
      8U, 8U);
  (void)dependencies.render_surface(
      surface, device_context, rectangle.left, rectangle.top,
      wrapping_subtract(rectangle.right, rectangle.left),
      wrapping_subtract(rectangle.bottom, rectangle.top));
}

void draw_colored_band(
    void* region, void* device_context, const StyledTextRectangle& clip,
    std::uint32_t color, std::int32_t system_color_index,
    const StyledTextRectangle& layout,
    const char* text, std::uint32_t draw_flags,
    const StyledTextDependencies& dependencies) noexcept {
  (void)dependencies.set_rectangle_region(
      region, clip.left, clip.top, clip.right, clip.bottom);
  (void)dependencies.select_clip_region(device_context, region);
  if (system_color_index >= 0) {
    color = dependencies.get_sys_color(system_color_index);
  }
  (void)dependencies.set_text_color(device_context, color);
  auto mutable_layout = layout;
  const auto length = dependencies.string_length(text);
  (void)dependencies.draw_text(device_context, text, length,
                               &mutable_layout, draw_flags);
}

}  // namespace

StyledTextDependencies& styled_text_dependencies() noexcept {
  return current_dependencies;
}

void reset_styled_text_dependencies() noexcept {
  current_dependencies = {
      &system_get_sys_color,
      &system_create_solid_brush,
      &system_fill_rect,
      &system_delete_object,
      &system_create_rectangle_region,
      &system_select_clip_region,
      &system_set_rectangle_region,
      &system_set_background_mode,
      &system_get_device_caps,
      &system_mul_div,
      &system_create_font,
      &system_select_object,
      &system_set_text_color,
      &system_draw_text,
      &format_into_buffer_480422,
      &string_length_47fc5a,
      &default_resolve_image,
      &initialize_raw_surface_40979d,
      &render_surface_40a154,
      &initialize_seven_dwords_40b830,
      &default_destroy_surface,
  };
}

void __fastcall render_styled_text_46146f(
    void* render_block, void* unused_edx, void* device_context,
    StyledTextRectangle* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  (void)unused_edx;
  const auto& dependencies = current_dependencies;
  auto style = select_style(render_block, mode, dependencies);
  std::array<char, 0x1C> formatted{};

  if (mode == 5U && load_u32(render_block, 0U) == 0xFFU &&
      text == nullptr) {
    static constexpr char kMaximumText[] = "MAX";
    dependencies.format_text(formatted.data(), "%s ", kMaximumText);
    text = formatted.data();
  } else if (mode == 8U && text == nullptr) {
    dependencies.format_text(formatted.data(), "%3d/%3d ",
                             load_i32(render_block, 0x04U),
                             load_i32(render_block, 0U));
    text = formatted.data();
  } else if (mode == 9U && text == nullptr) {
    dependencies.format_text(formatted.data(), "%3d/%3d ",
                             load_i32(render_block, 0x04U),
                             load_i32(render_block, 0x08U));
    text = formatted.data();
  }

  const StyledTextRectangle layout = *rectangle;
  const auto background_brush =
      dependencies.create_solid_brush(dependencies.get_sys_color(0x0F));
  (void)dependencies.fill_rect(device_context, rectangle, background_brush);
  (void)dependencies.delete_object(background_brush);

  void* const region = dependencies.create_rectangle_region(
      layout.left, layout.top, layout.right, layout.bottom);
  (void)dependencies.select_clip_region(device_context, region);

  auto initial_band = layout;
  const auto split_denominator = load_i32(render_block, 0x08U);
  const auto split_numerator = load_i32(render_block, 0x04U);
  const auto ratio_numerator = load_i32(render_block, 0x00U);
  if (split_denominator != 0) {
    initial_band.right = proportional_edge(
        layout.left, layout.right, split_numerator, split_denominator);
  }

  std::array<std::uint32_t, 7> surface{};
  (void)dependencies.clear_surface(surface.data());
  draw_texture(style.initial_image, surface.data(), device_context,
               initial_band, dependencies);

  StyledTextRectangle primary_band{};
  if (split_numerator != 0) {
    primary_band = initial_band;
    primary_band.right = proportional_edge(
        initial_band.left, initial_band.right, ratio_numerator,
        split_numerator);
  } else if (split_denominator != 0) {
    primary_band = layout;
    primary_band.right = proportional_edge(
        layout.left, layout.right, ratio_numerator,
        split_denominator);
  } else {
    primary_band = layout;
  }
  draw_texture(style.primary_image, surface.data(), device_context,
               primary_band, dependencies);

  if (text == nullptr) {
    if (split_numerator != 0) {
      dependencies.format_text(formatted.data(), "%3d/%3d ",
                               ratio_numerator, split_numerator);
    } else {
      dependencies.format_text(formatted.data(), "%3d ",
                               ratio_numerator);
    }
    text = formatted.data();
  }

  const auto previous_background_mode =
      dependencies.set_background_mode(device_context, 1);
  const auto font_height = dependencies.mul_div(
      9, dependencies.get_device_caps(device_context, 0x5A), 0x48);
  void* const font = dependencies.create_font(
      -font_height, 0, 0, 0, 400, 0, 0, 0, 0x86, 4, 0, 0, 0,
      kFontFace);
  void* const previous_font =
      dependencies.select_object(device_context, font);

  const auto draw_flags = load_u32(render_block, 0x0CU);
  const StyledTextRectangle upper_clip{
      initial_band.right, layout.top, layout.right, layout.bottom};
  draw_colored_band(
      region, device_context, upper_clip,
      0, 0x08, layout, text, draw_flags,
      dependencies);

  const StyledTextRectangle middle_clip{
      primary_band.right, initial_band.top, initial_band.right,
      initial_band.bottom};
  draw_colored_band(
      region, device_context, middle_clip, style.upper_color, -1,
      layout, text, draw_flags, dependencies);

  draw_colored_band(
      region, device_context, primary_band, style.lower_color, -1,
      layout, text, draw_flags, dependencies);

  (void)dependencies.set_rectangle_region(region, 0, 0, 0, 0);
  (void)dependencies.select_clip_region(device_context, region);
  (void)dependencies.select_object(device_context, previous_font);
  (void)dependencies.delete_object(font);
  (void)dependencies.set_background_mode(
      device_context, previous_background_mode);
  (void)dependencies.delete_object(region);
  dependencies.destroy_surface(surface.data(), nullptr);
}

}  // namespace caocao::native
