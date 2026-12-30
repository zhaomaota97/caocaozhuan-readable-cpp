#include <caocao/native/action_dialog_runtime.hpp>

#include <caocao/native/action_equipment_panel.hpp>
#include <caocao/native/action_list.hpp>
#include <caocao/native/action_panel_runtime.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/item_card_text_metric.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/record_validation.hpp>
#include <caocao/native/styled_text_renderer.hpp>
#include <caocao/native/window_state.hpp>

#include <windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeActionImageList = 0x00492E18U;
constexpr std::uintptr_t kNativeStatusImageList = 0x00492E0CU;

void* __stdcall default_get_item(void* dialog, int item_id) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), item_id);
}

std::int32_t __stdcall default_get_client_rect(
    void* window, void* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

void __fastcall default_paint_panel(
    void* render_block, void* unused_edx, void* device_context,
    const void* rectangle, const char* text, std::uint32_t mode) noexcept {
  render_styled_text(
      render_block, unused_edx, device_context,
      reinterpret_cast<StyledTextRectangle*>(const_cast<void*>(rectangle)), text,
      mode);
}

std::uint32_t __fastcall default_action_reach(
    void* object, void*, std::int32_t action_index) noexcept {
  return query_action_reach(object, nullptr, action_index);
}

std::uint32_t __fastcall default_read_limit_field(void* object, void*) noexcept {
  return field_u32_default_movement_value(object);
}

void __fastcall default_process_draw_item(
    void* object, void* unused_edx, void* draw_item) noexcept {
  draw_action_panel_item(object, unused_edx, draw_item);
}

std::uint32_t __fastcall default_availability(
    void* object, void* unused_edx, std::int32_t action_index) noexcept {
  return can_use_action(object, unused_edx, action_index);
}

std::uint32_t __fastcall default_lookup_identity(
    void* object, void*, std::int32_t action_index) noexcept {
  return lookup_action_record(object, nullptr, action_index);
}

std::uint32_t __stdcall default_set_text_color(
    void* device_context, std::uint32_t color) noexcept {
  return ::SetTextColor(static_cast<HDC>(device_context), color);
}

void* __fastcall default_get_image_list(void* holder, void*) noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      field_u32_add_available_actions(holder)));
}

std::uint32_t __fastcall default_virtual_width(
    void* object, void* unused_edx, std::uint32_t index) noexcept {
  return static_cast<std::uint32_t>(
      measure_item_card_text_width(object, unused_edx, index));
}

std::uint8_t* __fastcall default_copy_string(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept {
  return copy_c_string(destination, source);
}

void __fastcall default_relayout(void* object, void*) noexcept {
  relayout_action_panel(object, nullptr);
}

std::int32_t __stdcall default_redraw_window(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept {
  return ::RedrawWindow(static_cast<HWND>(window),
                        static_cast<const RECT*>(rectangle),
                        static_cast<HRGN>(region), flags);
}

std::uint32_t __fastcall default_marker_present(
    void* record, void*, std::int32_t marker) noexcept {
  return record_has_marker(record, nullptr, marker);
}

std::uint8_t __fastcall default_marker_value(
    void* record, void*, std::int32_t marker) noexcept {
  return record_marker_value(record, nullptr, marker);
}

std::uint32_t __fastcall default_read_unit_index(
    void* object, void*) noexcept {
  return field_u32_add_available_actions(object);
}

constexpr ActionDialogRuntimeDependencies kDefaultDependencies = {
    &default_get_item,
    &default_get_client_rect,
    &default_paint_panel,
    &default_action_reach,
    &default_read_limit_field,
    &default_process_draw_item,
    &default_availability,
    &default_lookup_identity,
    &default_set_text_color,
    &default_get_image_list,
    &refresh_action_dialog_columns,
    &default_virtual_width,
    &default_copy_string,
    &default_relayout,
    &default_redraw_window,
    &default_marker_present,
    &default_marker_value,
    &default_read_unit_index,
};

ActionDialogRuntimeDependencies dependencies = kDefaultDependencies;
std::array<std::uint8_t, 4> image_list_holder{};
std::array<std::uint8_t, 4> stat_image_list_holder{};

struct ActionColumnRecord {
  std::uint32_t sentinel;
  std::uint32_t style;
  std::uint32_t width;
  const char* text;
};

struct ActionColumnMapping {
  std::uint32_t style;
  const char* text;
};

constexpr std::array<ActionColumnMapping, 13> kRuntimeColumnMappings{{
    {0U, "\xC3\xFB\xB3\xC6"},
    {1U, "Lv"},
    {1U, "Exp"},
    {2U, "\xCA\xF4\xD0\xD4"},
    {2U, "\xB9\xA6\xD0\xA7"},
    {1U, "\xD0\xA7\xB9\xFB"},
    {1U, "\xBC\xDB\xB8\xF1"},
    {1U, "\xD7\xDC\xCA\xFD"},
    {2U, "\xD7\xB0\xB1\xB8"},
    {1U, "\xC2\xF4\xBC\xDB"},
    {2U, "\xCC\xD8\xCA\xE2\xD0\xA7\xB9\xFB"},
    {1U, "\xBF\xE2\xB4\xE6"},
    {2U, "\xB3\xD6\xD3\xD0\xD5\xDF"},
}};

constexpr std::array<ActionColumnMapping, 3> kCombatStatusMappings{{
    {0U, "\xB2\xDF\xC2\xD4\xC3\xFB"},
    {2U, "\xD0\xA7\xB9\xFB"},
    {1U, "MP"},
}};

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

}  // namespace

ActionDialogRuntimeDependencies&
action_dialog_runtime_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_runtime_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* action_dialog_runtime_image_list_holder() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<void*>(kNativeActionImageList);
  }
  return image_list_holder.data();
}

void* action_dialog_runtime_stat_image_list_holder() noexcept {
  if (native_image_is_mapped()) {
    return reinterpret_cast<void*>(kNativeStatusImageList);
  }
  return stat_image_list_holder.data();
}

std::uint32_t __fastcall paint_action_dialog_item_default_paint_item(
    void* object, void*, void* device_context, void* window) noexcept {
  auto& hooks = dependencies;
  void* const item = hooks.get_item(load_pointer(object, 0x0cU), 0x564);
  if (window != item) return 0U;

  std::array<std::int32_t, 4> rectangle{};
  (void)hooks.get_client_rect(window, rectangle.data());
  hooks.paint_panel(static_cast<std::uint8_t*>(object) + 0x54U, nullptr,
                    device_context, rectangle.data(), nullptr, 9U);
  return 0U;
}

std::uint32_t __fastcall can_use_action(
    void* object, void*, std::int32_t action_index) noexcept {
  if (action_index < 0) return 0U;
  auto& hooks = dependencies;
  const auto reach = query_action_reach(object, nullptr, action_index);
  const auto limit = hooks.read_limit_field(load_pointer(object, 0x50U),
                                            nullptr);
  return reach <= limit ? 1U : 0U;
}

void __fastcall color_action_draw_item(
    void* object, void*, void* draw_item) noexcept {
  auto& hooks = dependencies;
  hooks.process_draw_item(object, nullptr, draw_item);

  const auto action_index = static_cast<std::int32_t>(load_u32(draw_item, 0x08U));
  const auto selected = get_send_message_entry()(
      load_pointer(object, 0x10U), 0x102cU,
      static_cast<std::uintptr_t>(static_cast<std::uint32_t>(action_index)),
      2) == 2;
  const auto identity = hooks.lookup_identity(object, nullptr, action_index);
  if (!selected) {
    const auto* const record = reinterpret_cast<const std::uint8_t*>(
        static_cast<std::uintptr_t>(identity));
    if (hooks.availability(object, nullptr, action_index) != 0U &&
        record[1] == 0xc8U) {
      (void)hooks.set_text_color(load_pointer(draw_item, 0x18U), 0x00ff0000U);
    }
  }
}

void __fastcall refresh_action_dialog_image_list(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  void* const image_list = hooks.get_image_list(
      action_dialog_runtime_image_list_holder(), nullptr);
  (void)get_send_message_entry()(
      load_pointer(object, 0x10U), 0x1003U, 1U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(image_list)));
  hooks.refresh_columns(object, nullptr);
}

void __fastcall refresh_combat_status_columns(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto count = static_cast<const std::uint8_t*>(object)[0x14U];
  const auto* const layout = static_cast<const std::uint32_t*>(
      load_pointer(object, 0x18U));

  for (std::uint32_t index = 0; index < count; ++index) {
    std::array<std::uint8_t, 16> text{};
    ActionColumnRecord record{};
    record.sentinel = 0x0fU;
    record.width = hooks.virtual_width(object, nullptr, index);
    const auto value = layout[index];
    if (value < kCombatStatusMappings.size()) {
      const auto& mapping = kCombatStatusMappings[value];
      (void)hooks.copy_string(
          text.data(), nullptr,
          reinterpret_cast<const std::uint8_t*>(mapping.text));
      record.style = mapping.style;
    }
    record.text = reinterpret_cast<const char*>(text.data());
    (void)get_send_message_entry()(
        load_pointer(object, 0x10U), 0x101bU, index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&record)));
  }

  hooks.relayout(object, nullptr);
  void* const image_list = hooks.get_image_list(
      action_dialog_runtime_stat_image_list_holder(), nullptr);
  (void)get_send_message_entry()(
      load_pointer(object, 0x10U), 0x1003U, 1U,
      static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(image_list)));
}

void __fastcall refresh_action_reach(
    void* object, void*, std::int32_t action_index) noexcept {
  auto& hooks = dependencies;
  std::uint32_t reach = 0U;
  if (action_index >= 0 &&
      hooks.availability(object, nullptr, action_index) != 0U) {
    reach = query_action_reach(object, nullptr, action_index);
  }
  const auto limit = hooks.read_limit_field(load_pointer(object, 0x50U),
                                            nullptr);
  const auto remaining = static_cast<std::uint32_t>(limit - reach);
  std::memcpy(static_cast<std::uint8_t*>(object) + 0x54U, &remaining,
              sizeof(remaining));
  void* const item = hooks.get_item(load_pointer(object, 0x0cU), 0x564);
  (void)hooks.redraw_window(item, nullptr, nullptr, 1U);
}

std::uint32_t __fastcall query_action_reach(
    void* object, void*, std::int32_t action_index) noexcept {
  auto& hooks = dependencies;
  const auto table_index = hooks.lookup_identity(object, nullptr, action_index);
  std::size_t table_size = 0;
  const auto* const equipment_table =
      differential_action_equipment_table(table_size);
  (void)table_size;
  std::uint32_t reach = equipment_table[
      static_cast<std::uintptr_t>(table_index) * 0x46U + 0x0eU];

  auto* const record = differential_action_record(
      hooks.read_unit_index(load_pointer(object, 0x50U), nullptr));
  if (hooks.marker_present(record, nullptr, 0x31) != 0U) {
    auto* const marker_record = differential_action_record(
        hooks.read_unit_index(load_pointer(object, 0x50U), nullptr));
    const auto divisor = static_cast<std::int32_t>(
        hooks.marker_value(marker_record, nullptr, 0x31));
    auto divided = static_cast<std::int32_t>(reach);
    divided /= divisor;
    reach = static_cast<std::uint32_t>(divided);
  }
  return reach;
}

void __fastcall refresh_action_dialog_columns(
    void* object, void*) noexcept {
  auto& hooks = dependencies;
  const auto count = static_cast<const std::uint8_t*>(object)[0x14U];
  const auto* const layout = static_cast<const std::uint32_t*>(
      load_pointer(object, 0x18U));

  for (std::uint32_t index = 0; index < count; ++index) {
    std::array<std::uint8_t, 16> text{};
    ActionColumnRecord record{};
    record.sentinel = 0x0fU;
    record.width = hooks.virtual_width(object, nullptr, index);
    const auto value = layout[index];
    if (value < kRuntimeColumnMappings.size()) {
      const auto& mapping = kRuntimeColumnMappings[value];
      (void)hooks.copy_string(
          text.data(), nullptr,
          reinterpret_cast<const std::uint8_t*>(mapping.text));
      record.style = mapping.style;
    }
    record.text = reinterpret_cast<const char*>(text.data());
    hooks.relayout(object, nullptr);
    (void)get_send_message_entry()(
        load_pointer(object, 0x10U), 0x101bU, index,
        static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(&record)));
  }
}

}  // namespace caocao::native
