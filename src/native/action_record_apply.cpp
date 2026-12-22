#include <caocao/native/action_record_apply.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/quantity_dialog_initialization.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
#include <caocao/native/window_control_helpers.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstdint>

#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kActionDefinitionTable = 0x004A1140U;
constexpr std::uintptr_t kSharedActionState = 0x004B0770U;

std::uint32_t default_measure(const void* table_entry) noexcept {
  return measure_action_cost(table_entry);
}

std::uint32_t default_current_value(const void* state) noexcept {
  return read_available_action_value(state);
}

std::uint8_t default_binding_read(
    const void* state, std::uint32_t action) noexcept {
  return record_key_binding(
      static_cast<const std::uint8_t*>(state), action);
}

void default_binding_write(
    void* state, std::uint32_t action, std::uint32_t binding) noexcept {
  set_record_key_binding(
      static_cast<std::uint8_t*>(state), action, binding);
}

void default_subtract(void* state, std::uint32_t amount) noexcept {
  subtract_from_clamped_value(state, amount);
}

void* default_initialize_object(void* object) noexcept {
  return initialize_vtable_default_initialize_object(object, nullptr);
}

void default_destroy_object(void* object) noexcept {
  destroy_lambda(object, nullptr);
}

void default_begin_capture(void* object) noexcept {
  begin_action_panel_capture(object, nullptr);
}

void default_end_capture(void* object) noexcept {
  decrement_and_dispatch(object);
}

std::int32_t default_calculate(
    void* object, std::uintptr_t window, std::uint32_t action,
    std::uint8_t factor, std::uint32_t flag) noexcept {
  return initialize_quantity_dialog_default_calculate(
      object, nullptr, reinterpret_cast<void*>(window), action, factor, flag);
}

std::int32_t default_count(void* object) noexcept {
  return static_cast<std::int32_t>(notify_window_control_1004(object));
}

const std::uint8_t* default_select(
    void* object, std::int32_t index) noexcept {
  return reinterpret_cast<const std::uint8_t*>(
      static_cast<std::uintptr_t>(lookup_action_record(
          object, nullptr, index)));
}

void default_send_select(
    std::uintptr_t window, std::int32_t index) noexcept {
  SendMessageA(reinterpret_cast<HWND>(window), 0x1015,
               static_cast<WPARAM>(index), static_cast<LPARAM>(index));
}

void default_set_total(
    std::uintptr_t dialog, std::uint32_t value) noexcept {
  SetDlgItemInt(reinterpret_cast<HWND>(dialog), 0x475, value, FALSE);
}

void default_redraw(void* object, const std::uint8_t* record) noexcept {
  redraw_action_item_by_value(
      object, nullptr,
      static_cast<std::uint32_t>(
          reinterpret_cast<std::uintptr_t>(record)));
}

constexpr ActionRecordApplyDependencies kDefaultDependencies = {
    &default_measure,
    &default_current_value,
    &default_binding_read,
    &default_binding_write,
    &default_subtract,
    &default_initialize_object,
    &default_destroy_object,
    &default_begin_capture,
    &default_end_capture,
    &default_calculate,
    &default_count,
    &default_select,
    &default_send_select,
    &default_set_total,
    &default_redraw,
};

ActionRecordApplyDependencies dependencies = kDefaultDependencies;

void* action_table_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<void*>(
      kActionDefinitionTable + static_cast<std::uint32_t>(action) * 0x19U);
}

}  // namespace

ActionRecordApplyDependencies& action_record_apply_dependencies() noexcept {
  return dependencies;
}

void reset_action_record_apply_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint32_t __fastcall apply_action_record(
    void* receiver, void*, const std::uint8_t* record) noexcept {
  auto& hooks = action_record_apply_dependencies();
  auto* const state = reinterpret_cast<void*>(kSharedActionState);
  const std::uint32_t action = record[0];
  const std::uint32_t unit_cost = hooks.measure(
      action_table_entry(record[0]));
  const std::uint32_t current = hooks.current_value(state);
  std::uint8_t factor = static_cast<std::uint8_t>(
      99U - hooks.binding_read(state, action));
  const std::uint32_t required = unit_cost * static_cast<std::uint32_t>(factor);
  if (current <= required && required - current != 0U) {
    factor = static_cast<std::uint8_t>(current / unit_cost);
  }

  std::array<std::uint32_t, 20> object{};
  hooks.initialize_object_action_dialog_quantity_apply_dependencies(object.data());
  auto* const bytes = reinterpret_cast<std::uint8_t*>(receiver);
  const auto dialog = static_cast<std::uintptr_t>(
      *reinterpret_cast<const std::uint32_t*>(bytes + 0x0C));
  const auto control = static_cast<std::uintptr_t>(
      *reinterpret_cast<const std::uint32_t*>(bytes + 0x10));

  hooks.begin_capture(receiver);
  const std::int32_t quantity = hooks.calculate(
      object.data(), dialog, action, factor, 1U);
  hooks.end_capture(receiver);
  if (quantity < 1) {
    hooks.destroy_object_apply_action_record(object.data());
    return 0U;
  }

  const std::uint32_t old_binding =
      hooks.binding_read(state, action);
  hooks.binding_write(
      state, action,
      old_binding + static_cast<std::uint32_t>(quantity));

  const std::uint32_t consumed =
      unit_cost * static_cast<std::uint32_t>(quantity);
  const std::uint32_t old_total = hooks.current_value(state);
  hooks.subtract_action_record_apply_dependencies(state, consumed);
  const std::uint32_t new_total = hooks.current_value(state);
  hooks.set_total_475(dialog, new_total);

  for (std::int32_t index = 0;
       index < hooks.count_action_dialog_selection_commit_dependencies(receiver); ++index) {
    const std::uint8_t* const selected = hooks.select_action_dialog_entry_dependencies(receiver, index);
    const std::uint32_t selected_cost = hooks.measure(
        action_table_entry(selected[0]));
    if (selected_cost <= old_total) {
      const std::uint32_t selected_new_cost = hooks.measure(
          action_table_entry(selected[0]));
      if (new_total < selected_new_cost) {
        hooks.send_select_1015(control, index);
      }
    }
  }

  hooks.redraw(receiver, record);
  hooks.destroy_object_apply_action_record(object.data());
  return 1U;
}

}  // namespace caocao::native
