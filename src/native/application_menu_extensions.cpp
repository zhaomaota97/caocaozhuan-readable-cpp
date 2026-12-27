#include <caocao/native/application_menu_extensions.hpp>

#include <caocao/native/game_time.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/unit_class_attack_editor.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdint>
#include <cstdio>

namespace caocao::native {
namespace {

constexpr int kFunctionSubmenuPosition = 1;
constexpr int kSpeedSubmenuPosition = 4;

constexpr wchar_t kHalfSpeedLabel[] = {L'0', L'.', L'5', L'x', 0};
constexpr wchar_t kNormalSpeedLabel[] = {L'1', L'x', 0};
constexpr wchar_t kDoubleSpeedLabel[] = {L'2', L'x', 0};
constexpr wchar_t kTripleSpeedLabel[] = {L'3', L'x', 0};
constexpr wchar_t kQuintupleSpeedLabel[] = {L'5', L'x', 0};
constexpr wchar_t kSpeedLabel[] = {0x500d, 0x901f, 0};
constexpr wchar_t kEditorLabel[] = {0x7f16, 0x8f91, 0x5668, 0};
constexpr wchar_t kClassAttackRangeLabel[] = {
    0x5175, 0x79cd, 0x653b, 0x51fb, 0x8303, 0x56f4,
    L'.', L'.', L'.', 0};
constexpr char kAppendTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'a', 'p', 'p', 'e', 'n', 'd', ':', '5', 0};
constexpr char kSpeed50Trace[] = {
    'a', 'm', 'e', 'x', 't', ':', 's', 'p', 'e', 'e', 'd', ':', '5', '0', 0};
constexpr char kSpeed100Trace[] = {
    'a', 'm', 'e', 'x', 't', ':', 's', 'p', 'e', 'e', 'd', ':', '1', '0', '0', 0};
constexpr char kSpeed200Trace[] = {
    'a', 'm', 'e', 'x', 't', ':', 's', 'p', 'e', 'e', 'd', ':', '2', '0', '0', 0};
constexpr char kSpeed300Trace[] = {
    'a', 'm', 'e', 'x', 't', ':', 's', 'p', 'e', 'e', 'd', ':', '3', '0', '0', 0};
constexpr char kSpeed500Trace[] = {
    'a', 'm', 'e', 'x', 't', ':', 's', 'p', 'e', 'e', 'd', ':', '5', '0', '0', 0};
constexpr char kEditorCommandTrace[] = {
    'a', 'm', 'e', 'x', 't', ':', 'e', 'd', 'i', 't', 'o', 'r', ':',
    'c', 'o', 'm', 'm', 'a', 'n', 'd', 0};

bool menu_extensions_enabled = false;

HMENU submenu(HMENU menu, int position) noexcept {
  return menu == nullptr ? nullptr : ::GetSubMenu(menu, position);
}

void check_current_speed(HMENU speed_menu) noexcept {
  if (speed_menu == nullptr) return;
  UINT checked = kGameSpeedNormalCommand;
  switch (game_speed()) {
    case GameSpeed::half:
      checked = kGameSpeedHalfCommand;
      break;
    case GameSpeed::normal:
      checked = kGameSpeedNormalCommand;
      break;
    case GameSpeed::double_speed:
      checked = kGameSpeedDoubleCommand;
      break;
    case GameSpeed::triple_speed:
      checked = kGameSpeedTripleCommand;
      break;
    case GameSpeed::quintuple_speed:
      checked = kGameSpeedQuintupleCommand;
      break;
  }
  (void)::CheckMenuRadioItem(
      speed_menu, kGameSpeedHalfCommand, kGameSpeedQuintupleCommand, checked,
      MF_BYCOMMAND);
}

bool set_speed_from_command(std::uint32_t command) noexcept {
  switch (command) {
    case kGameSpeedHalfCommand:
      set_game_speed(GameSpeed::half);
      return true;
    case kGameSpeedNormalCommand:
      set_game_speed(GameSpeed::normal);
      return true;
    case kGameSpeedDoubleCommand:
      set_game_speed(GameSpeed::double_speed);
      return true;
    case kGameSpeedTripleCommand:
      set_game_speed(GameSpeed::triple_speed);
      return true;
    case kGameSpeedQuintupleCommand:
      set_game_speed(GameSpeed::quintuple_speed);
      return true;
    default:
      return false;
  }
}

}  // namespace

void set_application_menu_extensions_enabled(bool enabled) noexcept {
  menu_extensions_enabled = enabled;
}

bool application_menu_extensions_enabled() noexcept {
  return menu_extensions_enabled;
}

void append_application_menu_extensions(void* menu_handle) noexcept {
  auto* const menu = static_cast<HMENU>(menu_handle);
  auto* const feature_menu = submenu(menu, kFunctionSubmenuPosition);
  if (feature_menu == nullptr) return;

  auto* const speed_menu = ::CreatePopupMenu();
  if (speed_menu == nullptr) return;
  (void)::AppendMenuW(
      speed_menu, MF_STRING, kGameSpeedHalfCommand, kHalfSpeedLabel);
  (void)::AppendMenuW(
      speed_menu, MF_STRING, kGameSpeedNormalCommand, kNormalSpeedLabel);
  (void)::AppendMenuW(
      speed_menu, MF_STRING, kGameSpeedDoubleCommand, kDoubleSpeedLabel);
  (void)::AppendMenuW(
      speed_menu, MF_STRING, kGameSpeedTripleCommand, kTripleSpeedLabel);
  (void)::AppendMenuW(
      speed_menu, MF_STRING, kGameSpeedQuintupleCommand, kQuintupleSpeedLabel);
  check_current_speed(speed_menu);

  (void)::AppendMenuW(feature_menu, MF_SEPARATOR, 0U, nullptr);
  (void)::AppendMenuW(
      feature_menu, MF_POPUP,
      reinterpret_cast<UINT_PTR>(speed_menu),
      kSpeedLabel);

  auto* const editor_menu = ::CreatePopupMenu();
  if (editor_menu == nullptr) return;
  (void)::AppendMenuW(
      editor_menu, MF_STRING, kUnitClassEditorCommand,
      kClassAttackRangeLabel);
  (void)::AppendMenuW(
      menu, MF_POPUP, reinterpret_cast<UINT_PTR>(editor_menu),
      kEditorLabel);
  if (readable_runtime_trace_enabled()) {
    (void)std::fputs(kAppendTrace, stderr);
    (void)std::fputc(10, stderr);
    (void)std::fflush(stderr);
  }
}

void update_application_menu_extension_checks(void* menu_handle) noexcept {
  auto* const menu = static_cast<HMENU>(menu_handle);
  const auto feature_menu = submenu(menu, kFunctionSubmenuPosition);
  check_current_speed(submenu(feature_menu, kSpeedSubmenuPosition));
}

bool dispatch_application_menu_extension(
    void* game_window_handle, std::uint32_t command) noexcept {
  if (!menu_extensions_enabled) return false;
  if (command == kUnitClassEditorCommand) {
    if (readable_runtime_trace_enabled()) {
      (void)std::fputs(kEditorCommandTrace, stderr);
      (void)std::fputc(10, stderr);
      (void)std::fflush(stderr);
    }
    show_unit_class_attack_editor(game_window_handle);
    return true;
  }
  if (!set_speed_from_command(command)) return false;

  auto* const game_window = static_cast<HWND>(game_window_handle);
  if (game_window != nullptr) {
    update_application_menu_extension_checks(::GetMenu(game_window));
    (void)::DrawMenuBar(game_window);
  }
  if (readable_runtime_trace_enabled()) {
    switch (game_speed()) {
      case GameSpeed::half:
        (void)std::fputs(kSpeed50Trace, stderr);
        break;
      case GameSpeed::normal:
        (void)std::fputs(kSpeed100Trace, stderr);
        break;
      case GameSpeed::double_speed:
        (void)std::fputs(kSpeed200Trace, stderr);
        break;
      case GameSpeed::triple_speed:
        (void)std::fputs(kSpeed300Trace, stderr);
        break;
      case GameSpeed::quintuple_speed:
        (void)std::fputs(kSpeed500Trace, stderr);
        break;
    }
    (void)std::fputc(10, stderr);
    (void)std::fflush(stderr);
  }
  return true;
}

}  // namespace caocao::native
