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
constexpr std::uint32_t kTextureContainer = 0x004AEB50U;
constexpr std::uint32_t kTextLayout = 0x00492F38U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

bool __cdecl default_editor_mode() noexcept {
  return global_byte_4ac63c_equals_3();
}

std::uint32_t __cdecl default_read_metric(
    const std::uint32_t* metric) noexcept {
  const auto metrics = window_module_metrics();
  const auto address =
      reinterpret_cast<std::uintptr_t>(metric);
  if (address == kActionWidthMetric) return metrics.value_window_module_metrics_slot_5;
  if (address == kNoticeWidthMetric) return metrics.value_window_module_metrics_slot_9;
  if (address == kCommonHeightMetric) return metrics.value_window_module_metrics_slot_6;
  return 0U;
}

void __cdecl default_set_surface_state(std::uint8_t value) noexcept {
  set_text_surface_state(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_set_color(std::uint8_t value) noexcept {
  set_text_surface_color(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_set_tail_color(std::uint8_t value) noexcept {
  set_text_surface_tail_color(
      fixed_text_layout_cursor().surface, value);
}

void __cdecl default_move_text(
    std::uint32_t x, std::uint32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor(), x, y);
}

void __cdecl default_draw_text(
    const void* surface, const std::uint8_t* text) noexcept {
  draw_formatted_text(surface, text);
}

constexpr StartupWindowTextDependencies kDefaultDependencies = {
    &default_editor_mode,
    &default_read_metric,
    &string_length,
    &select_surface_draw_base,
    &retain_render_frame,
    &set_selected_surface_mode,
    &container_extent_pointer,
    &expand_draw_palette,
    &draw_surface_rectangle,
    &configure_selected_primary_surface,
    &default_set_surface_state,
    &default_move_text,
    &default_set_color,
    &default_set_tail_color,
    &default_draw_text,
    &release_render_frame,
    &refresh_selected_window_surface,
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
  if (hooks.editor_mode()) return;

  const auto width_quarters = native_divide_by_eight(
      hooks.read_metric(native_pointer<const std::uint32_t>(width_metric)));
  const auto text_length = hooks.string_length(text);
  const auto centered_x = static_cast<std::uint32_t>(
      static_cast<std::uint32_t>(width_quarters) - text_length) >> 1U;

  hooks.select_surface(surface);
  hooks.retain_frame();
  hooks.set_surface_mode(7U);
  const auto palette = hooks.lookup_palette(
      native_pointer<void>(kTextureContainer), 0x1B4C0U, 0U, 4U);
  hooks.expand_palette(
      8U, 0x12, native_pointer<const std::uint8_t>(palette));

  const auto height = hooks.read_metric(
      native_pointer<const std::uint32_t>(kCommonHeightMetric));
  const auto right = hooks.read_metric(
      native_pointer<const std::uint32_t>(width_metric));
  hooks.draw_rectangle(
      0, 0, static_cast<std::int32_t>(right - 1U),
      static_cast<std::int32_t>(height - 1U), 2);
  hooks.configure_surface_render_title_list_row(4U, 0x1FU, 0U);

  hooks.set_surface_state(4U);
  hooks.move_text(centered_x, 1U);
  hooks.set_color(0x12U);
  hooks.set_tail_color(0U);
  hooks.draw_text_draw_action_value_record(
      native_pointer<const void>(kTextLayout),
      reinterpret_cast<const std::uint8_t*>(text));

  hooks.release_frame();
  hooks.select_surface(0);
  hooks.refresh_window(
      transition_window_object(), nullptr, final_selector);
}

}  // namespace

StartupWindowTextDependencies& startup_window_text_dependencies() noexcept {
  return dependencies;
}

void reset_startup_window_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_action_window_text(char* text) noexcept {
  render_window_text(text, kActionWidthMetric, 0x12, 0);
}

void __cdecl render_notice_window_text(char* text) noexcept {
  render_window_text(text, kNoticeWidthMetric, 0x13, 1);
}

}  // namespace caocao::native
