#include <caocao/native/action_dialog_setup.hpp>

#include <caocao/native/wrapper_helpers.hpp>
#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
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
constexpr std::uintptr_t kActionSourceTable = 0x004A1B68U;
constexpr std::size_t kActionSourceStride = 0x48U;
constexpr std::uint32_t kActionSourceCount = 0xAEU;
constexpr std::uintptr_t kConditionTable = 0x004A1140U;
constexpr std::uintptr_t kCurrentClassTable = 0x004AEB68U;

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
  assign_action_layout_array(
      receiver, nullptr, static_cast<std::uint8_t>(count),
      static_cast<const std::uint32_t*>(values));
}

void __fastcall reset_menu(void* receiver, void*) noexcept {
  refresh_action_dialog_image_list(receiver, nullptr);
}

std::int32_t __fastcall fill_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  return fill_action_dialog_records(
      receiver, nullptr, records, filter, predicate, fill_values);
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

void __fastcall fill_commands(
    void* receiver, void*, void* records) noexcept {
  (void)fill_action_command_records(receiver, nullptr, records);
}

std::int32_t __fastcall populate_action_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  return populate_current_class_action_records(
      receiver, nullptr, records, filter, predicate, fill_values);
}

std::int32_t __fastcall fill_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  return fill_action_dialog_selection_records(
      receiver, nullptr, records, filter, predicate, fill_values);
}

std::int32_t __fastcall fill_class_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate) noexcept {
  return fill_action_class_selection_records(
      receiver, nullptr, records, filter, predicate);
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
    &fill_selection_records,
    &fill_class_selection_records,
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

std::uint8_t __fastcall default_read_action_name(
    void* table, void*, std::uint32_t index) noexcept {
  return indexed_byte_invoke_slot_1(table, index);
}

std::uint8_t __fastcall default_read_action_kind(
    void* table, void*, std::uint32_t index) noexcept {
  return indexed_byte_invoke_slot_2(table, index);
}

std::uint8_t __fastcall default_read_action_extra(
    void* table, void*, std::uint32_t index) noexcept {
  return indexed_byte_invoke_slot_3(table, index);
}

std::uint8_t __fastcall default_read_action_index(
    void* table, void*, std::uint32_t index) noexcept {
  return indexed_byte_main(table, index);
}

std::uint32_t __fastcall default_read_class_index(
    const void* game_record, void*) noexcept {
  return unsigned_byte_half(game_record);
}

std::uint32_t __fastcall default_evaluate_action_condition(
    void* owner, void*, std::uint8_t action) noexcept {
  return evaluate_action_condition_value(owner, action);
}

std::uint8_t __fastcall default_read_condition_band(
    const void* condition, void*) noexcept {
  return nested_state_band(condition);
}

constexpr ActionDialogRecordFillDependencies
    kDefaultRecordFillDependencies = {
        &default_read_action_name,
        &default_read_action_kind,
        &default_read_action_extra,
        &default_read_action_index,
        &default_read_class_index,
        &default_evaluate_action_condition,
        &default_read_condition_band,
        &default_notify_command_window,
        &default_insert_command_record,
};

ActionDialogRecordFillDependencies record_fill_dependencies =
    kDefaultRecordFillDependencies;

bool __cdecl default_action_is_available(std::uint32_t index) noexcept {
  return action_record_configuration_is_clear(index);
}

std::uint8_t __fastcall default_read_source_name(
    void* record, void*, std::uint32_t filter) noexcept {
  return record_triple_2e(static_cast<const std::uint8_t*>(record), filter);
}

std::uint8_t __fastcall default_read_source_kind(
    void* record, void*, std::uint32_t filter) noexcept {
  return record_triple_2f(static_cast<const std::uint8_t*>(record), filter);
}

std::uint8_t __fastcall default_read_source_extra(
    void* record, void*, std::uint32_t filter) noexcept {
  return record_triple_30(static_cast<const std::uint8_t*>(record), filter);
}

constexpr ActionDialogClassSelectionFillDependencies
    kDefaultClassSelectionFillDependencies = {
        &default_action_is_available,
        &default_read_source_name,
        &default_read_source_kind,
        &default_read_source_extra,
        &default_evaluate_action_condition,
        &default_notify_command_window,
        &default_insert_command_record,
};

ActionDialogClassSelectionFillDependencies class_selection_fill_dependencies =
    kDefaultClassSelectionFillDependencies;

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

ActionDialogRecordFillDependencies&
action_dialog_record_fill_dependencies() noexcept {
  return record_fill_dependencies;
}

void reset_action_dialog_record_fill_dependencies() noexcept {
  record_fill_dependencies = kDefaultRecordFillDependencies;
}

ActionDialogClassSelectionFillDependencies&
action_dialog_class_selection_fill_dependencies() noexcept {
  return class_selection_fill_dependencies;
}

void reset_action_dialog_class_selection_fill_dependencies() noexcept {
  class_selection_fill_dependencies =
      kDefaultClassSelectionFillDependencies;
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

void __fastcall initialize_class_action_dialog_records(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  auto* const bytes = static_cast<std::uint8_t*>(receiver);
  if (bytes[kModeOffset] == 0U) {
    constexpr std::array<std::uint32_t, 7> kActionOrder = {
        0, 12, 3, 5, 1, 2, 10,
    };
    hooks.initialize_list_action_dialog_setup_dependencies(
        receiver, nullptr, 7, kActionOrder.data());
    hooks.reset_menu(receiver, nullptr);
  } else {
    hooks.send_message(
        load_value<void*>(receiver, kWindowOffset), kRebuildMessage, 0, 0);
  }
  (void)hooks.fill_selection_records(
      receiver, nullptr, bytes + 0x50U, 0xffU, nullptr, 1);
  hooks.set_current(receiver, nullptr, 0, 0);
  std::int32_t inserted = 0;
  std::uint8_t filter = 0;
  while (filter < 3U) {
    const auto output_index =
        static_cast<std::uint32_t>(inserted) + 200U;
    const auto offset = output_index * 12U;
    inserted = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(inserted) +
        static_cast<std::uint32_t>(hooks.fill_class_selection_records(
            receiver, nullptr, bytes + 0x50U + offset, filter, nullptr)));
    ++filter;
  }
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

std::int32_t __fastcall fill_action_dialog_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  auto& hooks = action_dialog_record_fill_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(records);
  auto* const action_table =
      reinterpret_cast<void*>(kCommandBindingTable);
  std::int32_t inserted = 0;

  if (fill_values != 0) {
    for (std::uint32_t index = 0; index < 200U; ++index) {
      auto* const record = bytes + index * 8U;
      record[0] = hooks.read_action_name(action_table, nullptr, index);
      record[1] = static_cast<std::uint8_t>(index);
      record[2] = hooks.read_action_kind(action_table, nullptr, index);
      record[3] = hooks.read_action_extra(action_table, nullptr, index);
      const auto value = predicate == nullptr
                             ? 1U
                             : hooks.evaluate_condition(
                                   const_cast<void*>(predicate), nullptr,
                                   record[0]);
      store_value<std::uint32_t>(record, 4U, value);
    }
  }

  const auto requested_class = static_cast<std::uint8_t>(filter);
  for (std::uint32_t index = 0; index < 200U; ++index) {
    auto* const record = bytes + index * 8U;
    if (record[0] == 0xFFU) continue;
    const auto condition = reinterpret_cast<const void*>(
        kConditionTable + static_cast<std::uintptr_t>(record[0]) * 0x19U);
    const auto condition_class = hooks.condition_band(condition, nullptr);
    if (condition_class != requested_class && requested_class != 0xFFU) {
      continue;
    }

    const auto action = static_cast<std::uint32_t>(
        hooks.notify_window(receiver, nullptr));
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  (void)unused_edx;
  return inserted;
}

std::int32_t __fastcall fill_action_dialog_selection_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  auto& hooks = action_dialog_record_fill_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(records);
  auto* const action_table = reinterpret_cast<void*>(kCommandBindingTable);
  std::int32_t inserted = 0;

  if (fill_values != 0) {
    for (std::uint32_t index = 0; index < 200U; ++index) {
      auto* const record = bytes + index * 12U;
      record[0] = hooks.read_action_name(action_table, nullptr, index);
      record[1] = static_cast<std::uint8_t>(index);
      record[2] = hooks.read_action_kind(action_table, nullptr, index);
      record[3] = hooks.read_action_extra(action_table, nullptr, index);
      const auto value = predicate == nullptr
                             ? 1U
                             : hooks.evaluate_condition(
                                   const_cast<void*>(predicate), nullptr,
                                   record[0]);
      store_value<std::uint32_t>(record, 4U, value);
      store_value<std::uint32_t>(record, 8U, 0xffffffffU);
    }
  }

  const auto requested_class = static_cast<std::uint8_t>(filter);
  for (std::uint32_t index = 0; index < 200U; ++index) {
    auto* const record = bytes + index * 12U;
    if (record[0] == 0xFFU) continue;
    const auto condition = reinterpret_cast<const void*>(
        kConditionTable + static_cast<std::uintptr_t>(record[0]) * 0x19U);
    const auto condition_class = hooks.condition_band(condition, nullptr);
    if (condition_class != requested_class && requested_class != 0xFFU) {
      continue;
    }

    const auto action = static_cast<std::uint32_t>(
        hooks.notify_window(receiver, nullptr));
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  (void)unused_edx;
  return inserted;
}

std::int32_t __fastcall fill_action_class_selection_records(
    void* receiver, void*, void* records, std::uint32_t filter,
    const void* predicate) noexcept {
  auto& hooks = action_dialog_class_selection_fill_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(records);
  const auto requested_filter = filter & 0xffU;
  std::int32_t inserted = 0;

  for (std::uint32_t source = 0; source < kActionSourceCount; ++source) {
    if (!hooks.is_available(source)) continue;

    auto* const source_record = reinterpret_cast<void*>(
        kActionSourceTable + static_cast<std::uintptr_t>(source) *
                                 kActionSourceStride);
    auto* const record = bytes + static_cast<std::uintptr_t>(inserted) * 12U;
    record[0] = hooks.read_name(source_record, nullptr, requested_filter);
    record[1] = static_cast<std::uint8_t>(inserted);
    record[2] = hooks.read_kind(source_record, nullptr, requested_filter);
    record[3] = hooks.read_extra(source_record, nullptr, requested_filter);
    // The recovered binary uses the source index (not the compacted output
    // index) for both the predicate byte and its dword result. Preserve that
    // observable layout even when earlier 0xFF entries create a gap.
    auto* const predicate_record =
        bytes + static_cast<std::uintptr_t>(source) * 12U;
    const auto value = predicate == nullptr
                           ? 1U
                           : hooks.evaluate_condition(
                                 const_cast<void*>(predicate), nullptr,
                                 predicate_record[0]);
    store_value<std::uint32_t>(predicate_record, 4U, value);
    store_value<std::uint32_t>(record, 8U, source);

    if (record[0] == 0xFFU) continue;
    const auto action = static_cast<std::uint32_t>(
        hooks.notify_window(receiver, nullptr));
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  return inserted;
}

std::int32_t __fastcall populate_current_class_action_records(
    void* receiver, void* unused_edx, void* records, std::uint32_t filter,
    const void* predicate, std::int32_t fill_values) noexcept {
  auto& hooks = action_dialog_record_fill_dependencies();
  auto* const bytes = static_cast<std::uint8_t*>(records);
  auto* const game_record =
      reinterpret_cast<void*>(kCommandBindingTable);
  const auto class_index = hooks.read_class_index(game_record, nullptr) & 0xFFU;
  auto* const class_table = reinterpret_cast<void*>(
      kCurrentClassTable + static_cast<std::uintptr_t>(class_index) * 0x28U);
  std::int32_t inserted = 0;

  if (fill_values != 0) {
    for (std::uint32_t index = 0; index < 16U; ++index) {
      auto* const record = bytes + index * 8U;
      record[0] = hooks.read_action_index(class_table, nullptr, index);
      record[1] = static_cast<std::uint8_t>(index);
      record[2] = 1U;
      record[3] = 0U;
      const auto value = predicate == nullptr
                             ? 1U
                             : hooks.evaluate_condition(
                                   const_cast<void*>(predicate), nullptr,
                                   record[0]);
      store_value<std::uint32_t>(record, 4U, value);
    }
  }

  const auto requested_class = static_cast<std::uint8_t>(filter);
  for (std::uint32_t index = 0; index < 16U; ++index) {
    auto* const record = bytes + index * 8U;
    if (record[0] == 0xFFU) continue;
    const auto condition = reinterpret_cast<const void*>(
        kConditionTable + static_cast<std::uintptr_t>(record[0]) * 0x19U);
    const auto condition_class = hooks.condition_band(condition, nullptr);
    if (condition_class != requested_class && requested_class != 0xFFU) {
      continue;
    }

    const auto action = static_cast<std::uint32_t>(
        hooks.notify_window(receiver, nullptr));
    (void)hooks.insert_record(receiver, nullptr, action, record);
    ++inserted;
  }
  (void)unused_edx;
  return inserted;
}

}  // namespace caocao::native
