#include <caocao/native/dialog_pause_selection_panel.hpp>

#include <caocao/native/action_status_render.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/text_layout_cursor.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr char kPositionMarkerText[] = "VS";

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0U;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t as_signed(std::uint32_t value) noexcept {
  return std::bit_cast<std::int32_t>(value);
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame_41e5db();
}

void __cdecl default_release_frame() noexcept {
  release_render_frame_41e5f6();
}

void __cdecl default_configure_surface(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_secondary_surface_47d239(state, color, tail_color);
}

std::uint8_t* __fastcall default_copy_nondigits(
    void* record, void*) noexcept {
  return copy_nondigits_407757(record);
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

void __fastcall default_set_tail_color(
    void* surface, void*, std::uint32_t value) noexcept {
  set_text_surface_tail_color_40ecbc(
      static_cast<TextLayoutCursor*>(surface)->surface,
      static_cast<std::uint8_t>(value));
}

void __fastcall default_move_text(
    TextLayoutCursor* surface, void*, std::uint32_t x,
    std::uint32_t y) noexcept {
  move_text_to(*surface, x, y);
}

void __fastcall default_render_status(
    void* record, void*, std::uint32_t highlighted) noexcept {
  render_action_status_text_4403aa(record, nullptr, highlighted);
}

constexpr DialogPauseSelectionDependencies kDefaultDependencies = {
    &default_retain_frame,
    &default_release_frame,
    &render_offset_text_41ecf8,
    &default_configure_surface,
    &draw_splash_text_41e9b4,
    &default_copy_nondigits,
    &string_length_47fc5a,
    &default_set_surface_state,
    &default_set_shadow_enabled,
    &default_set_color,
    &default_set_tail_color,
    &default_move_text,
    &default_render_status,
};

DialogPauseSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogPauseSelectionDependencies&
dialog_pause_selection_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_pause_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_dialog_pause_position_marker(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto delta_x = load_u32(receiver, 0x6CU) -
      load_u32(receiver, 0x68U);
  const auto delta_y = load_u32(receiver, 0x74U) -
      load_u32(receiver, 0x70U);
  const auto left = load_u32(receiver, 0x68U) - 0x20U + (delta_x >> 1U);
  const auto top = load_u32(receiver, 0x70U) - 0x20U + (delta_y >> 1U);
  const auto right = left + 0x40U;
  const auto bottom = top + 0x40U;

  hooks.retain_frame();
  for (const auto pass : {
           std::pair{3U, 0x1FU}, std::pair{2U, 0x18U},
           std::pair{1U, 0x15U}}) {
    hooks.render_offset(
        as_signed(left), as_signed(top), as_signed(right),
        as_signed(bottom), 0x40, pass.first, pass.second,
        kPositionMarkerText, 0U);
  }
  hooks.configure_surface(4U, 0x12U, 0U);
  const std::int32_t rectangle[4] = {
      as_signed(left), as_signed(top), as_signed(right),
      as_signed(bottom)};
  hooks.draw_text(rectangle, 0x20, 0x40, kPositionMarkerText, 0U, 1U,
                  0U);
  hooks.release_frame();
}

void __fastcall draw_dialog_pause_selection(
    void* receiver, void* unused_edx, std::uint32_t side,
    std::uint32_t state) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  const auto side_offset = side != 0U ? 0x2CU : 0U;
  auto* const record = reinterpret_cast<std::uint32_t*>(
      static_cast<std::uint8_t*>(receiver) + side_offset + 4U);

  if (state == 0U) {
    auto left = record[6];
    if (side != 0U) {
      const auto left_width = hooks.string_length(
          reinterpret_cast<const char*>(
              hooks.copy_nondigits(record, nullptr)));
      left = record[4] - left_width * 0x20U - 0x20U;
    }
    const auto width = hooks.string_length(reinterpret_cast<const char*>(
        hooks.copy_nondigits(record, nullptr)));
    const auto right = left + width * 0x20U;
    const auto top = record[7];
    const auto bottom = top + 0x40U;

    hooks.retain_frame();
    for (const auto pass : {
             std::pair{7U, 0x18U}, std::pair{6U, 0x18U},
             std::pair{2U, side == 0U ? 0xACU : 0x2AU},
             std::pair{1U, side == 0U ? 0x3CU : 0x2AU}}) {
      const auto* const text = reinterpret_cast<const char*>(
          hooks.copy_nondigits(record, nullptr));
      hooks.render_offset(
          as_signed(left), as_signed(top), as_signed(right),
          as_signed(bottom), 0x40, pass.first, pass.second, text, 0U);
    }
    hooks.configure_surface(
        4U, side == 0U ? 0x3AU : 0x28U, 0U);
    const std::int32_t rectangle[4] = {
        as_signed(left), as_signed(top), as_signed(right),
        as_signed(bottom)};
    const auto* const text = reinterpret_cast<const char*>(
        hooks.copy_nondigits(record, nullptr));
    hooks.draw_text(rectangle, 0x20, 0x40, text, 0U, 1U, 0U);
    hooks.release_frame();
    return;
  }

  const auto x = record[4];
  const auto width = hooks.string_length(reinterpret_cast<const char*>(
      hooks.copy_nondigits(record, nullptr)));
  const auto y = side == 0U
      ? record[5] + 0x58U
      : record[5] - 0x18U;

  auto* const surface = &fixed_text_layout_cursor_492f38();
  hooks.set_surface_state(surface, nullptr, 4U);
  hooks.set_shadow_enabled(surface, nullptr, 1U);
  hooks.set_color(surface, nullptr, 0x12U);
  hooks.set_tail_color(surface, nullptr, 0U);
  hooks.move_text(surface, nullptr, ((x + 0x20U) >> 3U) -
                      (width >> 1U), y);
  hooks.render_status(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(record[1])),
      nullptr, 0U);
  hooks.set_shadow_enabled(surface, nullptr, 0U);
}

}  // namespace caocao::native
