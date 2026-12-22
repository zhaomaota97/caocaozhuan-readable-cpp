#include <caocao/native/quantity_dialog_input.hpp>

#include <caocao/native/dialog_format_render.hpp>
#include <caocao/native/dialog_purchase_message.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionEntryTable4A1140 = 0x004A1140U;
constexpr std::size_t kActionEntryStride = 0x19U;
constexpr std::int32_t kQuantityControl = 0x59DU;
constexpr std::uint32_t kWmCommand = 0x111U;
constexpr std::uint32_t kWmVscroll = 0x115U;
constexpr std::uint32_t kWmNotify = 0x4EU;

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  std::uint8_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_u8(void* object, std::size_t offset, std::uint8_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::int32_t __stdcall system_set_dialog_text(
    void* dialog, std::int32_t control, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), control, text);
}

std::int32_t __stdcall system_set_dialog_int(
    void* dialog, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(dialog), control, value,
                         signed_value);
}

std::uint32_t __stdcall system_get_dialog_int(
    void* dialog, std::int32_t control, std::int32_t* translated,
    std::int32_t signed_value) noexcept {
  return ::GetDlgItemInt(static_cast<HWND>(dialog), control,
                         reinterpret_cast<BOOL*>(translated), signed_value);
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __stdcall system_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

std::intptr_t __stdcall system_send_dialog_item(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  return ::SendDlgItemMessageA(static_cast<HWND>(dialog), control, message,
                               wparam, lparam);
}

std::uint32_t __fastcall default_condition_value(
    const std::uint8_t* entry, void*, std::uint32_t modifier) noexcept {
  return unit_condition_value_40c7a9(entry, modifier);
}

std::uint32_t __fastcall default_scaled_byte(
    const std::uint8_t* entry, void*) noexcept {
  return byte_times_100_40e070(entry);
}

std::uintptr_t __fastcall default_identity(
    const std::uint8_t* entry, void*) noexcept {
  return pointer_self_45f710(entry);
}

void __cdecl default_format_fragment(
    void* receiver, const char* format, std::uint32_t value) noexcept {
  format_dialog_fragment_46dcbb(receiver, format, value);
}

void __fastcall default_render_purchase_message(
    void* receiver, void* unused_edx) noexcept {
  render_purchase_message_46dde0(receiver, unused_edx);
}

constexpr QuantityDialogValueUpdateDependencies kDefaultUpdateDependencies = {
    &system_set_dialog_text,
    &system_set_dialog_int,
    &system_get_dialog_item,
    &system_enable_window,
    &system_send_dialog_item,
    &default_condition_value,
    &default_scaled_byte,
    &default_identity,
    &default_format_fragment,
    &default_render_purchase_message,
};

QuantityDialogValueUpdateDependencies update_dependencies =
    kDefaultUpdateDependencies;

std::int32_t __stdcall system_hide_caret(void* window) noexcept {
  return ::HideCaret(static_cast<HWND>(window));
}

void __fastcall default_update_value(
    void* object, void*, std::uint32_t value,
    std::int32_t translated) noexcept {
  update_quantity_dialog_value_46e1ac(object, nullptr, value, translated);
}

std::uint32_t __fastcall default_dispatch(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, object, sizeof(table));
  std::uintptr_t method = 0;
  std::memcpy(&method, reinterpret_cast<const void*>(table + 0x04U),
              sizeof(method));
  using Entry = std::uint32_t(__fastcall*)(
      void*, void*, std::uint32_t, std::uint32_t, std::uintptr_t);
  return reinterpret_cast<Entry>(method)(object, nullptr, message, wparam,
                                         lparam);
}

constexpr QuantityDialogWindowMessageDependencies kDefaultMessageDependencies = {
    &system_get_dialog_int,
    &system_hide_caret,
    &default_update_value,
    &default_dispatch,
};

QuantityDialogWindowMessageDependencies message_dependencies =
    kDefaultMessageDependencies;

constexpr std::uintptr_t kEmptyText4B6928 = 0x004B6928U;
constexpr std::uintptr_t kBuyFormat486DA8 = 0x00486DA8U;
constexpr std::uintptr_t kSellFormat486DC0 = 0x00486DC0U;

const std::uint8_t* action_entry(std::uint32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kActionEntryTable4A1140 + index * kActionEntryStride);
}

}  // namespace

QuantityDialogValueUpdateDependencies&
quantity_dialog_value_update_dependencies() noexcept {
  return update_dependencies;
}

void reset_quantity_dialog_value_update_dependencies() noexcept {
  update_dependencies = kDefaultUpdateDependencies;
}

void __fastcall update_quantity_dialog_value_46e1ac(
    void* object, void*, std::uint32_t value,
    std::int32_t translated) noexcept {
  auto& hooks = update_dependencies;
  const auto multiplier = load_u32(object, 0x48U);
  const auto remainder = value % multiplier;
  auto* const dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_u32(object, 0x04U)));

  if (translated == 0 || static_cast<std::int32_t>(remainder) <= 0) {
    (void)hooks.set_dialog_text(
        dialog, kQuantityControl,
        reinterpret_cast<const char*>(kEmptyText4B6928));
    store_u8(object, 0x40U, 0U);
    (void)hooks.enable_window(hooks.get_dialog_item(dialog, 1), 0);

    const auto* entry = action_entry(load_u32(object, 0x44U));
    if (load_u32(object, 0x3CU) != 0U) {
      (void)hooks.scaled_byte(entry, nullptr);
    } else {
      (void)hooks.condition_value(entry, nullptr, 0U);
    }
    hooks.format_fragment(
        object,
        reinterpret_cast<const char*>(
            load_u32(object, 0x3CU) != 0U ? kBuyFormat486DA8
                                          : kSellFormat486DC0),
        static_cast<std::uint32_t>(hooks.identity(entry, nullptr)));
    return;
  }

  auto quantity = remainder;
  const auto factor = static_cast<std::uint32_t>(load_u8(object, 0x41U));
  const auto step = multiplier / 10U;
  while (factor < static_cast<std::int32_t>(quantity)) quantity -= step;

  const auto low_quantity = static_cast<std::uint8_t>(quantity);
  store_u8(object, 0x40U, low_quantity);
  (void)hooks.set_dialog_int(dialog, kQuantityControl, low_quantity, 0);
  const auto password_character = load_u8(object, 0x4CU);
  (void)hooks.send_dialog_item(dialog, kQuantityControl, 0xB1U,
                               password_character, password_character);
  hooks.render_purchase_message(object, nullptr);
  (void)hooks.enable_window(hooks.get_dialog_item(dialog, 1), 1);
}

QuantityDialogWindowMessageDependencies&
quantity_dialog_window_message_dependencies() noexcept {
  return message_dependencies;
}

void reset_quantity_dialog_window_message_dependencies() noexcept {
  message_dependencies = kDefaultMessageDependencies;
}

std::uint32_t __fastcall handle_quantity_dialog_message_46de9c(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = message_dependencies;
  auto* const dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_u32(object, 0x04U)));

  if (message == kWmNotify) {
    auto* const notification = reinterpret_cast<const void*>(lparam);
    if (load_u32(notification, 0x08U) == 0x100U) {
      (void)hooks.hide_caret(reinterpret_cast<void*>(static_cast<std::uintptr_t>(
          load_u32(notification, 0x00U))));
    }
  } else if (message == kWmCommand) {
    if ((wparam & 0xFFFFU) == 0x59DU && (wparam >> 16U) == 0x300U) {
      std::int32_t translated = 0;
      const auto value = hooks.get_dialog_int(
          dialog, kQuantityControl, &translated, 1);
      hooks.update_value(object, nullptr, value, translated);
    }
  } else if (message == kWmVscroll) {
    std::int32_t translated = 0;
    const auto value = hooks.get_dialog_int(
        dialog, kQuantityControl, &translated, 1);
    hooks.update_value(object, nullptr, value, translated);
  }

  return hooks.dispatch_virtual(object, nullptr, message, wparam, lparam);
}

}  // namespace caocao::native
