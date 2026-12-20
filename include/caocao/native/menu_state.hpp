#pragma once

#include <cstdint>

namespace caocao::native {

using MenuHandleEntry = void*;

using MenuGetMenuEntry = MenuHandleEntry(__stdcall*)(void*) noexcept;
using MenuLoadMenuEntry = MenuHandleEntry(__stdcall*)(
    void* instance, const char* name) noexcept;
using MenuSetMenuEntry = std::int32_t(__stdcall*)(
    void* window, MenuHandleEntry menu) noexcept;
using MenuDestroyMenuEntry = std::int32_t(__stdcall*)(MenuHandleEntry menu) noexcept;
using MenuCheckMenuItemEntry = std::uint32_t(__stdcall*)(
    MenuHandleEntry menu, std::uint32_t item, std::uint32_t flags) noexcept;
using MenuGetMenuStateEntry = std::uint32_t(__stdcall*)(
    MenuHandleEntry, std::uint32_t, std::uint32_t) noexcept;
using MenuGetMenuItemCountEntry = std::int32_t(__stdcall*)(
    MenuHandleEntry) noexcept;
using MenuEnableMenuItemEntry = std::int32_t(__stdcall*)(
    MenuHandleEntry, std::uint32_t, std::uint32_t) noexcept;
using MenuGetSubMenuEntry = MenuHandleEntry(__stdcall*)(
    MenuHandleEntry, std::int32_t) noexcept;
using MenuDrawMenuBarEntry = std::int32_t(__stdcall*)(void*) noexcept;
using MenuUpdateWindowEntry = std::int32_t(__stdcall*)(void*) noexcept;
using MenuSendMessageEntry = std::intptr_t(__stdcall*)(
    void*, std::uint32_t, std::uintptr_t, std::intptr_t) noexcept;

struct MenuStateDependencies {
  MenuGetMenuEntry get_menu{};
  MenuLoadMenuEntry load_menu{};
  MenuSetMenuEntry set_menu{};
  MenuDestroyMenuEntry destroy_menu{};
  MenuCheckMenuItemEntry check_menu_item{};
  MenuGetMenuStateEntry get_menu_state{};
  MenuGetMenuItemCountEntry get_menu_item_count{};
  MenuEnableMenuItemEntry enable_menu_item{};
  MenuGetSubMenuEntry get_sub_menu{};
  MenuDrawMenuBarEntry draw_menu_bar{};
  MenuUpdateWindowEntry update_window{};
  MenuSendMessageEntry send_message{};
};

void set_menu_state_dependencies(
    const MenuStateDependencies& dependencies) noexcept;
void reset_menu_state_dependencies() noexcept;
const MenuStateDependencies& menu_state_dependencies() noexcept;

void send_game_window_commands_475b17(std::uint32_t parameter) noexcept;
void enable_game_menu_4759bc(std::uint32_t parameter) noexcept;
void rebuild_game_menu_475967() noexcept;
void clear_menu_check_marks_475cea(
    MenuHandleEntry menu, std::uint32_t count) noexcept;
void update_checked_game_menu_state_426b35(
    std::uint32_t parameter) noexcept;
void update_selected_game_menu_state_426ba3() noexcept;
void update_selected_game_menu_state_42979e() noexcept;

}  // namespace caocao::native
