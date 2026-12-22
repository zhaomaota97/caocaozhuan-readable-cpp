#include <caocao/native/action_dialog_quantity_apply.hpp>

#include <caocao/native/action_dialog_affordability.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/atl_destructor_wrappers.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/small_forwarder_variants.hpp>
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

constexpr std::uintptr_t kActionDefinitionTable = 0x004A1140U;
constexpr std::uintptr_t kActionState = 0x004B0770U;
constexpr std::uint32_t kActionStride = 0x19U;
constexpr std::size_t kDialogOffset = 0x0CU;

std::uint32_t __fastcall default_condition(
    const void* entry, void*, std::uint32_t modifier) noexcept {
  return unit_condition_value_40c7a9(
      static_cast<const std::uint8_t*>(entry), modifier);
}

std::uint32_t __fastcall default_current(const void* state, void*) noexcept {
  return field_u32_40e1d0(state);
}

std::uint8_t __fastcall default_binding_read(
    const void* state, void*, std::uint32_t action) noexcept {
  return record_key_binding_40db3e(
      static_cast<const std::uint8_t*>(state), action);
}

void __fastcall default_binding_write(
    void* state, void*, std::uint32_t action, std::uint32_t value) noexcept {
  set_record_key_binding_40dafb(
      static_cast<std::uint8_t*>(state), action, value);
}

void* __fastcall default_initialize_object(void* object, void*) noexcept {
  return initialize_vtable_472e50(object, nullptr);
}

void __fastcall default_destroy_object(void* object, void*) noexcept {
  destroy_lambda_472ef0(object, nullptr);
}

void __fastcall default_begin_capture(void* object, void*) noexcept {
  begin_action_panel_capture_463e67(object, nullptr);
}

void __fastcall default_end_capture(void* object, void*) noexcept {
  decrement_and_dispatch_463e95(object);
}

std::int32_t __fastcall default_calculate(
    void* object, void*, void* window, std::uint32_t action,
    std::uint8_t factor, std::uint32_t flag) noexcept {
  using Entry = std::int32_t(__fastcall*)(
      void*, void*, void*, std::uint32_t, std::uint8_t, std::uint32_t);
  return reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x0046DD57U))(
      object, nullptr, window, action, factor, flag);
}

void __fastcall default_redraw(
    void* receiver, void*, const void* record) noexcept {
  (void)redraw_action_item_by_value_464060(
      receiver, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record)));
}

void __fastcall default_begin_update(void* receiver, void*) noexcept {
  begin_action_panel_update_463f36(receiver, nullptr);
}

void __fastcall default_delete(
    void* receiver, void*, const void* record) noexcept {
  (void)delete_action_item_by_value_463dfa(
      receiver, nullptr,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(record)));
}

void __fastcall default_layout(void* receiver, void*) noexcept {
  relayout_action_panel_4640cd(receiver, nullptr);
}

void __fastcall default_end_update(void* receiver, void*) noexcept {
  end_action_panel_update_463f67(receiver, nullptr);
}

void __fastcall default_add(
    void* state, void*, std::uint32_t value) noexcept {
  add_to_clamped_value_40dbed(state, value);
}

std::int32_t __stdcall default_set_dialog_int(
    void* window, std::int32_t control, std::uint32_t value,
    std::int32_t signed_value) noexcept {
  return ::SetDlgItemInt(static_cast<HWND>(window), control, value,
                         signed_value);
}

constexpr ActionDialogQuantityApplyDependencies kDefaultDependencies = {
    &default_condition,
    &default_current,
    &default_binding_read,
    &default_initialize_object,
    &default_begin_capture,
    &default_calculate,
    &default_end_capture,
    &default_binding_write,
    &default_redraw,
    &default_begin_update,
    &default_delete,
    &default_layout,
    &default_end_update,
    &default_add,
    &default_set_dialog_int,
    &default_destroy_object,
};

ActionDialogQuantityApplyDependencies dependencies = kDefaultDependencies;

inline void* action_state() noexcept {
  return reinterpret_cast<void*>(kActionState);
}

inline const void* action_entry(std::uint8_t action) noexcept {
  return reinterpret_cast<const void*>(
      kActionDefinitionTable + static_cast<std::uint32_t>(action) *
                                   kActionStride);
}

void* load_window(const void* receiver) noexcept {
  void* window = nullptr;
  std::memcpy(&window, static_cast<const std::uint8_t*>(receiver) +
                          kDialogOffset,
              sizeof(window));
  return window;
}

}  // namespace

ActionDialogQuantityApplyDependencies&
action_dialog_quantity_apply_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_quantity_apply_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall apply_action_dialog_quantity_46b479(
    void* receiver, void* unused_edx, const std::uint8_t* selected) noexcept {
  auto& hooks = dependencies;
  auto* const state = action_state();
  const auto action = selected[0];
  const auto cost = hooks.condition_40c7a9(
      action_entry(action), unused_edx, 0U);
  (void)hooks.current_40e1d0(state, unused_edx);
  const auto initial_binding = hooks.binding_read_40db3e(
      state, unused_edx, action);

  std::array<std::uint32_t, 20> dialog_object{};
  (void)hooks.initialize_object_472e50(dialog_object.data(), unused_edx);
  hooks.begin_capture_463e67(receiver, unused_edx);
  const auto quantity = hooks.calculate_46dd57(
      dialog_object.data(), unused_edx, load_window(receiver), action,
      initial_binding, 0U);
  hooks.end_capture_463e95(receiver, unused_edx);

  if (quantity > 0) {
    const auto old_binding = hooks.binding_read_40db3e(
        state, unused_edx, action);
    hooks.binding_write_40dafb(
        state, unused_edx, action,
        static_cast<std::uint32_t>(old_binding) -
            static_cast<std::uint32_t>(quantity));
    if (static_cast<std::uint32_t>(old_binding) >
        static_cast<std::uint32_t>(quantity)) {
      hooks.redraw_464060(receiver, unused_edx, selected);
    } else {
      hooks.begin_update_463f36(receiver, unused_edx);
      hooks.delete_by_value_463dfa(receiver, unused_edx, selected);
      hooks.layout_4640cd(receiver, unused_edx);
      hooks.end_update_463f67(receiver, unused_edx);
    }
    hooks.add_current_40dbed(
        state, unused_edx,
        cost * static_cast<std::uint32_t>(quantity));
    (void)hooks.set_dialog_int(
        load_window(receiver), 0x475,
        hooks.current_40e1d0(state, unused_edx), 0);
  }

  hooks.destroy_object_472ef0(dialog_object.data(), unused_edx);
}

}  // namespace caocao::native
