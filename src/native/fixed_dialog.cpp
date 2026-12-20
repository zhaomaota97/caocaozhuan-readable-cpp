#include <caocao/native/fixed_dialog.hpp>

#include <caocao/native/dialog_entry.hpp>
#include <caocao/native/fixed_receiver_wrappers.hpp>
#include <caocao/native/native_object.hpp>
#include <caocao/native/window_state.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

// The native null fallback points at the unstyled title bytes stored at
// 0x0048E848; the dialog receives the original data address, not a copy.
constexpr std::uint32_t kDefaultDialogTextAddress = 0x0048E848U;
constexpr std::uint32_t kExitPromptAddress = 0x0048E878U;
constexpr std::uint32_t kExitConfirmationAddress = 0x0048E860U;

constexpr ProgramExitDependencies kDefaultProgramExitDependencies = {
    &show_exit_confirmation_474af0,
    &hide_auxiliary_windows_47c0e9,
    &invoke_fixed_one_42b7b7,
};

ProgramExitDependencies program_exit = kDefaultProgramExitDependencies;

}  // namespace

void __cdecl show_fixed_dialog_474b78(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  std::array<std::uint32_t, 6> receiver;
  (void)initialize_vtable_object_475600(receiver.data());
  (void)open_dialog_46f982(
      receiver.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(field_10)), parent,
      field_10, field_14, 0x0153U, field_0c);
}

void __cdecl show_main_window_dialog_474b59(
    std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  show_fixed_dialog_474b78(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), field_10, field_14,
      field_0c);
}

bool __cdecl confirm_fixed_dialog_474b0f(
    void* parent, std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  if (field_14 == 0U) field_14 = kDefaultDialogTextAddress;
  std::array<std::uint32_t, 6> receiver;
  (void)initialize_vtable_object_475600(receiver.data());
  const auto result = open_dialog_46f982(
      receiver.data(),
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(field_10)), parent,
      field_10, field_14, 0x0154U, field_0c);
  return result == 6;
}

bool __cdecl show_exit_confirmation_474af0(
    std::uint32_t field_10, std::uint32_t field_14,
    std::uint32_t field_0c) noexcept {
  return confirm_fixed_dialog_474b0f(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), field_10, field_14,
      field_0c);
}

ProgramExitDependencies& program_exit_dependencies() noexcept {
  return program_exit;
}

void reset_program_exit_dependencies() noexcept {
  program_exit = kDefaultProgramExitDependencies;
}

void __cdecl request_program_exit_474ba7() noexcept {
  if (program_exit_state_4b6a6c() != 0U) return;
  auto& hooks = program_exit_dependencies();
  if (!hooks.confirm(kExitPromptAddress, kExitConfirmationAddress, 1U)) return;
  hooks.hide_auxiliary_windows();
  hooks.destroy_runtime();
}

}  // namespace caocao::native
