#include <caocao/native/action_dialog_affordability.hpp>

#include <caocao/native/action_dialog_entry_helpers.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kUnitEntryTable4a1140 = 0x004A1140U;
constexpr std::uintptr_t kActionState4b0770 = 0x004B0770U;
constexpr std::uintptr_t kSecondaryTable4aeb68 = 0x004AEB68U;
constexpr std::size_t kUnitEntryStride = 0x19U;
constexpr std::size_t kSecondaryStride = 0x28U;
constexpr std::size_t kDialogOffset = 0x0CU;
constexpr std::size_t kCommandReceiverOffset = 0x50U;
constexpr std::size_t kActionSlotOffset = 0x54U;
constexpr std::size_t kActionSlotStride = 8U;
constexpr std::uintptr_t kPrimaryFormat = 0x00486DF8U;
constexpr std::uintptr_t kSecondaryFormat = 0x00486DD8U;
constexpr std::uintptr_t kConversionFormat = 0x00486E40U;
constexpr std::int32_t kCurrentValueControl = 0x475;
constexpr std::uint32_t kListNotification = 0x405U;
constexpr std::int32_t kPrimaryDisplayMode = 2;
constexpr std::int32_t kSecondaryDisplayMode = 0;
constexpr std::uint32_t kMaximumActionSlots = 200U;

std::uint32_t __fastcall default_condition(
    const void* entry, void*, std::uint32_t modifier) noexcept {
  return unit_condition_value(
      static_cast<const std::uint8_t*>(entry), modifier);
}

std::uint32_t __fastcall default_current(
    const void* object, void*) noexcept {
  return read_available_action_value(object);
}

std::uint8_t __fastcall default_band(
    const void* entry, void*) noexcept {
  return nested_state_band(entry);
}

std::uintptr_t __fastcall default_identity(
    const void* object, void*) noexcept {
  return pointer_self(object);
}

void __fastcall default_begin_capture(void* object, void*) noexcept {
  begin_action_panel_capture(object, nullptr);
}

std::uint32_t __fastcall default_class_index(
    const void* object, void*) noexcept {
  return unsigned_byte_half(object);
}

std::uint32_t __fastcall default_field(
    const void* object, void*) noexcept {
  return field_u32_default_field(object);
}

std::uint32_t __cdecl default_display(
    void* window, std::uint32_t object, const char* text,
    std::int32_t mode) noexcept {
  using Entry = std::uint32_t (__cdecl*)(void*, std::uint32_t,
                                          const char*, std::int32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046D9A4U))(
      window, object, text, mode);
}

void __fastcall default_begin_update(void* object, void*) noexcept {
  begin_action_panel_update(object, nullptr);
}

bool __fastcall default_delete_by_value(
    void* object, void*, std::uint32_t value) noexcept {
  return delete_action_item_by_value(object, nullptr, value);
}

void __fastcall default_layout(void* object, void*) noexcept {
  relayout_action_panel(object, nullptr);
}

void __fastcall default_end_update(void* object, void*) noexcept {
  end_action_panel_update(object, nullptr);
}

void __fastcall default_add_current(
    void* object, void*, std::uint32_t value) noexcept {
  add_to_clamped_value(object, value);
}

std::int32_t __stdcall default_set_dialog_int(
    void* window, std::int32_t identifier, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(window), identifier, value,
                         signed_value);
}

std::uint8_t __fastcall default_action_icon(
    void* object, void*, std::uint32_t index) noexcept {
  return unit_action_icon_main(
      static_cast<std::uint8_t*>(object),
      reinterpret_cast<const std::uint8_t*>(kUnitEntryTable4a1140), index);
}

std::uint8_t __fastcall default_adjust(
    void* object, void*, std::uint32_t value) noexcept {
  return adjust_record_key_or_condition(
      static_cast<std::uint8_t*>(object),
      reinterpret_cast<const std::uint8_t*>(kUnitEntryTable4a1140), value);
}

void __fastcall default_register_command(
    void* object, void*, std::uint32_t value) noexcept {
  register_action_dialog_command(object, nullptr, value);
}

std::int32_t __stdcall default_post_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::PostMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

void __fastcall default_release_capture(void* object, void*) noexcept {
  decrement_and_dispatch(object);
}

void __cdecl default_format_primary(
    char* output, std::uintptr_t identity, std::uint32_t value) noexcept {
  ::wsprintfA(output, reinterpret_cast<const char*>(kPrimaryFormat), identity,
              value);
}

void __cdecl default_format_secondary(
    char* output, std::uint32_t modifier, std::uintptr_t identity,
    std::uint32_t value) noexcept {
  ::wsprintfA(output, reinterpret_cast<const char*>(kSecondaryFormat),
              modifier, identity, value);
}

void __cdecl default_format_conversion(
    char* output, std::uint32_t modifier, std::uintptr_t source_identity,
    std::uintptr_t target_identity) noexcept {
  ::wsprintfA(output, reinterpret_cast<const char*>(kConversionFormat),
              modifier, source_identity, target_identity);
}

constexpr ActionDialogAffordabilityDependencies kDefaultDependencies{
    &default_condition,
    &default_current,
    &default_band,
    &default_identity,
    &default_begin_capture,
    &default_class_index,
    &default_field,
    &default_display,
    &default_begin_update,
    &default_delete_by_value,
    &default_layout,
    &default_end_update,
    &default_add_current,
    &default_set_dialog_int,
    &default_action_icon,
    &default_adjust,
    &default_register_command,
    &default_post_message,
    &default_release_capture,
    &default_format_primary,
    &default_format_secondary,
    &default_format_conversion,
};

ActionDialogAffordabilityDependencies dependencies = kDefaultDependencies;

template <typename Value>
Value load_value(const void* object, std::size_t offset) noexcept {
  Value value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const std::uint8_t* unit_entry(std::uint8_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kUnitEntryTable4a1140 + static_cast<std::uintptr_t>(index) *
                                  kUnitEntryStride);
}

const std::uint8_t* secondary_record(std::uint32_t value) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      kSecondaryTable4aeb68 + static_cast<std::uint8_t>(value) *
                                  kSecondaryStride);
}

void* action_state() noexcept {
  return reinterpret_cast<void*>(kActionState4b0770);
}

}  // namespace

ActionDialogAffordabilityDependencies&
action_dialog_affordability_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_affordability_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_action_dialog_affordability(
    void* receiver, void* unused_edx, const std::uint8_t* selected) noexcept {
  auto& hooks = dependencies;
  const auto* const entry = unit_entry(selected[0]);
  const auto modifier = (static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(receiver)) & 0xFFFFFF00U) |
      static_cast<std::uint32_t>(selected[2]);
  const auto value = hooks.condition(
      entry, unused_edx, modifier);
  (void)hooks.current_validate_action_record(action_state(), unused_edx);

  char text[128]{};
  const auto band = hooks.band(entry, unused_edx);
  const auto identity = hooks.identity_apply_action_dialog_affordability(entry, unused_edx);
  if (band == 2U) {
    hooks.format_primary(text, identity, value);
  } else {
    hooks.format_secondary(text, selected[2], identity, value);
  }

  hooks.begin_capture(receiver, unused_edx);
  const auto primary_index = hooks.class_index(
      action_state(), unused_edx);
  const auto primary_object = hooks.field_resize_help_dialog_slot_1(
      secondary_record(primary_index), unused_edx);
  const auto dialog = load_value<void*>(receiver, kDialogOffset);
  const auto displayed = hooks.display(
      dialog, primary_object, text, kPrimaryDisplayMode);
  if (displayed != 0U) {
    hooks.begin_update(receiver, unused_edx);
    (void)hooks.delete_by_value(
        receiver, unused_edx, static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(selected)));
    hooks.layout(receiver, unused_edx);
    hooks.end_update(receiver, unused_edx);
    hooks.add_current(action_state(), unused_edx, value);
    (void)hooks.set_dialog_int(
        dialog, kCurrentValueControl,
        hooks.current_validate_action_record(action_state(), unused_edx), 0);

    const auto slot = selected[1];
    if (slot < kMaximumActionSlots) {
      const auto icon = hooks.action_icon_action_dialog_affordability_dependencies(
          action_state(), unused_edx, slot);
      if (icon != 0xFFU) {
        const auto target_identity = hooks.identity_apply_action_dialog_affordability(
            unit_entry(icon), unused_edx);
        const auto source_identity = hooks.identity_apply_action_dialog_affordability(
            entry, unused_edx);
        hooks.format_conversion(
            text, selected[2], source_identity, target_identity);
        const auto secondary_index = hooks.class_index(
            action_state(), unused_edx);
        const auto secondary_object = hooks.field_resize_help_dialog_slot_1(
            secondary_record(secondary_index), unused_edx);
        (void)hooks.display(
            dialog, secondary_object, text, kSecondaryDisplayMode);
        if (hooks.adjust_action_dialog_affordability_dependencies(action_state(), unused_edx, icon) == 1U) {
          hooks.register_command(
              load_value<void*>(receiver, kCommandReceiverOffset),
              unused_edx, icon);
        }
      }
      auto* const raw = static_cast<std::uint8_t*>(receiver);
      const auto slot_offset = kActionSlotOffset +
          static_cast<std::size_t>(slot) * kActionSlotStride;
      raw[slot_offset] = 0xFFU;
      raw[slot_offset + 2U] = 0U;
      raw[slot_offset + 3U] = 0U;
    }
    (void)hooks.post_message(
        dialog, kListNotification, 0U,
        static_cast<std::intptr_t>(slot));
  }
  hooks.release_capture(receiver, unused_edx);
}

}  // namespace caocao::native
