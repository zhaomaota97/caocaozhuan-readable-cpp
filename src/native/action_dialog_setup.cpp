#include <caocao/native/action_dialog_setup.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/window_control_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x10U;
constexpr std::size_t kModeOffset = 0x14U;
constexpr std::size_t kCurrentOffset = 0x54U;
constexpr std::size_t kRecordOffset = 0x58U;
constexpr std::uint32_t kRebuildMessage = 0x1009U;
constexpr std::uintptr_t kCommandBindingTable = 0x004B0770U;

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

void* __stdcall system_set_focus(void* window) noexcept {
  return ::SetFocus(static_cast<HWND>(window));
}

void __fastcall initialize_list_action_dialog_setup_dependencies(
    void* receiver, void*, std::uint32_t count,
    const void* values) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t, const void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463CFBU))(
      receiver, nullptr, count, values);
}

void __fastcall reset_menu(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004676EFU))(
      receiver, nullptr);
}

std::int32_t __fastcall fill_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, const void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046677DU))(
      receiver, nullptr, records, filter, predicate, fill_values);
}

void __fastcall set_current(
    void* receiver, void*, std::int32_t value,
    std::int32_t condition) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::int32_t, std::int32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00464D2BU))(
      receiver, nullptr, value, condition);
}

void __fastcall layout(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004640CDU))(
      receiver, nullptr);
}

void __fastcall fill_commands(
    void* receiver, void*, void* records) noexcept {
  (void)fill_action_command_records(receiver, nullptr, records);
}

std::int32_t __fastcall populate_action_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, const void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00466B2DU))(
      receiver, nullptr, records, filter, predicate, fill_values);
}

constexpr ActionDialogSetupDependencies kDefaultDependencies = {
    &system_send_message,
    &system_set_focus,
    &initialize_list_action_dialog_setup_dependencies,
    &reset_menu,
    &fill_records,
    &set_current,
    &fill_commands,
    &layout,
    &populate_action_records,
};

ActionDialogSetupDependencies dependencies = kDefaultDependencies;

std::uint8_t __fastcall default_read_command_binding(
    void* record_table, void*, std::uint32_t command) noexcept {
  return record_key_binding(
      static_cast<const std::uint8_t*>(record_table), command);
}

std::intptr_t __fastcall default_notify_command_window(
    void* receiver, void*) noexcept {
  return notify_window_control_1004(receiver);
}

bool __fastcall default_insert_command_record(
    void* receiver, void*, std::uint32_t action_index,
    const void* action_record) noexcept {
  return insert_action_request(
      receiver, nullptr, action_index, action_record);
}

constexpr ActionDialogCommandFillDependencies
    kDefaultCommandFillDependencies = {
        &default_read_command_binding,
        &default_notify_command_window,
        &default_insert_command_record,
};

ActionDialogCommandFillDependencies command_fill_dependencies =
    kDefaultCommandFillDependencies;

template <typename T>
T load_value(const void* object, std::size_t offset) noexcept {
  T value{};
  const auto* const bytes = static_cast<const std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    reinterpret_cast<std::uint8_t*>(&value)[index] = bytes[offset + index];
  }
  return value;
}

template <typename T>
void store_value(void* object, std::size_t offset, T value) noexcept {
  auto* const bytes = static_cast<std::uint8_t*>(object);
  for (std::size_t index = 0; index < sizeof(T); ++index) {
    bytes[offset + index] = reinterpret_cast<const std::uint8_t*>(&value)[index];
  }
}

}  // namespace

ActionDialogSetupDependencies& action_dialog_setup_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_setup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ActionDialogCommandFillDependencies&
action_dialog_command_fill_dependencies() noexcept {
  return command_fill_dependencies;
}

void reset_action_dialog_command_fill_dependencies() noexcept {
  command_fill_dependencies = kDefaultCommandFillDependencies;
}

void __fastcall reset_action_dialog_records(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 6> kActionOrder = {0, 3, 1, 2, 5, 9};
    hooks.initialize_list_action_dialog_setup_dependencies(
        receiver, nullptr, 6, kActionOrder.data());
    hooks.reset_menu(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.fill_records(
      receiver, nullptr, bytes + kCurrentOffset, 0xffU, nullptr, 1);
  hooks.set_current(receiver, nullptr, 0, 0);
  hooks.layout(receiver, nullptr);
  (void)hooks.set_focus(load_value<void*>(receiver, kWindowOffset));
}

void __fastcall reset_action_dialog_commands(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 5> kActionOrder = {0, 4, 5, 11, 9};
    hooks.initialize_list_action_dialog_setup_dependencies(
        receiver, nullptr, 5, kActionOrder.data());
    hooks.reset_menu(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  hooks.fill_commands(receiver, nullptr, bytes + 0x50U);
  store_value<std::int32_t>(receiver, 0x1cU, 0);
  hooks.layout(receiver, nullptr);
}

void __fastcall finish_action_dialog_setup(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint8_t, 25> kActionOrder = {
        0, 0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 5, 0, 0, 0, 8, 0,
        0, 0, 6,
    };
    hooks.initialize_list_action_dialog_setup_dependencies(
        receiver, nullptr, 6, kActionOrder.data());
    hooks.reset_menu(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.fill_records(
      receiver, nullptr, bytes + kRecordOffset, 0xffU, nullptr, 1);
  hooks.set_current(receiver, nullptr, 0, 0);
  store_value<std::int32_t>(receiver, kCurrentOffset, -1);
  hooks.layout(receiver, nullptr);
}

void __fastcall initialize_action_dialog_record_order(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 7> kActionOrder = {
        0, 3, 8, 5, 11, 7, 6,
    };
    hooks.initialize_list_action_dialog_setup_dependencies(
        receiver, nullptr, 7, kActionOrder.data());
    hooks.reset_menu(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.populate_action_records(
      receiver, nullptr, bytes + kCurrentOffset, 0xffU, nullptr, 1);
  hooks.set_current(receiver, nullptr, 0, 0);
  hooks.layout(receiver, nullptr);
}

std::int32_t __fastcall fill_action_command_records(
    void* receiver, void*, void* records) noexcept {
  auto& hooks = action_dialog_command_fill_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(records);
  auto* const binding_table = reinterpret_cast<void*>(kCommandBindingTable);
  std::int32_t inserted = 0;

  for (std::int32_t index = 0; index < 0x11; ++index) {
    auto* const record = bytes + index * 8;
    record[0] = static_cast<std::uint8_t>(index + 0x57);
    record[1] = static_cast<std::uint8_t>(index);
    record[2] = 0U;
    record[3] = 0U;
    store_value<std::uint32_t>(record, 4U, 1U);

    if (hooks.read_binding(
            binding_table, nullptr, static_cast<std::uint32_t>(record[0])) ==
        0U) {
      continue;
    }

    const auto action = static_cast<std::uint32_t>(
        hooks.notify_window(receiver, nullptr));
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  return inserted;
}

}  // namespace caocao::native
