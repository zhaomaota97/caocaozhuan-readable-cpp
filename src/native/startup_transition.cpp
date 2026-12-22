#include <caocao/native/startup_transition.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/palette_loading.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/startup_attract_loop.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

std::uint8_t __fastcall default_read_second_byte(
    const void*, void*) noexcept {
  return read_global_byte_default_read_selector();
}

std::uint8_t __fastcall default_read_first_byte(
    const void*, void*) noexcept {
  return read_global_byte_render_status_in_mode_two();
}

void __cdecl default_initialize_menu(std::uint32_t value) noexcept {
  update_game_window_cursor(value);
}

std::uint32_t __fastcall default_query_holder(
    void* receiver, void*, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept {
  return container_extent_pointer(
      receiver, offset, first_index, count);
}

void __fastcall default_decode_resource(
    void*, void*, std::uint32_t index, std::uint32_t data) noexcept {
  decode_fixed_unit_resource(
      index, reinterpret_cast<std::uint8_t*>(
                 static_cast<std::uintptr_t>(data)));
}

void __cdecl default_select_surface(std::uint32_t value) noexcept {
  select_surface_draw_base(static_cast<std::int32_t>(value));
}

void __cdecl default_reset_window_layout() noexcept {
  reset_window_layout();
}

void __cdecl default_retain_frame() noexcept {
  retain_render_frame();
}

void __cdecl default_refresh_surface() noexcept {
  refresh_selected_surface();
}

void __cdecl default_load_palette(
    std::uint32_t first, std::uint32_t second) noexcept {
  load_palette_resource(
      first, static_cast<std::uint8_t>(second));
}

void __cdecl default_set_surface_mode(std::uint32_t value) noexcept {
  set_selected_surface_mode(value);
}

void __cdecl default_wait_tick() noexcept {
  release_render_frame();
}

void __cdecl default_draw_bitmap(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t bitmap) noexcept {
  draw_surface_bitmap(
      static_cast<std::int32_t>(x), static_cast<std::int32_t>(y), width,
      static_cast<std::int32_t>(height),
      reinterpret_cast<const std::uint8_t*>(
          static_cast<std::uintptr_t>(bitmap)));
}

void __cdecl default_wait_transition() noexcept {
  wait_for_startup_transition();
}

constexpr StartupTransitionDependencies kDefaultDependencies = {
    &default_read_second_byte,
    &default_read_first_byte,
    &default_initialize_menu,
    &default_query_holder,
    &default_decode_resource,
    &default_select_surface,
    &default_reset_window_layout,
    &default_retain_frame,
    &default_refresh_surface,
    &default_load_palette,
    &default_set_surface_mode,
    &default_wait_tick,
    &default_draw_bitmap,
    &default_wait_transition,
};

StartupTransitionDependencies dependencies = kDefaultDependencies;

}  // namespace

StartupTransitionDependencies& startup_transition_dependencies() noexcept {
  return dependencies;
}

void reset_startup_transition_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl set_startup_mode(
    std::uint32_t first, std::uint32_t second) noexcept {
  auto& access = startup_transition_dependencies();
  write_global_byte_set_startup_mode_slot_1(static_cast<std::uint8_t>(first));
  write_global_byte_set_startup_mode_slot_2(
      access.read_first_byte(
          reinterpret_cast<const void*>(0x004AC63CU), nullptr) == 3U
          ? static_cast<std::uint8_t>(0xFFU)
          : static_cast<std::uint8_t>(second));
  attract_transition_state() |= 2U;
}

void __cdecl refresh_startup_display() noexcept {
  auto& access = startup_transition_dependencies();
  auto resource_byte = access.read_second_byte(
      reinterpret_cast<const void*>(0x004AC63CU), nullptr);
  const auto mode = access.read_first_byte(
      reinterpret_cast<const void*>(0x004AC63CU), nullptr);
  access.initialize_menu(0x0EU);

  std::uint32_t bitmap = 0;
  auto cache = menu_reset_values();
  if (mode == 0U) {
    bitmap = access.query_holder(
        reinterpret_cast<void*>(0x004AAB80U), nullptr,
        0x0003E800U, 0U, 4U);
    if (cache[1] != resource_byte) {
      access.decode_resource_startup_transition_dependencies(
          reinterpret_cast<void*>(0x004AC640U), nullptr,
          resource_byte, bitmap);
      cache[1] = resource_byte;
      set_menu_reset_values(cache[0], cache[1], cache[2]);
    }
  } else if (mode == 1U) {
    bitmap = access.query_holder(
        reinterpret_cast<void*>(0x004AAB80U), nullptr,
        0x0007D000U, 0U, 4U);
    resource_byte = static_cast<std::uint8_t>(resource_byte + 0x72U);
    if (cache[2] != resource_byte) {
      cache[2] = resource_byte;
      set_menu_reset_values(cache[0], cache[1], cache[2]);
      access.decode_resource_startup_transition_dependencies(
          reinterpret_cast<void*>(0x004AC640U), nullptr,
          resource_byte, bitmap);
    }
  } else if (mode == 2U) {
    bitmap = access.query_holder(
        reinterpret_cast<void*>(0x004AAB80U), nullptr, 0U, 0U, 4U);
    resource_byte = static_cast<std::uint8_t>(resource_byte + 0x28U);
    if (cache[0] != resource_byte) {
      cache[0] = resource_byte;
      set_menu_reset_values(cache[0], cache[1], cache[2]);
      access.decode_resource_startup_transition_dependencies(
          reinterpret_cast<void*>(0x004AC640U), nullptr,
          resource_byte, bitmap);
    }
  }

  access.select_surface(0U);
  access.reset_window_layout();
  access.retain_frame();
  access.refresh_surface_save_prompt_sequence_dependencies();
  access.load_palette(resource_byte, 0U);
  access.set_surface_mode(7U);
  access.draw_bitmap_draw_map_viewport_border(
      0U, 0x28U, 0x280U, 400U, bitmap);
  access.wait_tick();
  access.initialize_menu(0U);
}

std::uint32_t __cdecl reset_and_wait_startup_display() noexcept {
  attract_transition_state() = 0;
  refresh_startup_display();
  startup_transition_dependencies().wait_transition();
  return attract_transition_state();
}

}  // namespace caocao::native
