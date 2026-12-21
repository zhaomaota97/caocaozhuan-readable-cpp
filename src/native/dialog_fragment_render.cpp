#include <caocao/native/dialog_fragment_render.hpp>

#include <caocao/native/dialog_support.hpp>
#include <caocao/native/dialog_text.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/text_layout_cursor.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::int32_t kDialogTextX = 0x0e;
constexpr std::int32_t kDialogTextY = 0x1f;
constexpr std::int32_t kDialogTextEndY = 0x5b;
constexpr std::int32_t kDialogTextLinePitch = 0x14;
constexpr std::int32_t kDialogBackgroundX = 0x71;
constexpr std::int32_t kDialogBackgroundY = 0x1b;
constexpr std::int32_t kDialogBackgroundInset = 0x94;
constexpr std::int32_t kDialogBackgroundHeight = 0x40;
constexpr std::uint32_t kDialogBackgroundColor = 0x12;
constexpr std::uint32_t kDialogTextColor = 0x1f;

void __cdecl select_surface(std::int32_t surface) noexcept {
  select_surface_draw_base_47cae3(surface);
}

void __cdecl retain_frame() noexcept {
  retain_render_frame_41e5db();
}

std::int32_t __cdecl window_width() noexcept {
  RECT rectangle{};
  if (!::GetClientRect(
          reinterpret_cast<HWND>(game_window_handle_4b6a68()), &rectangle)) {
    return 0;
  }
  return rectangle.right;
}

void __cdecl fill_dialog_background(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept {
  fill_dialog_rectangle_41e6a3(x, y, width, height, mode, color);
}

void __cdecl set_dialog_text_color(std::uint32_t color) noexcept {
  set_text_surface_color_40ec84(
      fixed_text_layout_cursor_492f38().surface,
      static_cast<std::uint8_t>(color));
}

std::int32_t __cdecl render_fragment(
    std::uint32_t x, std::int32_t y, const std::uint8_t* text,
    std::int32_t interactive) noexcept {
  return render_dialog_text_42c8b0(x, y, text, interactive);
}

void __cdecl release_frame() noexcept {
  release_render_frame_41e5f6();
}

constexpr DialogFragmentRenderDependencies kDefaultDependencies = {
    &select_surface,
    &retain_frame,
    &window_width,
    &fill_dialog_background,
    &set_dialog_text_color,
    &render_fragment,
    &release_frame,
};

DialogFragmentRenderDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogFragmentRenderDependencies&
dialog_fragment_render_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_fragment_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall render_dialog_fragment_46d43a(
    void* unused_receiver, void* unused_edx,
    const std::uint8_t* text) noexcept {
  (void)unused_receiver;
  (void)unused_edx;
  auto& hooks = dependencies;
  hooks.select_surface(0x14);
  hooks.retain_frame();
  hooks.fill_rectangle(
      kDialogBackgroundX, kDialogBackgroundY,
      hooks.window_width() - kDialogBackgroundInset,
      kDialogBackgroundHeight, 0, kDialogBackgroundColor);
  hooks.set_text_color(kDialogTextColor);

  auto* current = text;
  for (auto y = kDialogTextY; *current != 0U && y < kDialogTextEndY;
       y += kDialogTextLinePitch) {
    current += hooks.render_text(kDialogTextX, y, current, 0);
  }

  hooks.release_frame();
  hooks.select_surface(0);
}

}  // namespace caocao::native
