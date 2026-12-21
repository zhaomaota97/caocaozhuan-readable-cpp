#include <caocao/native/action_status_render.hpp>

#include <caocao/native/native_forwarders.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <cstdarg>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint8_t kStringFormat[] = {'%', 's', 0};

std::uint8_t __fastcall default_state(
    const void* object, void*) noexcept {
  return byte_if_at_most_three_43fc1a(object);
}

std::uint32_t __fastcall default_mask(
    const void* object, void*, std::uint32_t mask) noexcept {
  return byte_mask_is_set_425af0(object, mask);
}

void* fixed_surface() noexcept {
  return &fixed_text_layout_cursor_492f38();
}

void __fastcall default_set_surface_state(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(surface), value);
}

void __fastcall default_set_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_index(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_shadow_index(*static_cast<TextLayoutCursor*>(surface), value);
}

std::uint8_t* __fastcall default_copy_selected_record(
    const void* object, void*) noexcept {
  return copy_selected_record_nondigits_4430e0(
      static_cast<const std::uint32_t*>(object));
}

void __cdecl default_draw_formatted_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto* const record =
      va_arg(arguments, const std::uint8_t*);
  va_end(arguments);
  draw_formatted_text_40faa0(ignored, format, record);
}

constexpr ActionStatusRenderDependencies kDefaultDependencies = {
    &default_state,
    &default_mask,
    &default_set_surface_state,
    &default_set_shadow_enabled,
    &default_set_color,
    &default_set_shadow_index,
    &default_copy_selected_record,
    &default_draw_formatted_text,
};

ActionStatusRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

ActionStatusRenderDependencies& action_status_render_dependencies() noexcept {
  return dependencies;
}

void reset_action_status_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_action_status_text_4403aa(
    const void* object, void*, std::uint32_t highlighted) noexcept {
  auto& hooks = action_status_render_dependencies();
  std::uint8_t color = 0x12U;
  std::uint8_t shadow = 0x1fU;
  const auto state = hooks.state_43fc1a(object, nullptr);

  switch (state) {
    case 0U:
      shadow = 0x2aU;
      if (highlighted != 0U &&
          hooks.mask_425af0(object, nullptr, 2U) != 0U) {
        color = 0x18U;
      }
      break;
    case 1U:
      shadow = 0xadU;
      break;
    case 2U:
    case 3U:
      shadow = 0xacU;
      break;
    default:
      break;
  }

  auto* const surface = fixed_surface();
  hooks.set_surface_state_40ed36(surface, nullptr, 4U);
  hooks.set_shadow_enabled_40ed0a(surface, nullptr, 1U);
  hooks.set_color_40ec84(surface, nullptr, color);
  hooks.set_shadow_index_40ecf4(surface, nullptr, shadow);
  const auto* const record = hooks.copy_selected_record_4430e0(
      object, nullptr);
  hooks.draw_formatted_text_40faa0(surface, kStringFormat, record);
  hooks.set_color_40ec84(surface, nullptr, 0x12U);
  hooks.set_shadow_index_40ecf4(surface, nullptr, 0U);
  hooks.set_shadow_enabled_40ed0a(surface, nullptr, 0U);
}

}  // namespace caocao::native
