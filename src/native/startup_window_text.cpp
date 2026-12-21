#include <caocao/native/startup_window_text.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_module_state.hpp>
#include <caocao/native/window_transition.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kActionWidthMetric = 0x00486908U;
constexpr std::uint32_t kNoticeWidthMetric = 0x00486918U;
constexpr std::uint32_t kCommonHeightMetric = 0x0048690CU;
constexpr std::uint32_t kTextureContainer_4aeb50 = 0x004AEB50U;
constexpr std::uint32_t kTextLayout_492f38 = 0x00492F38U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

bool __cdecl default_editor_mode() noexcept {
  return global_byte_4ac63c_equals_3_40b922();
}

std::uint32_t __cdecl default_read_metric(
    const std::uint32_t* metric) noexcept {
  const auto metrics = window_module_metrics();
  const auto address =
      reinterpret_cast<std::uintptr_t>(metric);
  if (address == kActionWidthMetric) return metrics.value_486908;
  if (address == kNoticeWidthMetric) return metrics.value_486918;
  if (address == kCommonHeightMetric) return metrics.value_48690c;
  return 0U;
}

void __cdecl default_set_surface_state(std::uint8_t value) noexcept {
  set_text_surface_state_40ed36(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_set_color(std::uint8_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_set_tail_color(std::uint8_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      fixed_text_layout_cursor_492f38().surface, value);
}

void __cdecl default_move_text(
    std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor_492f38(), x, y);
}

void __cdecl default_draw_text(
    const void* surface, const std::uint8_t* text) noexcept {
  draw_formatted_text_40faa0(surface, text);
}

constexpr StartupWindowTextDependencies kDefaultDependencies = {
    &default_editor_mode,
    &default_read_metric,
    &string_length_47fc5a,
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &set_selected_surface_mode_47d1ca,
    &container_extent_pointer_47fa40,
    &expand_draw_palette_47d38d,
    &draw_surface_rectangle_47dbc3,
    &configure_selected_primary_surface_47d1f1,
    &default_set_surface_state,
    &default_move_text,
    &default_set_color,
    &default_set_tail_color,
    &default_draw_text,
    &release_render_frame_41e5f6,
    &refresh_selected_window_surface_475fc7,
};

StartupWindowTextDependencies dependencies = kDefaultDependencies;

std::int32_t native_divide_by_eight(std::uint32_t value) noexcept {
  const auto signed_value = static_cast<std::int32_t>(value);
  if (signed_value >= 0) return signed_value / 8;
  return static_cast<std::int32_t>(
      (signed_value + 7) >> 3);
}

void render_window_text(
    char* text, std::uint32_t width_metric, std::int32_t surface,
    std::int32_t final_selector) noexcept {
  auto& hooks = startup_window_text_dependencies();
  if (hooks.editor_mode_40b922()) return;

  const auto width_quarters = native_divide_by_eight(
      hooks.read_metric(native_pointer<const std::uint32_t>(width_metric)));
  const auto text_length = hooks.string_length_47fc5a(text);
  const auto centered_x = static_cast<std::uint32_t>(
      static_cast<std::uint32_t>(width_quarters) - text_length) >> 1U;

  hooks.select_surface_47cae3(surface);
  hooks.retain_frame_41e5db();
  hooks.set_surface_mode_47d1ca(7U);
  const auto palette = hooks.lookup_palette_47fa40(
      native_pointer<void>(kTextureContainer_4aeb50), 0x1B4C0U, 0U, 4U);
  hooks.expand_palette_47d38d(
      8U, 0x12, native_pointer<const std::uint8_t>(palette));

  const auto height = hooks.read_metric(
      native_pointer<const std::uint32_t>(kCommonHeightMetric));
  const auto right = hooks.read_metric(
      native_pointer<const std::uint32_t>(width_metric));
  hooks.draw_rectangle_47dbc3(
      0, 0, static_cast<std::int32_t>(right - 1U),
      static_cast<std::int32_t>(height - 1U), 2);
  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);

  hooks.set_surface_state_40ed36(4U);
  hooks.move_text_40ebd7(centered_x, 1U);
  hooks.set_color_40ec84(0x12U);
  hooks.set_tail_color_40ecbc(0U);
  hooks.draw_text_40faa0(
      native_pointer<const void>(kTextLayout_492f38),
      reinterpret_cast<const std::uint8_t*>(text));

  hooks.release_frame_41e5f6();
  hooks.select_surface_47cae3(0);
  hooks.refresh_window_475fc7(
      transition_window_object_4b6a98(), nullptr, final_selector);
}

}  // namespace

StartupWindowTextDependencies& startup_window_text_dependencies() noexcept {
  return dependencies;
}

void reset_startup_window_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_action_window_text_47650f(char* text) noexcept {
  render_window_text(text, kActionWidthMetric, 0x12, 0);
}

void __cdecl render_notice_window_text_476612(char* text) noexcept {
  render_window_text(text, kNoticeWidthMetric, 0x13, 1);
}

}  // namespace caocao::native
