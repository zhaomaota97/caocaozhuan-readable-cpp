#include <caocao/native/startup_credits_splash.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_splash.hpp>
#include <caocao/native/startup_text_render.hpp>
#include <caocao/native/timing_wait.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kBitmapContainer4aab68 = 0x004AAB68U;

constexpr char kGameTitle[] = {
    '\xC8', '\xFD', '\xB9', '\xFA', '\xD6', '\xBE', '\xB2', '\xDC',
    '\xB2', '\xD9', '\xB4', '\xAB', '\0'};
constexpr char kProductionGroup[] = {
    ' ', ' ', '\xD6', '\xC6', '\xD7', '\xF7', '\xC8', '\xBA', ' ', ' ',
    '\0'};
constexpr char kSimplifiedChineseEdition[] = {
    '\xD6', '\xD0', '\xCE', '\xC4', '\xBC', '\xF2', '\xCC', '\xE5',
    '\xB0', '\xE6', '\0'};
constexpr char kTianjinGlory[] = {
    ' ', ' ', ' ', ' ', ' ', ' ', '\xCC', '\xEC', '\xBD', '\xF2', '\xB9',
    '\xE2', '\xC8', '\xD9', ' ', ' ', ' ', ' ', '\0'};
constexpr char kSoftwareCompany[] = {
    ' ', ' ', ' ', ' ', '\xC8', '\xED', '\xBC', '\xFE', '\xD3', '\xD0',
    '\xCF', '\xDE', '\xB9', '\xAB', '\xCB', '\xBE', ' ', ' ', ' ', ' ',
    '\0'};

std::uintptr_t __cdecl default_container(
    std::uintptr_t object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept {
  return container_extent_pointer_47fa40(
      reinterpret_cast<void*>(object), offset, first_index, count);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

void __cdecl default_offset_text(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t width, std::uint32_t offset,
    std::uint32_t surface_mode, const char* text,
    std::uint32_t text_flag) noexcept {
  render_offset_text_41ecf8(
      left, top, right, bottom, width, offset, surface_mode, text,
      text_flag);
}

constexpr StartupCreditsSplashDependencies kDefaultDependencies = {
    &retain_render_frame_41e5db,
    &default_container,
    &default_draw_bitmap,
    &default_offset_text,
    &configure_selected_secondary_surface_47d239,
    &draw_splash_text_41e9b4,
    &release_render_frame_41e5f6,
    &restore_loaded_palette_41e405,
    &set_timing_deadline_403340,
    &wait_for_timing_42c4e0,
};

StartupCreditsSplashDependencies dependencies = kDefaultDependencies;

void draw_background() noexcept {
  auto& hooks = startup_credits_splash_dependencies();
  const auto bitmap = hooks.container_47fa40(
      kBitmapContainer4aab68, 0U, 0U, 4U);
  hooks.draw_bitmap_47e09b(
      0, 0x28, 0x280U, 0x190, reinterpret_cast<const std::uint8_t*>(bitmap));
}

void configure_and_draw(
    const std::int32_t* rectangle, std::int32_t half_width,
    std::int32_t height, const char* text) noexcept {
  auto& hooks = startup_credits_splash_dependencies();
  hooks.configure_surface_47d239(4U, 0x12U, 0U);
  hooks.draw_text_41e9b4(
      rectangle, half_width, height, text, 0U, 1U, 0U);
}

}  // namespace

StartupCreditsSplashDependencies&
startup_credits_splash_dependencies() noexcept {
  return dependencies;
}

void reset_startup_credits_splash_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl render_startup_title_432385() noexcept {
  auto& hooks = startup_credits_splash_dependencies();
  hooks.retain_frame_41e5db();
  draw_background();

  const std::int32_t game_title_rectangle[4] = {0x80, 0x64, 0x200, 0xA4};
  hooks.render_offset_text_41ecf8(
      0x80, 0x64, 0x200, 0xA4, 0x40, 1U, 0x15U, kGameTitle, 0U);
  configure_and_draw(game_title_rectangle, 0x20, 0x40, kGameTitle);
  hooks.release_frame_41e5f6();
  hooks.restore_palette_41e405();
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_for_deadline_42c4e0();

  hooks.retain_frame_41e5db();
  const std::int32_t group_rectangle[4] = {0xB0, 0xDC, 0x1D0, 0x11C};
  hooks.render_offset_text_41ecf8(
      0xB0, 0xDC, 0x1D0, 0x11C, 0x40, 3U, 0xACU, kProductionGroup, 0U);
  hooks.render_offset_text_41ecf8(
      group_rectangle[0], group_rectangle[1], group_rectangle[2],
      group_rectangle[3], 0x40, 2U, 0x3AU, kProductionGroup, 0U);
  hooks.render_offset_text_41ecf8(
      group_rectangle[0], group_rectangle[1], group_rectangle[2],
      group_rectangle[3], 0x40, 1U, 0x35U, kProductionGroup, 0U);
  configure_and_draw(group_rectangle, 0x20, 0x40, kProductionGroup);
  hooks.release_frame_41e5f6();
}

void __cdecl render_startup_credits_432546() noexcept {
  auto& hooks = startup_credits_splash_dependencies();
  hooks.retain_frame_41e5db();
  draw_background();

  const std::int32_t edition_rectangle[4] = {0x64, 0x82, 0x1E4, 0xC2};
  configure_and_draw(
      edition_rectangle, 0x10, 0x20, kSimplifiedChineseEdition);
  hooks.release_frame_41e5f6();
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x14U);
  hooks.wait_for_deadline_42c4e0();

  hooks.retain_frame_41e5db();
  const std::int32_t glory_rectangle[4] = {0x2E, 0xC3, 0x14E, 0x103};
  configure_and_draw(glory_rectangle, 0x20, 0x40, kTianjinGlory);
  hooks.release_frame_41e5f6();

  hooks.retain_frame_41e5db();
  const std::int32_t company_rectangle[4] = {0x2E, 0x104, 0x14E, 0x144};
  configure_and_draw(company_rectangle, 0x20, 0x40, kSoftwareCompany);
  hooks.release_frame_41e5f6();
  hooks.set_deadline_403340(
      timing_deadline_object_4b1b18(), nullptr, 0x50U);
  hooks.wait_for_deadline_42c4e0();
}

}  // namespace caocao::native
