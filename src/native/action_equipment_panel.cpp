#include <caocao/native/action_equipment_panel.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <caocao/native/action_list.hpp>
#include <caocao/native/action_dialog_runtime.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_lookup_tables.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kEquipmentSlotCount = 0x44U;
constexpr std::size_t kEquipmentSlotStride = 0x46U;
constexpr std::size_t kEquipmentClassOffset = 0x11U;
constexpr std::uint32_t kEquipmentChildId = 0x521U;
constexpr std::uintptr_t kNativeEquipmentTable = 0x004AF4C0U;

std::array<std::uint8_t, kEquipmentSlotCount * kEquipmentSlotStride>
    equipment_table{};

std::uint8_t load_u8(const void* object, std::size_t offset) noexcept {
  return static_cast<const std::uint8_t*>(object)[offset];
}

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void* __stdcall default_get_dlg_item(
    void* dialog, std::int32_t id) noexcept {
  return static_cast<void*>(::GetDlgItem(static_cast<HWND>(dialog), id));
}

void __cdecl default_refresh_fixed_object() noexcept {
  std::size_t byte_count = 0;
  refresh_action_equipment_object(
      differential_global_object_default_refresh_fixed_object(byte_count), nullptr);
}

void __fastcall default_initialize_list(
    void* object, void* unused_edx, std::uint32_t count,
    const std::uint32_t* values) noexcept {
  assign_action_layout_array(
      object, unused_edx, static_cast<std::uint8_t>(count), values);
}
void __fastcall default_populate_list(void* object, void* unused_edx) noexcept {
  refresh_combat_status_columns(object, unused_edx);
}
void __fastcall default_add_slot(
    void* object, void* unused_edx, std::uint32_t action_index,
    std::uint32_t slot) noexcept {
  (void)unused_edx;
  std::size_t table_size = 0;
  auto* const table = differential_action_equipment_table(table_size);
  (void)table_size;
  (void)insert_action_request(
      object, unused_edx, action_index,
      table + slot * kEquipmentSlotStride);
}
void __fastcall default_refresh_layout(void* object, void* unused_edx) noexcept {
  relayout_action_panel(object, unused_edx);
}
void __fastcall default_select_row(
    void* object, void* unused_edx, std::uint32_t value,
    std::uint32_t preserve_value) noexcept {
  (void)unused_edx;
  store_and_dispatch(object, value, preserve_value);
}

std::intptr_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(static_cast<HWND>(window), message, wparam, lparam);
}

std::uint32_t __fastcall default_slot_byte(
    const void* entry, void*, std::uint32_t class_index) noexcept {
  return action_equipment_slot_byte(entry, nullptr, class_index);
}

std::uint32_t __cdecl default_selected_action() noexcept {
  return selected_action_list_index();
}

std::uint32_t __cdecl default_action_table_entry(
    std::uint32_t index) noexcept {
  return action_identity_table_word_at_index(index);
}

void* __cdecl default_action_record(std::uint32_t index) noexcept {
  return differential_action_record(index);
}

constexpr ActionEquipmentPanelDependencies kDefaultPanelDependencies = {
    &default_get_dlg_item,
    &default_refresh_fixed_object,
};

constexpr ActionEquipmentObjectDependencies kDefaultObjectDependencies = {
    &default_initialize_list,
    &default_populate_list,
    &default_add_slot,
    &default_refresh_layout,
    &default_select_row,
    &default_send_message,
    &default_slot_byte,
    &default_selected_action,
    &default_action_table_entry,
    &default_action_record,
};

ActionEquipmentPanelDependencies panel_dependencies =
    kDefaultPanelDependencies;
ActionEquipmentObjectDependencies object_dependencies =
    kDefaultObjectDependencies;

}  // namespace

ActionEquipmentPanelDependencies&
action_equipment_panel_dependencies() noexcept {
  return panel_dependencies;
}

void reset_action_equipment_panel_dependencies() noexcept {
  panel_dependencies = kDefaultPanelDependencies;
}

ActionEquipmentObjectDependencies&
action_equipment_object_dependencies() noexcept {
  return object_dependencies;
}

void reset_action_equipment_object_dependencies() noexcept {
  object_dependencies = kDefaultObjectDependencies;
}

std::uint32_t __fastcall action_equipment_slot_byte(
    const void* entry, void*, std::uint32_t class_index) noexcept {
  return load_u8(entry, kEquipmentClassOffset + class_index);
}

std::uint8_t* differential_action_equipment_table(
    std::size_t& byte_count) noexcept {
  byte_count = equipment_table.size();
  if (native_image_is_mapped()) {
    return reinterpret_cast<std::uint8_t*>(kNativeEquipmentTable);
  }
  return equipment_table.data();
}

void __fastcall refresh_action_equipment_object(
    void* object, void*) noexcept {
  auto& hooks = action_equipment_object_dependencies();
  if (load_u8(object, 0x14) == 0U) {
    constexpr std::array<std::uint32_t, 2> initial_values = {0U, 2U};
    hooks.initialize_list(object, nullptr, 2U, initial_values.data());
    hooks.populate_list(object, nullptr);
  } else {
    (void)hooks.send_message(load_pointer(object, 0x10), 0x1009U, 0U, 0);
  }

  const auto selected = hooks.selected_action();
  if (selected == 0xFFFFU) return;

  auto* const record = static_cast<const std::uint8_t*>(
      hooks.action_record(hooks.action_table_entry(selected)));
  const auto action_class = static_cast<std::uint32_t>(record_byte_2b(record));
  std::size_t table_size = 0;
  auto* const table = differential_action_equipment_table(table_size);
  (void)table_size;
  for (std::uint32_t slot = 0; slot < kEquipmentSlotCount; ++slot) {
    const auto* const entry = table + slot * kEquipmentSlotStride;
    auto value = hooks.slot_byte(entry, nullptr, action_class);
    if (value == 0U) continue;
    value = hooks.slot_byte(entry, nullptr, action_class);
    if (value <= record_byte_2c(record)) {
      hooks.add_slot(object, nullptr, 0U, slot);
    }
  }
  hooks.refresh_layout(object, nullptr);
  hooks.select_row(object, nullptr, 0U, 0U);
}

void __cdecl refresh_action_equipment_panel(void* dialog) noexcept {
  auto& hooks = action_equipment_panel_dependencies();
  if (hooks.get_dlg_item(dialog, kEquipmentChildId) != nullptr) {
    hooks.refresh_fixed_object();
  }
}

}  // namespace caocao::native
