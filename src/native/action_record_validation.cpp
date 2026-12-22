#include <caocao/native/action_record_validation.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/rich_edit_message_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/text_dialog_dispatch.hpp>
#include <caocao/native/window_control_helpers.hpp>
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

constexpr std::uintptr_t kActionDefinitionTable4a1140 = 0x004A1140U;
constexpr std::uintptr_t kSecondaryTable4aeb68 = 0x004AEB68U;
constexpr std::uintptr_t kSharedActionState4b0770 = 0x004B0770U;
constexpr std::uintptr_t kFailureText = 0x0048E720U;
constexpr std::uintptr_t kConfirmationFormat = 0x00486D48U;
constexpr std::size_t kActionStride = 0x19U;
constexpr std::size_t kSecondaryStride = 0x28U;
constexpr std::size_t kDialogWindowOffset = 0x0CU;
constexpr std::size_t kControlWindowOffset = 0x10U;
constexpr std::size_t kControllerOffset = 0x50U;
constexpr std::int32_t kTotalControl = 0x475;
constexpr std::uint32_t kSetSelectionMessage = 0x1015U;
constexpr std::uint8_t kRecordLimit = 200U;

std::uint32_t __fastcall default_measure(
    const void* entry, void*) noexcept {
  return measure_action_cost(entry);
}

std::uint32_t __fastcall default_current(
    const void* state, void*) noexcept {
  return read_available_action_value(state);
}

std::uint8_t __fastcall default_band(
    const void* entry, void*) noexcept {
  return nested_state_band(entry);
}

std::uint32_t __fastcall default_controller_field(
    const void* object, void*) noexcept {
  return read_object_controller_field(object);
}

std::uint8_t __fastcall default_lookup(
    const void* controller, void*, std::uint32_t action) noexcept {
  return record_triple_2e(
      static_cast<const std::uint8_t*>(controller), action);
}

std::uint32_t __fastcall default_count(
    const void* state, void*) noexcept {
  return count_non_ff_entries(state);
}

std::uint32_t __fastcall default_secondary_identity(
    const void* object, void*) noexcept {
  return field_u32_add_available_actions(object);
}

std::int32_t __fastcall default_item_count(
    void* receiver, void*) noexcept {
  return static_cast<std::int32_t>(
      notify_window_control_1004(receiver));
}

std::uint32_t __fastcall default_select(
    void* receiver, void*, std::int32_t index) noexcept {
  return lookup_action_record(receiver, nullptr, index);
}

std::uintptr_t __fastcall default_identity(
    const void* object, void*) noexcept {
  return pointer_self(object);
}

std::uint32_t __fastcall default_class_index(
    const void* state, void*) noexcept {
  return unsigned_byte_half(state);
}

std::uint32_t __fastcall default_field(
    const void* object, void*) noexcept {
  return field_u32_default_field(object);
}

void __fastcall default_subtract(
    void* state, void*, std::uint32_t value) noexcept {
  subtract_from_clamped_value(state, value);
}

std::uint32_t __cdecl default_display(
    void* window, std::uint32_t object, const char* text,
    std::int32_t mode) noexcept {
  return dispatch_text_dialog(
      window, object, reinterpret_cast<const std::uint16_t*>(text), mode);
}

void __cdecl default_format(
    char* output, std::uintptr_t identity, std::uint32_t value) noexcept {
  ::wsprintfA(output, reinterpret_cast<const char*>(kConfirmationFormat),
              reinterpret_cast<const char*>(identity), value);
}

std::int32_t __stdcall default_set_dialog_int(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(window), control, value,
                         signed_value);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message,
                        static_cast<WPARAM>(wparam),
                        static_cast<LPARAM>(lparam));
}

std::uint32_t __fastcall default_redraw(
    void* receiver, void*, std::uint32_t value) noexcept {
  return redraw_action_item_by_value(receiver, nullptr, value) ? 1U
                                                                      : 0U;
}

void __fastcall default_release(void* receiver, void*) noexcept {
  decrement_and_dispatch(receiver);
}

constexpr ActionRecordValidationDependencies kDefaultDependencies = {
    &update_fixed_rich_edit_bold,
    &default_measure,
    &default_current,
    &default_band,
    &default_controller_field,
    &default_lookup,
    &default_count,
    &default_secondary_identity,
    &default_item_count,
    &default_select,
    &default_identity,
    &default_class_index,
    &default_field,
    &default_subtract,
    &default_display,
    &default_format,
    &default_set_dialog_int,
    &default_send_message,
    &default_redraw,
    &default_release,
};

ActionRecordValidationDependencies dependencies = kDefaultDependencies;

template <typename Value>
Value load_value(const void* object, std::size_t offset) noexcept {
  Value value{};
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

const void* action_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionDefinitionTable4a1140 +
      static_cast<std::uintptr_t>(action) * kActionStride);
}

const void* secondary_entry(std::uint32_t index) noexcept {
  return reinterpret_cast<const void*>(
      kSecondaryTable4aeb68 +
      static_cast<std::uintptr_t>(static_cast<std::uint8_t>(index)) *
          kSecondaryStride);
}

void* action_state() noexcept {
  return reinterpret_cast<void*>(kSharedActionState4b0770);
}

}  // namespace

ActionRecordValidationDependencies&
action_record_validation_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_validation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall validate_action_record(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  if (load_value<std::int32_t>(record, 4U) == 0) return 0U;

  auto& hooks = dependencies;
  auto* const state = action_state();
  hooks.sound_action_dialog_mode_dependencies();
  const auto* const selected_entry = action_entry(record[0]);
  const auto selected_measure = hooks.measure(selected_entry, nullptr);
  (void)hooks.current_validate_action_record(state, nullptr);
  const auto selection_band = hooks.band(selected_entry, nullptr);

  void* const nested = load_value<void*>(receiver, kControllerOffset);
  void* const controller = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      hooks.controller_20(nested, nullptr)));
  const auto lookup = hooks.lookup_commit_action_dialog_action_selection(
      controller, nullptr, static_cast<std::uint32_t>(selection_band));
  void* const dialog = load_value<void*>(receiver, kDialogWindowOffset);

  if (lookup != 0xFFU &&
      hooks.count_action_dialog_action_commit_dependencies(state, nullptr) >= kRecordLimit) {
    const auto secondary_index = hooks.class_index(state, nullptr);
    const auto display_object = hooks.secondary_identity(
        secondary_entry(secondary_index), nullptr);
    (void)hooks.display(
        dialog, display_object,
        reinterpret_cast<const char*>(kFailureText), 0);
    hooks.release_capture(receiver, nullptr);
    return 0U;
  }

  const auto measure = hooks.measure(selected_entry, nullptr);
  char text[128]{};
  hooks.format(text, hooks.identity_apply_action_dialog_affordability(selected_entry, nullptr), measure);
  const auto secondary_index = hooks.class_index(state, nullptr);
  const auto display_object =
      hooks.field_resize_help_dialog_slot_1(secondary_entry(secondary_index), nullptr);
  if (hooks.display(dialog, display_object, text, 1) == 0U) {
    hooks.release_capture(receiver, nullptr);
    return 0U;
  }

  const auto old_total = hooks.current_validate_action_record(state, nullptr);
  hooks.subtract_action_record_apply_dependencies(state, nullptr, selected_measure);
  const auto new_total = hooks.current_validate_action_record(state, nullptr);
  (void)hooks.set_dialog_int(dialog, kTotalControl, new_total, 0);

  for (std::int32_t index = 0;
       index < hooks.count_action_dialog_selection_commit_dependencies(receiver, nullptr); ++index) {
    const auto* const selected = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(hooks.select_action_dialog_entry_dependencies(
            receiver, nullptr, index)));
    const auto* const entry = action_entry(selected[0]);
    if (hooks.measure(entry, nullptr) <= old_total &&
        new_total < hooks.measure(entry, nullptr)) {
      void* const control = load_value<void*>(receiver, kControlWindowOffset);
      (void)hooks.send_message(
          control, kSetSelectionMessage,
          static_cast<std::uintptr_t>(index),
          static_cast<std::intptr_t>(index));
    }
  }

  (void)hooks.redraw(
      receiver, nullptr, static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record)));
  hooks.release_capture(receiver, nullptr);
  return 1U;
}

}  // namespace caocao::native
