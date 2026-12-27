#include <caocao/native/menu_state.hpp>

#include <caocao/native/application_menu_extensions.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/trivial_calls.hpp>
#include <caocao/native/window_state.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>
#include <cstdio>

namespace caocao::native {

namespace {

void trace_menu_step(char step) noexcept {
  if (!readable_runtime_trace_enabled()) return;
  std::fputc('|', stderr);
  std::fputc('M', stderr);
  std::fputc(step, stderr);
  std::fputc('|', stderr);
  std::fflush(stderr);
}

MenuHandleEntry __stdcall system_get_menu(void* window) noexcept {
  return ::GetMenu(static_cast<HWND>(window));
}

MenuHandleEntry __stdcall system_load_menu(
    void* instance, const char* name) noexcept {
  return ::LoadMenuA(static_cast<HINSTANCE>(instance), name);
}

std::int32_t __stdcall system_set_menu(
    void* window, MenuHandleEntry menu) noexcept {
  return ::SetMenu(static_cast<HWND>(window), static_cast<HMENU>(menu));
}

std::int32_t __stdcall system_destroy_menu(MenuHandleEntry menu) noexcept {
  return ::DestroyMenu(static_cast<HMENU>(menu));
}

std::uint32_t __stdcall system_check_menu_item(
    MenuHandleEntry menu, std::uint32_t item,
    std::uint32_t flags) noexcept {
  return ::CheckMenuItem(static_cast<HMENU>(menu), item, flags);
}

std::uint32_t __stdcall system_get_menu_state(
    MenuHandleEntry menu, std::uint32_t item,
    std::uint32_t flags) noexcept {
  return ::GetMenuState(static_cast<HMENU>(menu), item, flags);
}

std::int32_t __stdcall system_get_menu_item_count(
    MenuHandleEntry menu) noexcept {
  return ::GetMenuItemCount(static_cast<HMENU>(menu));
}

std::int32_t __stdcall system_enable_menu_item(
    MenuHandleEntry menu, std::uint32_t item,
    std::uint32_t flags) noexcept {
  return ::EnableMenuItem(static_cast<HMENU>(menu), item, flags);
}

MenuHandleEntry __stdcall system_get_sub_menu(
    MenuHandleEntry menu, std::int32_t position) noexcept {
  return ::GetSubMenu(static_cast<HMENU>(menu), position);
}

std::int32_t __stdcall system_draw_menu_bar(void* window) noexcept {
  return ::DrawMenuBar(static_cast<HWND>(window));
}

std::int32_t __stdcall system_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(w_param),
      static_cast<LPARAM>(l_param)));
}

constexpr MenuStateDependencies kDefaultDependencies{
    &system_get_menu,
    &system_load_menu,
    &system_set_menu,
    &system_destroy_menu,
    &system_check_menu_item,
    &system_get_menu_state,
    &system_get_menu_item_count,
    &system_enable_menu_item,
    &system_get_sub_menu,
    &system_draw_menu_bar,
    &system_update_window,
    &system_send_message,
};

MenuStateDependencies dependencies = kDefaultDependencies;

void* game_window() noexcept {
  return reinterpret_cast<void*>(game_window_handle());
}

void* size_window() noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(
          window_layout_snapshot().size_window_window_layout_snapshot));
}

void send_command(std::uint32_t command, std::uint32_t parameter) noexcept {
  dependencies.send_message(
      size_window(), 0x401U, command,
      static_cast<std::intptr_t>(parameter & 0xffffU));
}

void set_first_four_menu_bits(void* state) noexcept {
  for (std::uint32_t bit = 0U; bit < 4U; ++bit) {
    set_object_bit(state, bit);
  }
}

void clear_first_four_menu_bits(void* state) noexcept {
  for (std::uint32_t bit = 0U; bit < 4U; ++bit) {
    clear_object_bit(state, bit);
  }
}

}  // namespace

void set_menu_state_dependencies(
    const MenuStateDependencies& new_dependencies) noexcept {
  dependencies = new_dependencies;
}

void reset_menu_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

const MenuStateDependencies& menu_state_dependencies() noexcept {
  return dependencies;
}

void send_game_window_commands(std::uint32_t parameter) noexcept {
  constexpr std::array<std::uint32_t, 12> commands{
      0x65U, 0x66U, 0x6bU, 0x69U, 0x9cd3U, 0x9cd6U,
      0x9cd7U, 0x6aU, 0x6cU, 0x6dU, 0x6eU, 0x6fU};
  for (const auto command : commands) {
    send_command(command, parameter);
  }

  if (parameter != 0U && !configuration_byte_is_three()) {
    send_command(0x6cU, 0U);
    send_command(0x6dU, 0U);
    send_command(0x6eU, 0U);
    send_command(0x6fU, 0U);
  }
}

void enable_game_menu(std::uint32_t parameter) noexcept {
  auto* menu = dependencies.get_menu(game_window());
  (void)dependencies.get_menu_item_count(menu);
  send_game_window_commands(parameter);

  const std::uint32_t enable = parameter == 0U ? 1U : 0U;
  for (std::uint32_t index = 0U; index < 3U; ++index) {
    dependencies.enable_menu_item(menu, index, enable | 0x400U);
  }

  auto* sub_menu = dependencies.get_sub_menu(menu, 1);
  dependencies.enable_menu_item(sub_menu, 0x6bU, enable);
  if (parameter != 0U &&
      !configuration_byte_is_three()) {
    dependencies.enable_menu_item(sub_menu, 0x6eU, 1U);
    dependencies.enable_menu_item(sub_menu, 0x6dU, 1U);
  } else {
    dependencies.enable_menu_item(sub_menu, 0x6eU, enable);
    dependencies.enable_menu_item(sub_menu, 0x6dU, enable);
  }

  sub_menu = dependencies.get_sub_menu(menu, 2);
  for (std::uint32_t index = 0U; index < 6U; ++index) {
    dependencies.enable_menu_item(sub_menu, index, enable | 0x400U);
  }
  if (!configuration_byte_is_three() && parameter != 0U) {
    dependencies.enable_menu_item(sub_menu, 0x6aU, 1U);
    dependencies.enable_menu_item(sub_menu, 0x6cU, 1U);
  }

  dependencies.draw_menu_bar(game_window());
  dependencies.update_window(game_window());
}

void rebuild_game_menu() noexcept {
  trace_menu_step('A');
  auto* const old_menu = dependencies.get_menu(game_window());
  trace_menu_step('B');
  auto* const new_menu = dependencies.load_menu(
      reinterpret_cast<void*>(program_instance_handle()),
      reinterpret_cast<const char*>(
          static_cast<std::uintptr_t>(0x0048EBA8U)));
  trace_menu_step('C');
  if (application_menu_extensions_enabled()) {
    append_application_menu_extensions(new_menu);
  }
  (void)dependencies.set_menu(game_window(), new_menu);
  trace_menu_step('D');
  (void)dependencies.draw_menu_bar(game_window());
  trace_menu_step('E');
  (void)dependencies.destroy_menu(old_menu);
  trace_menu_step('F');
}

void clear_menu_check_marks(
    MenuHandleEntry menu, std::uint32_t count) noexcept {
  for (std::uint32_t item = 0U; item < count; ++item) {
    (void)dependencies.check_menu_item(menu, item, 0x400U);
  }
}

void update_checked_game_menu_state(
    std::uint32_t parameter) noexcept {
  auto* menu = dependencies.get_menu(game_window());
  const auto state = static_cast<std::uint8_t>(
      dependencies.get_menu_state(menu, 1, 0x400U) & 1U);
  if ((state != 0U && parameter == 0U) ||
      (state == 0U && parameter == 1U)) {
    return;
  }

  enable_game_menu(parameter);

  auto& menu_flags = fixed_zero_state();
  if (first_u32_is_zero(menu_flags.data()) == 0U) {
    if (parameter == 0U) {
      set_first_four_menu_bits(menu_flags.data());
    } else {
      clear_first_four_menu_bits(menu_flags.data());
    }
  }
}

void update_selected_game_menu_state_menu_state_slot_1() noexcept {
  update_checked_game_menu_state(
      discard_word());
}

void update_selected_game_menu_state_menu_state_slot_2() noexcept {
  update_selected_game_menu_state_menu_state_slot_1();
}

}  // namespace caocao::native
