#include <caocao/native/application_menu_extensions.hpp>
#include <caocao/native/game_time.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>
#include <iterator>
#include <string_view>

namespace {

constexpr wchar_t kFunctionLabel[] = {'F', 0};
constexpr wchar_t kSpeedLabel[] = {0x500d, 0x901f, 0};
constexpr wchar_t kEditorLabel[] = {0x7f16, 0x8f91, 0x5668, 0};

bool same_text(HMENU menu, UINT item, const wchar_t* expected) noexcept {
  wchar_t actual[32]{};
  const auto length = ::GetMenuStringW(
      menu, item, actual, static_cast<int>(std::size(actual)), MF_BYPOSITION);
  if (length <= 0 || std::wstring_view(actual) != expected) return false;
  return true;
}

}  // namespace

int main() {
  using namespace caocao::native;
  reset_game_speed();
  set_application_menu_extensions_enabled(true);

  const auto menu = ::CreateMenu();
  const auto file_menu = ::CreatePopupMenu();
  const auto function_menu = ::CreatePopupMenu();
  if (menu == nullptr || file_menu == nullptr || function_menu == nullptr) return 1;
  if (!::AppendMenuW(file_menu, MF_STRING, 0x65U, kFunctionLabel)) return 2;
  if (!::AppendMenuW(
          menu, MF_POPUP, reinterpret_cast<UINT_PTR>(file_menu),
          kFunctionLabel)) {
    return 2;
  }
  if (!::AppendMenuW(function_menu, MF_STRING, 0x66U, kFunctionLabel)) return 2;
  if (!::AppendMenuW(function_menu, MF_STRING, 0x6bU, kFunctionLabel)) return 3;
  if (!::AppendMenuW(function_menu, MF_STRING, 0x6dU, kFunctionLabel)) return 4;
  if (!::AppendMenuW(
          menu, MF_POPUP, reinterpret_cast<UINT_PTR>(function_menu),
          kFunctionLabel)) {
    return 5;
  }

  append_application_menu_extensions(menu);
  if (::GetMenuItemCount(menu) != 3) return 6;
  if (!same_text(menu, 2U, kEditorLabel)) return 6;
  const auto editor_menu = ::GetSubMenu(menu, 2);
  if (editor_menu == nullptr || ::GetMenuItemCount(editor_menu) != 1 ||
      ::GetMenuState(
          editor_menu, caocao::native::kUnitClassEditorCommand,
          MF_BYCOMMAND) == 0xffffffffU) {
    return 6;
  }
  if (::GetMenuItemCount(function_menu) != 5) return 6;
  if (!same_text(function_menu, 4U, kSpeedLabel)) return 7;

  const auto speed_menu = ::GetSubMenu(function_menu, 4);
  if (speed_menu == nullptr || ::GetMenuItemCount(speed_menu) != 5) return 8;
  constexpr std::uint32_t commands[] = {
      kGameSpeedHalfCommand, kGameSpeedNormalCommand,
      kGameSpeedDoubleCommand, kGameSpeedTripleCommand,
      kGameSpeedQuintupleCommand};
  for (const auto command : commands) {
    if (::GetMenuState(speed_menu, command, MF_BYCOMMAND) == 0xffffffffU) {
      return 9;
    }
  }
  if ((::GetMenuState(
           speed_menu, kGameSpeedNormalCommand, MF_BYCOMMAND) & MF_CHECKED) == 0U) {
    return 10;
  }

  if (!dispatch_application_menu_extension(nullptr, kGameSpeedDoubleCommand)) {
    return 11;
  }
  if (game_speed() != GameSpeed::double_speed) return 12;
  update_application_menu_extension_checks(menu);
  if ((::GetMenuState(
           speed_menu, kGameSpeedDoubleCommand, MF_BYCOMMAND) & MF_CHECKED) == 0U) {
    return 13;
  }
  if (dispatch_application_menu_extension(nullptr, 0x66U)) return 14;

  reset_game_speed();
  set_application_menu_extensions_enabled(false);
  if (!::DestroyMenu(menu)) return 15;
  return 0;
}
