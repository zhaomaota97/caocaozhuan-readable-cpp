#include <caocao/native/startup_frame_render.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uint32_t kDefaultImageCache = 0xFFFFU;
constexpr std::uintptr_t kImageBufferA4ad0a8 = 0x004AD0A8U;
constexpr std::uintptr_t kImageBufferB4aab98 = 0x004AAB98U;

void __cdecl default_select_surface(std::int32_t index) noexcept {
  select_surface_draw_base_47cae3(index);
}

void __cdecl default_draw_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept {
  draw_surface_bitmap_47e09b(x, y, width, height, bitmap);
}

void __cdecl default_set_surface_mode(std::uint32_t mode) noexcept {
  set_selected_surface_mode_47d1ca(mode);
}

void __cdecl default_capture_bitmap(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  capture_surface_bitmap_47e251(x, y, width, height, bitmap);
}

void __cdecl default_configure_primary(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept {
  configure_selected_primary_surface_47d1f1(state, color, tail_color);
}

void __cdecl default_decode_resource(
    std::uint32_t index, std::uint8_t* destination) noexcept {
  decode_fixed_ui_resource_41e6e2(index, destination);
}

constexpr StartupFrameRenderDependencies kDefaultDependencies = {
    &default_select_surface,
    &default_draw_bitmap,
    &default_set_surface_mode,
    &default_capture_bitmap,
    &default_configure_primary,
    &default_decode_resource,
};

StartupFrameRenderDependencies dependencies = kDefaultDependencies;
std::uint32_t image_cache_a = kDefaultImageCache;
std::uint32_t image_cache_b = kDefaultImageCache;
std::uint32_t image_side = 0;

std::uint8_t* image_buffer(std::uintptr_t address) noexcept {
  return reinterpret_cast<std::uint8_t*>(address);
}

}  // namespace

StartupFrameRenderDependencies& startup_frame_render_dependencies() noexcept {
  return dependencies;
}

void reset_startup_frame_render_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t& startup_image_cache_a_48bad8() noexcept {
  return image_cache_a;
}

std::uint32_t& startup_image_cache_b_48badc() noexcept {
  return image_cache_b;
}

std::uint32_t& startup_image_side_497a74() noexcept {
  return image_side;
}

void __cdecl draw_fixed_startup_image_41e8ba(
    std::int32_t x, std::int32_t y, const std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.select_surface_47cae3(0);
  access.draw_bitmap_47e09b(x, y, 0x40U, 0x50, bitmap);
}

void __cdecl draw_cached_startup_image_41e8e1(
    std::int32_t x, std::int32_t y, std::uint32_t selector) noexcept {
  auto& access = startup_frame_render_dependencies();
  if (selector > 0xE3U) selector %= 0xE4U;

  const auto buffer_a = image_buffer(kImageBufferA4ad0a8);
  const auto buffer_b = image_buffer(kImageBufferB4aab98);
  const std::uint8_t* selected = buffer_a;
  if (selector == startup_image_cache_a_48bad8()) {
    startup_image_side_497a74() = 1U;
  } else if (selector == startup_image_cache_b_48badc()) {
    selected = buffer_b;
    startup_image_side_497a74() = 0U;
  } else if (startup_image_side_497a74() == 0U) {
    access.decode_resource_41e6e2(selector, buffer_a);
    startup_image_cache_a_48bad8() = selector;
    startup_image_side_497a74() = 1U;
  } else {
    selected = buffer_b;
    access.decode_resource_41e6e2(selector, buffer_b);
    startup_image_cache_b_48badc() = selector;
    startup_image_side_497a74() = 0U;
  }

  draw_fixed_startup_image_41e8ba(x, y, selected);
}

void __cdecl capture_mode_seven_bitmap_41e61f(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.set_surface_mode_47d1ca(7U);
  access.capture_bitmap_47e251(x, y, width, height, bitmap);
}

void __cdecl draw_configured_bitmap_41e64a(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint32_t color,
    const std::uint8_t* bitmap) noexcept {
  auto& access = startup_frame_render_dependencies();
  access.select_surface_47cae3(0);
  access.set_surface_mode_47d1ca(7U);
  access.configure_primary_surface_47d1f1(color, 0U, 0U);
  access.draw_bitmap_47e09b(x, y, width, height, bitmap);
}

}  // namespace caocao::native
