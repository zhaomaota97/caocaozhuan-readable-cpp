#include <caocao/native/action_gauge_render.hpp>

#include <caocao/native/action_gauge.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/dialog_support.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <cstdarg>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextureContainer = 0x004AEB50U;
constexpr std::uint8_t kFormatNumeric[] = {'%', '4', 'u', ' ', '/', '%', '4',
                                           'u', 0};
constexpr std::uint8_t kFormatMaximum[] = {' ', ' ', ' ', ' ', 'M', 'A', 'X',
                                           ' ', ' ', ' ', 0};
constexpr std::uint32_t kSinglePaletteOffsets[] = {0x80U, 0x40U, 0x140U, 0U};

std::uint32_t __fastcall default_limit_500(
    const void* record, void*) noexcept {
  return action_score_limit_500(record, nullptr);
}

std::uint32_t __fastcall default_limit_250(
    const void* record, void*) noexcept {
  return action_score_limit_250(record, nullptr);
}

void __cdecl default_draw_formatted_text(
    const void* ignored, const std::uint8_t* format, ...) noexcept {
  va_list arguments;
  va_start(arguments, format);
  const auto value = va_arg(arguments, std::uint32_t);
  std::uint32_t maximum = 0U;
  if (format != kFormatMaximum) {
    maximum = va_arg(arguments, std::uint32_t);
  }
  va_end(arguments);
  if (format == kFormatMaximum) {
    draw_formatted_text(ignored, format, value);
  } else {
    draw_formatted_text(ignored, format, value, maximum);
  }
}

constexpr ActionGaugeRenderDependencies kDefaultDependencies = {
    &retain_render_frame,
    &fill_dialog_rectangle,
    &container_extent_pointer,
    &expand_draw_palette,
    &draw_surface_rectangle,
    &release_render_frame,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    &default_limit_500,
    &default_limit_250,
    &default_draw_formatted_text,
};

ActionGaugeRenderDependencies dependencies = kDefaultDependencies;

void* fixed_surface() noexcept {
  return &fixed_text_layout_cursor();
}

void __fastcall default_set_surface_state(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_state(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_enabled(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_shadow_enabled(*static_cast<TextLayoutCursor*>(surface), value);
}

void __fastcall default_set_tail_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_color(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_shadow_index(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_shadow_index(*static_cast<TextLayoutCursor*>(surface), value);
}

void __fastcall default_move_text(
    void* surface, void*, std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(surface), x, y);
}

void configure_text_render_dual_action_gauge(ActionGaugeRenderDependencies& hooks) noexcept {
  auto* const surface = fixed_surface();
  hooks.set_surface_state(surface, nullptr, 4U);
  hooks.set_shadow_enabled(surface, nullptr, 1U);
  hooks.set_tail_color(surface, nullptr, 0U);
  hooks.set_shadow_index(surface, nullptr, 0x1fU);
  hooks.set_color(surface, nullptr, 0x12U);
}

void configure_text_render_action_gauge(ActionGaugeRenderDependencies& hooks) noexcept {
  auto* const surface = fixed_surface();
  hooks.set_surface_state(surface, nullptr, 4U);
  hooks.set_shadow_enabled(surface, nullptr, 1U);
  hooks.set_tail_color(surface, nullptr, 0U);
  hooks.set_color(surface, nullptr, 0x12U);
  hooks.set_shadow_index(surface, nullptr, 0x1fU);
}

void draw_palette_segment(ActionGaugeRenderDependencies& hooks,
                          std::uint32_t offset) noexcept {
  const auto palette = hooks.lookup_draw_action_value_record(
      reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(kTextureContainer)),
      offset, 0U, 4U);
  hooks.expand_palette(
      8U, 8, reinterpret_cast<const std::uint8_t*>(
                 static_cast<std::uintptr_t>(palette)));
}

void draw_gauge_label(ActionGaugeRenderDependencies& hooks,
                      std::uint32_t mode, std::uint32_t x,
                      std::int32_t y, const void* record,
                      std::uint32_t value) noexcept {
  auto* const surface = fixed_surface();
  hooks.move_text(surface, nullptr, (x >> 3U) + 3U,
                         static_cast<std::uint32_t>(y));
  const auto maximum = mode == 0U
                           ? hooks.limit_500(record, nullptr)
                           : hooks.limit_250(record, nullptr);
  hooks.draw_formatted_text(
      surface, kFormatNumeric, value, maximum);
}

void initialize_dependencies() noexcept {
  dependencies.set_surface_state = &default_set_surface_state;
  dependencies.set_shadow_enabled = &default_set_shadow_enabled;
  dependencies.set_tail_color = &default_set_tail_color;
  dependencies.set_color = &default_set_color;
  dependencies.set_shadow_index = &default_set_shadow_index;
  dependencies.move_text = &default_move_text;
}

}  // namespace

ActionGaugeRenderDependencies& action_gauge_render_dependencies() noexcept {
  static const bool initialized = []() noexcept {
    initialize_dependencies();
    return true;
  }();
  (void)initialized;
  return dependencies;
}

void reset_action_gauge_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  initialize_dependencies();
}

void __cdecl render_dual_action_gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t first_value,
    std::uint32_t second_value, std::uint32_t label_mode) noexcept {
  auto& hooks = action_gauge_render_dependencies();
  const auto row = (static_cast<std::uint32_t>(y) * 8U + 0x40U) >> 3U;
  const bool special = label_mode == 3U || label_mode == 4U;

  hooks.retain_frame();
  hooks.fill_rectangle(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(row),
      0x80, 8, 0, 0x1fU);
  draw_palette_segment(hooks, special ? 0x100U : 0U);
  const auto first_amount = special ? second_value : first_value;
  const auto first_fill = action_gauge(
      record, mode, first_amount);
  if (first_fill != 0U) {
    hooks.draw_rectangle(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(row),
        static_cast<std::int32_t>(x - 1U + first_fill),
        static_cast<std::int32_t>(row + 7U), 2);
  }

  draw_palette_segment(hooks, mode != 0U ? 0x40U : 0x80U);
  const auto second_amount = special ? first_value : second_value;
  const auto second_fill = action_gauge(
      record, mode, second_amount);
  if (second_fill != 0U) {
    hooks.draw_rectangle(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(row),
        static_cast<std::int32_t>(x - 1U + second_fill),
        static_cast<std::int32_t>(row + 7U), 2);
  }
  hooks.release_frame();

  configure_text_render_dual_action_gauge(hooks);
  if (mode == 0U || mode == 1U) {
    draw_gauge_label(hooks, mode, x, y, record, first_value);
  }
  hooks.set_shadow_enabled(fixed_surface(), nullptr, 0U);
}

void __cdecl render_action_gauge(
    std::uint32_t mode, std::uint32_t x, std::int32_t y,
    const void* record, std::uint32_t value) noexcept {
  auto& hooks = action_gauge_render_dependencies();
  const auto row = (static_cast<std::uint32_t>(y) * 8U + 0x40U) >> 3U;
  const auto palette_offset = mode < 4U ? kSinglePaletteOffsets[mode] : 0U;

  hooks.retain_frame();
  hooks.fill_rectangle(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(row),
      0x80, 8, 0, 0x1fU);
  draw_palette_segment(hooks, palette_offset);
  const auto fill = action_gauge(record, mode, value);
  if (fill != 0U) {
    hooks.draw_rectangle(
        static_cast<std::int32_t>(x), static_cast<std::int32_t>(row),
        static_cast<std::int32_t>(x - 1U + fill),
        static_cast<std::int32_t>(row + 7U), 2);
  }
  hooks.release_frame();

  configure_text_render_action_gauge(hooks);
  auto* const surface = fixed_surface();
  if (mode == 0U || mode == 1U) {
    draw_gauge_label(hooks, mode, x, y, record, value);
  } else if (mode == 2U) {
    hooks.move_text(surface, nullptr, (x >> 3U) + 3U,
                           static_cast<std::uint32_t>(y));
    if ((value & 0xffU) == 0xffU) {
      hooks.draw_formatted_text(
          surface, kFormatMaximum, 100U);
    } else {
      hooks.draw_formatted_text(
          surface, kFormatNumeric, value, 100U);
    }
  }
  hooks.set_shadow_enabled(surface, nullptr, 0U);
}

}  // namespace caocao::native
