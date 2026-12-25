#include <caocao/native/action_dialog_commands.hpp>

#include <caocao/native/action_availability.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/dialog_stack.hpp>
#include <caocao/native/rich_edit_message_helpers.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr ActionDialogCommandDependencies kDefaultDependencies = {
    &lookup_action_record,
    &open_row_dialog,
    &play_fixed_click_sound,
    &action_availability_value,
};

ActionDialogCommandDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

ActionDialogCommandDependencies& action_dialog_command_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_command_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_action_dialog_image(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return;
  auto* const record = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(dependencies.lookup_identity(
          object, nullptr, action_index)));
  dependencies.draw_action_image(
      load_pointer(object, 0x0cU), record[0], record[2], record[3]);
}

void __fastcall close_action_dialog_by_identity(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return;
  dependencies.play_click_sound();
  auto* const record = reinterpret_cast<std::uint8_t*>(
      static_cast<std::uintptr_t>(dependencies.lookup_identity(
          object, nullptr, action_index)));
  (void)window_control_dependencies().end_dialog(
      load_pointer(object, 0x0cU), static_cast<std::intptr_t>(record[0]));
}

void __fastcall close_available_action_dialog(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return;
  if (dependencies.availability(object, nullptr, action_index) == 0U) return;
  dependencies.play_click_sound();
  const auto identity =
      dependencies.lookup_identity(object, nullptr, action_index);
  (void)window_control_dependencies().end_dialog(
      load_pointer(object, 0x0cU),
      static_cast<std::intptr_t>(static_cast<std::int32_t>(identity)));
}

}  // namespace caocao::native
