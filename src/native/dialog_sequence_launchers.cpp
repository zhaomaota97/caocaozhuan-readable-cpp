#include <caocao/native/dialog_sequence_launchers.hpp>

#include <caocao/native/action_dialog_constructor.hpp>
#include <caocao/native/composite_constructors.hpp>
#include <caocao/native/dialog_entry.hpp>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::size_t kPrimaryDialogBytes = 0x778U;
constexpr std::size_t kLowModeDialogBytes = 0x288U;
constexpr std::size_t kHighModeDialogBytes = 0x784U;

std::intptr_t __fastcall default_open_primary_dialog(
    void* object, void* unused_edx, void* instance, void* parent) noexcept {
  return open_dialog_46c030(object, unused_edx, instance, parent);
}

std::intptr_t __fastcall default_open_low_mode_dialog(
    void* object, void* unused_edx, void* instance, void* parent) noexcept {
  return open_alternative_dialog_46a9cd(
      object, unused_edx, instance, parent);
}

std::intptr_t __fastcall default_open_high_mode_dialog(
    void* object, void* unused_edx, void* instance, void* parent) noexcept {
  return open_dialog_46b799(object, unused_edx, instance, parent);
}

const DialogSequenceLauncherDependencies kDefaultDependencies = {
    &construct_action_dialog_46bfa5,
    &default_open_primary_dialog,
    &destroy_window_image_roots_472600,
    &construct_action_dialog_container_46a917,
    &default_open_low_mode_dialog,
    &destroy_nested_windows_4726d0,
    &construct_nested_window_4728c0,
    &default_open_high_mode_dialog,
    &destroy_nested_subobjects_472750,
};

DialogSequenceLauncherDependencies dependencies = kDefaultDependencies;

}  // namespace

DialogSequenceLauncherDependencies&
dialog_sequence_launcher_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_sequence_launcher_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl show_primary_dialog_sequence() noexcept {
  auto& hooks = dialog_sequence_launcher_dependencies();
  alignas(16) std::array<std::uint8_t, kPrimaryDialogBytes> object;
  (void)hooks.construct_primary_dialog(object.data(), nullptr);
  (void)hooks.open_primary_dialog(
      object.data(), nullptr, dialog_instance(), dialog_parent());
  hooks.destroy_primary_dialog(object.data(), nullptr);
}

void __cdecl show_mode_dialog_sequence(std::int32_t mode) noexcept {
  auto& hooks = dialog_sequence_launcher_dependencies();
  if (mode == 0) {
    alignas(16) std::array<std::uint8_t, kLowModeDialogBytes> object;
    (void)hooks.construct_low_mode_dialog(object.data(), nullptr);
    (void)hooks.open_low_mode_dialog(
        object.data(), nullptr, dialog_instance(), dialog_parent());
    hooks.destroy_low_mode_dialog(object.data(), nullptr);
  } else if (mode == 1) {
    alignas(16) std::array<std::uint8_t, kHighModeDialogBytes> object;
    (void)hooks.construct_high_mode_dialog(object.data(), nullptr);
    (void)hooks.open_high_mode_dialog(
        object.data(), nullptr, dialog_instance(), dialog_parent());
    hooks.destroy_high_mode_dialog(object.data(), nullptr);
  }
}

}  // namespace caocao::native
