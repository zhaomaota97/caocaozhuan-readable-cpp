#include <caocao/native/action_dialog_command_finish.hpp>

#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/action_dialog_setup.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/battle_status_window_layout.hpp>
#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kOwnerWindowOffset = 0x0cU;
constexpr std::size_t kActionWindowOffset = 0x10U;
constexpr std::size_t kModeOffset = 0x14U;
constexpr std::size_t kCurrentOffset = 0x1cU;
constexpr std::size_t kCommandOffset = 0x50U;
constexpr std::uint32_t kRebuildMessage = 0x1009U;
constexpr std::uintptr_t kFixedSoundState = 0x004b69b0U;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(T));
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value, sizeof(T));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

void __fastcall initialize_list(
    void* receiver, void*, std::uint32_t count,
    const std::uint32_t* values) noexcept {
  assign_action_layout_array(receiver, nullptr,
                             static_cast<std::uint8_t>(count), values);
}

void __fastcall reset_menu(void* receiver, void*) noexcept {
  refresh_action_dialog_image_list(receiver, nullptr);
}

std::int32_t __fastcall fill_commands(
    void* receiver, void*, void* records) noexcept {
  return fill_action_command_records(receiver, nullptr, records);
}

std::int32_t __fastcall fill_current_class_commands(
    void* receiver, void*, void* records) noexcept {
  return populate_current_class_command_records(receiver, nullptr, records);
}

void __fastcall set_current(
    void* receiver, void*, std::int32_t value,
    std::int32_t condition) noexcept {
  store_and_dispatch(receiver, static_cast<std::uint32_t>(value),
                     static_cast<std::uint32_t>(condition));
}

void __fastcall layout(void* receiver, void*) noexcept {
  relayout_action_panel(receiver, nullptr);
}

void __cdecl finish_line_layout(
    std::uint32_t unit_record, void* main_window,
    void* list_window) noexcept {
  (void)layout_battle_status_window(
      reinterpret_cast<void*>(static_cast<std::uintptr_t>(unit_record)),
      main_window, list_window);
}

constexpr ActionDialogCommandFinishDependencies kDefaultDependencies = {
    &system_send_message,
    &initialize_list,
    &reset_menu,
    &fill_commands,
    &fill_current_class_commands,
    &set_current,
    &layout,
    &finish_line_layout,
};

ActionDialogCommandFinishDependencies dependencies = kDefaultDependencies;

std::int32_t __stdcall system_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

void* __fastcall load_window_field(void* object, void*) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_value<std::uint32_t>(object, kActionWindowOffset)));
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __fastcall play_fixed_sound(
    void* state, void*, std::int32_t sound) noexcept {
  play_direct_sound_forced(static_cast<DirectSoundState*>(state), nullptr,
                           sound);
}

constexpr ActionDialogCommandVisibilityDependencies
    kDefaultCommandVisibilityDependencies = {
        &system_is_window_visible,
        &load_window_field,
        &system_show_window,
        &play_fixed_sound,
};

ActionDialogCommandVisibilityDependencies command_visibility_dependencies =
    kDefaultCommandVisibilityDependencies;

std::uint32_t __fastcall read_current_class_index(
    const void* game_record, void*) noexcept {
  return unsigned_byte_half(game_record);
}

std::uint8_t __fastcall read_current_class_action_name(
    const void* row, void*, std::uint32_t index) noexcept {
  return indexed_byte_invoke_slot_4(row, index);
}

std::uint32_t __fastcall notify_current_class_action_window(
    void* receiver, void*) noexcept {
  return static_cast<std::uint32_t>(
      notify_window_control_1004(receiver));
}

bool __fastcall insert_current_class_action(
    void* receiver, void*, std::uint32_t action,
    const void* record) noexcept {
  return insert_action_request(receiver, nullptr, action, record);
}

constexpr CurrentClassCommandDependencies kDefaultCurrentClassDependencies = {
    &read_current_class_index,
    &read_current_class_action_name,
    &notify_current_class_action_window,
    &insert_current_class_action,
};

CurrentClassCommandDependencies current_class_dependencies =
    kDefaultCurrentClassDependencies;

void initialize_or_rebuild(
    ActionDialogCommandFinishDependencies& hooks, void* receiver,
    std::uint32_t count, const std::uint32_t* values) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    hooks.initialize_list(receiver, nullptr, count, values);
    hooks.reset_menu(receiver, nullptr);
    return;
  }
  hooks.send_message(load_value<void*>(receiver, kActionWindowOffset),
                     kRebuildMessage, 0, 0);
}

}  // namespace

ActionDialogCommandFinishDependencies&
action_dialog_command_finish_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_command_finish_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionDialogCommandVisibilityDependencies&
action_dialog_command_visibility_dependencies() noexcept {
  return command_visibility_dependencies;
}

void reset_action_dialog_command_visibility_dependencies() noexcept {
  command_visibility_dependencies = kDefaultCommandVisibilityDependencies;
}

CurrentClassCommandDependencies&
current_class_command_dependencies() noexcept {
  return current_class_dependencies;
}

void reset_current_class_command_dependencies() noexcept {
  current_class_dependencies = kDefaultCurrentClassDependencies;
}

void __fastcall finish_action_dialog_with_three_commands(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const std::array<std::uint32_t, 4> kValues = {0U, 4U, 11U, 3U};
  initialize_or_rebuild(hooks, receiver, 3U, kValues.data());
  (void)hooks.fill_commands(receiver, nullptr, bytes + 0x54U);
  store_value<std::int32_t>(receiver, kCurrentOffset, 0);
  hooks.finish_line_layout(
      load_value<std::uint32_t>(receiver, kCommandOffset),
      load_value<void*>(receiver, kOwnerWindowOffset),
      load_value<void*>(receiver, kActionWindowOffset));
}

void __fastcall finish_action_dialog_with_four_commands(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const std::array<std::uint32_t, 5> kValues = {0U, 11U, 4U, 5U, 4U};
  initialize_or_rebuild(hooks, receiver, 4U, kValues.data());
  (void)hooks.fill_commands(receiver, nullptr, bytes + kCommandOffset);
  store_value<std::int32_t>(receiver, kCurrentOffset, 0);
  hooks.layout(receiver, nullptr);
}

void __fastcall finish_action_dialog_with_five_commands(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const std::array<std::uint32_t, 6> kValues = {0U, 4U, 5U, 11U, 6U, 5U};
  initialize_or_rebuild(hooks, receiver, 5U, kValues.data());
  (void)hooks.fill_current_class_commands(
      receiver, nullptr, bytes + kCommandOffset);
  hooks.set_current(receiver, nullptr, 0, 0);
  hooks.layout(receiver, nullptr);
}

std::int32_t __fastcall populate_current_class_command_records(
    void* receiver, void*, void* records) noexcept {
  auto& hooks = current_class_dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(records);
  auto* const game_record = reinterpret_cast<void*>(0x004b0770U);
  auto* const current_class_table = reinterpret_cast<std::uint8_t*>(
      0x004aeb68U);
  const auto class_index = hooks.read_class_index(game_record, nullptr);
  auto* const row = current_class_table + (class_index & 0xffU) * 0x28U;
  std::int32_t inserted = 0;

  for (std::uint32_t index = 0; index < 16U; ++index) {
    auto* const record = bytes + index * 8U;
    const auto action_name = hooks.read_action_name(row, nullptr, index);
    record[0] = action_name;
    record[1] = static_cast<std::uint8_t>(index);
    record[2] = 0U;
    record[3] = 0U;
    store_value<std::uint32_t>(record, 4U, 1U);
    if (action_name == 0xffU) continue;

    const auto action = hooks.notify_window(receiver, nullptr);
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  return inserted;
}

void __fastcall switch_action_dialog_visibility(
    void* receiver, void*, std::uint32_t mode) noexcept {
  auto& hooks = command_visibility_dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  const auto low_mode = static_cast<std::uint8_t>(mode);

  if (bytes[0x58U] != low_mode &&
      hooks.is_window_visible(
          load_value<void*>(receiver, 0x50U)) != 0) {
    hooks.play_sound(reinterpret_cast<void*>(kFixedSoundState), nullptr, 0);
  }

  if (low_mode == 0U) {
    hooks.show_window(hooks.look_up_window(bytes + 0xdb4U, nullptr), 0);
    hooks.show_window(hooks.look_up_window(bytes + 0x5cU, nullptr), 5);
  } else if (low_mode == 1U) {
    hooks.show_window(hooks.look_up_window(bytes + 0x5cU, nullptr), 0);
    hooks.show_window(hooks.look_up_window(bytes + 0xdb4U, nullptr), 5);
  }

  bytes[0x58U] = low_mode;
}

}  // namespace caocao::native
