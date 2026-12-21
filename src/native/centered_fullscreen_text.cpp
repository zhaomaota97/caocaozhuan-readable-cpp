#include <caocao/native/centered_fullscreen_text.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_module_state.hpp>

#include <bit>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kTextureContainer_4aeb50 = 0x004AEB50U;
constexpr std::uint32_t kTextLayout_492f38 = 0x00492F38U;

template <typename T>
T* native_pointer(std::uint32_t address) noexcept {
  return reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

std::uint32_t __cdecl default_read_width() noexcept {
  return window_module_metrics().value_486908;
}

std::uint32_t __cdecl default_read_height() noexcept {
  return window_module_metrics().value_48690c;
}

void __fastcall default_set_state(
    void* text_layout, void*, std::uint32_t value) noexcept {
  set_text_surface_state_40ed36(
      static_cast<TextLayoutCursor*>(text_layout)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    void* text_layout, void*, std::uint32_t x,
    std::uint32_t y) noexcept {
  move_text_to(*static_cast<TextLayoutCursor*>(text_layout), x, y);
}

void __fastcall default_set_color(
    void* text_layout, void*, std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      static_cast<TextLayoutCursor*>(text_layout)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_set_tail_color(
    void* text_layout, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      static_cast<TextLayoutCursor*>(text_layout)->surface,
      static_cast<std::uint8_t>(value));
}

void __cdecl default_draw_text(
    const void* text_layout, const std::uint8_t* text) noexcept {
  draw_formatted_text_40faa0(text_layout, text);
}

const CenteredFullscreenTextDependencies kDefaultDependencies = {
    &default_read_width,
    &default_read_height,
    &select_surface_draw_base_47cae3,
    &retain_render_frame_41e5db,
    &set_selected_surface_mode_47d1ca,
    &container_extent_pointer_47fa40,
    &expand_draw_palette_47d38d,
    &draw_surface_rectangle_47dbc3,
    &configure_selected_primary_surface_47d1f1,
    &string_length_47fc5a,
    &default_set_state,
    &default_move_text,
    &default_set_color,
    &default_set_tail_color,
    &default_draw_text,
    &release_render_frame_41e5f6,
};

CenteredFullscreenTextDependencies dependencies = kDefaultDependencies;

std::int32_t native_halve_signed(std::uint32_t bits) noexcept {
  return std::bit_cast<std::int32_t>(bits) / 2;
}

std::int32_t native_divide_by_eight(std::int32_t value) noexcept {
  return value / 8;
}

}  // namespace

CenteredFullscreenTextDependencies&
centered_fullscreen_text_dependencies() noexcept {
  return dependencies;
}

void reset_centered_fullscreen_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_centered_fullscreen_text_47622d(char* text) noexcept {
  auto& hooks = centered_fullscreen_text_dependencies();
  const auto width = hooks.read_width();
  auto centered_x = native_divide_by_eight(native_halve_signed(width));

  hooks.select_surface_47cae3(0x12);
  hooks.retain_frame_41e5db();
  hooks.set_surface_mode_47d1ca(7U);
  const auto palette = hooks.lookup_palette_47fa40(
      native_pointer<void>(kTextureContainer_4aeb50), 0x1B4C0U, 0U, 4U);
  hooks.expand_palette_47d38d(
      8U, 0x12, native_pointer<const std::uint8_t>(palette));

  const auto height = hooks.read_height();
  hooks.draw_rectangle_47dbc3(
      0, 0, static_cast<std::int32_t>(width - 1U),
      static_cast<std::int32_t>(height - 1U), 2);
  hooks.configure_surface_47d1f1(4U, 0x1FU, 0U);

  const auto half_length = hooks.string_length_47fc5a(text) >> 1U;
  const auto text_x = static_cast<std::uint32_t>(centered_x) - half_length;
  auto* const layout = native_pointer<void>(kTextLayout_492f38);
  hooks.set_surface_state_40ed36(layout, nullptr, 4U);
  hooks.move_text_40ebd7(layout, nullptr, text_x, 1U);
  hooks.set_color_40ec84(layout, nullptr, 0x12U);
  hooks.set_tail_color_40ecbc(layout, nullptr, 0U);
  hooks.draw_text_40faa0(
      layout, reinterpret_cast<const std::uint8_t*>(text));

  hooks.release_frame_41e5f6();
  hooks.select_surface_47cae3(0);
}

void __fastcall render_fixed_centered_fullscreen_text_449ea4(
    void* receiver, void* unused_edx) noexcept {
  (void)receiver;
  (void)unused_edx;
  auto& hooks = centered_fullscreen_text_dependencies();
  hooks.retain_frame_41e5db();
  render_centered_fullscreen_text_47622d(
      notice_text_buffer_4b0758().data());
  hooks.release_frame_41e5f6();
}

}  // namespace caocao::native
