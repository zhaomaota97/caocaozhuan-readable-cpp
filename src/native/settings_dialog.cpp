#include <caocao/native/settings_dialog.hpp>

#include <caocao/native/action_panel_redraw.hpp>
#include <caocao/native/action_panel_refresh.hpp>
#include <caocao/native/action_records.hpp>
#include <caocao/native/action_search.hpp>
#include <caocao/native/dialog_session.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/settings_tab_switch.hpp>
#include <caocao/native/settings_window_initialization.hpp>
#include <caocao/native/styled_text_renderer.hpp>
#include <caocao/native/window_dialog_content.hpp>
#include <caocao/native/window_paint_forwarders.hpp>
#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSelectedRecordIndex4b7504 = 0x004B7504U;
constexpr std::uintptr_t kRecordIndexTable4b6cf0 = 0x004B6CF0U;
constexpr std::uintptr_t kRecords4a1b68 = 0x004A1B68U;
constexpr std::uintptr_t kPopupWindow4b5fd0 = 0x004B5FD0U;
constexpr std::uintptr_t kPopupMessageWindow4b5fd8 = 0x004B5FD8U;
constexpr std::uintptr_t kMainWindow4b6a68 = 0x004B6A68U;
constexpr std::uintptr_t kSecondaryWindow4b7508 = 0x004B7508U;
constexpr std::uint32_t kActionRecordStride = 0x48U;

void __cdecl default_draw_list_item(
    void* item, std::int32_t mode, std::int32_t* point) noexcept {
  draw_window_list_item_default(item, mode, point);
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall system_set_parent(void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

void __fastcall default_initialize_settings(
    void* action_record, void* unused_edx, void* window) noexcept {
  initialize_settings_window(action_record, unused_edx, window);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(wparam),
      static_cast<LPARAM>(lparam)));
}

void __cdecl default_select_tab(std::int32_t tab) noexcept {
  select_settings_tab(tab);
}

void __cdecl default_draw_owner_draw(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_owner_draw_default(
      device_context, window, mode, nullptr, rectangle);
}

void __cdecl default_draw_default_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default(
      device_context, window, mode, rectangle);
}

void __cdecl default_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default(
      device_context, window, mode, rectangle);
}

void __fastcall default_refresh_panel(
    void* action_record, void* unused_edx, void* window) noexcept {
  refresh_action_panel_default_refresh_panel(action_record, unused_edx, window);
}

void __cdecl default_redraw_controls(void* window) noexcept {
  redraw_action_panel_controls(window);
}

void __cdecl default_reparent_child(void* window) noexcept {
  reparent_child_window(window);
}

void __cdecl default_repaint_window(void* window) noexcept {
  repaint_window_default_refresh_window(window);
}

std::uint32_t __cdecl default_unsigned_subtract(
    std::uint32_t first, std::uint32_t second) noexcept {
  return unsigned_saturating_subtract(first, second);
}

std::uint32_t __cdecl default_signed_sum(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t limit) noexcept {
  return signed_saturating_sum(first, second, limit);
}

void __cdecl default_render_stats(
    void* device_context, void* control,
    const void* action_record) noexcept {
  render_settings_stat_button(
      device_context, control, action_record);
}

void __fastcall default_set_settings_mode(
    void* receiver, void* unused_edx, std::uint32_t mode) noexcept {
  close_forwarded_dialog(receiver, unused_edx, mode);
}

std::uint8_t __fastcall default_find_unit(
    const std::uint16_t* identifier, void* unused_edx) noexcept {
  return find_unit_index_by_action_identity(identifier, unused_edx);
}

std::uint32_t __fastcall default_score_limit_500(
    const void* action_record, void* unused_edx) noexcept {
  return action_score_limit_500(action_record, unused_edx);
}

std::uint32_t __fastcall default_score_limit_250(
    const void* action_record, void* unused_edx) noexcept {
  return action_score_limit_250(action_record, unused_edx);
}

std::uint8_t __cdecl default_action_byte_2d(
    const std::uint8_t* action_record) noexcept {
  return record_byte_2d(action_record);
}

std::uint8_t __cdecl default_test_unit_bits(
    const std::uint8_t* unit_record, std::uint32_t mask) noexcept {
  return test_record_bits_1e(unit_record, mask);
}

std::uint32_t __fastcall default_unit_field_10(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_attack_value(unit_record);
}

std::uint32_t __fastcall default_unit_field_14(
    const void* unit_record, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u32_default_movement_value(unit_record);
}

std::int32_t __stdcall default_get_control_id(void* control) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(control));
}

void* __fastcall default_initialize_block(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept {
  return initialize_render_block_default_initialize_block(
      block, unused_edx, first, second, third, count);
}

std::int32_t __stdcall default_get_client_rectangle(
    void* control, std::int32_t* rectangle) noexcept {
  return ::GetClientRect(static_cast<HWND>(control),
                         reinterpret_cast<RECT*>(rectangle));
}

std::uint32_t __cdecl default_configure_block(
    void* block, std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept {
  return initialize_three_default_configure_block(block, first, second, third);
}

void __fastcall default_render_text(
    void* block, void* unused_edx, void* device_context,
    std::int32_t* rectangle, const char* text,
    std::uint32_t mode) noexcept {
  render_styled_text(
      block, unused_edx, device_context,
      reinterpret_cast<StyledTextRectangle*>(rectangle), text, mode);
}

const SettingsDialogState kDefaultState = {
    reinterpret_cast<std::uint32_t*>(kSelectedRecordIndex4b7504),
    reinterpret_cast<std::uint32_t*>(kRecordIndexTable4b6cf0),
    reinterpret_cast<std::uint8_t*>(kRecords4a1b68),
    reinterpret_cast<void*>(kPopupWindow4b5fd0),
    reinterpret_cast<void*>(kPopupMessageWindow4b5fd8),
    reinterpret_cast<void*>(kMainWindow4b6a68),
    reinterpret_cast<void*>(kSecondaryWindow4b7508),
};

const SettingsDialogDependencies kDefaultDependencies = {
    &default_draw_list_item,
    &system_show_window,
    &system_set_parent,
    &default_initialize_settings,
    &system_send_message,
    &default_select_tab,
    &default_draw_owner_draw,
    &default_draw_default_border,
    &default_draw_styled_border,
    &default_refresh_panel,
    &default_redraw_controls,
    &default_reparent_child,
    &default_repaint_window,
    &default_unsigned_subtract,
    &default_signed_sum,
    &default_render_stats,
};

const SettingsStatDependencies kDefaultStatDependencies = {
    &default_find_unit,
    &default_score_limit_500,
    &default_score_limit_250,
    &default_action_byte_2d,
    &default_test_unit_bits,
    &default_unit_field_10,
    &default_unit_field_14,
    &default_get_control_id,
    &default_initialize_block,
    &default_get_client_rectangle,
    &default_configure_block,
    &default_render_text,
};

const SettingsModeCommandDependencies kDefaultModeDependencies = {
    &default_set_settings_mode,
};

SettingsDialogState current_state = kDefaultState;
SettingsDialogDependencies current_dependencies = kDefaultDependencies;
SettingsModeCommandDependencies current_mode_dependencies =
    kDefaultModeDependencies;
SettingsStatDependencies current_stat_dependencies =
    kDefaultStatDependencies;

const void* selected_record(const SettingsDialogState& state) noexcept {
  const auto selected = *state.selected_record_index;
  const auto index = state.record_index_table[selected];
  return state.records + index * kActionRecordStride;
}

std::uint32_t load_u32_unaligned(const void* pointer) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, pointer, sizeof(value));
  return value;
}

}  // namespace

SettingsDialogState& settings_dialog_state() noexcept {
  return current_state;
}

SettingsDialogDependencies& settings_dialog_dependencies() noexcept {
  return current_dependencies;
}

SettingsModeCommandDependencies&
settings_mode_command_dependencies() noexcept {
  return current_mode_dependencies;
}

SettingsStatDependencies& settings_stat_dependencies() noexcept {
  return current_stat_dependencies;
}

void reset_settings_dialog_state() noexcept {
  current_state = kDefaultState;
}

void reset_settings_dialog_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

void reset_settings_mode_command_dependencies() noexcept {
  current_mode_dependencies = kDefaultModeDependencies;
}

void reset_settings_stat_dependencies() noexcept {
  current_stat_dependencies = kDefaultStatDependencies;
}

std::uint32_t __fastcall dispatch_settings_mode_command(
    void* receiver, void*, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept {
  auto& hooks = current_mode_dependencies;
  if (message == 0x0111U) {
    const auto identifier = static_cast<std::uint32_t>(wparam) & 0xFFFFU;
    switch (identifier) {
      case 0x0507U:
        hooks.set_mode(
            static_cast<std::uint8_t*>(receiver) + 0x24U, nullptr, 1U);
        break;
      case 0x0508U:
        hooks.set_mode(
            static_cast<std::uint8_t*>(receiver) + 0x24U, nullptr, 2U);
        break;
      case 0x0509U:
        hooks.set_mode(
            static_cast<std::uint8_t*>(receiver) + 0x24U, nullptr, 3U);
        break;
      case 0x050BU:
        hooks.set_mode(
            static_cast<std::uint8_t*>(receiver) + 0x24U, nullptr, 4U);
        break;
      default:
        break;
    }
  }

  const auto* const table = *static_cast<void* const*>(receiver);
  using DispatchEntry = std::uint32_t (__fastcall*)(
      void*, void*, std::uint32_t, std::uintptr_t, std::uintptr_t) noexcept;
  const auto dispatch = reinterpret_cast<DispatchEntry>(
      static_cast<void* const*>(table)[1]);
  return dispatch(receiver, nullptr, message, wparam, lparam);
}

std::uint32_t __stdcall dispatch_settings_dialog(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::uintptr_t lparam) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;

  switch (message) {
    case 0x002BU:
      hooks.draw_list_item(
          reinterpret_cast<void*>(lparam), 1, nullptr);
      break;
    case 0x0002U:
      (void)hooks.show_window(state.popup_window_dispatch_settings_dialog, 0);
      (void)hooks.set_parent(state.popup_window_dispatch_settings_dialog, nullptr);
      break;
    case 0x0110U:
      hooks.initialize_settings(
          const_cast<void*>(selected_record(state)), nullptr, window);
      break;
    case 0x004EU: {
      const auto* const notification =
          reinterpret_cast<const std::uint8_t*>(lparam);
      if (load_u32_unaligned(notification + 8) != 0xFFFFFDD9U) break;
      const auto control = load_u32_unaligned(notification);
      const auto tab = hooks.send_message(
          reinterpret_cast<void*>(static_cast<std::uintptr_t>(control)),
          0x130BU, 0, 0);
      hooks.select_tab(static_cast<std::int32_t>(tab));
      break;
    }
    case 0x0135U:
      hooks.draw_owner_draw(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), 1, nullptr);
      break;
    case 0x0111U: {
      const auto identifier = static_cast<std::uint32_t>(wparam) & 0xFFFFU;
      if (identifier == 0x403U) {
        *state.selected_record_index = hooks.unsigned_subtract(
            *state.selected_record_index, 1);
        hooks.refresh_panel(
            const_cast<void*>(selected_record(state)), nullptr, window);
        hooks.redraw_controls(window);
      } else if (identifier > 0U && identifier <= 2U) {
        (void)hooks.show_window(window, 0);
      } else if (identifier == 0x404U) {
        const auto next = hooks.signed_sum(
            *state.selected_record_index, 1, 0x200U);
        if (state.record_index_table[next] < 0x200U) {
          *state.selected_record_index = next;
          hooks.refresh_panel(
              const_cast<void*>(selected_record(state)), nullptr,
              state.secondary_window);
          hooks.redraw_controls(window);
        }
      }
      break;
    }
    case 0x0112U:
      if (wparam == 0xF120U) {
        (void)hooks.send_message(
            state.popup_message_window, 6U, 1U, 0);
        (void)hooks.send_message(state.main_window_settings_dialog_state, 6U, 1U, 0);
      }
      break;
    case 0x030FU:
      hooks.reparent_child(window);
      break;
    case 0x0136U:
      hooks.draw_default_border(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), 1, nullptr);
      break;
    case 0x0138U:
      hooks.draw_styled_border(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), 1, nullptr);
      hooks.render_stats(
          reinterpret_cast<void*>(wparam),
          reinterpret_cast<void*>(lparam), selected_record(state));
      break;
    case 0x0311U:
      hooks.repaint_window(window);
      break;
    default:
      break;
  }
  return 0;
}

void __cdecl render_settings_stat_button(
    void* device_context, void* control,
    const void* action_record) noexcept {
  auto& hooks = current_stat_dependencies;
  constexpr std::array<std::uint32_t, 3> kControlIds = {
      0x560U, 0x564U, 0x565U,
  };
  const auto unit_index = hooks.find_unit(
      static_cast<const std::uint16_t*>(action_record), nullptr);
  std::array<std::uint32_t, 3> modes = {1U, 3U, 5U};
  std::array<std::uint32_t, 3> values = {
      hooks.score_limit_500(action_record, nullptr),
      hooks.score_limit_250(action_record, nullptr),
      hooks.action_byte_2d(
          static_cast<const std::uint8_t*>(action_record)),
  };
  std::array<std::uint32_t, 3> secondary = {
      hooks.score_limit_500(action_record, nullptr),
      hooks.score_limit_250(action_record, nullptr),
      100U,
  };

  if (unit_index != 0xFFU) {
    const auto* const unit_record =
        differential_unit_record(unit_index);
    if (hooks.test_unit_bits(unit_record, 0x10U) != 0U) {
      modes[0] = 2U;
    }
    if (hooks.test_unit_bits(unit_record, 0x04U) != 0U) {
      modes[1] = 4U;
    }
    values[0] = hooks.unit_field_10(unit_record, nullptr);
    values[1] = hooks.unit_field_14(unit_record, nullptr);
  }

  const auto control_id = hooks.get_control_id(control);
  std::size_t selected = 0;
  while (selected < kControlIds.size() &&
         static_cast<std::int32_t>(kControlIds[selected]) != control_id) {
    ++selected;
  }
  if (selected == kControlIds.size()) return;

  std::array<std::uint32_t,
             (0x26U + sizeof(std::uint32_t) - 1U) /
                 sizeof(std::uint32_t)>
      block{};
  (void)hooks.initialize_block(
      block.data(), nullptr, 0U, 0U, 0U, 0x26U);
  std::array<std::int32_t, 4> rectangle{};
  (void)hooks.get_client_rectangle(control, rectangle.data());
  (void)hooks.configure_block(
      block.data(), values[selected], secondary[selected],
      secondary[selected]);
  hooks.render_text(
      block.data(), nullptr, device_context, rectangle.data(), nullptr,
      modes[selected]);
}

}  // namespace caocao::native
