#include <caocao/native/startup_ui_callbacks.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <array>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionRecords4a1b68 = 0x004A1B68U;
constexpr std::uint32_t kActionRecordCount = 0x200U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

const std::uint8_t* default_action_record_name(
    std::uint32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kActionRecords4a1b68 + static_cast<std::uintptr_t>(index) *
                                kActionRecordStride + 8U);
}

std::int32_t __cdecl default_compare_zero_strings(
    const std::uint8_t* left, const std::uint8_t* right) noexcept {
  return compare_zero_strings_47fcc3(left, right);
}

StartupUiCallbackDependencies make_default_dependencies() noexcept {
  return {
      &default_action_record_name,
      &default_compare_zero_strings,
      get_mci_send_command_entry(),
      get_call_next_hook_ex_entry(),
  };
}

StartupUiCallbackDependencies dependencies = make_default_dependencies();

}  // namespace

StartupUiCallbackDependencies& startup_ui_callback_dependencies() noexcept {
  return dependencies;
}

void reset_startup_ui_callback_dependencies() noexcept {
  dependencies = make_default_dependencies();
}

std::uint32_t __cdecl find_action_record_by_name_41eec0(
    const std::uint8_t* text) noexcept {
  const auto& current = startup_ui_callback_dependencies();
  for (std::uint32_t index = 0; index < kActionRecordCount; ++index) {
    if (current.compare_zero_strings_47fcc3(
            text, current.action_record_name_41ef20(index)) == 0) {
      return index;
    }
  }
  return 0xFFFFU;
}

std::int32_t __stdcall avi_mouse_hook_41efbe(
    std::int32_t code, std::uintptr_t wparam,
    const NativeMouseHookInfo* info) noexcept {
  auto& current = startup_ui_callback_dependencies();
  if (code >= 0) {
    const std::int32_t x = info->x;
    const std::uint32_t message = info->message;
    if (message == 0x201U) {
      if (avi_continue_flag_497a94() == 0U) {
        std::array<std::uint32_t, 3> parameters{};
        parameters[0] = game_window_handle_4b6a68() & 0xFFFFU;
        parameters[2] = 0U;
        parameters[1] = parameters[2];
        (void)current.send_mci_command(
            avi_mci_device_497ae0(), 0x806U, 1U, parameters.data());
      } else if (static_cast<std::uintptr_t>(
                     static_cast<std::uint32_t>(x)) ==
                 avi_overlay_window_497a9c()) {
        set_avi_completion_flag_497a90(1U);
      }
    }
  }

  return current.call_next_hook_ex(
      reinterpret_cast<void*>(avi_hook_handle_497a98()), code, wparam,
      const_cast<NativeMouseHookInfo*>(info));
}

}  // namespace caocao::native
