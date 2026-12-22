#include <caocao/native/quantity_dialog_control_setup.hpp>

#include <caocao/native/dialog_format_render.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/quantity_dialog_input.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_dialog_resize.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::int32_t kAcceptControl = 1;
constexpr std::int32_t kPriceControl = 0x59CU;
constexpr std::int32_t kQuantityControl = 0x59DU;
constexpr std::int32_t kFactorControl = 0x59EU;
constexpr std::uint32_t kCbResetContent = 0x0465U;
constexpr std::uint32_t kCbSetCurSel = 0x0467U;
constexpr std::uint32_t kEmSetSel = 0x00B1U;

constexpr std::uintptr_t kActionRecordTable4A1140 = 0x004A1140U;
constexpr std::size_t kActionRecordStride = 0x19U;
constexpr std::uintptr_t kActionBindingRecord4B0770 = 0x004B0770U;

constexpr std::uintptr_t kSellPriceFormat486E88 = 0x00486E88U;
constexpr std::uintptr_t kSellButtonText486E78 = 0x00486E78U;
constexpr std::uintptr_t kBuyPriceFormat486EA0 = 0x00486EA0U;
constexpr std::uintptr_t kBuyButtonText486E80 = 0x00486E80U;
constexpr std::uintptr_t kUnavailableNote486E18 = 0x00486E18U;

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

std::intptr_t __stdcall system_send_dialog_item(
    void* dialog, std::int32_t control, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendDlgItemMessageA(
      static_cast<HWND>(dialog), control, message, wparam, lparam));
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

void* __stdcall system_set_focus(void* window) noexcept {
  return ::SetFocus(static_cast<HWND>(window));
}

std::int32_t __stdcall system_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

std::int32_t __stdcall system_set_dialog_text(
    void* dialog, std::int32_t control, const char* text) noexcept {
  return ::SetDlgItemTextA(static_cast<HWND>(dialog), control, text);
}

void __cdecl format_window_text(
    void* window, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept {
  format_window_text_461ddc(window, format, first, second);
}

void __cdecl format_fragment(
    void* receiver, const char* format, std::uintptr_t value) noexcept {
  format_dialog_fragment_46dcbb(receiver, format, value);
}

std::uint32_t __fastcall default_condition_value(
    const std::uint8_t* record, void*, std::uint32_t value) noexcept {
  return record_key_binding_40db3e(record, value);
}

std::uintptr_t __fastcall default_identity(
    const std::uint8_t* entry, void*) noexcept {
  return pointer_self_45f710(entry);
}

std::uint32_t __fastcall dispatch_vtable_10(void* object, void*) noexcept {
  return dispatch_vtable_10_46dbfc(object);
}

constexpr QuantityDialogControlSetupDependencies kDefaultDependencies = {
    &system_send_dialog_item,
    &system_get_dialog_item,
    &system_set_focus,
    &update_quantity_dialog_value_46e1ac,
    &format_window_text,
    &default_condition_value,
    &default_identity,
    &format_fragment,
    &system_enable_window,
    &system_set_dialog_text,
    &dispatch_vtable_10,
};

QuantityDialogControlSetupDependencies dependencies = kDefaultDependencies;

std::uint32_t selected_factor(std::uint8_t factor) noexcept {
  return factor > 1U ? 1U : static_cast<std::uint32_t>(factor);
}

const std::uint8_t* action_record(std::uint32_t index) noexcept {
  const auto offset = static_cast<std::uint32_t>(
      kActionRecordTable4A1140 + index * kActionRecordStride);
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(offset));
}

}  // namespace

QuantityDialogControlSetupDependencies&
quantity_dialog_control_setup_dependencies() noexcept {
  return dependencies;
}

void reset_quantity_dialog_control_setup_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall initialize_quantity_dialog_controls_46dfa0(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  auto* const dialog = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      load_u32(object, 0x04U)));
  const auto factor = load_u8(object, 0x41U);

  (void)hooks.send_dialog_item(
      dialog, kFactorControl, kCbResetContent, 0U, factor);
  (void)hooks.send_dialog_item(
      dialog, kFactorControl, kCbSetCurSel, 0U,
      static_cast<std::intptr_t>(selected_factor(factor)));

  (void)hooks.set_focus(hooks.get_dialog_item(dialog, kQuantityControl));
  (void)hooks.send_dialog_item(dialog, kQuantityControl, kEmSetSel, 2U, 2);
  hooks.update_value(object, nullptr, 1U, 1);

  if (load_u32(object, 0x3CU) == 0U) {
    hooks.format_window_text(
        hooks.get_dialog_item(dialog, kPriceControl),
        reinterpret_cast<const char*>(kBuyPriceFormat486EA0),
        selected_factor(factor), factor);
    return static_cast<std::uint32_t>(hooks.set_dialog_text(
        dialog, kAcceptControl,
        reinterpret_cast<const char*>(kBuyButtonText486E80)));
  }

  hooks.format_window_text(
      hooks.get_dialog_item(dialog, kPriceControl),
      reinterpret_cast<const char*>(kSellPriceFormat486E88),
      selected_factor(factor), factor);
  auto result = static_cast<std::uint32_t>(hooks.set_dialog_text(
      dialog, kAcceptControl,
      reinterpret_cast<const char*>(kSellButtonText486E78)));

  const auto action_byte = load_u8(object, 0x44U);
  const auto binding = hooks.condition_value(
      reinterpret_cast<const std::uint8_t*>(kActionBindingRecord4B0770),
      nullptr, action_byte);
  if ((binding & 0xFFU) < 0x63U) return binding & 0xFFU;

  const auto action_index = load_u32(object, 0x44U);
  const auto* const entry = action_record(action_index);
  const auto identity = hooks.identity(entry, nullptr);
  hooks.format_fragment(
      object, reinterpret_cast<const char*>(kUnavailableNote486E18), identity);
  (void)hooks.enable_window(
      hooks.get_dialog_item(dialog, kQuantityControl), 0);
  (void)hooks.enable_window(hooks.get_dialog_item(dialog, kPriceControl), 0);
  store_u8(object, 0x40U, 0U);
  result = hooks.dispatch_vtable_10(object, nullptr);
  return result;
}

}  // namespace caocao::native
