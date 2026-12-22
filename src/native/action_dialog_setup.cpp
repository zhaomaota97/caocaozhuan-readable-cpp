#include <caocao/native/action_dialog_setup.hpp>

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

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

void* __stdcall system_set_focus(void* window) noexcept {
  return ::SetFocus(static_cast<HWND>(window));
}

void __fastcall initialize_list_463cfb(
    void* receiver, void*, std::uint32_t count,
    const void* values) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::uint32_t, const void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00463CFBU))(
      receiver, nullptr, count, values);
}

void __fastcall reset_menu_4676ef(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004676EFU))(
      receiver, nullptr);
}

std::int32_t __fastcall fill_records_46677d(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, const void*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046677DU))(
      receiver, nullptr, records, filter, predicate, fill_values);
}

void __fastcall set_current_464d2b(
    void* receiver, void*, std::int32_t value,
    std::int32_t condition) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::int32_t, std::int32_t);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00464D2BU))(
      receiver, nullptr, value, condition);
}

void __fastcall layout_4640cd(void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x004640CDU))(
      receiver, nullptr);
}

void __fastcall fill_commands_466a73(
    void* receiver, void*, void* records) noexcept {
  using Entry = void(__fastcall*)(void*, void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00466A73U))(
      receiver, nullptr, records);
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
    &initialize_list_463cfb,
    &reset_menu_4676ef,
    &fill_records_46677d,
    &set_current_464d2b,
    &fill_commands_466a73,
    &layout_4640cd,
    &populate_action_records,
};

ActionDialogSetupDependencies dependencies = kDefaultDependencies;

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

void __fastcall reset_action_dialog_records_46b32a(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 6> kActionOrder = {0, 3, 1, 2, 5, 9};
    hooks.initialize_list_463cfb(
        receiver, nullptr, 6, kActionOrder.data());
    hooks.reset_menu_4676ef(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.fill_records_46677d(
      receiver, nullptr, bytes + kCurrentOffset, 0xffU, nullptr, 1);
  hooks.set_current_464d2b(receiver, nullptr, 0, 0);
  hooks.layout_4640cd(receiver, nullptr);
  (void)hooks.set_focus(load_value<void*>(receiver, kWindowOffset));
}

void __fastcall reset_action_dialog_commands_46b5e0(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 5> kActionOrder = {0, 4, 5, 11, 9};
    hooks.initialize_list_463cfb(
        receiver, nullptr, 5, kActionOrder.data());
    hooks.reset_menu_4676ef(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  hooks.fill_commands_466a73(receiver, nullptr, bytes + 0x50U);
  store_value<std::int32_t>(receiver, 0x1cU, 0);
  hooks.layout_4640cd(receiver, nullptr);
}

void __fastcall finish_action_dialog_setup_46bbe0(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint8_t, 25> kActionOrder = {
        0, 0, 0, 0, 3, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 5, 0, 0, 0, 8, 0,
        0, 0, 6,
    };
    hooks.initialize_list_463cfb(
        receiver, nullptr, 6, kActionOrder.data());
    hooks.reset_menu_4676ef(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.fill_records_46677d(
      receiver, nullptr, bytes + kRecordOffset, 0xffU, nullptr, 1);
  hooks.set_current_464d2b(receiver, nullptr, 0, 0);
  store_value<std::int32_t>(receiver, kCurrentOffset, -1);
  hooks.layout_4640cd(receiver, nullptr);
}

void __fastcall initialize_action_dialog_record_order(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 7> kActionOrder = {
        0, 3, 8, 5, 11, 7, 6,
    };
    hooks.initialize_list_463cfb(
        receiver, nullptr, 7, kActionOrder.data());
    hooks.reset_menu_4676ef(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.populate_action_records(
      receiver, nullptr, bytes + kCurrentOffset, 0xffU, nullptr, 1);
  hooks.set_current_464d2b(receiver, nullptr, 0, 0);
  hooks.layout_4640cd(receiver, nullptr);
}

}  // namespace caocao::native
