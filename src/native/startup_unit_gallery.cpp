#include <caocao/native/startup_unit_gallery.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_frame_render.hpp>
#include <caocao/native/text_formatting.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kDecodedImage4ad0a8 = 0x004AD0A8U;
constexpr std::uintptr_t kEarlyFormat48b6c0 = 0x0048B6C0U;
constexpr std::uintptr_t kLateFormat48b6c8 = 0x0048B6C8U;

void default_retain() noexcept { retain_render_frame_41e5db(); }
void default_release() noexcept { release_render_frame_41e5f6(); }

void __cdecl default_fill(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept {
  fill_dialog_rectangle_41e6a3(x, y, width, height, mode, color);
}

void __cdecl default_configure(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_decode(
    std::uint32_t index, std::uint8_t* output) noexcept {
  decode_fixed_ui_resource_41e6e2(index, output);
}

void __cdecl default_draw(
    std::int32_t x, std::int32_t y,
    const std::uint8_t* bitmap) noexcept {
  draw_fixed_startup_image_41e8ba(x, y, bitmap);
}

void default_move(std::int32_t x, std::int32_t y) noexcept {
  move_text_to(fixed_text_layout_cursor_492f38(), static_cast<std::uint32_t>(x),
               static_cast<std::uint32_t>(y));
}

void default_set_shadow(std::uint32_t value) noexcept {
  set_text_shadow_enabled(fixed_text_layout_cursor_492f38(), value != 0U);
}

void default_set_color(std::uint32_t value) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(value));
}

void default_set_tail(std::uint32_t value) noexcept {
  fixed_text_layout_cursor_492f38().shadow_index = value;
}

void default_draw_early(std::uint32_t index) noexcept {
  draw_formatted_text_40faa0(
      &fixed_text_layout_cursor_492f38(),
      reinterpret_cast<const std::uint8_t*>(kEarlyFormat48b6c0), index);
}

void default_draw_late(std::uint32_t index) noexcept {
  draw_formatted_text_40faa0(
      &fixed_text_layout_cursor_492f38(),
      reinterpret_cast<const std::uint8_t*>(kLateFormat48b6c8), index);
}

StartupUnitGalleryDependencies make_default_dependencies() noexcept {
  return {
      &default_retain,
      &default_release,
      &default_fill,
      &default_configure,
      &default_decode,
      &default_draw,
      &default_move,
      &default_set_shadow,
      &default_set_color,
      &default_set_tail,
      &default_draw_early,
      &default_draw_late,
      &wait_for_cursor_press_42c615,
      get_set_cursor_entry(),
  };
}

StartupUnitGalleryDependencies dependencies = make_default_dependencies();

}  // namespace

StartupUnitGalleryDependencies&
startup_unit_gallery_dependencies() noexcept {
  return dependencies;
}

void reset_startup_unit_gallery_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

void __cdecl draw_startup_unit_gallery_41e6f9(
    std::uintptr_t saved_cursor) noexcept {
  auto& current = startup_unit_gallery_dependencies();
  auto* const image = reinterpret_cast<std::uint8_t*>(kDecodedImage4ad0a8);
  std::uint16_t frame_index = 0;

  for (;;) {
    current.retain_frame_41e5db();
    current.fill_rectangle_41e6a3(0, 0x28, 0x280, 0x1B8, 0, 0x81U);
    current.configure_primary_47d1f1(4U, 0x1FU, 0U);

    for (std::uint16_t y = 0x60;
         static_cast<std::uint32_t>(y) + 0x70U < 0x1E0U;
         y = static_cast<std::uint16_t>(y + 0x70U)) {
      for (std::uint16_t x = 0x30;
           static_cast<std::uint32_t>(x) + 0x70U < 0x280U;
           x = static_cast<std::uint16_t>(x + 0x70U)) {
        current.decode_resource_41e6e2(frame_index, image);
        current.draw_fixed_image_41e8ba(x, y, image);
        current.move_text_40ebd7(
            static_cast<std::int32_t>(x) / 8,
            static_cast<std::int32_t>(y) - 0x14);
        current.set_shadow_40ed0a(1U);
        current.set_color_40ec84(0x12U);
        current.set_tail_index_40ecf4(0x18U);
        if (frame_index <= 7U) {
          current.draw_early_index_40faa0(frame_index);
        } else {
          current.draw_late_index_40faa0(
              static_cast<std::uint32_t>(frame_index - 7U));
        }
        current.set_shadow_40ed0a(0U);

        frame_index = static_cast<std::uint16_t>(frame_index + 1U);
        if (frame_index == 0xE4U) {
          current.release_frame_41e5f6();
          (void)current.set_cursor(
              reinterpret_cast<void*>(saved_cursor));
          (void)current.wait_for_cursor_press_42c615();
          return;
        }
      }
    }

    current.release_frame_41e5f6();
    if (current.wait_for_cursor_press_42c615() == 2) return;
  }
}

}  // namespace caocao::native
