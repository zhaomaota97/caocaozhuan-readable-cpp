#pragma once

#include <caocao/native/game_globals.hpp>

#include <cstdint>

namespace caocao::native {

using ActionRecordNameEntry = const std::uint8_t*(*)(std::uint32_t index) noexcept;
using ZeroStringCompareEntry = std::int32_t(__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;

struct StartupUiCallbackDependencies {
  ActionRecordNameEntry action_record_name_41ef20;
  ZeroStringCompareEntry compare_zero_strings_47fcc3;
  MciSendCommandEntry send_mci_command;
  CallNextHookExEntry call_next_hook_ex;
};

struct NativeMouseHookInfo {
  std::int32_t x;
  std::uint32_t message;
  std::uintptr_t window;
  std::uint32_t hit_test_code;
  std::uintptr_t extra_info;
};

StartupUiCallbackDependencies& startup_ui_callback_dependencies() noexcept;
void reset_startup_ui_callback_dependencies() noexcept;

// Native function 0x0041EEC0. Scan all 0x200 fixed 0x48-byte action records,
// comparing the caller text against the record string at offset eight, and
// return the first zero-comparison index or 0xFFFF.
std::uint32_t __cdecl find_action_record_by_name_41eec0(
    const std::uint8_t* text) noexcept;

// Native function 0x0041EFBE. Handle the AVI overlay mouse hook, issue the
// native MCI window command when continuation is disabled, set the completion
// flag for a left click on the recorded overlay value when continuation is
// enabled, and always forward the original arguments to CallNextHookEx.
std::int32_t __stdcall avi_mouse_hook_41efbe(
    std::int32_t code, std::uintptr_t wparam,
    const NativeMouseHookInfo* info) noexcept;

}  // namespace caocao::native
